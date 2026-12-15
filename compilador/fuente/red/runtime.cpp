#include "nooki/red/runtime.hpp"

namespace nooki::red {

std::string_view fuente_runtime_red() {
    return R"(/* Red: sockets TCP.

   La capa cruza la frontera solo con enteros. Un texto entra como `const char*`;
   una línea sale byte a byte desde un búfer interno, porque el archivo principal
   no conoce las estructuras de esta capa.

   `escuchar(0)` pide al sistema un puerto libre, y `puerto` lo dice. Así un
   programa no choca con nada y una prueba puede usar puertos efímeros. */
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET nooki_socket;
typedef int nooki_largo;
#define NOOKI_SOCKET_INVALIDO INVALID_SOCKET
#else
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
typedef int nooki_socket;
typedef ssize_t nooki_largo;
#define NOOKI_SOCKET_INVALIDO (-1)
#endif

#define NOOKI_RED_BUFFER 4096

/* El búfer de la última línea recibida y su largo. Hay uno por proceso: la API
   es secuencial y el programa lo consume antes de pedir otra. */
static char nooki_red_limite[NOOKI_RED_BUFFER];
static long long nooki_red_ultimo = 0;

static int nooki_red_iniciar(void) {
#if defined(_WIN32)
    WSADATA datos;
    return WSAStartup(MAKEWORD(2, 2), &datos) == 0 ? 1 : 0;
#else
    return 1;
#endif
}

static void nooki_red_terminar(void) {
#if defined(_WIN32)
    WSACleanup();
#endif
}

/* Pone el descriptor en una tabla: el lenguaje solo ve un entero. */
static nooki_socket* nooki_red_guardar(nooki_socket s) {
    if (s == NOOKI_SOCKET_INVALIDO) {
        return NULL;
    }
    nooki_socket* guardado = (nooki_socket*)malloc(sizeof(nooki_socket));
    if (guardado == NULL) {
        return NULL;
    }
    *guardado = s;
    return guardado;
}

/* --- Servidor --- */

long long nooki_socket_escuchar(long long puerto) {
    nooki_red_iniciar();
    nooki_socket s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == NOOKI_SOCKET_INVALIDO) {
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
#if defined(_WIN32)
        closesocket(s);
#else
        close(s);
#endif
        return 0;
    }
    nooki_socket* guardado = nooki_red_guardar(s);
    return guardado == NULL ? 0 : (long long)(size_t)guardado;
}

/* El puerto que quedó asignado, útil cuando se pidió el 0. */
long long nooki_socket_puerto(long long id) {
    if (id == 0) {
        return 0;
    }
    nooki_socket s = *(nooki_socket*)(size_t)id;
    struct sockaddr_in direccion;
    socklen_t largo = sizeof(direccion);
    if (getsockname(s, (struct sockaddr*)&direccion, &largo) != 0) {
        return 0;
    }
    return (long long)ntohs(direccion.sin_port);
}

long long nooki_socket_aceptar(long long id) {
    if (id == 0) {
        return 0;
    }
    nooki_socket s = *(nooki_socket*)(size_t)id;
    nooki_socket nueva = accept(s, NULL, NULL);
    if (nueva == NOOKI_SOCKET_INVALIDO) {
        return 0;
    }
    nooki_socket* guardado = nooki_red_guardar(nueva);
    return guardado == NULL ? 0 : (long long)(size_t)guardado;
}

/* --- Cliente --- */

long long nooki_socket_conectar(const char* host, long long puerto) {
    nooki_red_iniciar();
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
    nooki_socket s = socket(resultado->ai_family, resultado->ai_socktype,
                            resultado->ai_protocol);
    if (s == NOOKI_SOCKET_INVALIDO) {
        freeaddrinfo(resultado);
        return 0;
    }
    const int conectado = connect(s, resultado->ai_addr, (int)resultado->ai_addrlen);
    freeaddrinfo(resultado);
    if (conectado != 0) {
#if defined(_WIN32)
        closesocket(s);
#else
        close(s);
#endif
        return 0;
    }
    nooki_socket* guardado = nooki_red_guardar(s);
    return guardado == NULL ? 0 : (long long)(size_t)guardado;
}

/* --- Datos --- */

/* Envía un texto entero. Devuelve cuántos bytes salieron, o -1 si falló. */
long long nooki_socket_enviar(long long id, const char* datos) {
    if (id == 0 || datos == NULL) {
        return -1;
    }
    nooki_socket s = *(nooki_socket*)(size_t)id;
    const size_t largo = strlen(datos);
    size_t enviados = 0;
    while (enviados < largo) {
        const nooki_largo salio = send(s, datos + enviados, (int)(largo - enviados), 0);
        if (salio <= 0) {
            return -1;
        }
        enviados += (size_t)salio;
    }
    return (long long)enviados;
}

/* Lee hasta un salto de línea (sin incluirlo). Devuelve su largo, o -1 si el
   otro extremo cerró la conexión. El contenido queda en el búfer interno. */
long long nooki_socket_recibir(long long id) {
    if (id == 0) {
        return -1;
    }
    nooki_socket s = *(nooki_socket*)(size_t)id;
    long long cuantos = 0;
    for (;;) {
        char letra = 0;
        const nooki_largo leido = recv(s, &letra, 1, 0);
        if (leido <= 0) {
            nooki_red_ultimo = cuantos;
            return cuantos > 0 ? cuantos : -1;
        }
        if (letra == '\n') {
            break;
        }
        if (letra != '\r' && cuantos < NOOKI_RED_BUFFER - 1) {
            nooki_red_limite[cuantos] = letra;
            cuantos = cuantos + 1;
        }
    }
    nooki_red_limite[cuantos] = '\0';
    nooki_red_ultimo = cuantos;
    return cuantos;
}

/* El byte `indice` de la última línea recibida. -1 fuera de rango. */
long long nooki_socket_letra(long long indice) {
    if (indice < 0 || indice >= nooki_red_ultimo) {
        return -1;
    }
    return (long long)(unsigned char)nooki_red_limite[indice];
}

void nooki_socket_cerrar(long long id) {
    if (id == 0) {
        return;
    }
    nooki_socket* guardado = (nooki_socket*)(size_t)id;
    nooki_socket s = *guardado;
#if defined(_WIN32)
    closesocket(s);
#else
    close(s);
#endif
    free(guardado);
}
)";
}

}  // namespace nooki::red
