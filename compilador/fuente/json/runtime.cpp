#include "nooki/json/runtime.hpp"

#include <string>

namespace nooki::json {

std::string_view fuente_runtime_json() {
    static const std::string fuente = std::string(R"NOOKI(/* JSON: análisis, consulta y escritura.

   Un valor es un nodo con tipo: nulo, booleano, número, texto, lista u objeto.
   El identificador es la dirección del nodo devuelta como entero, como en los
   hilos y la red. `analizar` devuelve 0 si el texto no es JSON válido.

   El texto que se devuelve sale de un búfer estático que se reutiliza: la capa
   no lo guarda más allá de la llamada, y el lenguaje lo copia al recibirlo. */

#define NOOKI_JS_NULO 0
#define NOOKI_JS_BOOLEANO 1
#define NOOKI_JS_NUMERO 2
#define NOOKI_JS_TEXTO 3
#define NOOKI_JS_LISTA 4
#define NOOKI_JS_OBJETO 5

typedef struct nooki_js_nodo {
    int tipo;
    int booleano;
    double numero;
    char* texto;
    char** claves;
    struct nooki_js_nodo** hijos;
    long long cuantos;
} nooki_js_nodo;

static char* nooki_js_copiar(const char* datos) {
    if (datos == NULL) {
        datos = "";
    }
    const size_t largo = strlen(datos);
    char* copia = (char*)malloc(largo + 1);
    if (copia != NULL) {
        memcpy(copia, datos, largo + 1);
    }
    return copia;
}

static nooki_js_nodo* nooki_js_nodo_nuevo(int tipo) {
    nooki_js_nodo* nodo = (nooki_js_nodo*)calloc(1, sizeof(nooki_js_nodo));
    if (nodo != NULL) {
        nodo->tipo = tipo;
    }
    return nodo;
}

static void nooki_js_soltar(nooki_js_nodo* nodo) {
    if (nodo == NULL) {
        return;
    }
    for (long long i = 0; i < nodo->cuantos; ++i) {
        nooki_js_soltar(nodo->hijos[i]);
        if (nodo->claves != NULL) {
            free(nodo->claves[i]);
        }
    }
    free(nodo->hijos);
    free(nodo->claves);
    free(nodo->texto);
    free(nodo);
}

static int nooki_js_anadir_miembro(nooki_js_nodo* objeto, char* clave, nooki_js_nodo* hijo) {
    nooki_js_nodo** mas_hijos = (nooki_js_nodo**)realloc(
        objeto->hijos, sizeof(nooki_js_nodo*) * (size_t)(objeto->cuantos + 1));
    if (mas_hijos == NULL) {
        return 0;
    }
    objeto->hijos = mas_hijos;
    char** mas_claves = (char**)realloc(objeto->claves,
                                       sizeof(char*) * (size_t)(objeto->cuantos + 1));
    if (mas_claves == NULL) {
        return 0;
    }
    objeto->claves = mas_claves;
    objeto->claves[objeto->cuantos] = clave;
    objeto->hijos[objeto->cuantos] = hijo;
    objeto->cuantos = objeto->cuantos + 1;
    return 1;
}

)NOOKI") +
                                      R"NOOKI(/* --- Análisis --- */

typedef struct {
    const char* pos;
    int error;
} nooki_js_lector;

static void nooki_js_espacios(nooki_js_lector* lector) {
    while (*lector->pos == ' ' || *lector->pos == '\t' || *lector->pos == '\n' ||
           *lector->pos == '\r') {
        lector->pos = lector->pos + 1;
    }
}

static int nooki_js_reservar(char** datos, size_t* usado, size_t* capacidad, size_t extra) {
    if (*usado + extra + 1 > *capacidad) {
        size_t nueva = *capacidad == 0 ? 32 : *capacidad;
        while (nueva < *usado + extra + 1) {
            nueva = nueva * 2;
        }
        char* mas = (char*)realloc(*datos, nueva);
        if (mas == NULL) {
            return 0;
        }
        *datos = mas;
        *capacidad = nueva;
    }
    return 1;
}

static void nooki_js_poner_en(char** datos, size_t* usado, size_t* capacidad, const char* texto,
                              size_t largo) {
    if (!nooki_js_reservar(datos, usado, capacidad, largo)) {
        return;
    }
    memcpy(*datos + *usado, texto, largo);
    *usado = *usado + largo;
    (*datos)[*usado] = '\0';
}

static void nooki_js_poner_letra(char** datos, size_t* usado, size_t* capacidad, char letra) {
    nooki_js_poner_en(datos, usado, capacidad, &letra, 1);
}

static int nooki_js_hexa(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    return -1;
}

/* Los cuatro dígitos de un `\uXXXX`. Devuelve 0xFFFFFFFF si no lo son. */
static unsigned nooki_js_codigo4(const char* p) {
    unsigned valor = 0;
    for (int i = 0; i < 4; ++i) {
        const int digito = nooki_js_hexa(p[i]);
        if (digito < 0) {
            return 0xFFFFFFFFU;
        }
        valor = valor * 16 + (unsigned)digito;
    }
    return valor;
}

static void nooki_js_poner_codigo(char** datos, size_t* usado, size_t* capacidad,
                                  unsigned codigo) {
    char bytes[4];
    size_t cuantos = 0;
    if (codigo < 0x80) {
        bytes[0] = (char)codigo;
        cuantos = 1;
    } else if (codigo < 0x800) {
        bytes[0] = (char)(0xC0 | (codigo >> 6));
        bytes[1] = (char)(0x80 | (codigo & 0x3F));
        cuantos = 2;
    } else if (codigo < 0x10000) {
        bytes[0] = (char)(0xE0 | (codigo >> 12));
        bytes[1] = (char)(0x80 | ((codigo >> 6) & 0x3F));
        bytes[2] = (char)(0x80 | (codigo & 0x3F));
        cuantos = 3;
    } else {
        bytes[0] = (char)(0xF0 | (codigo >> 18));
        bytes[1] = (char)(0x80 | ((codigo >> 12) & 0x3F));
        bytes[2] = (char)(0x80 | ((codigo >> 6) & 0x3F));
        bytes[3] = (char)(0x80 | (codigo & 0x3F));
        cuantos = 4;
    }
    nooki_js_poner_en(datos, usado, capacidad, bytes, cuantos);
}

/* Lee una cadena `"..."` y devuelve un búfer propio. */
static char* nooki_js_leer_cadena(nooki_js_lector* lector) {
    if (*lector->pos != '"') {
        lector->error = 1;
        return NULL;
    }
    lector->pos = lector->pos + 1;
    char* datos = (char*)malloc(1);
    if (datos == NULL) {
        lector->error = 1;
        return NULL;
    }
    datos[0] = '\0';
    size_t usado = 0;
    size_t capacidad = 1;
    while (*lector->pos != '"') {
        const unsigned char c = (unsigned char)*lector->pos;
        if (c == '\0') {
            lector->error = 1;
            break;
        }
        if (c == '\\') {
            lector->pos = lector->pos + 1;
            const char esc = *lector->pos;
            switch (esc) {
                case '"':
                    nooki_js_poner_letra(&datos, &usado, &capacidad, '"');
                    break;
                case '\\':
                    nooki_js_poner_letra(&datos, &usado, &capacidad, '\\');
                    break;
                case '/':
                    nooki_js_poner_letra(&datos, &usado, &capacidad, '/');
                    break;
                case 'b':
                    nooki_js_poner_letra(&datos, &usado, &capacidad, '\b');
                    break;
                case 'f':
                    nooki_js_poner_letra(&datos, &usado, &capacidad, '\f');
                    break;
                case 'n':
                    nooki_js_poner_letra(&datos, &usado, &capacidad, '\n');
                    break;
                case 'r':
                    nooki_js_poner_letra(&datos, &usado, &capacidad, '\r');
                    break;
                case 't':
                    nooki_js_poner_letra(&datos, &usado, &capacidad, '\t');
                    break;
                case 'u': {
                    unsigned codigo = nooki_js_codigo4(lector->pos + 1);
                    if (codigo == 0xFFFFFFFFU) {
                        lector->error = 1;
                        break;
                    }
                    lector->pos = lector->pos + 4;
                    if (codigo >= 0xD800 && codigo <= 0xDBFF && lector->pos[1] == '\\' &&
                        lector->pos[2] == 'u') {
                        const unsigned bajo = nooki_js_codigo4(lector->pos + 3);
                        if (bajo != 0xFFFFFFFFU && bajo >= 0xDC00 && bajo <= 0xDFFF) {
                            codigo = 0x10000 + ((codigo - 0xD800) << 10) + (bajo - 0xDC00);
                            lector->pos = lector->pos + 6;
                        }
                    }
                    nooki_js_poner_codigo(&datos, &usado, &capacidad, codigo);
                    break;
                }
                default:
                    lector->error = 1;
                    break;
            }
            if (lector->error) {
                break;
            }
            if (*lector->pos != '\0') {
                lector->pos = lector->pos + 1;
            }
        } else {
            nooki_js_poner_letra(&datos, &usado, &capacidad, (char)c);
            lector->pos = lector->pos + 1;
        }
    }
    if (lector->error) {
        free(datos);
        return NULL;
    }
    if (*lector->pos == '"') {
        lector->pos = lector->pos + 1;
    }
    return datos;
}

static nooki_js_nodo* nooki_js_leer_valor(nooki_js_lector* lector);

/* Añade un elemento a una lista, tomando su propiedad. */
static int nooki_js_anadir_elemento(nooki_js_nodo* lista, nooki_js_nodo* hijo) {
    nooki_js_nodo** mas = (nooki_js_nodo**)realloc(
        lista->hijos, sizeof(nooki_js_nodo*) * (size_t)(lista->cuantos + 1));
    if (mas == NULL) {
        return 0;
    }
    lista->hijos = mas;
    lista->hijos[lista->cuantos] = hijo;
    lista->cuantos = lista->cuantos + 1;
    return 1;
}

static nooki_js_nodo* nooki_js_leer_valor(nooki_js_lector* lector) {
    nooki_js_espacios(lector);
    if (lector->error) {
        return NULL;
    }
    const char c = *lector->pos;
    if (c == '"') {
        char* texto = nooki_js_leer_cadena(lector);
        if (texto == NULL) {
            return NULL;
        }
        nooki_js_nodo* nodo = nooki_js_nodo_nuevo(NOOKI_JS_TEXTO);
        if (nodo == NULL) {
            free(texto);
            return NULL;
        }
        nodo->texto = texto;
        return nodo;
    }
    if (c == '{') {
        lector->pos = lector->pos + 1;
        nooki_js_nodo* objeto = nooki_js_nodo_nuevo(NOOKI_JS_OBJETO);
        if (objeto == NULL) {
            lector->error = 1;
            return NULL;
        }
        nooki_js_espacios(lector);
        if (*lector->pos == '}') {
            lector->pos = lector->pos + 1;
            return objeto;
        }
        for (;;) {
            nooki_js_espacios(lector);
            char* clave = nooki_js_leer_cadena(lector);
            if (clave == NULL) {
                nooki_js_soltar(objeto);
                return NULL;
            }
            nooki_js_espacios(lector);
            if (*lector->pos != ':') {
                lector->error = 1;
                free(clave);
                nooki_js_soltar(objeto);
                return NULL;
            }
            lector->pos = lector->pos + 1;
            nooki_js_nodo* hijo = nooki_js_leer_valor(lector);
            if (hijo == NULL) {
                free(clave);
                nooki_js_soltar(objeto);
                return NULL;
            }
            if (!nooki_js_anadir_miembro(objeto, clave, hijo)) {
                lector->error = 1;
                free(clave);
                nooki_js_soltar(hijo);
                nooki_js_soltar(objeto);
                return NULL;
            }
            nooki_js_espacios(lector);
            if (*lector->pos == ',') {
                lector->pos = lector->pos + 1;
                continue;
            }
            if (*lector->pos == '}') {
                lector->pos = lector->pos + 1;
                return objeto;
            }
            lector->error = 1;
            nooki_js_soltar(objeto);
            return NULL;
        }
    }
    if (c == '[') {
        lector->pos = lector->pos + 1;
        nooki_js_nodo* lista = nooki_js_nodo_nuevo(NOOKI_JS_LISTA);
        if (lista == NULL) {
            lector->error = 1;
            return NULL;
        }
        nooki_js_espacios(lector);
        if (*lector->pos == ']') {
            lector->pos = lector->pos + 1;
            return lista;
        }
        for (;;) {
            nooki_js_nodo* hijo = nooki_js_leer_valor(lector);
            if (hijo == NULL) {
                nooki_js_soltar(lista);
                return NULL;
            }
            if (!nooki_js_anadir_elemento(lista, hijo)) {
                lector->error = 1;
                nooki_js_soltar(hijo);
                nooki_js_soltar(lista);
                return NULL;
            }
            nooki_js_espacios(lector);
            if (*lector->pos == ',') {
                lector->pos = lector->pos + 1;
                continue;
            }
            if (*lector->pos == ']') {
                lector->pos = lector->pos + 1;
                return lista;
            }
            lector->error = 1;
            nooki_js_soltar(lista);
            return NULL;
        }
    }
    if (c == 't' && strncmp(lector->pos, "true", 4) == 0) {
        lector->pos = lector->pos + 4;
        nooki_js_nodo* nodo = nooki_js_nodo_nuevo(NOOKI_JS_BOOLEANO);
        if (nodo != NULL) {
            nodo->booleano = 1;
        }
        return nodo;
    }
    if (c == 'f' && strncmp(lector->pos, "false", 5) == 0) {
        lector->pos = lector->pos + 5;
        return nooki_js_nodo_nuevo(NOOKI_JS_BOOLEANO);
    }
    if (c == 'n' && strncmp(lector->pos, "null", 4) == 0) {
        lector->pos = lector->pos + 4;
        return nooki_js_nodo_nuevo(NOOKI_JS_NULO);
    }
    if (c == '-' || (c >= '0' && c <= '9')) {
        char* fin = NULL;
        const double valor = strtod(lector->pos, &fin);
        if (fin == lector->pos) {
            lector->error = 1;
            return NULL;
        }
        lector->pos = fin;
        nooki_js_nodo* nodo = nooki_js_nodo_nuevo(NOOKI_JS_NUMERO);
        if (nodo != NULL) {
            nodo->numero = valor;
        }
        return nodo;
    }
    lector->error = 1;
    return NULL;
}

long long nooki_js_analizar(const char* datos) {
    if (datos == NULL) {
        return 0;
    }
    nooki_js_lector lector;
    lector.pos = datos;
    lector.error = 0;
    nooki_js_nodo* raiz = nooki_js_leer_valor(&lector);
    if (raiz == NULL) {
        return 0;
    }
    nooki_js_espacios(&lector);
    if (*lector.pos != '\0') {
        nooki_js_soltar(raiz);
        return 0;
    }
    return (long long)(size_t)raiz;
}

void nooki_js_liberar(long long id) {
    nooki_js_soltar((nooki_js_nodo*)(size_t)id);
}

)NOOKI" +
                                      R"NOOKI(/* --- Consulta --- */

long long nooki_js_tipo(long long id) {
    nooki_js_nodo* nodo = (nooki_js_nodo*)(size_t)id;
    return nodo == NULL ? -1 : nodo->tipo;
}

long long nooki_js_cuantos(long long id) {
    nooki_js_nodo* nodo = (nooki_js_nodo*)(size_t)id;
    return nodo == NULL ? 0 : nodo->cuantos;
}

long long nooki_js_hijo(long long id, long long indice) {
    nooki_js_nodo* nodo = (nooki_js_nodo*)(size_t)id;
    if (nodo == NULL || indice < 0 || indice >= nodo->cuantos) {
        return 0;
    }
    return (long long)(size_t)nodo->hijos[indice];
}

const char* nooki_js_clave(long long id, long long indice) {
    nooki_js_nodo* nodo = (nooki_js_nodo*)(size_t)id;
    if (nodo == NULL || nodo->claves == NULL || indice < 0 || indice >= nodo->cuantos) {
        return "";
    }
    return nodo->claves[indice];
}

long long nooki_js_buscar(long long id, const char* clave) {
    nooki_js_nodo* nodo = (nooki_js_nodo*)(size_t)id;
    if (nodo == NULL || nodo->tipo != NOOKI_JS_OBJETO || clave == NULL) {
        return 0;
    }
    for (long long i = 0; i < nodo->cuantos; ++i) {
        if (strcmp(nodo->claves[i], clave) == 0) {
            return (long long)(size_t)nodo->hijos[i];
        }
    }
    return 0;
}

/* Resuelve una ruta con puntos e índices: `usuario.nombre`, `items[2].id`. */
long long nooki_js_resolver(long long id, const char* ruta) {
    nooki_js_nodo* actual = (nooki_js_nodo*)(size_t)id;
    if (actual == NULL || ruta == NULL) {
        return 0;
    }
    const char* p = ruta;
    while (*p != '\0') {
        if (*p == '.') {
            p = p + 1;
            continue;
        }
        if (*p == '[') {
            p = p + 1;
            long long indice = 0;
            int hay = 0;
            while (*p >= '0' && *p <= '9') {
                indice = indice * 10 + (*p - '0');
                p = p + 1;
                hay = 1;
            }
            if (!hay || *p != ']') {
                return 0;
            }
            p = p + 1;
            if (actual->tipo != NOOKI_JS_LISTA || indice < 0 || indice >= actual->cuantos) {
                return 0;
            }
            actual = actual->hijos[indice];
        } else {
            const char* inicio = p;
            while (*p != '\0' && *p != '.' && *p != '[') {
                p = p + 1;
            }
            const size_t largo = (size_t)(p - inicio);
            if (actual->tipo != NOOKI_JS_OBJETO) {
                return 0;
            }
            nooki_js_nodo* encontrado = NULL;
            for (long long i = 0; i < actual->cuantos; ++i) {
                if (strlen(actual->claves[i]) == largo &&
                    strncmp(actual->claves[i], inicio, largo) == 0) {
                    encontrado = actual->hijos[i];
                    break;
                }
            }
            if (encontrado == NULL) {
                return 0;
            }
            actual = encontrado;
        }
    }
    return (long long)(size_t)actual;
}

const char* nooki_js_texto(long long id) {
    nooki_js_nodo* nodo = (nooki_js_nodo*)(size_t)id;
    if (nodo == NULL || nodo->tipo != NOOKI_JS_TEXTO || nodo->texto == NULL) {
        return "";
    }
    return nodo->texto;
}

long long nooki_js_entero(long long id) {
    nooki_js_nodo* nodo = (nooki_js_nodo*)(size_t)id;
    if (nodo == NULL || nodo->tipo != NOOKI_JS_NUMERO) {
        return 0;
    }
    return (long long)nodo->numero;
}

double nooki_js_numero(long long id) {
    nooki_js_nodo* nodo = (nooki_js_nodo*)(size_t)id;
    if (nodo == NULL || nodo->tipo != NOOKI_JS_NUMERO) {
        return 0.0;
    }
    return nodo->numero;
}

int nooki_js_booleano(long long id) {
    nooki_js_nodo* nodo = (nooki_js_nodo*)(size_t)id;
    if (nodo == NULL || nodo->tipo != NOOKI_JS_BOOLEANO) {
        return 0;
    }
    return nodo->booleano ? 1 : 0;
}

)NOOKI" +
                                      R"NOOKI(/* --- Construcción --- */

long long nooki_js_objeto(void) {
    return (long long)(size_t)nooki_js_nodo_nuevo(NOOKI_JS_OBJETO);
}

long long nooki_js_lista(void) {
    return (long long)(size_t)nooki_js_nodo_nuevo(NOOKI_JS_LISTA);
}

long long nooki_js_de_texto(const char* valor) {
    nooki_js_nodo* nodo = nooki_js_nodo_nuevo(NOOKI_JS_TEXTO);
    if (nodo == NULL) {
        return 0;
    }
    nodo->texto = nooki_js_copiar(valor);
    if (nodo->texto == NULL) {
        nooki_js_soltar(nodo);
        return 0;
    }
    return (long long)(size_t)nodo;
}

long long nooki_js_de_numero(double valor) {
    nooki_js_nodo* nodo = nooki_js_nodo_nuevo(NOOKI_JS_NUMERO);
    if (nodo != NULL) {
        nodo->numero = valor;
    }
    return (long long)(size_t)nodo;
}

long long nooki_js_de_entero(long long valor) {
    nooki_js_nodo* nodo = nooki_js_nodo_nuevo(NOOKI_JS_NUMERO);
    if (nodo != NULL) {
        nodo->numero = (double)valor;
    }
    return (long long)(size_t)nodo;
}

long long nooki_js_de_booleano(int valor) {
    nooki_js_nodo* nodo = nooki_js_nodo_nuevo(NOOKI_JS_BOOLEANO);
    if (nodo != NULL) {
        nodo->booleano = valor ? 1 : 0;
    }
    return (long long)(size_t)nodo;
}

long long nooki_js_de_nulo(void) {
    return (long long)(size_t)nooki_js_nodo_nuevo(NOOKI_JS_NULO);
}

/* Si la clave ya existe, se reemplaza el hijo y se suelta el viejo. */
void nooki_js_poner(long long id, const char* clave, long long hijo) {
    nooki_js_nodo* objeto = (nooki_js_nodo*)(size_t)id;
    nooki_js_nodo* nodo = (nooki_js_nodo*)(size_t)hijo;
    if (objeto == NULL || objeto->tipo != NOOKI_JS_OBJETO) {
        nooki_js_soltar(nodo);
        return;
    }
    if (nodo == NULL) {
        return;
    }
    for (long long i = 0; i < objeto->cuantos; ++i) {
        if (strcmp(objeto->claves[i], clave) == 0) {
            nooki_js_soltar(objeto->hijos[i]);
            objeto->hijos[i] = nodo;
            return;
        }
    }
    char* copia = nooki_js_copiar(clave);
    if (copia == NULL || !nooki_js_anadir_miembro(objeto, copia, nodo)) {
        free(copia);
        nooki_js_soltar(nodo);
    }
}

/* Quita el hijo en esa posición (lista o miembro de objeto) y lo suelta. */
int nooki_js_quitar(long long id, long long indice) {
    nooki_js_nodo* nodo = (nooki_js_nodo*)(size_t)id;
    if (nodo == NULL || indice < 0 || indice >= nodo->cuantos) {
        return 0;
    }
    nooki_js_soltar(nodo->hijos[indice]);
    if (nodo->claves != NULL) {
        free(nodo->claves[indice]);
    }
    for (long long i = indice + 1; i < nodo->cuantos; ++i) {
        nodo->hijos[i - 1] = nodo->hijos[i];
        if (nodo->claves != NULL) {
            nodo->claves[i - 1] = nodo->claves[i];
        }
    }
    nodo->cuantos = nodo->cuantos - 1;
    return 1;
}

void nooki_js_anadir(long long id, long long hijo) {
    nooki_js_nodo* lista = (nooki_js_nodo*)(size_t)id;
    nooki_js_nodo* nodo = (nooki_js_nodo*)(size_t)hijo;
    if (lista == NULL || lista->tipo != NOOKI_JS_LISTA) {
        nooki_js_soltar(nodo);
        return;
    }
    if (nodo == NULL) {
        return;
    }
    if (!nooki_js_anadir_elemento(lista, nodo)) {
        nooki_js_soltar(nodo);
    }
}

)NOOKI" +
                                      R"NOOKI(/* --- Escritura --- */

typedef struct {
    char* datos;
    size_t usado;
    size_t capacidad;
} nooki_js_salida;

static nooki_js_salida nooki_js_buf = {NULL, 0, 0};

static void nooki_js_escribir_texto(nooki_js_salida* b, const char* texto) {
    nooki_js_poner_en(&b->datos, &b->usado, &b->capacidad, texto, strlen(texto));
}

static void nooki_js_escribir_letra(nooki_js_salida* b, char letra) {
    nooki_js_poner_letra(&b->datos, &b->usado, &b->capacidad, letra);
}

static void nooki_js_escribir_cadena(nooki_js_salida* b, const char* texto) {
    if (texto == NULL) {
        texto = "";
    }
    nooki_js_escribir_letra(b, '"');
    for (const unsigned char* p = (const unsigned char*)texto; *p != '\0'; ++p) {
        switch (*p) {
            case '"':
                nooki_js_escribir_texto(b, "\\\"");
                break;
            case '\\':
                nooki_js_escribir_texto(b, "\\\\");
                break;
            case '\b':
                nooki_js_escribir_texto(b, "\\b");
                break;
            case '\f':
                nooki_js_escribir_texto(b, "\\f");
                break;
            case '\n':
                nooki_js_escribir_texto(b, "\\n");
                break;
            case '\r':
                nooki_js_escribir_texto(b, "\\r");
                break;
            case '\t':
                nooki_js_escribir_texto(b, "\\t");
                break;
            default:
                if (*p < 0x20) {
                    char escape[8];
                    snprintf(escape, sizeof(escape), "\\u%04x", (unsigned)*p);
                    nooki_js_escribir_texto(b, escape);
                } else {
                    nooki_js_escribir_letra(b, (char)*p);
                }
                break;
        }
    }
    nooki_js_escribir_letra(b, '"');
}

static void nooki_js_sangria(nooki_js_salida* b, int nivel) {
    for (int i = 0; i < nivel; ++i) {
        nooki_js_escribir_texto(b, "  ");
    }
}

static void nooki_js_escribir_nodo(nooki_js_salida* b, const nooki_js_nodo* nodo, int bonito,
                                   int nivel) {
    if (nodo == NULL) {
        nooki_js_escribir_texto(b, "null");
        return;
    }
    switch (nodo->tipo) {
        case NOOKI_JS_NULO:
            nooki_js_escribir_texto(b, "null");
            break;
        case NOOKI_JS_BOOLEANO:
            nooki_js_escribir_texto(b, nodo->booleano ? "true" : "false");
            break;
        case NOOKI_JS_NUMERO: {
            char numero[64];
            const double valor = nodo->numero;
            if (valor == (double)(long long)valor && valor > -1e15 && valor < 1e15) {
                snprintf(numero, sizeof(numero), "%lld", (long long)valor);
            } else {
                snprintf(numero, sizeof(numero), "%.17g", valor);
            }
            nooki_js_escribir_texto(b, numero);
            break;
        }
        case NOOKI_JS_TEXTO:
            nooki_js_escribir_cadena(b, nodo->texto);
            break;
        case NOOKI_JS_LISTA: {
            nooki_js_escribir_letra(b, '[');
            for (long long i = 0; i < nodo->cuantos; ++i) {
                if (i > 0) {
                    nooki_js_escribir_letra(b, ',');
                }
                if (bonito) {
                    nooki_js_escribir_letra(b, '\n');
                    nooki_js_sangria(b, nivel + 1);
                }
                nooki_js_escribir_nodo(b, nodo->hijos[i], bonito, nivel + 1);
            }
            if (bonito && nodo->cuantos > 0) {
                nooki_js_escribir_letra(b, '\n');
                nooki_js_sangria(b, nivel);
            }
            nooki_js_escribir_letra(b, ']');
            break;
        }
        case NOOKI_JS_OBJETO: {
            nooki_js_escribir_letra(b, '{');
            for (long long i = 0; i < nodo->cuantos; ++i) {
                if (i > 0) {
                    nooki_js_escribir_letra(b, ',');
                }
                if (bonito) {
                    nooki_js_escribir_letra(b, '\n');
                    nooki_js_sangria(b, nivel + 1);
                }
                nooki_js_escribir_cadena(b, nodo->claves[i]);
                nooki_js_escribir_letra(b, ':');
                if (bonito) {
                    nooki_js_escribir_letra(b, ' ');
                }
                nooki_js_escribir_nodo(b, nodo->hijos[i], bonito, nivel + 1);
            }
            if (bonito && nodo->cuantos > 0) {
                nooki_js_escribir_letra(b, '\n');
                nooki_js_sangria(b, nivel);
            }
            nooki_js_escribir_letra(b, '}');
            break;
        }
        default:
            nooki_js_escribir_texto(b, "null");
            break;
    }
}

/* El texto se reutiliza entre llamadas: el lenguaje lo copia al recibirlo. */
const char* nooki_js_escribir(long long id, long long bonito) {
    nooki_js_buf.usado = 0;
    if (nooki_js_buf.datos != NULL) {
        nooki_js_buf.datos[0] = '\0';
    }
    nooki_js_escribir_nodo(&nooki_js_buf, (const nooki_js_nodo*)(size_t)id, bonito != 0, 0);
    return nooki_js_buf.datos == NULL ? "" : nooki_js_buf.datos;
}
)NOOKI";
    return fuente;
}

}  // namespace nooki::json
