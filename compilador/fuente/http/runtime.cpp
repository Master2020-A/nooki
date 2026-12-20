#include "nooki/http/runtime.hpp"

#include <string>

namespace nooki::http {

std::string_view fuente_runtime_http() {
    static const std::string fuente =
        std::string(R"NOOKI(/* HTTP sobre TCP.

   Un identificador es la dirección de un objeto, como en hilos, red y json.
   Cliente: `pedir` arma y envía la petición, lee la respuesta entera y la
   devuelve como un objeto consultable. Servidor: `servidor` escucha en
   loopback, `atender` lee una petición y `responder` contesta.

   Cliente con http:// y https:// (TLS del sistema: OpenSSL en Unix, SChannel en
   Windows). La conexión se cierra tras cada respuesta. */

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET nooki_ht_socket;
#define NOOKI_HT_INVALIDO INVALID_SOCKET
#else
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
typedef int nooki_ht_socket;
#define NOOKI_HT_INVALIDO (-1)
#endif

#include <time.h>

/* --- TLS de cliente (`https://`) ---
   Se declara aquí y se implementa al final con la librería del sistema. */
typedef struct nooki_ht_tls nooki_ht_tls;
static nooki_ht_tls* nooki_ht_tls_abrir(nooki_ht_socket s, const char* host);
static int nooki_ht_tls_enviar(nooki_ht_tls* t, const char* datos, size_t largo);
static int nooki_ht_tls_recibir(nooki_ht_tls* t, char* datos, size_t largo);
static void nooki_ht_tls_cerrar(nooki_ht_tls* t);

/* --- TLS de servidor: `escuchar_seguro` --- */
typedef struct nooki_ht_tls_srv nooki_ht_tls_srv;
static nooki_ht_tls_srv* nooki_ht_tls_servidor_abrir(const char* certificado, const char* clave);
static void nooki_ht_tls_servidor_cerrar(nooki_ht_tls_srv* s);
static nooki_ht_tls* nooki_ht_tls_aceptar(nooki_ht_tls_srv* s, nooki_ht_socket socket);

typedef struct {
    char* datos;
    size_t largo;
    size_t capacidad;
} nooki_ht_texto;

static void nooki_ht_agregar(nooki_ht_texto* t, const char* datos, size_t largo) {
    if (t->largo + largo + 1 > t->capacidad) {
        size_t nueva = t->capacidad == 0 ? 256 : t->capacidad;
        while (nueva < t->largo + largo + 1) {
            nueva = nueva * 2;
        }
        char* mas = (char*)realloc(t->datos, nueva);
        if (mas == NULL) {
            return;
        }
        t->datos = mas;
        t->capacidad = nueva;
    }
    memcpy(t->datos + t->largo, datos, largo);
    t->largo = t->largo + largo;
    t->datos[t->largo] = '\0';
}

static char* nooki_ht_copiar_rango(const char* datos, size_t largo) {
    char* copia = (char*)malloc(largo + 1);
    if (copia == NULL) {
        return NULL;
    }
    memcpy(copia, datos, largo);
    copia[largo] = '\0';
    return copia;
}

static void nooki_ht_cerrar_socket(nooki_ht_socket s) {
    if (s == NOOKI_HT_INVALIDO) {
        return;
    }
#if defined(_WIN32)
    closesocket(s);
#else
    close(s);
#endif
}

static void nooki_ht_iniciar(void) {
#if defined(_WIN32)
    static int hecho = 0;
    if (!hecho) {
        WSADATA datos;
        WSAStartup(MAKEWORD(2, 2), &datos);
        hecho = 1;
    }
#endif
}

static int nooki_ht_enviar_todo(nooki_ht_socket s, nooki_ht_tls* tls, const char* datos,
                                size_t largo) {
    size_t enviados = 0;
    while (enviados < largo) {
        const int salio = tls != NULL
                              ? nooki_ht_tls_enviar(tls, datos + enviados, largo - enviados)
                              : (int)send(s, datos + enviados, (int)(largo - enviados), 0);
        if (salio <= 0) {
            return 0;
        }
        enviados = enviados + (size_t)salio;
    }
    return 1;
}

/* Lee del canal: con TLS pasa por el descifrado. */
static int nooki_ht_recibir(nooki_ht_socket s, nooki_ht_tls* tls, char* datos, size_t largo) {
    if (tls != NULL) {
        return nooki_ht_tls_recibir(tls, datos, largo);
    }
    return (int)recv(s, datos, (int)largo, 0);
}

static int nooki_ht_mayusculas_iguales(const char* a, const char* b) {
    while (*b != '\0') {
        char x = *a;
        char y = *b;
        if (x >= 'A' && x <= 'Z') {
            x = (char)(x - 'A' + 'a');
        }
        if (y >= 'A' && y <= 'Z') {
            y = (char)(y - 'A' + 'a');
        }
        if (x != y) {
            return 0;
        }
        a = a + 1;
        b = b + 1;
    }
    return 1;
}

/* El número que sigue a «Content-Length:» en el bloque de cabeceras, o -1. */
static long long nooki_ht_largo_cuerpo(const char* datos, size_t hasta) {
    const char* p = datos;
    const char* fin = datos + hasta;
    while (p < fin) {
        const char* salto = strstr(p, "\r\n");
        if (salto == NULL || salto >= fin) {
            break;
        }
        if (nooki_ht_mayusculas_iguales(p, "content-length:")) {
            const char* v = p + 15;
            while (v < salto && (*v == ' ' || *v == '\t')) {
                v = v + 1;
            }
            long long n = 0;
            while (v < salto && *v >= '0' && *v <= '9') {
                n = n * 10 + (*v - '0');
                v = v + 1;
            }
            return n;
        }
        p = salto + 2;
    }
    return -1;
}

/* El código de estado de «HTTP/1.1 200 OK», o 0 si no se reconoce. */
static long long nooki_ht_codigo(const char* datos, size_t hasta) {
    size_t i = 0;
    while (i < hasta && datos[i] != ' ') {
        i = i + 1;
    }
    if (i >= hasta) {
        return 0;
    }
    i = i + 1;
    long long codigo = 0;
    int digitos = 0;
    while (i < hasta && datos[i] >= '0' && datos[i] <= '9') {
        codigo = codigo * 10 + (datos[i] - '0');
        digitos = digitos + 1;
        i = i + 1;
    }
    return digitos > 0 ? codigo : 0;
}

static const char* nooki_ht_razon(long long estado) {
    switch (estado) {
        case 200:
            return "OK";
        case 201:
            return "Created";
        case 204:
            return "No Content";
        case 301:
            return "Moved Permanently";
        case 302:
            return "Found";
        case 303:
            return "See Other";
        case 400:
            return "Bad Request";
        case 401:
            return "Unauthorized";
        case 403:
            return "Forbidden";
        case 404:
            return "Not Found";
        case 405:
            return "Method Not Allowed";
        case 500:
            return "Internal Server Error";
        default:
            return "OK";
    }
}

/* --- Cabeceras --- */

#if defined(_MSC_VER)
#define NOOKI_HT_HILO __declspec(thread)
#else
#define NOOKI_HT_HILO _Thread_local
#endif

/* ¿Aparece la aguja, sin distinguir mayúsculas, en el texto? */
static int nooki_ht_contiene_mayusculas(const char* texto, const char* aguja) {
    if (texto == NULL || aguja == NULL || aguja[0] == '\0') {
        return 0;
    }
    for (const char* p = texto; *p != '\0'; ++p) {
        if (nooki_ht_mayusculas_iguales(p, aguja)) {
            return 1;
        }
    }
    return 0;
}

/* El valor de una cabecera, sin distinguir mayúsculas; vacío si no está. Se
   copia a un búfer del hilo: el llamante lo pasa a `nooki_texto` enseguida. */
const char* nooki_ht_cabecera(const char* cabeceras, const char* nombre) {
    static NOOKI_HT_HILO char valor[1024];
    valor[0] = '\0';
    if (cabeceras == NULL || nombre == NULL || nombre[0] == '\0') {
        return valor;
    }
    const size_t largo_nombre = strlen(nombre);
    const char* p = cabeceras;
    while (*p != '\0') {
        const char* salto = strstr(p, "\r\n");
        const size_t largo = salto != NULL ? (size_t)(salto - p) : strlen(p);
        if (largo > largo_nombre && p[largo_nombre] == ':' &&
            nooki_ht_mayusculas_iguales(p, nombre)) {
            const char* v = p + largo_nombre + 1;
            const char* fin = p + largo;
            while (v < fin && (*v == ' ' || *v == '\t')) {
                v = v + 1;
            }
            while (fin > v && (fin[-1] == ' ' || fin[-1] == '\t')) {
                fin = fin - 1;
            }
            size_t n = (size_t)(fin - v);
            if (n > sizeof(valor) - 1) {
                n = sizeof(valor) - 1;
            }
            memcpy(valor, v, n);
            valor[n] = '\0';
            return valor;
        }
        if (salto == NULL) {
            break;
        }
        p = salto + 2;
    }
    return valor;
}

/* Conexiones abiertas de un servidor: una misma conexión puede traer varias
   peticiones (keep-alive). Se guarda lo que llegue de más en su búfer. */
#define NOOKI_HT_CUPO 24
/* Segundos que se deja abierta una conexión de servidor sin uso. */
#define NOOKI_HT_OCIOSA 30

typedef struct {
    nooki_ht_socket s;
    nooki_ht_tls* tls;
    char* datos;
    size_t largo;
    size_t capacidad;
    int ocupada;
    time_t visto;
} nooki_ht_conexion;

typedef struct {
    nooki_ht_socket escucha;
    long long puerto;
    nooki_ht_tls_srv* tls_srv;
    nooki_ht_conexion conexiones[NOOKI_HT_CUPO];
} nooki_ht_oyente;

/* Cierra una conexión del servidor y suelta lo que tenga, TLS incluido. */
static void nooki_ht_conexion_cerrar(nooki_ht_conexion* c) {
    if (c->tls != NULL) {
        nooki_ht_tls_cerrar(c->tls);
        c->tls = NULL;
    }
    if (c->s != NOOKI_HT_INVALIDO) {
        nooki_ht_cerrar_socket(c->s);
        c->s = NOOKI_HT_INVALIDO;
    }
    free(c->datos);
    c->datos = NULL;
    c->largo = 0;
    c->capacidad = 0;
}

typedef struct nooki_ht {
    int es_peticion;
    int http11;
    long long estado;
    char* metodo;
    char* ruta;
    char* cuerpo;
    char* cabeceras;
    nooki_ht_socket conexion;
    nooki_ht_tls* tls;
    nooki_ht_oyente* oyente;
    int indice_conexion;
} nooki_ht;

static nooki_ht* nooki_ht_nuevo(void) {
    nooki_ht* r = (nooki_ht*)calloc(1, sizeof(nooki_ht));
    if (r != NULL) {
        r->conexion = NOOKI_HT_INVALIDO;
        r->indice_conexion = -1;
    }
    return r;
}

static void nooki_ht_destruir(nooki_ht* r) {
    if (r == NULL) {
        return;
    }
    if (r->conexion != NOOKI_HT_INVALIDO) {
        if (r->oyente != NULL && r->indice_conexion >= 0 &&
            r->indice_conexion < NOOKI_HT_CUPO) {
            /* Petición de servidor sin responder: se cierra su conexión. */
            nooki_ht_conexion* c = &r->oyente->conexiones[r->indice_conexion];
            nooki_ht_conexion_cerrar(c);
            c->ocupada = 0;
        } else {
            if (r->tls != NULL) {
                nooki_ht_tls_cerrar(r->tls);
            }
            nooki_ht_cerrar_socket(r->conexion);
        }
    }
    free(r->metodo);
    free(r->ruta);
    free(r->cuerpo);
    free(r->cabeceras);
    free(r);
}
)NOOKI") +
        R"NOOKI(
/* --- Cliente --- */

/* Junta los trozos de un cuerpo «chunked». Deja en `consumidos` cuántos bytes
   crudos ocupaban, o -1 si todavía no está entero. */
static nooki_ht_texto nooki_ht_juntar_trozos(const char* datos, size_t largo,
                                             long long* consumidos) {
    nooki_ht_texto salida = {NULL, 0, 0};
    size_t i = 0;
    *consumidos = -1;
    for (;;) {
        size_t fin = i;
        while (fin < largo && datos[fin] != '\r' && datos[fin] != '\n') {
            fin = fin + 1;
        }
        if (fin >= largo) {
            break;
        }
        long long tamano = 0;
        int digitos = 0;
        for (size_t k = i; k < fin; ++k) {
            const char c = datos[k];
            int valor = -1;
            if (c >= '0' && c <= '9') {
                valor = c - '0';
            } else if (c >= 'a' && c <= 'f') {
                valor = c - 'a' + 10;
            } else if (c >= 'A' && c <= 'F') {
                valor = c - 'A' + 10;
            } else {
                break;
            }
            tamano = tamano * 16 + valor;
            digitos = digitos + 1;
        }
        if (digitos == 0) {
            break;
        }
        /* El tamaño va en su línea: se salta solo su fin de línea, no todos los
           que haya (el cuerpo de un trozo puede empezar con un salto). */
        size_t j = fin;
        if (j < largo && datos[j] == '\r' && j + 1 < largo && datos[j + 1] == '\n') {
            j = j + 2;
        } else if (j < largo && (datos[j] == '\r' || datos[j] == '\n')) {
            j = j + 1;
        }
        if (tamano == 0) {
            /* Fin de los trozos: se saltan las cabeceras finales hasta la línea en blanco
               (`0\r\n\r\n` termina aquí mismo). */
            int listo = 0;
            while (j < largo) {
                if (datos[j] == '\r' && j + 1 < largo && datos[j + 1] == '\n') {
                    j = j + 2;
                    listo = 1;
                    break;
                }
                if (datos[j] == '\n') {
                    j = j + 1;
                    listo = 1;
                    break;
                }
                const char* salto = strstr(datos + j, "\r\n");
                if (salto == NULL) {
                    break;
                }
                j = (size_t)(salto - datos) + 2;
            }
            if (listo) {
                *consumidos = (long long)j;
            }
            break;
        }
        if ((long long)(largo - j) < tamano) {
            break;
        }
        nooki_ht_agregar(&salida, datos + j, (size_t)tamano);
        i = j + (size_t)tamano;
        if (i + 1 < largo && datos[i] == '\r' && datos[i + 1] == '\n') {
            i = i + 2;
        } else if (i < largo && datos[i] == '\n') {
            i = i + 1;
        } else {
            break;
        }
    }
    return salida;
}

/* Pone `cuerpo` en la respuesta: si viene con trozos, se juntan. */
static void nooki_ht_poner_cuerpo(nooki_ht* r, const char* datos, size_t largo) {
    free(r->cuerpo);
    r->cuerpo = NULL;
    if (nooki_ht_contiene_mayusculas(nooki_ht_cabecera(r->cabeceras, "Transfer-Encoding"),
                                     "chunked")) {
        nooki_ht_texto cuerpo = {NULL, 0, 0};
        long long consumidos = 0;
        cuerpo = nooki_ht_juntar_trozos(datos, largo, &consumidos);
        r->cuerpo = nooki_ht_copiar_rango(cuerpo.datos == NULL ? "" : cuerpo.datos, cuerpo.largo);
        free(cuerpo.datos);
    } else {
        r->cuerpo = nooki_ht_copiar_rango(datos, largo);
    }
}

/* Lee toda la respuesta: cabeceras hasta el bloque vacío y el cuerpo que diga
   Content-Length, los trozos, o hasta que el servidor cierre si no lo dice. */
static nooki_ht* nooki_ht_leer_respuesta(nooki_ht_socket s, nooki_ht_tls* tls) {
    nooki_ht_texto todo = {NULL, 0, 0};
    size_t hasta = 0;
    for (;;) {
        char parte[4096];
        const int leido = nooki_ht_recibir(s, tls, parte, sizeof(parte));
        if (leido <= 0) {
            break;
        }
        nooki_ht_agregar(&todo, parte, (size_t)leido);
        if (todo.datos == NULL) {
            break;
        }
        const char* fin_cabeceras = strstr(todo.datos, "\r\n\r\n");
        if (fin_cabeceras != NULL) {
            hasta = (size_t)(fin_cabeceras - todo.datos) + 4;
            const long long esperado = nooki_ht_largo_cuerpo(todo.datos, hasta);
            if (esperado >= 0 && (long long)todo.largo >= (long long)hasta + esperado) {
                break;
            }
        }
    }
    if (todo.datos == NULL || hasta == 0) {
        free(todo.datos);
        return NULL;
    }
    nooki_ht* r = nooki_ht_nuevo();
    if (r == NULL) {
        free(todo.datos);
        return NULL;
    }
    r->estado = nooki_ht_codigo(todo.datos, hasta);
    const char* fin_linea = strstr(todo.datos, "\r\n");
    const size_t inicio = fin_linea != NULL ? (size_t)(fin_linea - todo.datos) + 2 : hasta;
    r->cabeceras = nooki_ht_copiar_rango(todo.datos + inicio, hasta - inicio);
    nooki_ht_poner_cuerpo(r, todo.datos + hasta, todo.largo - hasta);
    free(todo.datos);
    return r;
}

long long nooki_ht_pedir(const char* metodo, const char* url, const char* cuerpo_datos,
                         const char* cabeceras_extra) {
    nooki_ht_iniciar();
    if (url == NULL) {
        return 0;
    }
    const char* p = url;
    int seguro = 0;
    if (strncmp(p, "https://", 8) == 0) {
        seguro = 1;
        p = p + 8;
    } else if (strncmp(p, "http://", 7) == 0) {
        p = p + 7;
    }
    const char* host_inicio = p;
    while (*p != '\0' && *p != '/' && *p != ':') {
        p = p + 1;
    }
    const size_t largo_host = (size_t)(p - host_inicio);
    if (largo_host == 0 || largo_host >= 256) {
        return 0;
    }
    char host[256];
    memcpy(host, host_inicio, largo_host);
    host[largo_host] = '\0';
    long long puerto = seguro ? 443 : 80;
    if (*p == ':') {
        p = p + 1;
        long long n = 0;
        int hay = 0;
        while (*p >= '0' && *p <= '9') {
            n = n * 10 + (*p - '0');
            p = p + 1;
            hay = 1;
        }
        if (!hay) {
            return 0;
        }
        puerto = n;
    }
    const char* ruta = *p == '/' ? p : "/";

    struct addrinfo pista;
    memset(&pista, 0, sizeof(pista));
    pista.ai_family = AF_INET;
    pista.ai_socktype = SOCK_STREAM;
    char texto_puerto[16];
    snprintf(texto_puerto, sizeof(texto_puerto), "%lld", puerto);
    struct addrinfo* resultado = NULL;
    if (getaddrinfo(host, texto_puerto, &pista, &resultado) != 0 || resultado == NULL) {
        return 0;
    }
    nooki_ht_socket s =
        socket(resultado->ai_family, resultado->ai_socktype, resultado->ai_protocol);
    if (s == NOOKI_HT_INVALIDO) {
        freeaddrinfo(resultado);
        return 0;
    }
    if (connect(s, resultado->ai_addr, (int)resultado->ai_addrlen) != 0) {
        freeaddrinfo(resultado);
        nooki_ht_cerrar_socket(s);
        return 0;
    }
    freeaddrinfo(resultado);
    nooki_ht_tls* tls = NULL;
    if (seguro) {
        tls = nooki_ht_tls_abrir(s, host);
        if (tls == NULL) {
            nooki_ht_cerrar_socket(s);
            return 0;
        }
    }

    const char* metodo_real = (metodo != NULL && metodo[0] != '\0') ? metodo : "GET";
    nooki_ht_texto peticion = {NULL, 0, 0};
    nooki_ht_agregar(&peticion, metodo_real, strlen(metodo_real));
    nooki_ht_agregar(&peticion, " ", 1);
    nooki_ht_agregar(&peticion, ruta, strlen(ruta));
    nooki_ht_agregar(&peticion, " HTTP/1.1\r\nHost: ", strlen(" HTTP/1.1\r\nHost: "));
    nooki_ht_agregar(&peticion, host, strlen(host));
    if (puerto != (seguro ? 443 : 80)) {
        char parte[32];
        snprintf(parte, sizeof(parte), ":%lld", puerto);
        nooki_ht_agregar(&peticion, parte, strlen(parte));
    }
    nooki_ht_agregar(&peticion, "\r\nConnection: close\r\n", strlen("\r\nConnection: close\r\n"));
    if (cuerpo_datos != NULL && cuerpo_datos[0] != '\0') {
        char parte[64];
        snprintf(parte, sizeof(parte), "Content-Length: %zu\r\n", strlen(cuerpo_datos));
        nooki_ht_agregar(&peticion, parte, strlen(parte));
    }
    if (cabeceras_extra != NULL && cabeceras_extra[0] != '\0') {
        nooki_ht_agregar(&peticion, cabeceras_extra, strlen(cabeceras_extra));
        const size_t largo_extra = strlen(cabeceras_extra);
        if (largo_extra > 0 && cabeceras_extra[largo_extra - 1] != '\n') {
            nooki_ht_agregar(&peticion, "\r\n", 2);
        }
    }
    nooki_ht_agregar(&peticion, "\r\n", 2);
    if (cuerpo_datos != NULL) {
        nooki_ht_agregar(&peticion, cuerpo_datos, strlen(cuerpo_datos));
    }
    int enviado = 1;
    if (peticion.datos != NULL) {
        enviado = nooki_ht_enviar_todo(s, tls, peticion.datos, peticion.largo);
    }
    free(peticion.datos);
    if (!enviado) {
        if (tls != NULL) {
            nooki_ht_tls_cerrar(tls);
        }
        nooki_ht_cerrar_socket(s);
        return 0;
    }
    nooki_ht* respuesta = nooki_ht_leer_respuesta(s, tls);
    if (tls != NULL) {
        nooki_ht_tls_cerrar(tls);
    }
    nooki_ht_cerrar_socket(s);
    return (long long)(size_t)respuesta;
}
)NOOKI" +
        R"NOOKI(
/* --- Sesión de cliente: una conexión para varias peticiones --- */

typedef struct {
    nooki_ht_socket s;
    nooki_ht_tls* tls;
    char* host;
    long long puerto;
    int seguro;
    char* datos;
    size_t largo;
    size_t capacidad;
} nooki_ht_sesion;

static nooki_ht_sesion* nooki_ht_sesion_de(long long id) {
    return (nooki_ht_sesion*)(size_t)id;
}

static void nooki_ht_sesion_soltar_socket(nooki_ht_sesion* ses) {
    if (ses->tls != NULL) {
        nooki_ht_tls_cerrar(ses->tls);
        ses->tls = NULL;
    }
    if (ses->s != NOOKI_HT_INVALIDO) {
        nooki_ht_cerrar_socket(ses->s);
        ses->s = NOOKI_HT_INVALIDO;
    }
    ses->largo = 0;
    if (ses->datos != NULL) {
        ses->datos[0] = '\0';
    }
}

static int nooki_ht_sesion_abrir(nooki_ht_sesion* ses) {
    struct addrinfo pista;
    memset(&pista, 0, sizeof(pista));
    pista.ai_family = AF_INET;
    pista.ai_socktype = SOCK_STREAM;
    char texto_puerto[16];
    snprintf(texto_puerto, sizeof(texto_puerto), "%lld", ses->puerto);
    struct addrinfo* resultado = NULL;
    if (getaddrinfo(ses->host, texto_puerto, &pista, &resultado) != 0 || resultado == NULL) {
        return 0;
    }
    nooki_ht_socket s =
        socket(resultado->ai_family, resultado->ai_socktype, resultado->ai_protocol);
    if (s == NOOKI_HT_INVALIDO) {
        freeaddrinfo(resultado);
        return 0;
    }
    if (connect(s, resultado->ai_addr, (int)resultado->ai_addrlen) != 0) {
        freeaddrinfo(resultado);
        nooki_ht_cerrar_socket(s);
        return 0;
    }
    freeaddrinfo(resultado);
    if (ses->seguro) {
        nooki_ht_tls* tls = nooki_ht_tls_abrir(s, ses->host);
        if (tls == NULL) {
            nooki_ht_cerrar_socket(s);
            return 0;
        }
        ses->tls = tls;
    }
    ses->s = s;
    ses->largo = 0;
    if (ses->datos != NULL) {
        ses->datos[0] = '\0';
    }
    return 1;
}

static long long nooki_ht_conectar_con(const char* host, long long puerto, int seguro) {
    nooki_ht_iniciar();
    if (host == NULL || host[0] == '\0' || puerto <= 0 || puerto > 65535) {
        return 0;
    }
    nooki_ht_sesion* ses = (nooki_ht_sesion*)calloc(1, sizeof(nooki_ht_sesion));
    if (ses == NULL) {
        return 0;
    }
    ses->s = NOOKI_HT_INVALIDO;
    ses->seguro = seguro;
    ses->host = nooki_ht_copiar_rango(host, strlen(host));
    ses->puerto = puerto;
    if (ses->host == NULL || !nooki_ht_sesion_abrir(ses)) {
        free(ses->host);
        free(ses);
        return 0;
    }
    return (long long)(size_t)ses;
}

long long nooki_ht_conectar(const char* host, long long puerto) {
    return nooki_ht_conectar_con(host, puerto, 0);
}

long long nooki_ht_conectar_seguro(const char* host, long long puerto) {
    return nooki_ht_conectar_con(host, puerto, 1);
}

void nooki_ht_cerrar_sesion(long long id) {
    nooki_ht_sesion* ses = nooki_ht_sesion_de(id);
    if (ses == NULL) {
        return;
    }
    nooki_ht_sesion_soltar_socket(ses);
    free(ses->host);
    free(ses->datos);
    free(ses);
}

/* Añade a la sesión lo que llegue; 0 si el servidor cerró. */
static int nooki_ht_sesion_recibir(nooki_ht_sesion* ses) {
    char parte[4096];
    const int leido = nooki_ht_recibir(ses->s, ses->tls, parte, sizeof(parte));
    if (leido <= 0) {
        return 0;
    }
    if (ses->largo + (size_t)leido + 1 > ses->capacidad) {
        size_t nueva = ses->capacidad == 0 ? 8192 : ses->capacidad * 2;
        while (nueva < ses->largo + (size_t)leido + 1) {
            nueva = nueva * 2;
        }
        char* datos = (char*)realloc(ses->datos, nueva);
        if (datos == NULL) {
            return 0;
        }
        ses->datos = datos;
        ses->capacidad = nueva;
    }
    memcpy(ses->datos + ses->largo, parte, (size_t)leido);
    ses->largo += (size_t)leido;
    ses->datos[ses->largo] = '\0';
    return 1;
}

/* Lee una respuesta de la sesión con su búfer; deja lo que sobre para la
   siguiente petición. NULL si no llega a completarse. */
static nooki_ht* nooki_ht_leer_respuesta_sesion(nooki_ht_sesion* ses) {
    for (;;) {
        size_t hasta = 0;
        int cabeceras = 0;
        for (size_t i = 0; i + 3 < ses->largo; ++i) {
            if (ses->datos[i] == '\r' && ses->datos[i + 1] == '\n' &&
                ses->datos[i + 2] == '\r' && ses->datos[i + 3] == '\n') {
                hasta = i + 4;
                cabeceras = 1;
                break;
            }
        }
        int trozos = 0;
        long long esperado = -1;
        if (cabeceras) {
            const char* fin_linea = strstr(ses->datos, "\r\n");
            const size_t inicio =
                fin_linea != NULL ? (size_t)(fin_linea - ses->datos) + 2 : hasta;
            char* bloque = nooki_ht_copiar_rango(ses->datos + inicio, hasta - inicio);
            if (bloque != NULL) {
                trozos = nooki_ht_contiene_mayusculas(
                    nooki_ht_cabecera(bloque, "Transfer-Encoding"), "chunked");
                free(bloque);
            }
            if (!trozos) {
                esperado = nooki_ht_largo_cuerpo(ses->datos, hasta);
            }
        }

        size_t total = 0;
        int listo = 0;
        int por_cierre = 0;
        if (cabeceras) {
            if (trozos) {
                long long consumidos = 0;
                nooki_ht_texto cuerpo =
                    nooki_ht_juntar_trozos(ses->datos + hasta, ses->largo - hasta, &consumidos);
                free(cuerpo.datos);
                if (consumidos >= 0) {
                    total = hasta + (size_t)consumidos;
                    listo = 1;
                }
            } else if (esperado >= 0) {
                if (ses->largo >= hasta + (size_t)esperado) {
                    total = hasta + (size_t)esperado;
                    listo = 1;
                }
            }
        }
        if (!listo) {
            if (!nooki_ht_sesion_recibir(ses)) {
                /* El servidor cerró: sin longitud ni trozos, lo que queda es el cuerpo. */
                if (cabeceras && esperado < 0 && !trozos) {
                    total = ses->largo;
                    listo = 1;
                    por_cierre = 1;
                }
            }
        }
        if (!listo) {
            if (ses->s == NOOKI_HT_INVALIDO) {
                return NULL;
            }
            continue;
        }

        nooki_ht* r = nooki_ht_nuevo();
        if (r == NULL) {
            return NULL;
        }
        r->estado = nooki_ht_codigo(ses->datos, hasta);
        const char* fin = strstr(ses->datos, "\r\n");
        const size_t ini = fin != NULL ? (size_t)(fin - ses->datos) + 2 : hasta;
        r->cabeceras = nooki_ht_copiar_rango(ses->datos + ini, hasta - ini);
        nooki_ht_poner_cuerpo(r, ses->datos + hasta, total - hasta);
        int cerrar = por_cierre;
        if (nooki_ht_contiene_mayusculas(nooki_ht_cabecera(r->cabeceras, "Connection"), "close")) {
            cerrar = 1;
        }
        if (strncmp(ses->datos, "HTTP/1.0", 8) == 0 &&
            !nooki_ht_contiene_mayusculas(nooki_ht_cabecera(r->cabeceras, "Connection"),
                                          "keep-alive")) {
            cerrar = 1;
        }
        if (cerrar) {
            nooki_ht_sesion_soltar_socket(ses);
        } else {
            const size_t resto = ses->largo - total;
            if (resto > 0) {
                memmove(ses->datos, ses->datos + total, resto);
            }
            ses->largo = resto;
            if (ses->datos != NULL) {
                ses->datos[ses->largo] = '\0';
            }
        }
        return r;
    }
}

long long nooki_ht_pedir_en(long long sesion, const char* metodo, const char* ruta,
                            const char* cuerpo_datos, const char* cabeceras_extra) {
    nooki_ht_iniciar();
    nooki_ht_sesion* ses = nooki_ht_sesion_de(sesion);
    if (ses == NULL) {
        return 0;
    }
    const char* metodo_real = (metodo != NULL && metodo[0] != '\0') ? metodo : "GET";
    char camino[2048];
    if (ruta == NULL || ruta[0] == '\0') {
        snprintf(camino, sizeof(camino), "/");
    } else if (ruta[0] == '/') {
        snprintf(camino, sizeof(camino), "%.2047s", ruta);
    } else {
        snprintf(camino, sizeof(camino), "/%.2046s", ruta);
    }
    for (int intento = 0; intento < 2; ++intento) {
        if (ses->s == NOOKI_HT_INVALIDO && !nooki_ht_sesion_abrir(ses)) {
            return 0;
        }
        nooki_ht_texto peticion = {NULL, 0, 0};
        nooki_ht_agregar(&peticion, metodo_real, strlen(metodo_real));
        nooki_ht_agregar(&peticion, " ", 1);
        nooki_ht_agregar(&peticion, camino, strlen(camino));
        nooki_ht_agregar(&peticion, " HTTP/1.1\r\nHost: ", strlen(" HTTP/1.1\r\nHost: "));
        nooki_ht_agregar(&peticion, ses->host, strlen(ses->host));
        if (ses->puerto != (ses->seguro ? 443 : 80)) {
            char parte[32];
            snprintf(parte, sizeof(parte), ":%lld", ses->puerto);
            nooki_ht_agregar(&peticion, parte, strlen(parte));
        }
        nooki_ht_agregar(&peticion, "\r\n", 2);
        if (cabeceras_extra == NULL ||
            !nooki_ht_contiene_mayusculas(cabeceras_extra, "Connection:")) {
            nooki_ht_agregar(&peticion, "Connection: keep-alive\r\n",
                             strlen("Connection: keep-alive\r\n"));
        }
        if (cuerpo_datos != NULL && cuerpo_datos[0] != '\0') {
            char parte[64];
            snprintf(parte, sizeof(parte), "Content-Length: %zu\r\n", strlen(cuerpo_datos));
            nooki_ht_agregar(&peticion, parte, strlen(parte));
        }
        if (cabeceras_extra != NULL && cabeceras_extra[0] != '\0') {
            nooki_ht_agregar(&peticion, cabeceras_extra, strlen(cabeceras_extra));
            const size_t largo_extra = strlen(cabeceras_extra);
            if (largo_extra > 0 && cabeceras_extra[largo_extra - 1] != '\n') {
                nooki_ht_agregar(&peticion, "\r\n", 2);
            }
        }
        nooki_ht_agregar(&peticion, "\r\n", 2);
        if (cuerpo_datos != NULL) {
            nooki_ht_agregar(&peticion, cuerpo_datos, strlen(cuerpo_datos));
        }
        int enviado = 0;
        if (peticion.datos != NULL) {
            enviado = nooki_ht_enviar_todo(ses->s, ses->tls, peticion.datos, peticion.largo);
        }
        free(peticion.datos);
        nooki_ht* respuesta = NULL;
        if (enviado) {
            respuesta = nooki_ht_leer_respuesta_sesion(ses);
        }
        if (respuesta != NULL) {
            return (long long)(size_t)respuesta;
        }
        /* Falló: puede que el servidor cerrara la conexión inactiva; se reintenta una vez. */
        nooki_ht_sesion_soltar_socket(ses);
    }
    return 0;
}
)NOOKI" +
        R"NOOKI(
/* --- Servidor --- */

static long long nooki_ht_servidor_con(long long puerto, const char* certificado,
                                          const char* clave) {
    nooki_ht_iniciar();
    nooki_ht_tls_srv* tls_srv = NULL;
    if (certificado != NULL) {
        tls_srv = nooki_ht_tls_servidor_abrir(certificado, clave == NULL ? "" : clave);
        if (tls_srv == NULL) {
            return 0;
        }
    }
    nooki_ht_socket s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == NOOKI_HT_INVALIDO) {
        nooki_ht_tls_servidor_cerrar(tls_srv);
        return 0;
    }
    int activo = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (const char*)&activo, sizeof(activo));
    struct sockaddr_in direccion;
    memset(&direccion, 0, sizeof(direccion));
    direccion.sin_family = AF_INET;
    direccion.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    direccion.sin_port = htons((unsigned short)puerto);
    if (bind(s, (struct sockaddr*)&direccion, sizeof(direccion)) != 0 ||
        listen(s, 8) != 0) {
        nooki_ht_cerrar_socket(s);
        nooki_ht_tls_servidor_cerrar(tls_srv);
        return 0;
    }
    socklen_t largo = sizeof(direccion);
    if (getsockname(s, (struct sockaddr*)&direccion, &largo) != 0) {
        nooki_ht_cerrar_socket(s);
        nooki_ht_tls_servidor_cerrar(tls_srv);
        return 0;
    }
    nooki_ht_oyente* sv = (nooki_ht_oyente*)calloc(1, sizeof(nooki_ht_oyente));
    if (sv == NULL) {
        nooki_ht_cerrar_socket(s);
        nooki_ht_tls_servidor_cerrar(tls_srv);
        return 0;
    }
    sv->escucha = s;
    sv->puerto = (long long)ntohs(direccion.sin_port);
    sv->tls_srv = tls_srv;
    for (int i = 0; i < NOOKI_HT_CUPO; ++i) {
        sv->conexiones[i].s = NOOKI_HT_INVALIDO;
    }
    return (long long)(size_t)sv;
}

long long nooki_ht_servidor(long long puerto) {
    return nooki_ht_servidor_con(puerto, NULL, NULL);
}

long long nooki_ht_servidor_seguro(long long puerto, const char* certificado,
                                   const char* clave) {
    return nooki_ht_servidor_con(puerto, certificado, clave);
}

long long nooki_ht_puerto(long long id) {
    nooki_ht_oyente* sv = (nooki_ht_oyente*)(size_t)id;
    return sv == NULL ? 0 : sv->puerto;
}

void nooki_ht_cerrar(long long id) {
    nooki_ht_oyente* sv = (nooki_ht_oyente*)(size_t)id;
    if (sv == NULL) {
        return;
    }
    nooki_ht_cerrar_socket(sv->escucha);
    for (int i = 0; i < NOOKI_HT_CUPO; ++i) {
        nooki_ht_conexion_cerrar(&sv->conexiones[i]);
        sv->conexiones[i].ocupada = 0;
    }
    if (sv->tls_srv != NULL) {
        nooki_ht_tls_servidor_cerrar(sv->tls_srv);
    }
    free(sv);
}

/* Añade al búfer de la conexión lo que llegue; falso si cerró el otro extremo. */
static int nooki_ht_recibir_mas(nooki_ht_conexion* c) {
    char parte[4096];
    const int leido = nooki_ht_recibir(c->s, c->tls, parte, sizeof(parte));
    if (leido <= 0) {
        return 0;
    }
    if (c->largo + (size_t)leido + 1 > c->capacidad) {
        size_t nueva = c->capacidad == 0 ? 8192 : c->capacidad * 2;
        while (nueva < c->largo + (size_t)leido + 1) {
            nueva *= 2;
        }
        char* datos = (char*)realloc(c->datos, nueva);
        if (datos == NULL) {
            return 0;
        }
        c->datos = datos;
        c->capacidad = nueva;
    }
    memcpy(c->datos + c->largo, parte, (size_t)leido);
    c->largo += (size_t)leido;
    c->datos[c->largo] = '\0';
    return 1;
}

/* Si el búfer tiene una petición completa, la extrae y deja el resto. */
static nooki_ht* nooki_ht_extraer(nooki_ht_oyente* sv, int indice) {
    nooki_ht_conexion* c = &sv->conexiones[indice];
    size_t hasta = 0;
    int completo = 0;
    for (size_t i = 0; i + 3 < c->largo; ++i) {
        if (c->datos[i] == '\r' && c->datos[i + 1] == '\n' && c->datos[i + 2] == '\r' &&
            c->datos[i + 3] == '\n') {
            hasta = i + 4;
            completo = 1;
            break;
        }
    }
    if (!completo) {
        return NULL;
    }
    long long esperado = nooki_ht_largo_cuerpo(c->datos, hasta);
    if (esperado < 0) {
        esperado = 0;
    }
    const size_t total = hasta + (size_t)esperado;
    if (c->largo < total) {
        return NULL;
    }

    nooki_ht* r = nooki_ht_nuevo();
    if (r == NULL) {
        return NULL;
    }
    const char* fin_linea = strstr(c->datos, "\r\n");
    const char* espacio = strchr(c->datos, ' ');
    const size_t largo_metodo =
        (espacio != NULL && (fin_linea == NULL || espacio < fin_linea))
            ? (size_t)(espacio - c->datos)
            : 0;
    r->metodo = nooki_ht_copiar_rango(c->datos, largo_metodo);
    const char* inicio_ruta = espacio != NULL ? espacio + 1 : c->datos;
    const char* fin_ruta = strchr(inicio_ruta, ' ');
    if (fin_ruta == NULL || (fin_linea != NULL && fin_ruta > fin_linea)) {
        fin_ruta = fin_linea != NULL ? fin_linea : inicio_ruta;
    }
    r->ruta = nooki_ht_copiar_rango(inicio_ruta, (size_t)(fin_ruta - inicio_ruta));
    const size_t inicio_cabeceras =
        fin_linea != NULL ? (size_t)(fin_linea - c->datos) + 2 : hasta;
    r->cabeceras =
        nooki_ht_copiar_rango(c->datos + inicio_cabeceras, hasta - inicio_cabeceras);
    r->cuerpo = nooki_ht_copiar_rango(c->datos + hasta, total - hasta);
    r->es_peticion = 1;
    const char* version = strstr(c->datos, " HTTP/1.1");
    r->http11 = version != NULL && version < c->datos + total;
    r->conexion = c->s;
    r->tls = c->tls;
    r->oyente = sv;
    r->indice_conexion = indice;
    c->ocupada = 1;
    c->visto = time(NULL);
    const size_t resto = c->largo - total;
    if (resto > 0) {
        memmove(c->datos, c->datos + total, resto);
    }
    c->largo = resto;
    if (c->datos != NULL) {
        c->datos[c->largo] = '\0';
    }
    return r;
}

long long nooki_ht_atender(long long id) {
    nooki_ht_oyente* sv = (nooki_ht_oyente*)(size_t)id;
    if (sv == NULL) {
        return 0;
    }
    for (;;) {
        /* Una conexión ya abierta puede traer la siguiente petición en el búfer. */
        for (int i = 0; i < NOOKI_HT_CUPO; ++i) {
            nooki_ht_conexion* c = &sv->conexiones[i];
            if (c->s == NOOKI_HT_INVALIDO || c->ocupada || c->largo == 0) {
                continue;
            }
            nooki_ht* r = nooki_ht_extraer(sv, i);
            if (r != NULL) {
                return (long long)(size_t)r;
            }
        }

        fd_set lectura;
        FD_ZERO(&lectura);
        FD_SET(sv->escucha, &lectura);
        nooki_ht_socket maximo = sv->escucha;
        for (int i = 0; i < NOOKI_HT_CUPO; ++i) {
            nooki_ht_conexion* c = &sv->conexiones[i];
            if (c->s == NOOKI_HT_INVALIDO || c->ocupada) {
                continue;
            }
            FD_SET(c->s, &lectura);
            if (c->s > maximo) {
                maximo = c->s;
            }
        }
        struct timeval espera;
        espera.tv_sec = 5;
        espera.tv_usec = 0;
        const int listos = select((int)(maximo + 1), &lectura, NULL, NULL, &espera);
        if (listos < 0) {
            return 0;
        }
        if (listos == 0) {
            /* Sin novedades: se cierran las conexiones que llevan mucho sin usar. */
            const time_t ahora = time(NULL);
            for (int i = 0; i < NOOKI_HT_CUPO; ++i) {
                nooki_ht_conexion* c = &sv->conexiones[i];
                if (c->s == NOOKI_HT_INVALIDO || c->ocupada) {
                    continue;
                }
                if (ahora - c->visto > NOOKI_HT_OCIOSA) {
                    nooki_ht_conexion_cerrar(c);
                }
            }
            continue;
        }

        if (FD_ISSET(sv->escucha, &lectura)) {
            nooki_ht_socket nueva = accept(sv->escucha, NULL, NULL);
            if (nueva != NOOKI_HT_INVALIDO) {
                int hueco = -1;
                for (int i = 0; i < NOOKI_HT_CUPO; ++i) {
                    if (sv->conexiones[i].s == NOOKI_HT_INVALIDO) {
                        hueco = i;
                        break;
                    }
                }
                if (hueco < 0) {
                    /* Sin cupo: se cierra la conexión inactiva más antigua para hacer sitio. */
                    int vieja = -1;
                    for (int i = 0; i < NOOKI_HT_CUPO; ++i) {
                        nooki_ht_conexion* c = &sv->conexiones[i];
                        if (c->s == NOOKI_HT_INVALIDO || c->ocupada) {
                            continue;
                        }
                        if (vieja < 0 || c->visto < sv->conexiones[vieja].visto) {
                            vieja = i;
                        }
                    }
                    if (vieja >= 0) {
                        nooki_ht_conexion* c = &sv->conexiones[vieja];
                        nooki_ht_conexion_cerrar(c);
                        hueco = vieja;
                    }
                }
                if (hueco < 0) {
                    /* Todas ocupadas: se rechaza la conexión nueva. */
                    nooki_ht_cerrar_socket(nueva);
                } else {
                    nooki_ht_conexion* c = &sv->conexiones[hueco];
                    c->s = nueva;
                    c->tls = NULL;
                    if (sv->tls_srv != NULL) {
                        /* Apretón de manos TLS antes de leer la petición. */
                        c->tls = nooki_ht_tls_aceptar(sv->tls_srv, nueva);
                        if (c->tls == NULL) {
                            nooki_ht_cerrar_socket(nueva);
                            c->s = NOOKI_HT_INVALIDO;
                            continue;
                        }
                    }
                    c->datos = NULL;
                    c->largo = 0;
                    c->capacidad = 0;
                    c->ocupada = 0;
                    c->visto = time(NULL);
                }
            }
        }

        for (int i = 0; i < NOOKI_HT_CUPO; ++i) {
            nooki_ht_conexion* c = &sv->conexiones[i];
            if (c->s == NOOKI_HT_INVALIDO || c->ocupada) {
                continue;
            }
            if (!FD_ISSET(c->s, &lectura)) {
                continue;
            }
            if (!nooki_ht_recibir_mas(c)) {
                nooki_ht_conexion_cerrar(c);
                continue;
            }
            nooki_ht* r = nooki_ht_extraer(sv, i);
            if (r != NULL) {
                return (long long)(size_t)r;
            }
        }
    }
}

/* Envía la respuesta. Mantiene viva la conexión si el cliente la quiere para
   más peticiones (`Connection: keep-alive`, o HTTP/1.1 sin `close`). */
static void nooki_ht_enviar_respuesta(nooki_ht* r, long long estado, const char* cuerpo,
                                      const char* extra) {
    if (r == NULL || !r->es_peticion || r->conexion == NOOKI_HT_INVALIDO) {
        return;
    }
    const char* datos = cuerpo == NULL ? "" : cuerpo;
    int cerrar = r->http11 ? 0 : 1;
    const char* conexion = nooki_ht_cabecera(r->cabeceras, "Connection");
    if (conexion[0] != '\0' && nooki_ht_contiene_mayusculas(conexion, "close")) {
        cerrar = 1;
    } else if (conexion[0] != '\0' &&
               nooki_ht_contiene_mayusculas(conexion, "keep-alive")) {
        cerrar = 0;
    }

    nooki_ht_texto respuesta = {NULL, 0, 0};
    char parte[160];
    snprintf(parte, sizeof(parte), "HTTP/1.1 %lld %s\r\n", estado, nooki_ht_razon(estado));
    nooki_ht_agregar(&respuesta, parte, strlen(parte));
    snprintf(parte, sizeof(parte), "Content-Length: %zu\r\n", strlen(datos));
    nooki_ht_agregar(&respuesta, parte, strlen(parte));
    nooki_ht_agregar(&respuesta, "Connection: ", strlen("Connection: "));
    nooki_ht_agregar(&respuesta, cerrar ? "close" : "keep-alive",
                     strlen(cerrar ? "close" : "keep-alive"));
    nooki_ht_agregar(&respuesta, "\r\n", 2);
    if (extra != NULL && extra[0] != '\0') {
        nooki_ht_agregar(&respuesta, extra, strlen(extra));
        const size_t largo_extra = strlen(extra);
        if (extra[largo_extra - 1] != '\n') {
            nooki_ht_agregar(&respuesta, "\r\n", 2);
        }
    }
    nooki_ht_agregar(&respuesta, "\r\n", 2);
    nooki_ht_enviar_todo(r->conexion, r->tls, respuesta.datos, respuesta.largo);
    if (datos[0] != '\0') {
        nooki_ht_enviar_todo(r->conexion, r->tls, datos, strlen(datos));
    }
    free(respuesta.datos);

    r->conexion = NOOKI_HT_INVALIDO;
    r->tls = NULL;
    if (r->oyente != NULL && r->indice_conexion >= 0 &&
        r->indice_conexion < NOOKI_HT_CUPO) {
        nooki_ht_conexion* c = &r->oyente->conexiones[r->indice_conexion];
        c->ocupada = 0;
        c->visto = time(NULL);
        if (cerrar) {
            nooki_ht_conexion_cerrar(c);
        }
    }
    r->oyente = NULL;
    r->indice_conexion = -1;
}

void nooki_ht_responder(long long id, long long estado, const char* cuerpo) {
    nooki_ht_enviar_respuesta((nooki_ht*)(size_t)id, estado, cuerpo,
                              "Content-Type: text/plain; charset=utf-8\r\n");
}

void nooki_ht_responder_con(long long id, long long estado, const char* cuerpo,
                            const char* cabeceras) {
    nooki_ht* r = (nooki_ht*)(size_t)id;
    if (cabeceras == NULL || cabeceras[0] == '\0') {
        nooki_ht_enviar_respuesta(r, estado, cuerpo,
                                  "Content-Type: text/plain; charset=utf-8\r\n");
        return;
    }
    nooki_ht_enviar_respuesta(r, estado, cuerpo, cabeceras);
}
)NOOKI" +
        R"NOOKI(
/* --- Consulta --- */

long long nooki_ht_estado(long long id) {
    nooki_ht* r = (nooki_ht*)(size_t)id;
    return r == NULL ? 0 : r->estado;
}

const char* nooki_ht_metodo(long long id) {
    nooki_ht* r = (nooki_ht*)(size_t)id;
    return r == NULL || r->metodo == NULL ? "" : r->metodo;
}

const char* nooki_ht_ruta(long long id) {
    nooki_ht* r = (nooki_ht*)(size_t)id;
    return r == NULL || r->ruta == NULL ? "" : r->ruta;
}

const char* nooki_ht_cuerpo(long long id) {
    nooki_ht* r = (nooki_ht*)(size_t)id;
    return r == NULL || r->cuerpo == NULL ? "" : r->cuerpo;
}

const char* nooki_ht_cabeceras(long long id) {
    nooki_ht* r = (nooki_ht*)(size_t)id;
    return r == NULL || r->cabeceras == NULL ? "" : r->cabeceras;
}

void nooki_ht_liberar(long long id) {
    nooki_ht_destruir((nooki_ht*)(size_t)id);
}

)NOOKI"
        R"NOOKI(/* --- TLS de cliente con OpenSSL (Unix) --- */
#if !defined(_WIN32)
#include <openssl/ssl.h>

struct nooki_ht_tls {
    SSL_CTX* contexto;
    SSL* sesion;
};

static nooki_ht_tls* nooki_ht_tls_abrir(nooki_ht_socket s, const char* host) {
    nooki_ht_tls* t = (nooki_ht_tls*)calloc(1, sizeof(nooki_ht_tls));
    if (t == NULL) {
        return NULL;
    }
    t->contexto = SSL_CTX_new(TLS_client_method());
    if (t->contexto == NULL) {
        free(t);
        return NULL;
    }
    SSL_CTX_set_min_proto_version(t->contexto, TLS1_2_VERSION);
    SSL_CTX_set_verify(t->contexto, SSL_VERIFY_PEER, NULL);
    if (SSL_CTX_set_default_verify_paths(t->contexto) != 1) {
        nooki_ht_tls_cerrar(t);
        return NULL;
    }
    t->sesion = SSL_new(t->contexto);
    if (t->sesion == NULL) {
        nooki_ht_tls_cerrar(t);
        return NULL;
    }
    SSL_set_tlsext_host_name(t->sesion, host);
    SSL_set1_host(t->sesion, host);
    if (SSL_set_fd(t->sesion, (int)s) != 1) {
        nooki_ht_tls_cerrar(t);
        return NULL;
    }
    if (SSL_connect(t->sesion) != 1) {
        nooki_ht_tls_cerrar(t);
        return NULL;
    }
    return t;
}

static int nooki_ht_tls_enviar(nooki_ht_tls* t, const char* datos, size_t largo) {
    if (t == NULL || t->sesion == NULL) {
        return -1;
    }
    return SSL_write(t->sesion, datos, (int)largo);
}

static int nooki_ht_tls_recibir(nooki_ht_tls* t, char* datos, size_t largo) {
    if (t == NULL || t->sesion == NULL) {
        return -1;
    }
    return SSL_read(t->sesion, datos, (int)largo);
}

static void nooki_ht_tls_cerrar(nooki_ht_tls* t) {
    if (t == NULL) {
        return;
    }
    if (t->sesion != NULL) {
        SSL_shutdown(t->sesion);
        SSL_free(t->sesion);
    }
    if (t->contexto != NULL) {
        SSL_CTX_free(t->contexto);
    }
    free(t);
}
#endif
)NOOKI"
        R"NOOKI(/* --- TLS de cliente con SChannel (Windows) --- */
#if defined(_WIN32)
#ifndef SECURITY_WIN32
#define SECURITY_WIN32
#endif
#include <windows.h>
#include <schannel.h>
#include <sspi.h>

struct nooki_ht_tls {
    nooki_ht_socket s;
    CredHandle credenciales;
    int credenciales_propias;
    CtxtHandle contexto;
    int hay_credenciales;
    int hay_contexto;
    SecPkgContext_StreamSizes tamanos;
    unsigned char* cifrado;
    size_t largo_cifrado;
    size_t capacidad_cifrado;
    unsigned char* claro;
    size_t largo_claro;
    size_t leido_claro;
};

static int nooki_ht_tls_guardar_cifrado(nooki_ht_tls* t, const unsigned char* datos,
                                        size_t largo) {
    if (t->largo_cifrado + largo > t->capacidad_cifrado) {
        size_t nueva = t->capacidad_cifrado == 0 ? 4096 : t->capacidad_cifrado;
        while (nueva < t->largo_cifrado + largo) {
            nueva = nueva * 2;
        }
        unsigned char* mas = (unsigned char*)realloc(t->cifrado, nueva);
        if (mas == NULL) {
            return 0;
        }
        t->cifrado = mas;
        t->capacidad_cifrado = nueva;
    }
    memcpy(t->cifrado + t->largo_cifrado, datos, largo);
    t->largo_cifrado = t->largo_cifrado + largo;
    return 1;
}

static int nooki_ht_tls_enviar_socket(nooki_ht_socket s, const char* datos, size_t largo) {
    size_t enviados = 0;
    while (enviados < largo) {
        const int salio = (int)send(s, datos + enviados, (int)(largo - enviados), 0);
        if (salio <= 0) {
            return 0;
        }
        enviados = enviados + (size_t)salio;
    }
    return 1;
}

static nooki_ht_tls* nooki_ht_tls_abrir(nooki_ht_socket s, const char* host) {
    nooki_ht_tls* t = (nooki_ht_tls*)calloc(1, sizeof(nooki_ht_tls));
    if (t == NULL) {
        return NULL;
    }
    t->s = s;
    SCHANNEL_CRED credencial;
    memset(&credencial, 0, sizeof(credencial));
    credencial.dwVersion = SCHANNEL_CRED_VERSION;
    credencial.dwFlags = SCH_CRED_AUTO_CRED_VALIDATION | SCH_CRED_NO_DEFAULT_CREDS;
    credencial.grbitEnabledProtocols = SP_PROT_TLS1_2_CLIENT;
    TimeStamp caducidad;
    if (AcquireCredentialsHandleA(NULL, UNISP_NAME_A, SECPKG_CRED_OUTBOUND, NULL, &credencial,
                                 NULL, NULL, &t->credenciales, &caducidad) != SEC_E_OK) {
        free(t);
        return NULL;
    }
    t->hay_credenciales = 1;
    t->credenciales_propias = 1;
    const DWORD peticiones = ISC_REQ_SEQUENCE_DETECT | ISC_REQ_REPLAY_DETECT |
                             ISC_REQ_CONFIDENTIALITY | ISC_REQ_STREAM |
                             ISC_RET_EXTENDED_ERROR;
    unsigned char buf_entrada[16384];
    size_t largo_entrada = 0;
    unsigned char buf_salida[16384];
    int primero = 1;
    int listo = 0;
    for (int vueltas = 0; vueltas < 32; ++vueltas) {
        SecBuffer entrada[2];
        SecBufferDesc desc_entrada;
        SecBufferDesc* p_entrada = NULL;
        if (largo_entrada > 0) {
            entrada[0].BufferType = SECBUFFER_TOKEN;
            entrada[0].pvBuffer = buf_entrada;
            entrada[0].cbBuffer = (unsigned long)largo_entrada;
            entrada[1].BufferType = SECBUFFER_EMPTY;
            entrada[1].pvBuffer = NULL;
            entrada[1].cbBuffer = 0;
            desc_entrada.ulVersion = SECBUFFER_VERSION;
            desc_entrada.cBuffers = 2;
            desc_entrada.pBuffers = entrada;
            p_entrada = &desc_entrada;
        }
        SecBuffer salida;
        salida.BufferType = SECBUFFER_TOKEN;
        salida.pvBuffer = buf_salida;
        salida.cbBuffer = (unsigned long)sizeof(buf_salida);
        SecBufferDesc desc_salida;
        desc_salida.ulVersion = SECBUFFER_VERSION;
        desc_salida.cBuffers = 1;
        desc_salida.pBuffers = &salida;
        DWORD atributos = 0;
        const SECURITY_STATUS estado =
            InitializeSecurityContextA(&t->credenciales, primero ? NULL : &t->contexto,
                                       (SEC_CHAR*)host, peticiones, 0, 0, p_entrada, 0,
                                       primero ? &t->contexto : NULL, &desc_salida, &atributos,
                                       NULL);
        primero = 0;
        if (estado == SEC_E_INCOMPLETE_MESSAGE) {
            if (largo_entrada >= sizeof(buf_entrada)) {
                nooki_ht_tls_cerrar(t);
                return NULL;
            }
            const int leido = (int)recv(s, (char*)buf_entrada + largo_entrada,
                                        (int)(sizeof(buf_entrada) - largo_entrada), 0);
            if (leido <= 0) {
                nooki_ht_tls_cerrar(t);
                return NULL;
            }
            largo_entrada = largo_entrada + (size_t)leido;
            continue;
        }
        if (estado != SEC_E_OK && estado != SEC_I_CONTINUE_NEEDED &&
            estado != SEC_I_INCOMPLETE_CREDENTIALS) {
            nooki_ht_tls_cerrar(t);
            return NULL;
        }
        t->hay_contexto = 1;
        if (salida.cbBuffer > 0 &&
            !nooki_ht_tls_enviar_socket(s, (const char*)buf_salida, salida.cbBuffer)) {
            nooki_ht_tls_cerrar(t);
            return NULL;
        }
        size_t extra = 0;
        if (p_entrada != NULL && entrada[1].BufferType == SECBUFFER_EXTRA) {
            extra = (size_t)entrada[1].cbBuffer;
        }
        if (extra > 0 && extra <= largo_entrada) {
            memmove(buf_entrada, buf_entrada + largo_entrada - extra, extra);
            largo_entrada = extra;
        } else {
            largo_entrada = 0;
        }
        if (estado == SEC_E_OK) {
            listo = 1;
            break;
        }
        if (largo_entrada == 0) {
            const int leido = (int)recv(s, (char*)buf_entrada, (int)sizeof(buf_entrada), 0);
            if (leido <= 0) {
                nooki_ht_tls_cerrar(t);
                return NULL;
            }
            largo_entrada = (size_t)leido;
        }
    }
    if (!listo || !t->hay_contexto) {
        nooki_ht_tls_cerrar(t);
        return NULL;
    }
    if (QueryContextAttributesA(&t->contexto, SECPKG_ATTR_STREAM_SIZES, &t->tamanos) != SEC_E_OK) {
        nooki_ht_tls_cerrar(t);
        return NULL;
    }
    if (largo_entrada > 0 && !nooki_ht_tls_guardar_cifrado(t, buf_entrada, largo_entrada)) {
        nooki_ht_tls_cerrar(t);
        return NULL;
    }
    return t;
}
)NOOKI"
        R"NOOKI(static int nooki_ht_tls_enviar(nooki_ht_tls* t, const char* datos, size_t largo) {
    if (t == NULL || !t->hay_contexto) {
        return -1;
    }
    size_t hecho = 0;
    const size_t maximo = t->tamanos.cbMaximumMessage;
    while (hecho < largo) {
        const size_t trozo = (largo - hecho) < maximo ? (largo - hecho) : maximo;
        const size_t total = (size_t)t->tamanos.cbHeader + trozo + (size_t)t->tamanos.cbTrailer;
        unsigned char* bloque = (unsigned char*)malloc(total);
        if (bloque == NULL) {
            return -1;
        }
        memcpy(bloque + t->tamanos.cbHeader, datos + hecho, trozo);
        SecBuffer partes[3];
        partes[0].BufferType = SECBUFFER_STREAM_HEADER;
        partes[0].pvBuffer = bloque;
        partes[0].cbBuffer = t->tamanos.cbHeader;
        partes[1].BufferType = SECBUFFER_DATA;
        partes[1].pvBuffer = bloque + t->tamanos.cbHeader;
        partes[1].cbBuffer = (unsigned long)trozo;
        partes[2].BufferType = SECBUFFER_STREAM_TRAILER;
        partes[2].pvBuffer = bloque + t->tamanos.cbHeader + trozo;
        partes[2].cbBuffer = t->tamanos.cbTrailer;
        SecBufferDesc desc;
        desc.ulVersion = SECBUFFER_VERSION;
        desc.cBuffers = 3;
        desc.pBuffers = partes;
        if (EncryptMessage(&t->contexto, 0, &desc, 0) != SEC_E_OK) {
            free(bloque);
            return -1;
        }
        const int bien =
            nooki_ht_tls_enviar_socket(t->s, (const char*)partes[0].pvBuffer, partes[0].cbBuffer) &&
            nooki_ht_tls_enviar_socket(t->s, (const char*)partes[1].pvBuffer, partes[1].cbBuffer) &&
            nooki_ht_tls_enviar_socket(t->s, (const char*)partes[2].pvBuffer, partes[2].cbBuffer);
        free(bloque);
        if (!bien) {
            return -1;
        }
        hecho = hecho + trozo;
    }
    return (int)hecho;
}

static int nooki_ht_tls_recibir(nooki_ht_tls* t, char* datos, size_t largo) {
    if (t == NULL || !t->hay_contexto) {
        return -1;
    }
    for (int vueltas = 0; vueltas < 128; ++vueltas) {
        if (t->largo_claro > t->leido_claro) {
            size_t pendiente = t->largo_claro - t->leido_claro;
            if (pendiente > largo) {
                pendiente = largo;
            }
            memcpy(datos, t->claro + t->leido_claro, pendiente);
            t->leido_claro = t->leido_claro + pendiente;
            if (t->leido_claro >= t->largo_claro) {
                t->largo_claro = 0;
                t->leido_claro = 0;
            }
            return (int)pendiente;
        }
        if (t->largo_cifrado > 0) {
            SecBuffer partes[4];
            partes[0].BufferType = SECBUFFER_DATA;
            partes[0].pvBuffer = t->cifrado;
            partes[0].cbBuffer = (unsigned long)t->largo_cifrado;
            for (int i = 1; i < 4; ++i) {
                partes[i].BufferType = SECBUFFER_EMPTY;
                partes[i].pvBuffer = NULL;
                partes[i].cbBuffer = 0;
            }
            SecBufferDesc desc;
            desc.ulVersion = SECBUFFER_VERSION;
            desc.cBuffers = 4;
            desc.pBuffers = partes;
            const SECURITY_STATUS estado = DecryptMessage(&t->contexto, &desc, 0, NULL);
            if (estado == SEC_E_OK) {
                unsigned char* claro = NULL;
                size_t largo_claro = 0;
                unsigned char* sobra = NULL;
                size_t extra = 0;
                for (int i = 0; i < 4; ++i) {
                    if (partes[i].BufferType == SECBUFFER_DATA) {
                        claro = (unsigned char*)partes[i].pvBuffer;
                        largo_claro = (size_t)partes[i].cbBuffer;
                    } else if (partes[i].BufferType == SECBUFFER_EXTRA) {
                        sobra = (unsigned char*)partes[i].pvBuffer;
                        extra = (size_t)partes[i].cbBuffer;
                    }
                }
                free(t->claro);
                t->claro = NULL;
                t->largo_claro = 0;
                t->leido_claro = 0;
                if (largo_claro > 0) {
                    t->claro = (unsigned char*)malloc(largo_claro);
                    if (t->claro == NULL) {
                        return -1;
                    }
                    memcpy(t->claro, claro, largo_claro);
                    t->largo_claro = largo_claro;
                }
                if (extra > 0 && sobra != NULL) {
                    memmove(t->cifrado, sobra, extra);
                }
                t->largo_cifrado = extra;
                continue;
            }
            if (estado == SEC_E_INCOMPLETE_MESSAGE) {
                /* Falta parte del registro: se lee m?s abajo. */
            } else if (estado == SEC_I_CONTEXT_EXPIRED) {
                return 0;
            } else {
                return -1;
            }
        }
        unsigned char parte[4096];
        const int leido = (int)recv(t->s, (char*)parte, sizeof(parte), 0);
        if (leido <= 0) {
            return 0;
        }
        if (!nooki_ht_tls_guardar_cifrado(t, parte, (size_t)leido)) {
            return -1;
        }
    }
    return -1;
}

static void nooki_ht_tls_cerrar(nooki_ht_tls* t) {
    if (t == NULL) {
        return;
    }
    if (t->hay_contexto) {
        DeleteSecurityContext(&t->contexto);
    }
    if (t->hay_credenciales && t->credenciales_propias) {
        FreeCredentialsHandle(&t->credenciales);
    }
    free(t->cifrado);
    free(t->claro);
    free(t);
}
#endif
)NOOKI"
        R"NOOKI(#if !defined(_WIN32)
/* --- TLS de servidor con OpenSSL (Unix): el certificado y la clave son PEM. --- */
struct nooki_ht_tls_srv {
    SSL_CTX* contexto;
};

static nooki_ht_tls_srv* nooki_ht_tls_servidor_abrir(const char* certificado, const char* clave) {
    if (certificado == NULL || clave == NULL) {
        return NULL;
    }
    SSL_CTX* contexto = SSL_CTX_new(TLS_server_method());
    if (contexto == NULL) {
        return NULL;
    }
    SSL_CTX_set_min_proto_version(contexto, TLS1_2_VERSION);
    if (SSL_CTX_use_certificate_chain_file(contexto, certificado) != 1 ||
        SSL_CTX_use_PrivateKey_file(contexto, clave, SSL_FILETYPE_PEM) != 1 ||
        SSL_CTX_check_private_key(contexto) != 1) {
        SSL_CTX_free(contexto);
        return NULL;
    }
    nooki_ht_tls_srv* s = (nooki_ht_tls_srv*)calloc(1, sizeof(nooki_ht_tls_srv));
    if (s == NULL) {
        SSL_CTX_free(contexto);
        return NULL;
    }
    s->contexto = contexto;
    return s;
}

static void nooki_ht_tls_servidor_cerrar(nooki_ht_tls_srv* s) {
    if (s == NULL) {
        return;
    }
    if (s->contexto != NULL) {
        SSL_CTX_free(s->contexto);
    }
    free(s);
}

static nooki_ht_tls* nooki_ht_tls_aceptar(nooki_ht_tls_srv* srv, nooki_ht_socket s) {
    if (srv == NULL || srv->contexto == NULL) {
        return NULL;
    }
    nooki_ht_tls* t = (nooki_ht_tls*)calloc(1, sizeof(nooki_ht_tls));
    if (t == NULL) {
        return NULL;
    }
    /* El contexto es del servidor; cada conexión solo lleva su sesión. */
    t->sesion = SSL_new(srv->contexto);
    if (t->sesion == NULL) {
        free(t);
        return NULL;
    }
    if (SSL_set_fd(t->sesion, (int)s) != 1 || SSL_accept(t->sesion) != 1) {
        nooki_ht_tls_cerrar(t);
        return NULL;
    }
    return t;
}
#endif

)NOOKI"
        R"NOOKI(#if defined(_WIN32)
/* --- TLS de servidor con SChannel (Windows).
   El «certificado» es un archivo PFX y la «clave» su contraseña. --- */
struct nooki_ht_tls_srv {
    CredHandle credenciales;
    int hay_credenciales;
    HCERTSTORE almacen;
    PCCERT_CONTEXT certificado;
};

static nooki_ht_tls_srv* nooki_ht_tls_servidor_abrir(const char* certificado, const char* clave) {
    if (certificado == NULL) {
        return NULL;
    }
    FILE* archivo = fopen(certificado, "rb");
    if (archivo == NULL) {
        return NULL;
    }
    fseek(archivo, 0, SEEK_END);
    const long largo = ftell(archivo);
    fseek(archivo, 0, SEEK_SET);
    if (largo <= 0 || largo > 16 * 1024 * 1024) {
        fclose(archivo);
        return NULL;
    }
    unsigned char* datos = (unsigned char*)malloc((size_t)largo);
    if (datos == NULL) {
        fclose(archivo);
        return NULL;
    }
    const size_t leido = fread(datos, 1, (size_t)largo, archivo);
    fclose(archivo);
    if (leido != (size_t)largo) {
        free(datos);
        return NULL;
    }
    wchar_t contrasena[256];
    contrasena[0] = 0;
    if (clave != NULL && clave[0] != '\0') {
        MultiByteToWideChar(CP_UTF8, 0, clave, -1, contrasena, 256);
    }
    CRYPT_DATA_BLOB blob;
    blob.cbData = (DWORD)largo;
    blob.pbData = datos;
    HCERTSTORE almacen = PFXImportCertStore(&blob, contrasena, 0);
    free(datos);
    if (almacen == NULL) {
        return NULL;
    }
    /* El certificado con clave privada (no los de la cadena). */
    PCCERT_CONTEXT elegido = NULL;
    int con_clave = 0;
    for (;;) {
        PCCERT_CONTEXT candidato = CertEnumCertificatesInStore(almacen, elegido);
        if (candidato == NULL) {
            break;
        }
        elegido = candidato;
        DWORD medida = 0;
        if (CertGetCertificateContextProperty(candidato, CERT_KEY_PROV_INFO_PROP_ID, NULL,
                                              &medida)) {
            con_clave = 1;
            break;
        }
    }
    if (!con_clave || elegido == NULL) {
        if (elegido != NULL) {
            CertFreeCertificateContext(elegido);
        }
        CertCloseStore(almacen, 0);
        return NULL;
    }
    nooki_ht_tls_srv* s = (nooki_ht_tls_srv*)calloc(1, sizeof(nooki_ht_tls_srv));
    if (s == NULL) {
        CertFreeCertificateContext(elegido);
        CertCloseStore(almacen, 0);
        return NULL;
    }
    s->almacen = almacen;
    s->certificado = elegido;
    SCHANNEL_CRED credencial;
    memset(&credencial, 0, sizeof(credencial));
    credencial.dwVersion = SCHANNEL_CRED_VERSION;
    credencial.paCred = &elegido;
    credencial.cCreds = 1;
    credencial.grbitEnabledProtocols = SP_PROT_TLS1_2_SERVER;
    credencial.dwFlags = SCH_CRED_NO_SYSTEM_MAPPER;
    TimeStamp caducidad;
    if (AcquireCredentialsHandleA(NULL, UNISP_NAME_A, SECPKG_CRED_INBOUND, NULL, &credencial,
                                 NULL, NULL, &s->credenciales, &caducidad) != SEC_E_OK) {
        CertFreeCertificateContext(elegido);
        CertCloseStore(almacen, 0);
        free(s);
        return NULL;
    }
    s->hay_credenciales = 1;
    return s;
}

static void nooki_ht_tls_servidor_cerrar(nooki_ht_tls_srv* s) {
    if (s == NULL) {
        return;
    }
    if (s->hay_credenciales) {
        FreeCredentialsHandle(&s->credenciales);
    }
    if (s->certificado != NULL) {
        CertFreeCertificateContext(s->certificado);
    }
    if (s->almacen != NULL) {
        CertCloseStore(s->almacen, 0);
    }
    free(s);
}

static nooki_ht_tls* nooki_ht_tls_aceptar(nooki_ht_tls_srv* srv, nooki_ht_socket s) {
    if (srv == NULL || !srv->hay_credenciales) {
        return NULL;
    }
    nooki_ht_tls* t = (nooki_ht_tls*)calloc(1, sizeof(nooki_ht_tls));
    if (t == NULL) {
        return NULL;
    }
    t->s = s;
    /* Las credenciales son del servidor: se comparten y no se liberan aquí. */
    t->credenciales = srv->credenciales;
    t->credenciales_propias = 0;
    t->hay_credenciales = 1;
    const DWORD peticiones = ASC_REQ_SEQUENCE_DETECT | ASC_REQ_REPLAY_DETECT |
                             ASC_REQ_CONFIDENTIALITY | ASC_REQ_STREAM |
                             ASC_RET_EXTENDED_ERROR;
    unsigned char buf_entrada[16384];
    size_t largo_entrada = 0;
    unsigned char buf_salida[16384];
    int listo = 0;
    for (int vueltas = 0; vueltas < 32; ++vueltas) {
        SecBuffer entrada[2];
        SecBufferDesc desc_entrada;
        SecBufferDesc* p_entrada = NULL;
        if (largo_entrada > 0) {
            entrada[0].BufferType = SECBUFFER_TOKEN;
            entrada[0].pvBuffer = buf_entrada;
            entrada[0].cbBuffer = (unsigned long)largo_entrada;
            entrada[1].BufferType = SECBUFFER_EMPTY;
            entrada[1].pvBuffer = NULL;
            entrada[1].cbBuffer = 0;
            desc_entrada.ulVersion = SECBUFFER_VERSION;
            desc_entrada.cBuffers = 2;
            desc_entrada.pBuffers = entrada;
            p_entrada = &desc_entrada;
        }
        SecBuffer salida;
        salida.BufferType = SECBUFFER_TOKEN;
        salida.pvBuffer = buf_salida;
        salida.cbBuffer = (unsigned long)sizeof(buf_salida);
        SecBufferDesc desc_salida;
        desc_salida.ulVersion = SECBUFFER_VERSION;
        desc_salida.cBuffers = 1;
        desc_salida.pBuffers = &salida;
        DWORD atributos = 0;
        TimeStamp caducidad;
        const SECURITY_STATUS estado =
            AcceptSecurityContext(&srv->credenciales, t->hay_contexto ? &t->contexto : NULL,
                                  p_entrada, peticiones, 0,
                                  t->hay_contexto ? NULL : &t->contexto, &desc_salida,
                                  &atributos, &caducidad);
        if (estado == SEC_E_INCOMPLETE_MESSAGE) {
            if (largo_entrada >= sizeof(buf_entrada)) {
                nooki_ht_tls_cerrar(t);
                return NULL;
            }
            const int leido = (int)recv(s, (char*)buf_entrada + largo_entrada,
                                        (int)(sizeof(buf_entrada) - largo_entrada), 0);
            if (leido <= 0) {
                nooki_ht_tls_cerrar(t);
                return NULL;
            }
            largo_entrada = largo_entrada + (size_t)leido;
            continue;
        }
        if (estado != SEC_E_OK && estado != SEC_I_CONTINUE_NEEDED) {
            nooki_ht_tls_cerrar(t);
            return NULL;
        }
        t->hay_contexto = 1;
        if (salida.cbBuffer > 0 &&
            !nooki_ht_tls_enviar_socket(s, (const char*)buf_salida, salida.cbBuffer)) {
            nooki_ht_tls_cerrar(t);
            return NULL;
        }
        size_t extra = 0;
        if (p_entrada != NULL && entrada[1].BufferType == SECBUFFER_EXTRA) {
            extra = (size_t)entrada[1].cbBuffer;
        }
        if (extra > 0 && extra <= largo_entrada) {
            memmove(buf_entrada, buf_entrada + largo_entrada - extra, extra);
            largo_entrada = extra;
        } else {
            largo_entrada = 0;
        }
        if (estado == SEC_E_OK) {
            listo = 1;
            break;
        }
        if (largo_entrada == 0) {
            const int leido = (int)recv(s, (char*)buf_entrada, (int)sizeof(buf_entrada), 0);
            if (leido <= 0) {
                nooki_ht_tls_cerrar(t);
                return NULL;
            }
            largo_entrada = (size_t)leido;
        }
    }
    if (!listo || !t->hay_contexto) {
        nooki_ht_tls_cerrar(t);
        return NULL;
    }
    if (QueryContextAttributesA(&t->contexto, SECPKG_ATTR_STREAM_SIZES, &t->tamanos) != SEC_E_OK) {
        nooki_ht_tls_cerrar(t);
        return NULL;
    }
    if (largo_entrada > 0 && !nooki_ht_tls_guardar_cifrado(t, buf_entrada, largo_entrada)) {
        nooki_ht_tls_cerrar(t);
        return NULL;
    }
    return t;
}
#endif

)NOOKI";
    return fuente;
}

}  // namespace nooki::http
