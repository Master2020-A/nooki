#include "nooki/http/runtime.hpp"

#include <string>

namespace nooki::http {

std::string_view fuente_runtime_http() {
    static const std::string fuente = std::string(R"NOOKI(/* HTTP sobre TCP.

   Un identificador es la dirección de un objeto, como en hilos, red y json.
   Cliente: `pedir` arma y envía la petición, lee la respuesta entera y la
   devuelve como un objeto consultable. Servidor: `servidor` escucha en
   loopback, `atender` lee una petición y `responder` contesta.

   Solo http:// (sin TLS). La conexión se cierra tras cada respuesta. */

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

static int nooki_ht_enviar_todo(nooki_ht_socket s, const char* datos, size_t largo) {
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

typedef struct nooki_ht {
    int es_peticion;
    long long estado;
    char* metodo;
    char* ruta;
    char* cuerpo;
    char* cabeceras;
    nooki_ht_socket conexion;
} nooki_ht;

static nooki_ht* nooki_ht_nuevo(void) {
    nooki_ht* r = (nooki_ht*)calloc(1, sizeof(nooki_ht));
    if (r != NULL) {
        r->conexion = NOOKI_HT_INVALIDO;
    }
    return r;
}

static void nooki_ht_destruir(nooki_ht* r) {
    if (r == NULL) {
        return;
    }
    if (r->conexion != NOOKI_HT_INVALIDO) {
        nooki_ht_cerrar_socket(r->conexion);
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

/* Lee toda la respuesta: cabeceras hasta el bloque vacío y el cuerpo que diga
   Content-Length (o hasta que el servidor cierre si no lo dice). */
static nooki_ht* nooki_ht_leer_respuesta(nooki_ht_socket s) {
    nooki_ht_texto todo = {NULL, 0, 0};
    size_t hasta = 0;
    for (;;) {
        char parte[4096];
        const int leido = (int)recv(s, parte, sizeof(parte), 0);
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
    r->cuerpo = nooki_ht_copiar_rango(todo.datos + hasta, todo.largo - hasta);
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
    if (strncmp(p, "http://", 7) == 0) {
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
    long long puerto = 80;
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

    const char* metodo_real = (metodo != NULL && metodo[0] != '\0') ? metodo : "GET";
    nooki_ht_texto peticion = {NULL, 0, 0};
    nooki_ht_agregar(&peticion, metodo_real, strlen(metodo_real));
    nooki_ht_agregar(&peticion, " ", 1);
    nooki_ht_agregar(&peticion, ruta, strlen(ruta));
    nooki_ht_agregar(&peticion, " HTTP/1.1\r\nHost: ", strlen(" HTTP/1.1\r\nHost: "));
    nooki_ht_agregar(&peticion, host, strlen(host));
    if (puerto != 80) {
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
        enviado = nooki_ht_enviar_todo(s, peticion.datos, peticion.largo);
    }
    free(peticion.datos);
    if (!enviado) {
        nooki_ht_cerrar_socket(s);
        return 0;
    }
    nooki_ht* respuesta = nooki_ht_leer_respuesta(s);
    nooki_ht_cerrar_socket(s);
    return (long long)(size_t)respuesta;
}
)NOOKI" +
                                      R"NOOKI(
/* --- Servidor --- */

typedef struct {
    nooki_ht_socket escucha;
    long long puerto;
} nooki_ht_oyente;

long long nooki_ht_servidor(long long puerto) {
    nooki_ht_iniciar();
    nooki_ht_socket s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == NOOKI_HT_INVALIDO) {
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
        return 0;
    }
    socklen_t largo = sizeof(direccion);
    if (getsockname(s, (struct sockaddr*)&direccion, &largo) != 0) {
        nooki_ht_cerrar_socket(s);
        return 0;
    }
    nooki_ht_oyente* sv = (nooki_ht_oyente*)malloc(sizeof(nooki_ht_oyente));
    if (sv == NULL) {
        nooki_ht_cerrar_socket(s);
        return 0;
    }
    sv->escucha = s;
    sv->puerto = (long long)ntohs(direccion.sin_port);
    return (long long)(size_t)sv;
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
    free(sv);
}

/* Lee una petición: línea de petición, cabeceras y el cuerpo que diga
   Content-Length. */
static nooki_ht* nooki_ht_leer_peticion(nooki_ht_socket s) {
    nooki_ht_texto todo = {NULL, 0, 0};
    size_t hasta = 0;
    for (;;) {
        char parte[4096];
        const int leido = (int)recv(s, parte, sizeof(parte), 0);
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
            if (esperado <= 0 || (long long)todo.largo >= (long long)hasta + esperado) {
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
    const char* fin_linea = strstr(todo.datos, "\r\n");
    const char* espacio = strchr(todo.datos, ' ');
    const size_t largo_metodo =
        (espacio != NULL && (fin_linea == NULL || espacio < fin_linea))
            ? (size_t)(espacio - todo.datos)
            : 0;
    r->metodo = nooki_ht_copiar_rango(todo.datos, largo_metodo);
    const char* inicio_ruta = espacio != NULL ? espacio + 1 : todo.datos;
    const char* fin_ruta = strchr(inicio_ruta, ' ');
    if (fin_ruta == NULL || (fin_linea != NULL && fin_ruta > fin_linea)) {
        fin_ruta = fin_linea != NULL ? fin_linea : inicio_ruta;
    }
    r->ruta = nooki_ht_copiar_rango(inicio_ruta, (size_t)(fin_ruta - inicio_ruta));
    const size_t inicio_cabeceras =
        fin_linea != NULL ? (size_t)(fin_linea - todo.datos) + 2 : hasta;
    r->cabeceras =
        nooki_ht_copiar_rango(todo.datos + inicio_cabeceras, hasta - inicio_cabeceras);
    r->cuerpo = nooki_ht_copiar_rango(todo.datos + hasta, todo.largo - hasta);
    r->es_peticion = 1;
    r->conexion = s;
    free(todo.datos);
    return r;
}

long long nooki_ht_atender(long long id) {
    nooki_ht_oyente* sv = (nooki_ht_oyente*)(size_t)id;
    if (sv == NULL) {
        return 0;
    }
    nooki_ht_socket conexion = accept(sv->escucha, NULL, NULL);
    if (conexion == NOOKI_HT_INVALIDO) {
        return 0;
    }
    nooki_ht* r = nooki_ht_leer_peticion(conexion);
    if (r == NULL) {
        nooki_ht_cerrar_socket(conexion);
        return 0;
    }
    return (long long)(size_t)r;
}

void nooki_ht_responder(long long id, long long estado, const char* cuerpo) {
    nooki_ht* r = (nooki_ht*)(size_t)id;
    if (r == NULL || !r->es_peticion || r->conexion == NOOKI_HT_INVALIDO) {
        return;
    }
    const char* datos = cuerpo == NULL ? "" : cuerpo;
    char cabecera[256];
    snprintf(cabecera, sizeof(cabecera),
             "HTTP/1.1 %lld %s\r\nContent-Length: %zu\r\n"
             "Content-Type: text/plain; charset=utf-8\r\nConnection: close\r\n\r\n",
             estado, nooki_ht_razon(estado), strlen(datos));
    nooki_ht_enviar_todo(r->conexion, cabecera, strlen(cabecera));
    if (datos[0] != '\0') {
        nooki_ht_enviar_todo(r->conexion, datos, strlen(datos));
    }
    nooki_ht_cerrar_socket(r->conexion);
    r->conexion = NOOKI_HT_INVALIDO;
}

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
)NOOKI";
    return fuente;
}

}  // namespace nooki::http
