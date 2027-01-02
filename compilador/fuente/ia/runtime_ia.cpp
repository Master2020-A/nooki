#include "nooki/ia/runtime_ia.hpp"

namespace nooki::ia {

std::string_view fuente_runtime_ia() {
    return R"nooki(


/* --- Tensores de Nooki (generado por el compilador) ---
 * Matrices de enteros de 64 bits con forma (filas x columnas). Todas las
 * operaciones comprueban las dimensiones: si no encajan devuelven 0 en lugar de
 * leer fuera de sitio. Un manejador es un puntero a la estructura. */

typedef struct {
    int filas;
    int columnas;
    long long* datos;
} nooki_tensor;

static nooki_tensor* nooki_tensor_de(long long manejador) {
    return (nooki_tensor*)(intptr_t)manejador;
}

static long long nooki_tensor_nuevo(int filas, int columnas, long long valor) {
    if (filas <= 0 || columnas <= 0 || filas > 100000 || columnas > 100000) {
        return 0;
    }
    nooki_tensor* tensor = (nooki_tensor*)malloc(sizeof(nooki_tensor));
    if (tensor == NULL) {
        return 0;
    }
    tensor->filas = filas;
    tensor->columnas = columnas;
    const size_t total = (size_t)filas * (size_t)columnas;
    tensor->datos = (long long*)malloc(total * sizeof(long long));
    if (tensor->datos == NULL) {
        free(tensor);
        return 0;
    }
    for (size_t i = 0; i < total; ++i) {
        tensor->datos[i] = valor;
    }
    return (long long)(intptr_t)tensor;
}

long long nooki_ia_tensor_ceros(long long filas, long long columnas) {
    return nooki_tensor_nuevo((int)filas, (int)columnas, 0);
}

long long nooki_ia_tensor_lleno(long long filas, long long columnas, long long valor) {
    return nooki_tensor_nuevo((int)filas, (int)columnas, valor);
}

long long nooki_ia_tensor_identidad(long long lado) {
    if (lado <= 0) {
        return 0;
    }
    const long long tensor = nooki_tensor_nuevo((int)lado, (int)lado, 0);
    nooki_tensor* t = nooki_tensor_de(tensor);
    if (t == NULL) {
        return 0;
    }
    for (int i = 0; i < t->filas; ++i) {
        t->datos[(size_t)i * t->columnas + i] = 1;
    }
    return tensor;
}

long long nooki_ia_tensor_filas(long long manejador) {
    nooki_tensor* t = nooki_tensor_de(manejador);
    return t == NULL ? 0 : t->filas;
}

long long nooki_ia_tensor_columnas(long long manejador) {
    nooki_tensor* t = nooki_tensor_de(manejador);
    return t == NULL ? 0 : t->columnas;
}

long long nooki_ia_tensor_leer(long long manejador, long long fila, long long columna) {
    nooki_tensor* t = nooki_tensor_de(manejador);
    if (t == NULL || fila < 0 || columna < 0 || fila >= t->filas || columna >= t->columnas) {
        return 0;
    }
    return t->datos[(size_t)fila * t->columnas + columna];
}

long long nooki_ia_tensor_poner(long long manejador, long long fila, long long columna,
                                long long valor) {
    nooki_tensor* t = nooki_tensor_de(manejador);
    if (t == NULL || fila < 0 || columna < 0 || fila >= t->filas || columna >= t->columnas) {
        return 0;
    }
    t->datos[(size_t)fila * t->columnas + columna] = valor;
    return 1;
}

void nooki_ia_tensor_liberar(long long manejador) {
    nooki_tensor* t = nooki_tensor_de(manejador);
    if (t == NULL) {
        return;
    }
    free(t->datos);
    free(t);
}

/* Suma o resta elemento a elemento; 0 si las formas no coinciden. */
static long long nooki_tensor_binaria(long long a_manejador, long long b_manejador, int signo) {
    nooki_tensor* a = nooki_tensor_de(a_manejador);
    nooki_tensor* b = nooki_tensor_de(b_manejador);
    if (a == NULL || b == NULL || a->filas != b->filas || a->columnas != b->columnas) {
        return 0;
    }
    const long long salida = nooki_tensor_nuevo(a->filas, a->columnas, 0);
    nooki_tensor* s = nooki_tensor_de(salida);
    if (s == NULL) {
        return 0;
    }
    const size_t total = (size_t)a->filas * (size_t)a->columnas;
    for (size_t i = 0; i < total; ++i) {
        s->datos[i] = signo > 0 ? a->datos[i] + b->datos[i] : a->datos[i] - b->datos[i];
    }
    return salida;
}

long long nooki_ia_tensor_suma(long long a, long long b) {
    return nooki_tensor_binaria(a, b, 1);
}

long long nooki_ia_tensor_resta(long long a, long long b) {
    return nooki_tensor_binaria(a, b, -1);
}

/* Multiplica todos los elementos por un nÃƒÂºmero. */
long long nooki_ia_tensor_escalar(long long manejador, long long factor) {
    nooki_tensor* a = nooki_tensor_de(manejador);
    if (a == NULL) {
        return 0;
    }
    const long long salida = nooki_tensor_nuevo(a->filas, a->columnas, 0);
    nooki_tensor* s = nooki_tensor_de(salida);
    if (s == NULL) {
        return 0;
    }
    const size_t total = (size_t)a->filas * (size_t)a->columnas;
    for (size_t i = 0; i < total; ++i) {
        s->datos[i] = a->datos[i] * factor;
    }
    return salida;
}

/* Producto matricial: (n x m) por (m x p) da (n x p). */
long long nooki_ia_tensor_producto(long long a_manejador, long long b_manejador) {
    nooki_tensor* a = nooki_tensor_de(a_manejador);
    nooki_tensor* b = nooki_tensor_de(b_manejador);
    if (a == NULL || b == NULL || a->columnas != b->filas) {
        return 0;
    }
    const long long salida = nooki_tensor_nuevo(a->filas, b->columnas, 0);
    nooki_tensor* s = nooki_tensor_de(salida);
    if (s == NULL) {
        return 0;
    }
    for (int i = 0; i < a->filas; ++i) {
        for (int j = 0; j < b->columnas; ++j) {
            long long suma = 0;
            for (int k = 0; k < a->columnas; ++k) {
                suma += a->datos[(size_t)i * a->columnas + k] *
                        b->datos[(size_t)k * b->columnas + j];
            }
            s->datos[(size_t)i * s->columnas + j] = suma;
        }
    }
    return salida;
}

long long nooki_ia_tensor_transpuesta(long long manejador) {
    nooki_tensor* a = nooki_tensor_de(manejador);
    if (a == NULL) {
        return 0;
    }
    const long long salida = nooki_tensor_nuevo(a->columnas, a->filas, 0);
    nooki_tensor* s = nooki_tensor_de(salida);
    if (s == NULL) {
        return 0;
    }
    for (int i = 0; i < a->filas; ++i) {
        for (int j = 0; j < a->columnas; ++j) {
            s->datos[(size_t)j * s->columnas + i] = a->datos[(size_t)i * a->columnas + j];
        }
    }
    return salida;
}

/* Determinante por eliminaciÃƒÂ³n de Gauss con doble precisiÃƒÂ³n. */
long long nooki_ia_tensor_determinante(long long manejador) {
    nooki_tensor* a = nooki_tensor_de(manejador);
    if (a == NULL || a->filas != a->columnas) {
        return 0;
    }
    const int n = a->filas;
    double* copia = (double*)malloc((size_t)n * (size_t)n * sizeof(double));
    if (copia == NULL) {
        return 0;
    }
    for (size_t i = 0; i < (size_t)n * (size_t)n; ++i) {
        copia[i] = (double)a->datos[i];
    }

    double determinante = 1.0;
    for (int columna = 0; columna < n; ++columna) {
        int pivote = columna;
        for (int fila = columna + 1; fila < n; ++fila) {
            const double actual = copia[(size_t)fila * n + columna];
            const double mejor = copia[(size_t)pivote * n + columna];
            if ((actual < 0 ? -actual : actual) > (mejor < 0 ? -mejor : mejor)) {
                pivote = fila;
            }
        }
        const double valor = copia[(size_t)pivote * n + columna];


        if (valor == 0.0) {
            free(copia);
            return 0;
        }
        if (pivote != columna) {
            for (int j = 0; j < n; ++j) {
                const double temporal = copia[(size_t)columna * n + j];
                copia[(size_t)columna * n + j] = copia[(size_t)pivote * n + j];
                copia[(size_t)pivote * n + j] = temporal;
            }
            determinante = -determinante;
        }
        determinante *= copia[(size_t)columna * n + columna];
        for (int fila = columna + 1; fila < n; ++fila) {
            const double factor = copia[(size_t)fila * n + columna] / copia[(size_t)columna * n + columna];
            for (int j = columna; j < n; ++j) {
                copia[(size_t)fila * n + j] -= factor * copia[(size_t)columna * n + j];
            }
        }
    }
    free(copia);
    return (long long)(determinante < 0 ? determinante - 0.5 : determinante + 0.5);
}

/* Suma de todos los elementos. */
long long nooki_ia_tensor_suma_total(long long manejador) {
    nooki_tensor* a = nooki_tensor_de(manejador);
    if (a == NULL) {
        return 0;
    }
    const size_t total = (size_t)a->filas * (size_t)a->columnas;
    long long suma = 0;
    for (size_t i = 0; i < total; ++i) {
        suma += a->datos[i];
    }
    return suma;
}

/* --- EstadÃƒÂ­stica. Los resultados con decimales se dan por mil. --- */

long long nooki_ia_tensor_minimo(long long manejador) {
    nooki_tensor* a = nooki_tensor_de(manejador);
    if (a == NULL || a->filas == 0 || a->columnas == 0) {
        return 0;
    }
    const size_t total = (size_t)a->filas * (size_t)a->columnas;
    long long minimo = a->datos[0];
    for (size_t i = 1; i < total; ++i) {
        if (a->datos[i] < minimo) {
            minimo = a->datos[i];
        }
    }
    return minimo;
}

long long nooki_ia_tensor_maximo(long long manejador) {
    nooki_tensor* a = nooki_tensor_de(manejador);
    if (a == NULL || a->filas == 0 || a->columnas == 0) {
        return 0;
    }
    const size_t total = (size_t)a->filas * (size_t)a->columnas;
    long long maximo = a->datos[0];
    for (size_t i = 1; i < total; ++i) {
        if (a->datos[i] > maximo) {
            maximo = a->datos[i];
        }
    }
    return maximo;
}

/* Media de todos los elementos, por mil. */
long long nooki_ia_tensor_media(long long manejador) {
    nooki_tensor* a = nooki_tensor_de(manejador);
    if (a == NULL) {
        return 0;
    }
    const size_t total = (size_t)a->filas * (size_t)a->columnas;
    if (total == 0) {
        return 0;
    }
    double suma = 0.0;
    for (size_t i = 0; i < total; ++i) {
        suma += (double)a->datos[i];
    }
    const double media = suma / (double)total;
    return (long long)(media < 0 ? media * 1000.0 - 0.5 : media * 1000.0 + 0.5);
}

/* Varianza poblacional, por mil al cuadrado (escala de la media). */
long long nooki_ia_tensor_varianza(long long manejador) {
)nooki"
           R"nooki(    nooki_tensor* a = nooki_tensor_de(manejador);
    if (a == NULL) {
        return 0;
    }
    const size_t total = (size_t)a->filas * (size_t)a->columnas;
    if (total == 0) {
        return 0;
    }
    double suma = 0.0;
    for (size_t i = 0; i < total; ++i) {
        suma += (double)a->datos[i];
    }
    const double media = suma / (double)total;
    double acumulado = 0.0;
    for (size_t i = 0; i < total; ++i) {
        const double diferencia = (double)a->datos[i] - media;
        acumulado += diferencia * diferencia;
    }
    const double varianza = acumulado / (double)total;
    return (long long)(varianza * 1000.0 + 0.5);
}

/* DesviaciÃƒÂ³n tÃƒÂ­pica, por mil. */
long long nooki_ia_tensor_desviacion(long long manejador) {
    const long long varianza = nooki_ia_tensor_varianza(manejador);
    if (varianza <= 0) {
        return 0;
    }
    /* La varianza viene por mil, asÃƒÂ­ que hay que multiplicarla otra vez por mil
     * para que la raÃƒÂ­z quede tambiÃƒÂ©n por mil. */
    double raiz = (double)varianza * 1000.0;
    double estimacion = raiz > 1.0 ? raiz / 2.0 : 1.0;
    for (int i = 0; i < 40; ++i) {
        estimacion = 0.5 * (estimacion + raiz / estimacion);
    }
    return (long long)(estimacion + 0.5);
}

/* Lleva los valores a 0..1000 conservando las proporciones. */
long long nooki_ia_tensor_normalizar(long long manejador) {
    nooki_tensor* a = nooki_tensor_de(manejador);
    if (a == NULL) {
        return 0;
    }
    const size_t total = (size_t)a->filas * (size_t)a->columnas;
    if (total == 0) {
        return 0;
    }
    const long long minimo = nooki_ia_tensor_minimo(manejador);
    const long long maximo = nooki_ia_tensor_maximo(manejador);
    const long long rango = maximo - minimo;
    const long long salida = nooki_tensor_nuevo(a->filas, a->columnas, 0);
    nooki_tensor* s = nooki_tensor_de(salida);
    if (s == NULL) {
        return 0;
    }
    for (size_t i = 0; i < total; ++i) {
        s->datos[i] = rango == 0 ? 0 : (a->datos[i] - minimo) * 1000 / rango;
    }
    return salida;
}

/* --- Activaciones --- */

long long nooki_ia_tensor_relu(long long manejador) {
    nooki_tensor* a = nooki_tensor_de(manejador);
    if (a == NULL) {
        return 0;
    }
    const long long salida = nooki_tensor_nuevo(a->filas, a->columnas, 0);
    nooki_tensor* s = nooki_tensor_de(salida);
    if (s == NULL) {
        return 0;
    }
    const size_t total = (size_t)a->filas * (size_t)a->columnas;
    for (size_t i = 0; i < total; ++i) {
        s->datos[i] = a->datos[i] > 0 ? a->datos[i] : 0;
    }
    return salida;
}

/* e^x sin libm, con reducciÃƒÂ³n de rango.
 *
 * La serie de Taylor directa se rompe con |x| grande: en x = -20 los tÃƒÂ©rminos
 * llegan a 4Ã‚Â·10^7 y se cancelan entre sÃƒÂ­, asÃƒÂ­ que el resultado era basura. Eso
 * estropeaba el softmax, donde los logits pueden separarse mucho.
 *
 * Se escribe x = kÃ‚Â·ln2 + r con r en [-ln2/2, ln2/2]; la serie de e^r converge en
 * pocos tÃƒÂ©rminos y el 2^k solo escala. */
static double nooki_tensor_exp(double x) {
    const double LN2 = 0.69314718055994530942;
    if (x > 700.0) {
        return 1.0e308;
    }
    if (x < -745.0) {
        return 0.0;
    }
    const double k = x / LN2;
    double escala = (k >= 0.0) ? (double)(long long)(k + 0.5) : (double)(long long)(k - 0.5);
    const double r = x - escala * LN2;

    double termino = 1.0;
    double suma = 1.0;
    for (int i = 1; i < 18; ++i) {
        termino *= r / (double)i;
        suma += termino;
    }
    while (escala > 0.0) {
        suma *= 2.0;
        escala -= 1.0;
    }
    while (escala < 0.0) {
        suma *= 0.5;
        escala += 1.0;
    }
    return suma;
}

/* Sigmoide por mil: 0..1000. */
long long nooki_ia_tensor_sigmoides(long long manejador) {
    nooki_tensor* a = nooki_tensor_de(manejador);
    if (a == NULL) {
        return 0;
    }
    const long long salida = nooki_tensor_nuevo(a->filas, a->columnas, 0);
    nooki_tensor* s = nooki_tensor_de(salida);
    if (s == NULL) {
        return 0;
    }
    const size_t total = (size_t)a->filas * (size_t)a->columnas;

    for (size_t i = 0; i < total; ++i) {
        const double valor = 1000.0 / (1.0 + nooki_tensor_exp(-(double)a->datos[i]));
        s->datos[i] = (long long)(valor + 0.5);
    }
    return salida;
}

/* Softmax por mil: cada elemento entre 0 y 1000, y el total suma 1000. */
long long nooki_ia_tensor_softmax(long long manejador) {
    nooki_tensor* a = nooki_tensor_de(manejador);
    if (a == NULL) {
        return 0;
    }
    const size_t total = (size_t)a->filas * (size_t)a->columnas;
    if (total == 0) {
        return 0;
    }
    const long long salida = nooki_tensor_nuevo(a->filas, a->columnas, 0);
    nooki_tensor* s = nooki_tensor_de(salida);
    if (s == NULL) {

        return 0;
    }
    /* Se resta el mÃƒÂ¡ximo para que la exponencial no se dispare. */
    const long long maximo = nooki_ia_tensor_maximo(manejador);
    double suma = 0.0;
    double* temporal = (double*)malloc(total * sizeof(double));
    if (temporal == NULL) {
        nooki_ia_tensor_liberar(salida);
        return 0;
    }
    for (size_t i = 0; i < total; ++i) {
        temporal[i] = nooki_tensor_exp((double)(a->datos[i] - maximo));
        suma += temporal[i];
    }
    long long repartido = 0;
    for (size_t i = 0; i < total; ++i) {
        s->datos[i] = (long long)(temporal[i] / suma * 1000.0);
        repartido += s->datos[i];
    }
    /* El redondeo deja algunos puntos sueltos: se le dan al mayor. */
    if (repartido != 1000) {
        int mayor = 0;
        for (size_t i = 1; i < total; ++i) {
            if (s->datos[i] > s->datos[mayor]) {
                mayor = (int)i;
            }
        }
        s->datos[mayor] += 1000 - repartido;
    }
    free(temporal);
    return salida;
}

/* --- Autograd: derivadas automÃƒÂ¡ticas sobre un grafo de operaciones ---
 * Cada nodo guarda su valor, su gradiente y de dÃƒÂ³nde viene. Todos los nodos
 * viven en una lista global: asÃƒÂ­ se limpian los gradientes y se libera todo de
 * una vez, sin recorrer el grafo dos veces ni compartir ÃƒÂ¡reas. */

typedef struct nooki_auto_nodo {
    double valor;
    double gradiente;
    int operacion; /* 0 dato, 1 suma, 2 resta, 3 producto, 4 divisiÃƒÂ³n, 5 relu, 6 sigmoide */
    struct nooki_auto_nodo* izquierda;
    struct nooki_auto_nodo* derecha;
    struct nooki_auto_nodo* siguiente_global;
    int visitado;
} nooki_auto_nodo;

static nooki_auto_nodo* nooki_auto_todos = NULL;

static nooki_auto_nodo* nooki_auto_nodo_de(long long manejador) {
    return (nooki_auto_nodo*)(intptr_t)manejador;
}

static nooki_auto_nodo* nooki_auto_crear(double valor, int operacion, nooki_auto_nodo* izquierda,
                                         nooki_auto_nodo* derecha) {
    nooki_auto_nodo* nodo = (nooki_auto_nodo*)malloc(sizeof(nooki_auto_nodo));
    if (nodo == NULL) {
        return NULL;
    }
    nodo->valor = valor;
    nodo->gradiente = 0.0;
    nodo->operacion = operacion;
    nodo->izquierda = izquierda;
    nodo->derecha = derecha;
    nodo->visitado = 0;
    nodo->siguiente_global = nooki_auto_todos;
    nooki_auto_todos = nodo;
    return nodo;
}

/* Marca el principio del grafo de una pasada: lo creado despuÃƒÂ©s se puede
 * liberar al terminar, dejando vivos los parÃƒÂ¡metros. */
long long nooki_ia_auto_marca(void) {
    return (long long)(intptr_t)nooki_auto_todos;
}

void nooki_ia_auto_soltar_hasta(long long marca) {
    nooki_auto_nodo* limite = (nooki_auto_nodo*)(intptr_t)marca;
    while (nooki_auto_todos != NULL && nooki_auto_todos != limite) {
        nooki_auto_nodo* siguiente = nooki_auto_todos->siguiente_global;
        free(nooki_auto_todos);
        nooki_auto_todos = siguiente;
    }
}

long long nooki_ia_auto_dato(double valor) {
    return (long long)(intptr_t)nooki_auto_crear(valor, 0, NULL, NULL);
}

double nooki_ia_auto_valor(long long manejador) {
    nooki_auto_nodo* nodo = nooki_auto_nodo_de(manejador);
    return nodo == NULL ? 0.0 : nodo->valor;
}

double nooki_ia_auto_gradiente(long long manejador) {
    nooki_auto_nodo* nodo = nooki_auto_nodo_de(manejador);
    return nodo == NULL ? 0.0 : nodo->gradiente;
}

static long long nooki_auto_binaria(long long a_manejador, long long b_manejador, int operacion,
                                    double valor) {
    nooki_auto_nodo* a = nooki_auto_nodo_de(a_manejador);
    nooki_auto_nodo* b = nooki_auto_nodo_de(b_manejador);
    if (a == NULL || b == NULL) {
        return 0;
    }
    return (long long)(intptr_t)nooki_auto_crear(valor, operacion, a, b);
}

long long nooki_ia_auto_suma(long long a, long long b) {
    nooki_auto_nodo* na = nooki_auto_nodo_de(a);
    nooki_auto_nodo* nb = nooki_auto_nodo_de(b);
    if (na == NULL || nb == NULL) {
        return 0;
    }
    return nooki_auto_binaria(a, b, 1, na->valor + nb->valor);
}

long long nooki_ia_auto_resta(long long a, long long b) {
    nooki_auto_nodo* na = nooki_auto_nodo_de(a);
    nooki_auto_nodo* nb = nooki_auto_nodo_de(b);
    if (na == NULL || nb == NULL) {
        return 0;
    }
    return nooki_auto_binaria(a, b, 2, na->valor - nb->valor);
}

long long nooki_ia_auto_producto(long long a, long long b) {
    nooki_auto_nodo* na = nooki_auto_nodo_de(a);
    nooki_auto_nodo* nb = nooki_auto_nodo_de(b);
    if (na == NULL || nb == NULL) {
        return 0;
    }
    return nooki_auto_binaria(a, b, 3, na->valor * nb->valor);
}

long long nooki_ia_auto_division(long long a, long long b) {
    nooki_auto_nodo* na = nooki_auto_nodo_de(a);
    nooki_auto_nodo* nb = nooki_auto_nodo_de(b);
    if (na == NULL || nb == NULL || nb->valor == 0.0) {
        return 0;
    }
    return nooki_auto_binaria(a, b, 4, na->valor / nb->valor);
}

static double nooki_auto_exponencial(double x) {
    if (x > 40.0) {
        return 1e17;
    }
    if (x < -40.0) {
        return 0.0;
    }
    double termino = 1.0;
    double suma = 1.0;
    for (int i = 1; i < 60; ++i) {
)nooki"
           R"nooki(        termino *= x / (double)i;
        suma += termino;
    }
    return suma;
}

long long nooki_ia_auto_relu(long long manejador) {
    nooki_auto_nodo* a = nooki_auto_nodo_de(manejador);
    if (a == NULL) {
        return 0;
    }
    return (long long)(intptr_t)nooki_auto_crear(a->valor > 0.0 ? a->valor : 0.0, 5, a, NULL);
}

long long nooki_ia_auto_sigmoides(long long manejador) {
    nooki_auto_nodo* a = nooki_auto_nodo_de(manejador);
    if (a == NULL) {
        return 0;
    }
    const double valor = 1.0 / (1.0 + nooki_auto_exponencial(-a->valor));
    return (long long)(intptr_t)nooki_auto_crear(valor, 6, a, NULL);
}

typedef struct {
    nooki_auto_nodo** datos;
    int cuantos;
    int capacidad;
} nooki_auto_pila;

static void nooki_auto_orden(nooki_auto_nodo* nodo, nooki_auto_pila* pila) {
    if (nodo == NULL || nodo->visitado) {
        return;
    }
    nodo->visitado = 1;
    nooki_auto_orden(nodo->izquierda, pila);
    nooki_auto_orden(nodo->derecha, pila);
    if (pila->cuantos >= pila->capacidad) {
        const int nueva_capacidad = pila->capacidad == 0 ? 16 : pila->capacidad * 2;
        nooki_auto_nodo** nueva = (nooki_auto_nodo**)realloc(

            pila->datos, (size_t)nueva_capacidad * sizeof(nooki_auto_nodo*));
        if (nueva == NULL) {
            return;
        }
        pila->datos = nueva;
        pila->capacidad = nueva_capacidad;
    }
    pila->datos[pila->cuantos++] = nodo;
}

void nooki_ia_auto_atras(long long manejador) {
    nooki_auto_nodo* raiz = nooki_auto_nodo_de(manejador);
    if (raiz == NULL) {
        return;
    }
    /* Se limpian gradientes y marcas de todos los nodos vivos. */
    for (nooki_auto_nodo* nodo = nooki_auto_todos; nodo != NULL; nodo = nodo->siguiente_global) {
        nodo->gradiente = 0.0;
        nodo->visitado = 0;
    }

    nooki_auto_pila pila;
    pila.datos = NULL;
    pila.cuantos = 0;
    pila.capacidad = 0;
    nooki_auto_orden(raiz, &pila);
    if (pila.datos == NULL) {
        return;
    }

    raiz->gradiente = 1.0;
    /* La pila va de hojas a raÃƒÂ­z: se recorre al revÃƒÂ©s, de la raÃƒÂ­z a las hojas. */
    for (int i = pila.cuantos - 1; i >= 0; --i) {
        nooki_auto_nodo* nodo = pila.datos[i];
        const double g = nodo->gradiente;
        switch (nodo->operacion) {
            case 1:
                if (nodo->izquierda) nodo->izquierda->gradiente += g;
                if (nodo->derecha) nodo->derecha->gradiente += g;

                break;
            case 2:
                if (nodo->izquierda) nodo->izquierda->gradiente += g;
                if (nodo->derecha) nodo->derecha->gradiente -= g;
                break;
            case 3:
                if (nodo->izquierda) nodo->izquierda->gradiente += g * nodo->derecha->valor;
                if (nodo->derecha) nodo->derecha->gradiente += g * nodo->izquierda->valor;
                break;
            case 4:
                if (nodo->izquierda) nodo->izquierda->gradiente += g / nodo->derecha->valor;
                if (nodo->derecha) {
                    nodo->derecha->gradiente -=
                        g * nodo->izquierda->valor /
                        (nodo->derecha->valor * nodo->derecha->valor);
                }
                break;
            case 5:
                if (nodo->izquierda) nodo->izquierda->gradiente += nodo->valor > 0.0 ? g : 0.0;
                break;
            case 6:
                if (nodo->izquierda) {
                    nodo->izquierda->gradiente += g * nodo->valor * (1.0 - nodo->valor);
                }
                break;
            default:
                break;
        }
    }
    free(pila.datos);
}

/* Libera todos los nodos vivos. Los manejadores dejan de ser vÃƒÂ¡lidos. */
void nooki_ia_auto_liberar(long long manejador) {
    (void)manejador;
    nooki_auto_nodo* nodo = nooki_auto_todos;
    while (nodo != NULL) {
        nooki_auto_nodo* siguiente = nodo->siguiente_global;
        free(nodo);
        nodo = siguiente;
    }
    nooki_auto_todos = NULL;
}
/* --- Redes: una capa oculta, activaciÃƒÂ³n sigmoide, descenso de gradiente ---
 * Los pesos son nodos del grafo de autograd, asÃƒÂ­ que el entrenamiento es
 * construir la expresiÃƒÂ³n de cada ejemplo, llamar a `atras` y mover los pesos. */

typedef struct {
    int entradas;
    int ocultas;
    double* muestras; /* entradas (4) + esperado, por ejemplo */
    int cuantas;
    int capacidad;
    unsigned int semilla;
    nooki_auto_nodo** pesos1;
    nooki_auto_nodo** sesgos1;
    nooki_auto_nodo** pesos2;
    nooki_auto_nodo* sesgo2;
    int tipo; /* 1: binaria (sigmoide), 2: varias clases (softmax) */
} nooki_red;

/* NÃƒÂºmero pseudoaleatorio pequeÃƒÂ±o y determinista: la red parte siempre igual. */
static double nooki_red_aleatorio(nooki_red* red, double amplitud) {
    red->semilla = red->semilla * 1103515245u + 12345u;
    const double unidad = (double)((red->semilla >> 16) & 0x7FFF) / 32767.0;
    return (unidad - 0.5) * 2.0 * amplitud;
}

long long nooki_ia_red_nueva(long long entradas, long long ocultas) {
    if (entradas < 1 || entradas > 4 || ocultas < 1 || ocultas > 64) {
        return 0;
    }
    nooki_red* red = (nooki_red*)malloc(sizeof(nooki_red));
    if (red == NULL) {
        return 0;
    }
    red->entradas = (int)entradas;
    red->ocultas = (int)ocultas;
    red->tipo = 1;
    red->cuantas = 0;
    red->capacidad = 16;
    red->muestras = (double*)malloc((size_t)red->capacidad * 5 * sizeof(double));
    red->semilla = 20261113u;
    red->pesos1 = (nooki_auto_nodo**)malloc((size_t)entradas * (size_t)ocultas *
                                            sizeof(nooki_auto_nodo*));
    red->sesgos1 = (nooki_auto_nodo**)malloc((size_t)ocultas * sizeof(nooki_auto_nodo*));
    red->pesos2 = (nooki_auto_nodo**)malloc((size_t)ocultas * sizeof(nooki_auto_nodo*));
    if (red->muestras == NULL || red->pesos1 == NULL || red->sesgos1 == NULL ||
        red->pesos2 == NULL) {
        free(red->muestras);
        free(red->pesos1);
        free(red->sesgos1);
        free(red->pesos2);
        free(red);
        return 0;
    }
    for (int i = 0; i < entradas * ocultas; ++i) {
        red->pesos1[i] = nooki_auto_nodo_de(nooki_ia_auto_dato(nooki_red_aleatorio(red, 0.9)));
    }
    for (int h = 0; h < ocultas; ++h) {
        red->sesgos1[h] = nooki_auto_nodo_de(nooki_ia_auto_dato(nooki_red_aleatorio(red, 0.9)));
        red->pesos2[h] = nooki_auto_nodo_de(nooki_ia_auto_dato(nooki_red_aleatorio(red, 0.9)));
    }
    red->sesgo2 = nooki_auto_nodo_de(nooki_ia_auto_dato(nooki_red_aleatorio(red, 0.9)));
    return (long long)(intptr_t)red;
}

static nooki_red* nooki_red_de(long long manejador) {
    return (nooki_red*)(intptr_t)manejador;
}

void nooki_ia_red_ejemplo(long long manejador, double x1, double x2, double x3, double x4,
                          double esperado) {
    nooki_red* red = nooki_red_de(manejador);
    if (red == NULL) {
        return;
    }
    if (red->cuantas >= red->capacidad) {
        const int nueva = red->capacidad * 2;
        double* muestras = (double*)realloc(red->muestras, (size_t)nueva * 5 * sizeof(double));
        if (muestras == NULL) {
            return;
        }
        red->muestras = muestras;
        red->capacidad = nueva;
    }
    double* fila = red->muestras + (size_t)red->cuantas * 5;
    fila[0] = x1;
    fila[1] = x2;
    fila[2] = x3;
    fila[3] = x4;
    fila[4] = esperado;
    ++red->cuantas;
}

long long nooki_ia_red_ejemplos(long long manejador) {
    nooki_red* red = nooki_red_de(manejador);
    return red == NULL ? 0 : red->cuantas;
}

/* Salida de la red para una entrada, sin construir grafo. */
double nooki_ia_red_predecir(long long manejador, double x1, double x2, double x3, double x4) {
    nooki_red* red = nooki_red_de(manejador);
    if (red == NULL) {
        return 0.0;
    }
    const double entradas[4] = {x1, x2, x3, x4};
    double ocultas[64];
    for (int h = 0; h < red->ocultas; ++h) {
        double z = red->sesgos1[h]->valor;
        for (int i = 0; i < red->entradas; ++i) {
            z += entradas[i] * red->pesos1[i * red->ocultas + h]->valor;
        }
        ocultas[h] = 1.0 / (1.0 + nooki_auto_exponencial(-z));

    }
    double salida = red->sesgo2->valor;
    for (int h = 0; h < red->ocultas; ++h) {
        salida += ocultas[h] * red->pesos2[h]->valor;
    }
    return 1.0 / (1.0 + nooki_auto_exponencial(-salida));
}

/* Error cuadrÃƒÂ¡tico medio de los ejemplos guardados. */
double nooki_ia_red_error(long long manejador) {
    nooki_red* red = nooki_red_de(manejador);
    if (red == NULL || red->cuantas == 0) {
        return 0.0;
    }
    double total = 0.0;
    for (int m = 0; m < red->cuantas; ++m) {
        const double* fila = red->muestras + (size_t)m * 5;
        const double salida = nooki_ia_red_predecir(manejador, fila[0], fila[1], fila[2], fila[3]);
        const double diferencia = salida - fila[4];
        total += diferencia * diferencia;
    }
    return total / (double)red->cuantas;
}

/* Construye la expresiÃƒÂ³n de un ejemplo y devuelve la pÃƒÂ©rdida. */
static nooki_auto_nodo* nooki_red_adelante(nooki_red* red, const double* fila) {
    nooki_auto_nodo* ocultas[64];
    for (int h = 0; h < red->ocultas; ++h) {
        nooki_auto_nodo* z = red->sesgos1[h];
        for (int i = 0; i < red->entradas; ++i) {
            nooki_auto_nodo* entrada = nooki_auto_nodo_de(
                nooki_ia_auto_dato(fila[i]));
            nooki_auto_nodo* producto = nooki_auto_nodo_de(
                (long long)(intptr_t)nooki_auto_crear(
                    entrada->valor * red->pesos1[i * red->ocultas + h]->valor, 3,

                    red->pesos1[i * red->ocultas + h], entrada));
            z = nooki_auto_nodo_de((long long)(intptr_t)nooki_auto_crear(
                z->valor + producto->valor, 1, z, producto));
        }
        ocultas[h] = nooki_auto_nodo_de((long long)(intptr_t)nooki_ia_auto_sigmoides(
            (long long)(intptr_t)z));
    }
)nooki"
           R"nooki(    nooki_auto_nodo* salida = red->sesgo2;
    for (int h = 0; h < red->ocultas; ++h) {
        nooki_auto_nodo* producto = nooki_auto_nodo_de((long long)(intptr_t)nooki_auto_crear(
            ocultas[h]->valor * red->pesos2[h]->valor, 3, red->pesos2[h], ocultas[h]));
        salida = nooki_auto_nodo_de((long long)(intptr_t)nooki_auto_crear(
            salida->valor + producto->valor, 1, salida, producto));
    }
    nooki_auto_nodo* prediccion = nooki_auto_nodo_de(
        (long long)(intptr_t)nooki_ia_auto_sigmoides((long long)(intptr_t)salida));
    nooki_auto_nodo* esperado =
        nooki_auto_nodo_de(nooki_ia_auto_dato(fila[4]));
    nooki_auto_nodo* diferencia = nooki_auto_nodo_de((long long)(intptr_t)nooki_auto_crear(
        prediccion->valor - esperado->valor, 2, prediccion, esperado));
    return nooki_auto_nodo_de((long long)(intptr_t)nooki_auto_crear(
        diferencia->valor * diferencia->valor, 3, diferencia, diferencia));
}

/* Mueve los pesos con el gradiente: descenso de gradiente por ejemplo. */
static void nooki_red_actualizar(nooki_red* red, double tasa) {
    for (int i = 0; i < red->entradas * red->ocultas; ++i) {
        red->pesos1[i]->valor -= tasa * red->pesos1[i]->gradiente;
    }
    for (int h = 0; h < red->ocultas; ++h) {
        red->sesgos1[h]->valor -= tasa * red->sesgos1[h]->gradiente;
        red->pesos2[h]->valor -= tasa * red->pesos2[h]->gradiente;
    }
    red->sesgo2->valor -= tasa * red->sesgo2->gradiente;
}

void nooki_ia_red_entrenar(long long manejador, long long vueltas, double tasa) {
    nooki_red* red = nooki_red_de(manejador);
    if (red == NULL || red->cuantas == 0) {
        return;
    }
    for (long long vuelta = 0; vuelta < vueltas; ++vuelta) {
        for (int m = 0; m < red->cuantas; ++m) {
            const double* fila = red->muestras + (size_t)m * 5;
            // Los nodos de esta pasada se liberan al terminarla: si no, el grafo
            // crecerÃƒÂ­a sin lÃƒÂ­mite y el entrenamiento se volverÃƒÂ­a cuadrÃƒÂ¡tico.
            const long long marca = nooki_ia_auto_marca();
            nooki_auto_nodo* perdida = nooki_red_adelante(red, fila);
            nooki_ia_auto_atras((long long)(intptr_t)perdida);
            nooki_red_actualizar(red, tasa);
            nooki_ia_auto_soltar_hasta(marca);
        }
    }
}

/* --- Guardar y cargar una red ---
 *
 * Formato binario, en el orden en que se escribe y se lee:
 *   "NOOKIRED" (8 bytes) Ã‚Â· version, entradas, ocultas, cuantas (4 int de 32 bits)
 *   pesos1[entradas*ocultas] Ã‚Â· sesgos1[ocultas] Ã‚Â· pesos2[ocultas] Ã‚Â· sesgo2
 *   muestras[cuantas*5]
 * Todo en double de 64 bits. Guarda tambiÃƒÂ©n los ejemplos, para poder seguir
 * entrenando maÃƒÂ±ana donde se dejÃƒÂ³. */

/* Se declara antes porque `cargar` la usa y estÃƒÂ¡ definida mÃƒÂ¡s abajo. */
void nooki_ia_red_liberar(long long manejador);

static int nooki_red_escribir_dobles(FILE* flujo, const double* valores, int cuantos) {
    return fwrite(valores, sizeof(double), (size_t)cuantos, flujo) == (size_t)cuantos;
}

static int nooki_red_leer_dobles(FILE* flujo, double* valores, int cuantos) {
    return fread(valores, sizeof(double), (size_t)cuantos, flujo) == (size_t)cuantos;
}

long long nooki_ia_red_guardar(long long manejador, const char* ruta) {
    nooki_red* red = nooki_red_de(manejador);
    if (red == NULL || ruta == NULL) {
        return 0;
    }
    FILE* flujo = fopen(ruta, "wb");
    if (flujo == NULL) {
        return 0;
    }

    int bien = fwrite("NOOKIRED", 1, 8, flujo) == 8;
    const int32_t cabecera[4] = {1, red->entradas, red->ocultas, red->cuantas};
    bien = bien && fwrite(cabecera, sizeof(int32_t), 4, flujo) == 4;

    double* valores = (double*)malloc((size_t)(red->entradas * red->ocultas) * sizeof(double));
    if (valores != NULL) {
        for (int i = 0; i < red->entradas * red->ocultas; ++i) {
            valores[i] = red->pesos1[i]->valor;
        }
        bien = bien && nooki_red_escribir_dobles(flujo, valores, red->entradas * red->ocultas);
        free(valores);
    } else {
        bien = 0;
    }

    double* sesgos = (double*)malloc((size_t)red->ocultas * sizeof(double));
    if (sesgos != NULL) {
        for (int h = 0; h < red->ocultas; ++h) {
            sesgos[h] = red->sesgos1[h]->valor;
        }
        bien = bien && nooki_red_escribir_dobles(flujo, sesgos, red->ocultas);
        for (int h = 0; h < red->ocultas; ++h) {
            sesgos[h] = red->pesos2[h]->valor;
        }
        bien = bien && nooki_red_escribir_dobles(flujo, sesgos, red->ocultas);
        free(sesgos);
    } else {
        bien = 0;
    }

    const double salida = red->sesgo2->valor;
    bien = bien && nooki_red_escribir_dobles(flujo, &salida, 1);
    bien = bien && nooki_red_escribir_dobles(flujo, red->muestras, red->cuantas * 5);

    if (fclose(flujo) != 0) {
        bien = 0;
    }
    return bien;
}

long long nooki_ia_red_cargar(const char* ruta) {
    if (ruta == NULL) {
        return 0;
    }
    FILE* flujo = fopen(ruta, "rb");
    if (flujo == NULL) {
        return 0;
    }

    char magia[8];
    int32_t cabecera[4] = {0, 0, 0, 0};
    long long resultado = 0;
    if (fread(magia, 1, 8, flujo) == 8 && memcmp(magia, "NOOKIRED", 8) == 0 &&
        fread(cabecera, sizeof(int32_t), 4, flujo) == 4 && cabecera[0] == 1 &&

        cabecera[1] >= 1 && cabecera[1] <= 64 && cabecera[2] >= 1 && cabecera[2] <= 64 &&
        cabecera[3] >= 0) {
        const int entradas = cabecera[1];
        const int ocultas = cabecera[2];
        const int cuantas = cabecera[3];

        const long long manejador = nooki_ia_red_nueva(entradas, ocultas);
        nooki_red* red = nooki_red_de(manejador);
        if (red != NULL) {
            double* valores = (double*)malloc((size_t)(entradas * ocultas) * sizeof(double));
            double* sesgos = (double*)malloc((size_t)ocultas * sizeof(double));
            double salida = 0.0;

            int bien = valores != NULL && sesgos != NULL;
            if (bien) {
                bien = nooki_red_leer_dobles(flujo, valores, entradas * ocultas);
                for (int i = 0; bien && i < entradas * ocultas; ++i) {
                    red->pesos1[i]->valor = valores[i];
                }
                bien = bien && nooki_red_leer_dobles(flujo, sesgos, ocultas);
                for (int h = 0; bien && h < ocultas; ++h) {
                    red->sesgos1[h]->valor = sesgos[h];
                }
                bien = bien && nooki_red_leer_dobles(flujo, sesgos, ocultas);
                for (int h = 0; bien && h < ocultas; ++h) {
                    red->pesos2[h]->valor = sesgos[h];
                }
                bien = bien && nooki_red_leer_dobles(flujo, &salida, 1);
                if (bien) {
                    red->sesgo2->valor = salida;
                }
            }
            free(valores);
            free(sesgos);

            // Los ejemplos: si no caben, se pide memoria a medida.
            if (bien && cuantas > 0) {
                if (cuantas > red->capacidad) {
                    double* muestras =
                        (double*)realloc(red->muestras, (size_t)cuantas * 5 * sizeof(double));
                    if (muestras == NULL) {
                        bien = 0;
                    } else {
                        red->muestras = muestras;
                        red->capacidad = cuantas;
                    }
                }
                bien = bien && nooki_red_leer_dobles(flujo, red->muestras, cuantas * 5);
                if (bien) {
                    red->cuantas = cuantas;
                }
            }

            if (bien) {
                resultado = manejador;
            } else {
                nooki_ia_red_liberar(manejador);
            }
        }
    }

    fclose(flujo);
    return resultado;
}

void nooki_ia_red_liberar(long long manejador) {
    nooki_red* red = nooki_red_de(manejador);
    if (red == NULL) {
        return;
    }
    free(red->muestras);
    free(red->pesos1);
    free(red->sesgos1);
    free(red->pesos2);
    free(red);
}

/* --- Red de varias clases ---
 *
 * Una capa oculta con sigmoide y una salida softmax, una neurona por clase.
 * Se entrena con gradientes escritos a mano (el grafo de autograd es para la
 * red binaria): asÃƒÂ­ el caso de varias clases no toca el que ya funciona.
 *
 *   h[k]  = sigmoide(b1[k] + ÃŽÂ£_i w1[i][k]Ã‚Â·x[i])
 *   z[c]  = b2[c] + ÃŽÂ£_k w2[k][c]Ã‚Â·h[k]
 *   p[c]  = exp(z[c] Ã¢Ë†â€™ max) / ÃŽÂ£ exp(z Ã¢Ë†â€™ max)          (softmax estable)
 *   pÃƒÂ©rdida = Ã¢Ë†â€™log p[etiqueta]                        (entropÃƒÂ­a cruzada)
 *   Ã¢Ë†â€špÃƒÂ©rdida/Ã¢Ë†â€šz[c] = p[c] Ã¢Ë†â€™ [c == etiqueta]
 *
 * Con esa derivada, el resto son reglas de la cadena normales. */

typedef struct {
    int tipo; /* 2 */
    int entradas;
    int ocultas;
    int clases;
    int cuantas;
    int capacidad;
    unsigned int semilla;
    double* w1;    /* entradas Ãƒâ€” ocultas */
    double* b1;    /* ocultas */
    double* w2;    /* ocultas Ãƒâ€” clases */
    double* b2;    /* clases */
    double* xs;    /* cuantas Ãƒâ€” 4 entradas */
    int* etiquetas;
} nooki_red_clases;

static nooki_red_clases* nooki_clases_de(long long manejador) {
    nooki_red_clases* red = (nooki_red_clases*)(intptr_t)manejador;
    if (red == NULL || red->tipo != 2) {
        return NULL;
    }
    return red;
}

static double nooki_clases_aleatorio(nooki_red_clases* red) {
    red->semilla = red->semilla * 1103515245u + 12345u;
    const double unidad = (double)((red->semilla >> 16) & 0x7FFF) / 32767.0;
    return (unidad - 0.5) * 1.8;
}

long long nooki_ia_clases_nueva(long long entradas, long long ocultas, long long clases) {
    if (entradas < 1 || entradas > 64 || ocultas < 1 || ocultas > 64 || clases < 2 ||
        clases > 16) {
        return 0;
    }
    nooki_red_clases* red = (nooki_red_clases*)malloc(sizeof(nooki_red_clases));
    if (red == NULL) {
        return 0;
    }
    red->tipo = 2;
)nooki"
           R"nooki(    red->entradas = (int)entradas;
    red->ocultas = (int)ocultas;
    red->clases = (int)clases;
    red->cuantas = 0;
    red->capacidad = 16;
    red->semilla = 20261114u;
    red->w1 = (double*)malloc((size_t)(entradas * ocultas) * sizeof(double));
    red->b1 = (double*)malloc((size_t)ocultas * sizeof(double));
    red->w2 = (double*)malloc((size_t)(ocultas * clases) * sizeof(double));
    red->b2 = (double*)malloc((size_t)clases * sizeof(double));
    red->xs = (double*)malloc((size_t)red->capacidad * (size_t)entradas * sizeof(double));
    red->etiquetas = (int*)malloc((size_t)red->capacidad * sizeof(int));
    if (red->w1 == NULL || red->b1 == NULL || red->w2 == NULL || red->b2 == NULL ||
        red->xs == NULL || red->etiquetas == NULL) {
        free(red->w1);
        free(red->b1);
        free(red->w2);
        free(red->b2);
        free(red->xs);
        free(red->etiquetas);
        free(red);
        return 0;
    }
    for (int i = 0; i < entradas * ocultas; ++i) {
        red->w1[i] = nooki_clases_aleatorio(red);
    }
    for (int h = 0; h < ocultas; ++h) {
        red->b1[h] = 0.0;
    }
    for (int i = 0; i < ocultas * clases; ++i) {
        red->w2[i] = nooki_clases_aleatorio(red);
    }
    for (int c = 0; c < clases; ++c) {
        red->b2[c] = 0.0;
    }
    return (long long)(intptr_t)red;
}

void nooki_ia_clases_ejemplo(long long manejador, double x1, double x2, double x3, double x4,
                             long long clase) {
    nooki_red_clases* red = nooki_clases_de(manejador);
    if (red == NULL || clase < 0 || clase >= red->clases) {
        return;
    }
    if (red->cuantas >= red->capacidad) {
        const int nueva = red->capacidad * 2;
        double* xs = (double*)realloc(red->xs, (size_t)nueva * (size_t)red->entradas * sizeof(double));
        int* etiquetas = (int*)realloc(red->etiquetas, (size_t)nueva * sizeof(int));
        if (xs == NULL || etiquetas == NULL) {
            return;
        }
        red->xs = xs;
        red->etiquetas = etiquetas;
        red->capacidad = nueva;
    }
    double* fila = red->xs + (size_t)red->cuantas * (size_t)red->entradas;
    for (int i = 0; i < red->entradas; ++i) {
        fila[i] = 0.0;
    }
    fila[0] = x1;
    if (red->entradas > 1) {
        fila[1] = x2;
    }
    if (red->entradas > 2) {
        fila[2] = x3;
    }
    if (red->entradas > 3) {
        fila[3] = x4;
    }
    red->etiquetas[red->cuantas] = (int)clase;
    red->cuantas += 1;
}

long long nooki_ia_clases_total(long long manejador) {
    nooki_red_clases* red = nooki_clases_de(manejador);
    return red == NULL ? 0 : red->cuantas;

}

/* Calcula las probabilidades de una muestra. `h` y `p` los pone quien llama. */
static void nooki_clases_adelante(const nooki_red_clases* red, const double* x, double* h,
                                  double* p) {
    for (int k = 0; k < red->ocultas; ++k) {
        double z = red->b1[k];
        for (int i = 0; i < red->entradas; ++i) {
            z += red->w1[i * red->ocultas + k] * x[i];
        }
        h[k] = 1.0 / (1.0 + nooki_tensor_exp(-z));
    }
    double maximo = -1e300;
    for (int c = 0; c < red->clases; ++c) {
        double z = red->b2[c];
        for (int k = 0; k < red->ocultas; ++k) {
            z += red->w2[k * red->clases + c] * h[k];
        }
        p[c] = z;
        if (z > maximo) {
            maximo = z;
        }
    }
    double suma = 0.0;
    for (int c = 0; c < red->clases; ++c) {
        p[c] = nooki_tensor_exp(p[c] - maximo);
        suma += p[c];
    }
    if (suma <= 0.0) {
        suma = 1.0;
    }
    for (int c = 0; c < red->clases; ++c) {
        p[c] /= suma;
    }
}

long long nooki_ia_clases_predecir(long long manejador, double x1, double x2, double x3,
                                   double x4) {
    nooki_red_clases* red = nooki_clases_de(manejador);
    if (red == NULL) {
        return -1;
    }
    double x[4] = {x1, x2, x3, x4};
    double h[64];
    double p[16];
    nooki_clases_adelante(red, x, h, p);

    int mejor = 0;
    for (int c = 1; c < red->clases; ++c) {
        if (p[c] > p[mejor]) {
            mejor = c;
        }
    }
    return mejor;
}

double nooki_ia_clases_probabilidad(long long manejador, double x1, double x2, double x3,
                                    double x4, long long clase) {
    nooki_red_clases* red = nooki_clases_de(manejador);
    if (red == NULL || clase < 0 || clase >= red->clases) {
        return 0.0;
    }
    double x[4] = {x1, x2, x3, x4};
    double h[64];
    double p[16];
    nooki_clases_adelante(red, x, h, p);
    return p[clase];
}

void nooki_ia_clases_entrenar(long long manejador, long long vueltas, double tasa) {
    nooki_red_clases* red = nooki_clases_de(manejador);
    if (red == NULL || red->cuantas == 0) {
        return;
    }
    const int entradas = red->entradas;
    const int ocultas = red->ocultas;
    const int clases = red->clases;

    double* h = (double*)malloc((size_t)ocultas * sizeof(double));
    double* p = (double*)malloc((size_t)clases * sizeof(double));
    double* dz = (double*)malloc((size_t)clases * sizeof(double));
    double* dh = (double*)malloc((size_t)ocultas * sizeof(double));
    if (h == NULL || p == NULL || dz == NULL || dh == NULL) {
        free(h);
        free(p);
        free(dz);
        free(dh);
        return;
    }

    for (long long vuelta = 0; vuelta < vueltas; ++vuelta) {
        for (int m = 0; m < red->cuantas; ++m) {
            const double* x = red->xs + (size_t)m * (size_t)red->entradas;
            const int etiqueta = red->etiquetas[m];
            nooki_clases_adelante(red, x, h, p);

            /* Ã¢Ë†â€špÃƒÂ©rdida/Ã¢Ë†â€šz = p Ã¢Ë†â€™ y */
            for (int c = 0; c < clases; ++c) {
                dz[c] = p[c] - (c == etiqueta ? 1.0 : 0.0);
            }
            for (int c = 0; c < clases; ++c) {
                red->b2[c] -= tasa * dz[c];
                for (int k = 0; k < ocultas; ++k) {
                    red->w2[k * clases + c] -= tasa * dz[c] * h[k];
                }
            }
            /* Ã¢Ë†â€špÃƒÂ©rdida/Ã¢Ë†â€šh[k], y a travÃƒÂ©s de la sigmoide */
            for (int k = 0; k < ocultas; ++k) {
                double suma = 0.0;
                for (int c = 0; c < clases; ++c) {
                    suma += red->w2[k * clases + c] * dz[c];
                }
                dh[k] = suma * h[k] * (1.0 - h[k]);
            }
            for (int k = 0; k < ocultas; ++k) {
                red->b1[k] -= tasa * dh[k];
                for (int i = 0; i < entradas; ++i) {
                    red->w1[i * ocultas + k] -= tasa * dh[k] * x[i];
                }
            }
        }
    }

    free(h);
    free(p);
    free(dz);
    free(dh);
}

long long nooki_ia_clases_aciertos(long long manejador) {
    nooki_red_clases* red = nooki_clases_de(manejador);
    if (red == NULL) {
        return 0;
    }
    double h[64];
    double p[16];
    long long bien = 0;
    for (int m = 0; m < red->cuantas; ++m) {
        const double* x = red->xs + (size_t)m * (size_t)red->entradas;
        nooki_clases_adelante(red, x, h, p);
        int mejor = 0;
        for (int c = 1; c < red->clases; ++c) {
            if (p[c] > p[mejor]) {
                mejor = c;
            }
        }
        if (mejor == red->etiquetas[m]) {
            bien += 1;
        }
    }
    return bien;
}

void nooki_ia_clases_liberar(long long manejador) {
    nooki_red_clases* red = nooki_clases_de(manejador);
    if (red == NULL) {
        return;
    }
    free(red->w1);
    free(red->b1);
    free(red->w2);
    free(red->b2);
    free(red->xs);
    free(red->etiquetas);
    free(red);
}

/* --- Tablas: columnas con nombre, como un DataFrame ---
 * Cada columna es numÃƒÂ©rica o de texto. Las de texto guardan copias propias. */

typedef struct {
    char* nombre;
    int es_texto;
    long long* numeros;
    char** textos;
} nooki_columna;

typedef struct {
    int filas;
    int columnas;
    nooki_columna* columnas_datos;
} nooki_tabla;

void nooki_ia_tabla_liberar(long long manejador);

static nooki_tabla* nooki_tabla_de(long long manejador) {
    return (nooki_tabla*)(intptr_t)manejador;
}

static char* nooki_tabla_copiar(const char* texto) {
    if (texto == NULL) {
        texto = "";
    }
    const size_t largo = strlen(texto);
    char* copia = (char*)malloc(largo + 1);
    if (copia == NULL) {
        return NULL;
    }
    memcpy(copia, texto, largo + 1);
    return copia;
}

long long nooki_ia_tabla_crear(long long filas) {
    if (filas < 0 || filas > 10000000) {
        return 0;
    }
    nooki_tabla* tabla = (nooki_tabla*)malloc(sizeof(nooki_tabla));
    if (tabla == NULL) {
        return 0;
    }
    tabla->filas = (int)filas;
    tabla->columnas = 0;
    tabla->columnas_datos = NULL;
    return (long long)(intptr_t)tabla;
}

/* AÃƒÂ±ade una columna y devuelve su ÃƒÂ­ndice, o -1 si no se puede. */
static long long nooki_tabla_anadir(long long manejador, const char* nombre, int es_texto) {
    nooki_tabla* tabla = nooki_tabla_de(manejador);
    if (tabla == NULL) {
        return -1;
    }
    const int cuantas = tabla->columnas + 1;
    nooki_columna* columnas =
        (nooki_columna*)realloc(tabla->columnas_datos, (size_t)cuantas * sizeof(nooki_columna));
    if (columnas == NULL) {
        return -1;
    }
    tabla->columnas_datos = columnas;
    nooki_columna* columna = &columnas[tabla->columnas];
    columna->nombre = nooki_tabla_copiar(nombre);
    columna->es_texto = es_texto;
    columna->numeros = NULL;
    columna->textos = NULL;

    const size_t filas = (size_t)tabla->filas;
    if (es_texto) {
        columna->textos = (char**)calloc(filas == 0 ? 1 : filas, sizeof(char*));

        if (columna->textos == NULL) {
            free(columna->nombre);
            return -1;
        }
    } else {
        columna->numeros = (long long*)calloc(filas == 0 ? 1 : filas, sizeof(long long));
        if (columna->numeros == NULL) {
)nooki"
           R"nooki(            free(columna->nombre);
            return -1;
        }
    }
    ++tabla->columnas;
    return tabla->columnas - 1;
}

long long nooki_ia_tabla_columna_entero(long long manejador, const char* nombre) {
    return nooki_tabla_anadir(manejador, nombre, 0);
}

long long nooki_ia_tabla_columna_texto(long long manejador, const char* nombre) {
    return nooki_tabla_anadir(manejador, nombre, 1);
}

long long nooki_ia_tabla_filas(long long manejador) {
    nooki_tabla* tabla = nooki_tabla_de(manejador);
    return tabla == NULL ? 0 : tabla->filas;
}

long long nooki_ia_tabla_columnas(long long manejador) {
    nooki_tabla* tabla = nooki_tabla_de(manejador);
    return tabla == NULL ? 0 : tabla->columnas;
}

/* Nombre de la columna; cadena vacÃƒÂ­a si no existe. */
const char* nooki_ia_tabla_nombre(long long manejador, long long columna) {
    nooki_tabla* tabla = nooki_tabla_de(manejador);
    if (tabla == NULL || columna < 0 || columna >= tabla->columnas) {
        return "";
    }
    return tabla->columnas_datos[columna].nombre;
}

static nooki_columna* nooki_tabla_columna(nooki_tabla* tabla, long long fila, long long columna) {
    if (tabla == NULL || columna < 0 || columna >= tabla->columnas || fila < 0 ||
        fila >= tabla->filas) {
        return NULL;
    }
    return &tabla->columnas_datos[columna];
}

void nooki_ia_tabla_poner_entero(long long manejador, long long fila, long long columna,
                                 long long valor) {
    nooki_tabla* tabla = nooki_tabla_de(manejador);
    nooki_columna* c = nooki_tabla_columna(tabla, fila, columna);
    if (c == NULL || c->es_texto) {
        return;
    }
    c->numeros[fila] = valor;
}

void nooki_ia_tabla_poner_texto(long long manejador, long long fila, long long columna,
                                const char* valor) {
    nooki_tabla* tabla = nooki_tabla_de(manejador);
    nooki_columna* c = nooki_tabla_columna(tabla, fila, columna);
    if (c == NULL || !c->es_texto) {
        return;
    }
    free(c->textos[fila]);
    c->textos[fila] = nooki_tabla_copiar(valor);

}

long long nooki_ia_tabla_valor_entero(long long manejador, long long fila, long long columna) {
    nooki_columna* c = nooki_tabla_columna(nooki_tabla_de(manejador), fila, columna);
    if (c == NULL || c->es_texto) {
        return 0;
    }
    return c->numeros[fila];
}

const char* nooki_ia_tabla_valor_texto(long long manejador, long long fila, long long columna) {
    nooki_columna* c = nooki_tabla_columna(nooki_tabla_de(manejador), fila, columna);
    if (c == NULL || !c->es_texto || c->textos[fila] == NULL) {
        return "";
    }
    return c->textos[fila];
}

long long nooki_ia_tabla_suma(long long manejador, long long columna) {
    nooki_tabla* tabla = nooki_tabla_de(manejador);
    if (tabla == NULL || columna < 0 || columna >= tabla->columnas) {
        return 0;
    }
    nooki_columna* c = &tabla->columnas_datos[columna];
    if (c->es_texto) {
        return 0;
    }
    long long total = 0;
    for (int i = 0; i < tabla->filas; ++i) {
        total += c->numeros[i];
    }
    return total;
}

long long nooki_ia_tabla_minimo(long long manejador, long long columna) {
    nooki_tabla* tabla = nooki_tabla_de(manejador);
    if (tabla == NULL || columna < 0 || columna >= tabla->columnas || tabla->filas == 0) {
        return 0;
    }
    nooki_columna* c = &tabla->columnas_datos[columna];
    if (c->es_texto) {
        return 0;
    }
    long long minimo = c->numeros[0];
    for (int i = 1; i < tabla->filas; ++i) {
        if (c->numeros[i] < minimo) {
            minimo = c->numeros[i];
        }
    }
    return minimo;
}

long long nooki_ia_tabla_maximo(long long manejador, long long columna) {
    nooki_tabla* tabla = nooki_tabla_de(manejador);
    if (tabla == NULL || columna < 0 || columna >= tabla->columnas || tabla->filas == 0) {
        return 0;
    }
    nooki_columna* c = &tabla->columnas_datos[columna];
    if (c->es_texto) {
        return 0;
    }
    long long maximo = c->numeros[0];
    for (int i = 1; i < tabla->filas; ++i) {
        if (c->numeros[i] > maximo) {
            maximo = c->numeros[i];
        }
    }
    return maximo;
}

/* Media de la columna, por mil. */
long long nooki_ia_tabla_media(long long manejador, long long columna) {
    nooki_tabla* tabla = nooki_tabla_de(manejador);
    if (tabla == NULL || columna < 0 || columna >= tabla->columnas || tabla->filas == 0) {
        return 0;
    }
    nooki_columna* c = &tabla->columnas_datos[columna];
    if (c->es_texto) {
        return 0;
    }
    double suma = 0.0;
    for (int i = 0; i < tabla->filas; ++i) {
        suma += (double)c->numeros[i];
    }
    const double media = suma / (double)tabla->filas;
    return (long long)(media < 0 ? media * 1000.0 - 0.5 : media * 1000.0 + 0.5);
}

/* Copia la estructura de la tabla y las columnas elegidas. */
static nooki_tabla* nooki_tabla_nueva_de(const nooki_tabla* origen, int filas) {
    const long long manejador = nooki_ia_tabla_crear(filas);
    nooki_tabla* nueva = nooki_tabla_de(manejador);
    if (nueva == NULL) {
        return NULL;
    }
    for (int c = 0; c < origen->columnas; ++c) {
        if (origen->columnas_datos[c].es_texto) {
            nooki_ia_tabla_columna_texto((long long)(intptr_t)nueva,
                                         origen->columnas_datos[c].nombre);
        } else {
            nooki_ia_tabla_columna_entero((long long)(intptr_t)nueva,
                                          origen->columnas_datos[c].nombre);
        }
    }
    return nueva;
}

/* Filas cuyo valor de texto coincide exactamente. */
long long nooki_ia_tabla_filtrar_texto(long long manejador, long long columna,
                                       const char* valor) {
    nooki_tabla* tabla = nooki_tabla_de(manejador);
    if (tabla == NULL || columna < 0 || columna >= tabla->columnas) {
        return 0;
    }
    nooki_columna* c = &tabla->columnas_datos[columna];
    if (!c->es_texto) {
        return 0;
    }
    int cuantas = 0;
    for (int i = 0; i < tabla->filas; ++i) {
        if (c->textos[i] != NULL && strcmp(c->textos[i], valor) == 0) {
            ++cuantas;
        }
    }
    nooki_tabla* nueva = nooki_tabla_nueva_de(tabla, cuantas);
    if (nueva == NULL) {
        return 0;
    }
    int destino = 0;
    for (int i = 0; i < tabla->filas; ++i) {
        if (c->textos[i] == NULL || strcmp(c->textos[i], valor) != 0) {
            continue;
        }
        for (int j = 0; j < tabla->columnas; ++j) {
            nooki_columna* origen = &tabla->columnas_datos[j];
            if (origen->es_texto) {
                nooki_ia_tabla_poner_texto((long long)(intptr_t)nueva, destino, j,
                                           origen->textos[i] == NULL ? "" : origen->textos[i]);

            } else {
                nooki_ia_tabla_poner_entero((long long)(intptr_t)nueva, destino, j,
                                            origen->numeros[i]);
            }
        }
        ++destino;
    }
    return (long long)(intptr_t)nueva;
}

/* Filas ordenadas de menor a mayor por una columna numÃƒÂ©rica. */
long long nooki_ia_tabla_ordenar(long long manejador, long long columna) {
    nooki_tabla* tabla = nooki_tabla_de(manejador);
    if (tabla == NULL || columna < 0 || columna >= tabla->columnas) {
        return 0;
    }
    nooki_columna* c = &tabla->columnas_datos[columna];
    if (c->es_texto) {
        return 0;
    }
    nooki_tabla* nueva = nooki_tabla_nueva_de(tabla, tabla->filas);
    if (nueva == NULL) {
        return 0;
    }
    int* orden = (int*)malloc((size_t)tabla->filas * sizeof(int));
    if (orden == NULL) {
        nooki_ia_tabla_liberar((long long)(intptr_t)nueva);
        return 0;
    }
    for (int i = 0; i < tabla->filas; ++i) {
        orden[i] = i;
    }
    /* Orden por inserciÃƒÂ³n: simple y suficiente para tablas de trabajo. */
    for (int i = 1; i < tabla->filas; ++i) {
        const int actual = orden[i];
        int j = i - 1;
        while (j >= 0 && c->numeros[orden[j]] > c->numeros[actual]) {
            orden[j + 1] = orden[j];
            --j;
        }
        orden[j + 1] = actual;
    }
    for (int i = 0; i < tabla->filas; ++i) {
        for (int j = 0; j < tabla->columnas; ++j) {
            nooki_columna* origen = &tabla->columnas_datos[j];
            const int fila = orden[i];
            if (origen->es_texto) {
                nooki_ia_tabla_poner_texto((long long)(intptr_t)nueva, i, j,
                                           origen->textos[fila] == NULL ? ""
                                                                        : origen->textos[fila]);
            } else {
                nooki_ia_tabla_poner_entero((long long)(intptr_t)nueva, i, j,
                                            origen->numeros[fila]);
            }
        }
    }
    free(orden);
    return (long long)(intptr_t)nueva;
}

/* CuÃƒÂ¡ntas filas de cada valor de una columna de texto. La tabla resultante
 * tiene dos columnas: Ã‚Â«valorÃ‚Â» y Ã‚Â«cuentaÃ‚Â». */
long long nooki_ia_tabla_contar_por(long long manejador, long long columna) {

    nooki_tabla* tabla = nooki_tabla_de(manejador);
    if (tabla == NULL || columna < 0 || columna >= tabla->columnas) {
        return 0;
    }
    nooki_columna* c = &tabla->columnas_datos[columna];
    if (!c->es_texto) {
        return 0;
    }
    /* Valores distintos. */
    char** valores = (char**)calloc((size_t)tabla->filas, sizeof(char*));
    if (valores == NULL) {
        return 0;
    }
    int cuantos = 0;
    for (int i = 0; i < tabla->filas; ++i) {
        const char* valor = c->textos[i] == NULL ? "" : c->textos[i];
        int encontrado = -1;
        for (int j = 0; j < cuantos; ++j) {
            if (strcmp(valores[j], valor) == 0) {
                encontrado = j;
                break;
            }
        }
        if (encontrado < 0) {
            valores[cuantos] = nooki_tabla_copiar(valor);
            ++cuantos;
)nooki"
           R"nooki(        }
    }
    const long long salida = nooki_ia_tabla_crear(cuantos);
    nooki_tabla* nueva = nooki_tabla_de(salida);
    if (nueva == NULL) {
        for (int i = 0; i < cuantos; ++i) {
            free(valores[i]);
        }
        free(valores);
        return 0;
    }
    nooki_ia_tabla_columna_texto(salida, "valor");
    nooki_ia_tabla_columna_entero(salida, "cuenta");
    for (int i = 0; i < cuantos; ++i) {
        int cuenta = 0;
        for (int f = 0; f < tabla->filas; ++f) {
            const char* valor = c->textos[f] == NULL ? "" : c->textos[f];
            if (strcmp(valor, valores[i]) == 0) {
                ++cuenta;
            }
        }
        nooki_ia_tabla_poner_texto(salida, i, 0, valores[i]);
        nooki_ia_tabla_poner_entero(salida, i, 1, cuenta);
        free(valores[i]);
    }
    free(valores);
    return salida;
}

void nooki_ia_tabla_liberar(long long manejador) {
    nooki_tabla* tabla = nooki_tabla_de(manejador);
    if (tabla == NULL) {
        return;
    }
    for (int c = 0; c < tabla->columnas; ++c) {
        nooki_columna* columna = &tabla->columnas_datos[c];
        free(columna->nombre);
        if (columna->es_texto) {
            for (int i = 0; i < tabla->filas; ++i) {
                free(columna->textos[i]);
            }
            free(columna->textos);
        } else {
            free(columna->numeros);
        }
    }
    free(tabla->columnas_datos);
    free(tabla);
}

/* 1 si las dos formas y todos los elementos coinciden. */
long long nooki_ia_tensor_iguales(long long a_manejador, long long b_manejador) {
    nooki_tensor* a = nooki_tensor_de(a_manejador);
    nooki_tensor* b = nooki_tensor_de(b_manejador);
    if (a == NULL || b == NULL || a->filas != b->filas || a->columnas != b->columnas) {
        return 0;
    }
    const size_t total = (size_t)a->filas * (size_t)a->columnas;
    for (size_t i = 0; i < total; ++i) {
        if (a->datos[i] != b->datos[i]) {
            return 0;
        }
    }
    return 1;
}


/* --- Guardar y cargar la red de clases ---
 *
 * Formato propio, con su cabecera, para no confundirla con la binaria:
 *   "NOOKICLS" (8 bytes) Â· versiÃ³n, entradas, ocultas, clases y cuÃ¡ntas (5 int de 32)
 *   w1[entradas*ocultas] Â· b1[ocultas] Â· w2[ocultas*clases] Â· b2[clases]
 *   xs[cuantas*4] Â· etiquetas[cuantas] (int de 32 bits) */

long long nooki_ia_clases_guardar(long long manejador, const char* ruta) {
    nooki_red_clases* red = nooki_clases_de(manejador);
    if (red == NULL || ruta == NULL) {
        return 0;
    }
    FILE* flujo = fopen(ruta, "wb");
    if (flujo == NULL) {
        return 0;
    }

    int bien = fwrite("NOOKICLS", 1, 8, flujo) == 8;
    const int32_t cabecera[5] = {1, red->entradas, red->ocultas, red->clases, red->cuantas};
    bien = bien && fwrite(cabecera, sizeof(int32_t), 5, flujo) == 5;
    bien = bien && nooki_red_escribir_dobles(flujo, red->w1, red->entradas * red->ocultas);
    bien = bien && nooki_red_escribir_dobles(flujo, red->b1, red->ocultas);
    bien = bien && nooki_red_escribir_dobles(flujo, red->w2, red->ocultas * red->clases);
    bien = bien && nooki_red_escribir_dobles(flujo, red->b2, red->clases);
    bien = bien && nooki_red_escribir_dobles(flujo, red->xs, red->cuantas * red->entradas);
    if (red->cuantas > 0) {
        bien = bien && fwrite(red->etiquetas, sizeof(int32_t), (size_t)red->cuantas, flujo) ==
                           (size_t)red->cuantas;
    }

    if (fclose(flujo) != 0) {
        bien = 0;
    }
    return bien;
}

long long nooki_ia_clases_cargar(const char* ruta) {
    if (ruta == NULL) {
        return 0;
    }
    FILE* flujo = fopen(ruta, "rb");
    if (flujo == NULL) {
        return 0;
    }

    char magia[8];
    int32_t cabecera[5] = {0, 0, 0, 0, 0};
    long long resultado = 0;
    if (fread(magia, 1, 8, flujo) == 8 && memcmp(magia, "NOOKICLS", 8) == 0 &&
        fread(cabecera, sizeof(int32_t), 5, flujo) == 5 && cabecera[0] == 1 &&
        cabecera[1] >= 1 && cabecera[1] <= 64 && cabecera[2] >= 1 && cabecera[2] <= 64 &&
        cabecera[3] >= 2 && cabecera[3] <= 16 && cabecera[4] >= 0) {
        const int entradas = cabecera[1];
        const int ocultas = cabecera[2];
        const int clases = cabecera[3];
        const int cuantas = cabecera[4];

        const long long manejador = nooki_ia_clases_nueva(entradas, ocultas, clases);
        nooki_red_clases* red = nooki_clases_de(manejador);
        if (red != NULL) {
            int bien = nooki_red_leer_dobles(flujo, red->w1, entradas * ocultas) &&
                       nooki_red_leer_dobles(flujo, red->b1, ocultas) &&
                       nooki_red_leer_dobles(flujo, red->w2, ocultas * clases) &&
                       nooki_red_leer_dobles(flujo, red->b2, clases);

            if (bien && cuantas > 0) {
                if (cuantas > red->capacidad) {
                    double* xs = (double*)realloc(red->xs, (size_t)cuantas * (size_t)entradas * sizeof(double));
                    int* etiquetas = (int*)realloc(red->etiquetas, (size_t)cuantas * sizeof(int));
                    if (xs == NULL || etiquetas == NULL) {
                        free(xs);
                        free(etiquetas);
                        bien = 0;
                    } else {
                        red->xs = xs;
                        red->etiquetas = etiquetas;
                        red->capacidad = cuantas;
                    }
                }
                bien = bien && nooki_red_leer_dobles(flujo, red->xs, cuantas * entradas);
                int32_t* leidas = (int32_t*)malloc((size_t)cuantas * sizeof(int32_t));
                if (leidas == NULL) {
                    bien = 0;
                } else {
                    bien = bien && fread(leidas, sizeof(int32_t), (size_t)cuantas, flujo) ==
                                       (size_t)cuantas;
                    for (int m = 0; bien && m < cuantas; ++m) {
                        if (leidas[m] < 0 || leidas[m] >= clases) {
                            bien = 0;
                            break;
                        }
                        red->etiquetas[m] = (int)leidas[m];
                    }
                    free(leidas);
                }
                if (bien) {
                    red->cuantas = cuantas;
                }
            }

            if (bien) {
                resultado = manejador;
            } else {
                nooki_ia_clases_liberar(manejador);
            }
        }
    }

    fclose(flujo);
    return resultado;
}


/* --- Entradas de cualquier tamaño ---
 *
 * El tipo `Vector<flotante>` del lenguaje (nooki_vector_flotante) viene en la
 * cabecera del preludio, que esta capa incluye; no se declara una vista aparte. */

static const double* nooki_ia_clases_fila(const nooki_vector_flotante* x, const nooki_red_clases* red) {
    if (x == NULL || x->datos == NULL || x->largo != (long long)red->entradas) {
        return NULL;
    }
    return x->datos;
}

long long nooki_ia_clases_ejemplo_datos(long long manejador, const nooki_vector_flotante* x,
                                 long long cual) {
    nooki_red_clases* red = nooki_clases_de(manejador);
    if (red == NULL || cual < 0 || cual >= red->clases) {
        return 0;
    }
    const double* datos = nooki_ia_clases_fila(x, red);
    if (datos == NULL) {
        return 0;
    }
    if (red->cuantas >= red->capacidad) {
        const int nueva = red->capacidad * 2;
        double* xs = (double*)realloc(red->xs,
                                      (size_t)nueva * (size_t)red->entradas * sizeof(double));
        int* etiquetas = (int*)realloc(red->etiquetas, (size_t)nueva * sizeof(int));
        if (xs == NULL || etiquetas == NULL) {
            return 0;
        }
        red->xs = xs;
        red->etiquetas = etiquetas;
        red->capacidad = nueva;
    }
    double* fila = red->xs + (size_t)red->cuantas * (size_t)red->entradas;
    for (int i = 0; i < red->entradas; ++i) {
        fila[i] = datos[i];
    }
    red->etiquetas[red->cuantas] = (int)cual;
    red->cuantas += 1;
    return 1;
}

long long nooki_ia_clases_predecir_datos(long long manejador, const nooki_vector_flotante* x) {
    nooki_red_clases* red = nooki_clases_de(manejador);
    if (red == NULL) {
        return -1;
    }
    const double* datos = nooki_ia_clases_fila(x, red);
    if (datos == NULL) {
        return -1;
    }
    double h[64];
    double p[16];
    nooki_clases_adelante(red, datos, h, p);

    int mejor = 0;
    for (int c = 1; c < red->clases; ++c) {
        if (p[c] > p[mejor]) {
            mejor = c;
        }
    }
    return mejor;
}

double nooki_ia_clases_probabilidad_datos(long long manejador,
                                          const nooki_vector_flotante* x, long long cual) {
    nooki_red_clases* red = nooki_clases_de(manejador);
    if (red == NULL || cual < 0 || cual >= red->clases) {
        return 0.0;
    }
    const double* datos = nooki_ia_clases_fila(x, red);
    if (datos == NULL) {
        return 0.0;
    }
    double h[64];
    double p[16];
    nooki_clases_adelante(red, datos, h, p);
    return p[cual];
}


/* --- Red de dos capas ocultas ---
 *
 * La de una capa oculta no puede aprender problemas que necesitan combinar
 * rasgos en dos niveles. Esta tiene dos, con softmax a la salida:
 *
 *   h1 = sigmoide(W1Â·x + b1)
 *   h2 = sigmoide(W2Â·h1 + b2)
 *   z  = W3Â·h2 + b3
 *   p  = softmax(z)
 *
 * Se entrena con gradientes escritos a mano, igual que la de una capa. Va en su
 * propia estructura para no tocar la que ya funciona y estÃ¡ probada. */

typedef struct {
    int tipo; /* 3 */
    int entradas;
    int ocultas;
    int clases;
    int cuantas;
    int capacidad;
    unsigned int semilla;
    double* w1; /* entradas Ã— ocultas */
    double* b1; /* ocultas */
    double* w2; /* ocultas Ã— ocultas */
    double* b2; /* ocultas */
    double* w3; /* ocultas Ã— clases */
    double* b3; /* clases */
)nooki"
           R"nooki(    double* xs; /* cuantas Ã— entradas */
    int* etiquetas;
} nooki_red_profunda;

static nooki_red_profunda* nooki_profunda_de(long long manejador) {
    nooki_red_profunda* red = (nooki_red_profunda*)(intptr_t)manejador;
    if (red == NULL || red->tipo != 3) {
        return NULL;
    }
    return red;
}

static double nooki_profunda_aleatorio(nooki_red_profunda* red, double amplitud) {
    red->semilla = red->semilla * 1103515245u + 12345u;
    const double unidad = (double)((red->semilla >> 16) & 0x7FFF) / 32767.0;
    return (unidad - 0.5) * amplitud;
}

long long nooki_ia_profunda_nueva(long long entradas, long long ocultas, long long clases) {
    if (entradas < 1 || entradas > 64 || ocultas < 1 || ocultas > 64 || clases < 2 ||
        clases > 16) {
        return 0;
    }
    nooki_red_profunda* red = (nooki_red_profunda*)malloc(sizeof(nooki_red_profunda));
    if (red == NULL) {
        return 0;
    }
    const size_t e = (size_t)entradas;
    const size_t h = (size_t)ocultas;
    const size_t c = (size_t)clases;

    red->tipo = 3;
    red->entradas = (int)entradas;
    red->ocultas = (int)ocultas;
    red->clases = (int)clases;
    red->cuantas = 0;
    red->capacidad = 16;
    red->semilla = 20261115u;
    red->w1 = (double*)malloc(e * h * sizeof(double));
    red->b1 = (double*)malloc(h * sizeof(double));
    red->w2 = (double*)malloc(h * h * sizeof(double));
    red->b2 = (double*)malloc(h * sizeof(double));
    red->w3 = (double*)malloc(h * c * sizeof(double));
    red->b3 = (double*)malloc(c * sizeof(double));
    red->xs = (double*)malloc((size_t)red->capacidad * e * sizeof(double));
    red->etiquetas = (int*)malloc((size_t)red->capacidad * sizeof(int));
    if (red->w1 == NULL || red->b1 == NULL || red->w2 == NULL || red->b2 == NULL ||
        red->w3 == NULL || red->b3 == NULL || red->xs == NULL || red->etiquetas == NULL) {
        free(red->w1);
        free(red->b1);
        free(red->w2);
        free(red->b2);
        free(red->w3);
        free(red->b3);
        free(red->xs);
        free(red->etiquetas);
        free(red);
        return 0;
    }

    /* Xavier: la escala depende del nÃºmero de conexiones de cada capa. */
    const double escala1 = 1.0 / (double)(entradas > 0 ? entradas : 1);
    const double escala2 = 1.0 / (double)(ocultas > 0 ? ocultas : 1);
    for (size_t i = 0; i < e * h; ++i) {
        red->w1[i] = nooki_profunda_aleatorio(red, 2.0 * escala1 + 0.5);
    }
    for (size_t i = 0; i < h; ++i) {
        red->b1[i] = 0.0;
        red->b2[i] = 0.0;
    }
    for (size_t i = 0; i < h * h; ++i) {
        red->w2[i] = nooki_profunda_aleatorio(red, 2.0 * escala2 + 0.5);
    }
    for (size_t i = 0; i < h * c; ++i) {
        red->w3[i] = nooki_profunda_aleatorio(red, 2.0 * escala2 + 0.5);
    }
    for (size_t i = 0; i < c; ++i) {
        red->b3[i] = 0.0;
    }
    return (long long)(intptr_t)red;
}

long long nooki_ia_profunda_ejemplo(long long manejador, const nooki_vector_flotante* x,
                             long long cual) {
    nooki_red_profunda* red = nooki_profunda_de(manejador);
    if (red == NULL || cual < 0 || cual >= red->clases || x == NULL || x->datos == NULL ||
        x->largo != (long long)red->entradas) {
        return 0;
    }
    if (red->cuantas >= red->capacidad) {
        const int nueva = red->capacidad * 2;
        double* xs = (double*)realloc(red->xs,
                                      (size_t)nueva * (size_t)red->entradas * sizeof(double));
        int* etiquetas = (int*)realloc(red->etiquetas, (size_t)nueva * sizeof(int));
        if (xs == NULL || etiquetas == NULL) {
            return 0;
        }
        red->xs = xs;
        red->etiquetas = etiquetas;
        red->capacidad = nueva;
    }
    double* fila = red->xs + (size_t)red->cuantas * (size_t)red->entradas;
    for (int i = 0; i < red->entradas; ++i) {
        fila[i] = x->datos[i];
    }
    red->etiquetas[red->cuantas] = (int)cual;
    red->cuantas += 1;
    return 1;
}

long long nooki_ia_profunda_total(long long manejador) {
    nooki_red_profunda* red = nooki_profunda_de(manejador);
    return red == NULL ? 0 : red->cuantas;
}

/* Adelante: deja en `h1`, `h2` y `p` lo necesario para el atrÃ¡s. */
static void nooki_profunda_adelante(const nooki_red_profunda* red, const double* x,
                                    double* h1, double* h2, double* p) {
    for (int a = 0; a < red->ocultas; ++a) {
        double z = red->b1[a];
        for (int i = 0; i < red->entradas; ++i) {
            z += red->w1[i * red->ocultas + a] * x[i];
        }
        h1[a] = 1.0 / (1.0 + nooki_tensor_exp(-z));
    }
    for (int k = 0; k < red->ocultas; ++k) {
        double z = red->b2[k];
        for (int a = 0; a < red->ocultas; ++a) {
            z += red->w2[a * red->ocultas + k] * h1[a];
        }
        h2[k] = 1.0 / (1.0 + nooki_tensor_exp(-z));
    }
    double maximo = -1e300;
    for (int c = 0; c < red->clases; ++c) {
        double z = red->b3[c];
        for (int k = 0; k < red->ocultas; ++k) {
            z += red->w3[k * red->clases + c] * h2[k];
        }
        p[c] = z;
        if (z > maximo) {
            maximo = z;
        }
    }
    double suma = 0.0;
    for (int c = 0; c < red->clases; ++c) {
        p[c] = nooki_tensor_exp(p[c] - maximo);
        suma += p[c];
    }
    if (suma <= 0.0) {
        suma = 1.0;
    }
    for (int c = 0; c < red->clases; ++c) {
        p[c] /= suma;
    }
}

static int nooki_profunda_clase(const nooki_red_profunda* red, const double* x, double* confianza) {
    double h1[64];
    double h2[64];
    double p[16];
    nooki_profunda_adelante(red, x, h1, h2, p);
    int mejor = 0;
    for (int c = 1; c < red->clases; ++c) {
        if (p[c] > p[mejor]) {
            mejor = c;
        }
    }
    if (confianza != NULL) {
        *confianza = p[mejor];
    }
    return mejor;
}

long long nooki_ia_profunda_predecir(long long manejador, const nooki_vector_flotante* x) {
    nooki_red_profunda* red = nooki_profunda_de(manejador);
    if (red == NULL || x == NULL || x->datos == NULL ||
        x->largo != (long long)red->entradas) {
        return -1;
    }
    return nooki_profunda_clase(red, x->datos, NULL);
}

double nooki_ia_profunda_confianza(long long manejador, const nooki_vector_flotante* x) {
    nooki_red_profunda* red = nooki_profunda_de(manejador);
    if (red == NULL || x == NULL || x->datos == NULL ||
        x->largo != (long long)red->entradas) {
        return 0.0;
    }
    double confianza = 0.0;
    nooki_profunda_clase(red, x->datos, &confianza);
    return confianza;
}

void nooki_ia_profunda_entrenar(long long manejador, long long vueltas, double tasa) {
    nooki_red_profunda* red = nooki_profunda_de(manejador);
    if (red == NULL || red->cuantas == 0) {
        return;
    }
    const int e = red->entradas;
    const int h = red->ocultas;
    const int c = red->clases;

    double* h1 = (double*)malloc((size_t)h * sizeof(double));
    double* h2 = (double*)malloc((size_t)h * sizeof(double));
    double* p = (double*)malloc((size_t)c * sizeof(double));
    double* dz = (double*)malloc((size_t)c * sizeof(double));
    double* d2 = (double*)malloc((size_t)h * sizeof(double));
    double* d1 = (double*)malloc((size_t)h * sizeof(double));
    if (h1 == NULL || h2 == NULL || p == NULL || dz == NULL || d2 == NULL || d1 == NULL) {
        free(h1);
        free(h2);
        free(p);
        free(dz);
        free(d2);
        free(d1);
        return;
    }

    for (long long vuelta = 0; vuelta < vueltas; ++vuelta) {
        for (int m = 0; m < red->cuantas; ++m) {
            const double* x = red->xs + (size_t)m * (size_t)e;
            const int etiqueta = red->etiquetas[m];
            nooki_profunda_adelante(red, x, h1, h2, p);

            for (int k = 0; k < c; ++k) {
                dz[k] = p[k] - (k == etiqueta ? 1.0 : 0.0);
            }
            for (int k = 0; k < c; ++k) {
                red->b3[k] -= tasa * dz[k];
                for (int b = 0; b < h; ++b) {
                    red->w3[b * c + k] -= tasa * dz[k] * h2[b];
                }
            }
            for (int b = 0; b < h; ++b) {
                double suma = 0.0;
                for (int k = 0; k < c; ++k) {
                    suma += red->w3[b * c + k] * dz[k];
                }
                d2[b] = suma * h2[b] * (1.0 - h2[b]);
            }
            for (int b = 0; b < h; ++b) {
                red->b2[b] -= tasa * d2[b];
                for (int a = 0; a < h; ++a) {
                    red->w2[a * h + b] -= tasa * d2[b] * h1[a];
                }
            }
            for (int a = 0; a < h; ++a) {
                double suma = 0.0;
                for (int b = 0; b < h; ++b) {
                    suma += red->w2[a * h + b] * d2[b];
                }
                d1[a] = suma * h1[a] * (1.0 - h1[a]);
            }
            for (int a = 0; a < h; ++a) {
                red->b1[a] -= tasa * d1[a];
                for (int i = 0; i < e; ++i) {
                    red->w1[i * h + a] -= tasa * d1[a] * x[i];
                }
            }
        }
    }

    free(h1);
    free(h2);
    free(p);
    free(dz);
    free(d2);
    free(d1);
}

long long nooki_ia_profunda_aciertos(long long manejador) {
    nooki_red_profunda* red = nooki_profunda_de(manejador);
    if (red == NULL) {
        return 0;
    }
    long long bien = 0;
    for (int m = 0; m < red->cuantas; ++m) {
        const double* x = red->xs + (size_t)m * (size_t)red->entradas;
        if (nooki_profunda_clase(red, x, NULL) == red->etiquetas[m]) {
            bien += 1;
        }
    }
    return bien;
}

/* ¿Acierta esta muestra? Sirve para medir con datos que no se usaron al
 * entrenar: se guarda una parte del conjunto y se comprueba aquí. */
long long nooki_ia_profunda_evaluar(long long manejador, const nooki_vector_flotante* x,
                             long long cual) {
    nooki_red_profunda* red = nooki_profunda_de(manejador);
)nooki"
           R"nooki(    if (red == NULL || x == NULL || x->datos == NULL ||
        x->largo != (long long)red->entradas) {
        return 0;
    }
    const int adivinada = nooki_profunda_clase(red, x->datos, NULL);
    return adivinada == (int)cual ? 1 : 0;
}

void nooki_ia_profunda_liberar(long long manejador) {
    nooki_red_profunda* red = nooki_profunda_de(manejador);
    if (red == NULL) {
        return;
    }
    free(red->w1);
    free(red->b1);
    free(red->w2);
    free(red->b2);
    free(red->w3);
    free(red->b3);
    free(red->xs);
    free(red->etiquetas);
    free(red);
}




/* --- Entrenamiento por lotes, con momento ---
 *
 * El entrenamiento de antes actualizaba los pesos después de **cada** muestra:
 * el camino es ruidoso y hay que bajar mucho la tasa para que no se atore. Aquí
 * se acumulan los gradientes de un lote y se aplican de una vez, con momento:
 *
 *   v = momento·v − tasa·gradiente_acumulado
 *   peso += v
 *
 * Con momento, el paso conserva algo de la dirección anterior: atraviesa zonas
 * planas y amortigua el zigzag. Es lo que hace que un problema como la paridad
 * de cuatro bits —que con el descenso plano se queda en la clase mayoritaria—
 * se pueda aprender. */

void nooki_ia_profunda_entrenar_lote(long long manejador, long long vueltas, double tasa,
                                            long long lote, double momento) {
    nooki_red_profunda* red = nooki_profunda_de(manejador);
    if (red == NULL || red->cuantas == 0) {
        return;
    }
    if (lote < 1) {
        lote = 1;
    }
    if (lote > red->cuantas) {
        lote = red->cuantas;
    }
    if (momento < 0.0 || momento >= 1.0) {
        momento = 0.9;
    }

    const int e = red->entradas;
    const int h = red->ocultas;
    const int c = red->clases;
    const size_t ne = (size_t)e * (size_t)h;
    const size_t nh = (size_t)h * (size_t)h;
    const size_t nc = (size_t)h * (size_t)c;

    /* Gradientes acumulados y velocidades, del mismo tamaño que los pesos. */
    double* gw1 = (double*)calloc(ne, sizeof(double));
    double* gb1 = (double*)calloc((size_t)h, sizeof(double));
    double* gw2 = (double*)calloc(nh, sizeof(double));
    double* gb2 = (double*)calloc((size_t)h, sizeof(double));
    double* gw3 = (double*)calloc(nc, sizeof(double));
    double* gb3 = (double*)calloc((size_t)c, sizeof(double));
    double* vw1 = (double*)calloc(ne, sizeof(double));
    double* vb1 = (double*)calloc((size_t)h, sizeof(double));
    double* vw2 = (double*)calloc(nh, sizeof(double));
    double* vb2 = (double*)calloc((size_t)h, sizeof(double));
    double* vw3 = (double*)calloc(nc, sizeof(double));
    double* vb3 = (double*)calloc((size_t)c, sizeof(double));
    double* h1 = (double*)malloc((size_t)h * sizeof(double));
    double* h2 = (double*)malloc((size_t)h * sizeof(double));
    double* p = (double*)malloc((size_t)c * sizeof(double));
    double* dz = (double*)malloc((size_t)c * sizeof(double));
    double* d2 = (double*)malloc((size_t)h * sizeof(double));
    double* d1 = (double*)malloc((size_t)h * sizeof(double));

    if (gw1 == NULL || gb1 == NULL || gw2 == NULL || gb2 == NULL || gw3 == NULL ||
        gb3 == NULL || vw1 == NULL || vb1 == NULL || vw2 == NULL || vb2 == NULL ||
        vw3 == NULL || vb3 == NULL || h1 == NULL || h2 == NULL || p == NULL || dz == NULL ||
        d2 == NULL || d1 == NULL) {
        free(gw1); free(gb1); free(gw2); free(gb2); free(gw3); free(gb3);
        free(vw1); free(vb1); free(vw2); free(vb2); free(vw3); free(vb3);
        free(h1); free(h2); free(p); free(dz); free(d2); free(d1);
        return;
    }

    int en_lote = 0;
    for (long long vuelta = 0; vuelta < vueltas; ++vuelta) {
        for (int m = 0; m < red->cuantas; ++m) {
            const double* x = red->xs + (size_t)m * (size_t)e;
            const int etiqueta = red->etiquetas[m];
            nooki_profunda_adelante(red, x, h1, h2, p);

            for (int k = 0; k < c; ++k) {
                dz[k] = p[k] - (k == etiqueta ? 1.0 : 0.0);
            }
            for (int k = 0; k < c; ++k) {
                gb3[k] += dz[k];
                for (int b = 0; b < h; ++b) {
                    gw3[b * c + k] += dz[k] * h2[b];
                }
            }
            for (int b = 0; b < h; ++b) {
                double suma = 0.0;
                for (int k = 0; k < c; ++k) {
                    suma += red->w3[b * c + k] * dz[k];
                }
                d2[b] = suma * h2[b] * (1.0 - h2[b]);
            }
            for (int b = 0; b < h; ++b) {
                gb2[b] += d2[b];
                for (int a = 0; a < h; ++a) {
                    gw2[a * h + b] += d2[b] * h1[a];
                }
            }
            for (int a = 0; a < h; ++a) {
                double suma = 0.0;
                for (int b = 0; b < h; ++b) {
                    suma += red->w2[a * h + b] * d2[b];
                }
                d1[a] = suma * h1[a] * (1.0 - h1[a]);
            }
            for (int a = 0; a < h; ++a) {
                gb1[a] += d1[a];
                for (int i = 0; i < e; ++i) {
                    gw1[i * h + a] += d1[a] * x[i];
                }
            }

            en_lote += 1;
            if (en_lote < lote && m + 1 < red->cuantas) {
                continue;
            }

            /* Se aplica el lote: gradiente medio, momento y paso. */
            const double escala = 1.0 / (double)en_lote;
            for (size_t i = 0; i < ne; ++i) {
                const double g = gw1[i] * escala;
                vw1[i] = momento * vw1[i] - tasa * g;
                red->w1[i] += vw1[i];
                gw1[i] = 0.0;
            }
            for (size_t i = 0; i < (size_t)h; ++i) {
                const double g = gb1[i] * escala;
                vb1[i] = momento * vb1[i] - tasa * g;
                red->b1[i] += vb1[i];
                gb1[i] = 0.0;
            }
            for (size_t i = 0; i < nh; ++i) {
                const double g = gw2[i] * escala;
                vw2[i] = momento * vw2[i] - tasa * g;
                red->w2[i] += vw2[i];
                gw2[i] = 0.0;
            }
            for (size_t i = 0; i < (size_t)h; ++i) {
                const double g = gb2[i] * escala;
                vb2[i] = momento * vb2[i] - tasa * g;
                red->b2[i] += vb2[i];
                gb2[i] = 0.0;
            }
            for (size_t i = 0; i < nc; ++i) {
                const double g = gw3[i] * escala;
                vw3[i] = momento * vw3[i] - tasa * g;
                red->w3[i] += vw3[i];
                gw3[i] = 0.0;
            }
            for (size_t i = 0; i < (size_t)c; ++i) {
                const double g = gb3[i] * escala;
                vb3[i] = momento * vb3[i] - tasa * g;
                red->b3[i] += vb3[i];
                gb3[i] = 0.0;
            }
            en_lote = 0;
        }
    }

    free(gw1); free(gb1); free(gw2); free(gb2); free(gw3); free(gb3);
    free(vw1); free(vb1); free(vw2); free(vb2); free(vw3); free(vb3);
    free(h1); free(h2); free(p); free(dz); free(d2); free(d1);
}


/* --- Guardar y cargar la red de dos capas ---
 *
 * Tercer formato, con su cabecera para no confundirlo con los otros dos:
 *   "NOOKIPRF" (8 bytes) · versión, entradas, ocultas, clases y cuántas (5 int de 32)
 *   w1, b1, w2, b2, w3, b3 · xs[cuantas*entradas] · etiquetas[cuantas] */

long long nooki_ia_profunda_guardar(long long manejador, const char* ruta) {
    nooki_red_profunda* red = nooki_profunda_de(manejador);
    if (red == NULL || ruta == NULL) {
        return 0;
    }
    FILE* flujo = fopen(ruta, "wb");
    if (flujo == NULL) {
        return 0;
    }

    const int e = red->entradas;
    const int h = red->ocultas;
    const int c = red->clases;
    int bien = fwrite("NOOKIPRF", 1, 8, flujo) == 8;
    const int32_t cabecera[5] = {1, e, h, c, red->cuantas};
    bien = bien && fwrite(cabecera, sizeof(int32_t), 5, flujo) == 5;
    bien = bien && nooki_red_escribir_dobles(flujo, red->w1, e * h);
    bien = bien && nooki_red_escribir_dobles(flujo, red->b1, h);
    bien = bien && nooki_red_escribir_dobles(flujo, red->w2, h * h);
    bien = bien && nooki_red_escribir_dobles(flujo, red->b2, h);
    bien = bien && nooki_red_escribir_dobles(flujo, red->w3, h * c);
    bien = bien && nooki_red_escribir_dobles(flujo, red->b3, c);
    bien = bien && nooki_red_escribir_dobles(flujo, red->xs, red->cuantas * e);
    if (red->cuantas > 0) {
        bien = bien && fwrite(red->etiquetas, sizeof(int32_t), (size_t)red->cuantas, flujo) ==
                           (size_t)red->cuantas;
    }

    if (fclose(flujo) != 0) {
        bien = 0;
    }
    return bien;
}

long long nooki_ia_profunda_cargar(const char* ruta) {
    if (ruta == NULL) {
        return 0;
    }
    FILE* flujo = fopen(ruta, "rb");
    if (flujo == NULL) {
        return 0;
    }

    char magia[8];
    int32_t cabecera[5] = {0, 0, 0, 0, 0};
    long long resultado = 0;
    if (fread(magia, 1, 8, flujo) == 8 && memcmp(magia, "NOOKIPRF", 8) == 0 &&
        fread(cabecera, sizeof(int32_t), 5, flujo) == 5 && cabecera[0] == 1 &&
        cabecera[1] >= 1 && cabecera[1] <= 64 && cabecera[2] >= 1 && cabecera[2] <= 64 &&
        cabecera[3] >= 2 && cabecera[3] <= 16 && cabecera[4] >= 0) {
        const int e = cabecera[1];
        const int h = cabecera[2];
        const int c = cabecera[3];
        const int cuantas = cabecera[4];

        const long long manejador = nooki_ia_profunda_nueva(e, h, c);
        nooki_red_profunda* red = nooki_profunda_de(manejador);
        if (red != NULL) {
            int bien = nooki_red_leer_dobles(flujo, red->w1, e * h) &&
                       nooki_red_leer_dobles(flujo, red->b1, h) &&
                       nooki_red_leer_dobles(flujo, red->w2, h * h) &&
                       nooki_red_leer_dobles(flujo, red->b2, h) &&
                       nooki_red_leer_dobles(flujo, red->w3, h * c) &&
                       nooki_red_leer_dobles(flujo, red->b3, c);

)nooki"
           R"nooki(            if (bien && cuantas > 0) {
                if (cuantas > red->capacidad) {
                    double* xs = (double*)realloc(red->xs, (size_t)cuantas * (size_t)e *
                                                               sizeof(double));
                    int* etiquetas = (int*)realloc(red->etiquetas, (size_t)cuantas * sizeof(int));
                    if (xs == NULL || etiquetas == NULL) {
                        free(xs);
                        free(etiquetas);
                        bien = 0;
                    } else {
                        red->xs = xs;
                        red->etiquetas = etiquetas;
                        red->capacidad = cuantas;
                    }
                }
                bien = bien && nooki_red_leer_dobles(flujo, red->xs, cuantas * e);
                int32_t* leidas = (int32_t*)malloc((size_t)cuantas * sizeof(int32_t));
                if (leidas == NULL) {
                    bien = 0;
                } else {
                    bien = bien && fread(leidas, sizeof(int32_t), (size_t)cuantas, flujo) ==
                                       (size_t)cuantas;
                    for (int m = 0; bien && m < cuantas; ++m) {
                        if (leidas[m] < 0 || leidas[m] >= c) {
                            bien = 0;
                            break;
                        }
                        red->etiquetas[m] = (int)leidas[m];
                    }
                    free(leidas);
                }
                if (bien) {
                    red->cuantas = cuantas;
                }
            }

            if (bien) {
                resultado = manejador;
            } else {
                nooki_ia_profunda_liberar(manejador);
            }
        }
    }

    fclose(flujo);
    return resultado;
}

/* ====================================================================
 * Redes configurables (v1.35): capas dinamicas, activaciones, perdidas
 * y optimizadores elegibles. Los datos viven en un conjunto aparte.
 * ==================================================================== */

#define NOOKI_GEN_LINEAL 0
#define NOOKI_GEN_SIGMOIDE 1
#define NOOKI_GEN_TANH 2
#define NOOKI_GEN_RELU 3
#define NOOKI_GEN_SOFTMAX 4

#define NOOKI_GEN_ENTROPIA 0
#define NOOKI_GEN_BINARIA 1
#define NOOKI_GEN_MSE 2

#define NOOKI_GEN_SGD 0
#define NOOKI_GEN_MOMENTO 1
#define NOOKI_GEN_RMSPROP 2
#define NOOKI_GEN_ADAM 3

typedef struct {
    int entradas;
    int salidas;
    int activacion;
    double* pesos;
    double* sesgos;
    double* vel_w;
    double* vel_b;
    double* m_w;
    double* m_b;
    double* v_w;
    double* v_b;
} nooki_gen_capa;

typedef struct {
    int entradas;
    int salidas;
    int n_ocultas;
    int capacidad_ocultas;
    nooki_gen_capa* ocultas;
    nooki_gen_capa salida;
    int activacion_salida;
    int perdida;
    int optimizador;
    double tasa;
    int lote;
    double l2;
    double dropout;
    int paciencia;
    double mejora;
    double* pesos_clase;
    int hay_pesos_clase;
    unsigned int semilla;
    unsigned int rng_inicial;
    unsigned int rng_entrenamiento;
    int bloqueada;
    long long paso;
    long long datos_guardados;
    long long modelo_capas;
} nooki_gen_red;

typedef struct {
    int entradas;
    int salidas;
    int cuantas;
    int capacidad;
    double* xs;
    double* ys;
} nooki_gen_conjunto;

typedef struct {
    int n;
    int* anchos;
    double** a;
    double** z;
    unsigned char** mascara;
    double** gw;
    double** gb;
    double* delta_a;
    double* delta_b;
} nooki_gen_lienzo;

static double nooki_gen_absoluto(double v) {
    return v < 0.0 ? -v : v;
}

static double nooki_gen_raiz(double v) {
    if (v <= 0.0) {
        return 0.0;
    }
    double x = v > 1.0 ? v : 1.0;
    for (int i = 0; i < 60; ++i) {
        const double s = 0.5 * (x + v / x);
        if (nooki_gen_absoluto(s - x) < 1e-15 * x) {
            x = s;
            break;
        }
        x = s;
    }
    return x;
}

static double nooki_gen_log(double v) {
    if (v <= 0.0) {
        return -745.0;
    }
    const double LN2 = 0.69314718055994530942;
    int k = 0;
    while (v >= 2.0) {
        v *= 0.5;
        ++k;
    }
    while (v < 1.0) {
        v *= 2.0;
        --k;
    }
    const double t = (v - 1.0) / (v + 1.0);
    const double t2 = t * t;
    double termino = t;
    double suma = 0.0;
    for (int n = 1; n <= 25; n += 2) {
        suma += termino / (double)n;
        termino *= t2;
    }
    return 2.0 * suma + (double)k * LN2;
}

static double nooki_gen_tanh(double z) {
    if (z >= 0.0) {
        const double e = nooki_tensor_exp(-2.0 * z);
        return (1.0 - e) / (1.0 + e);
    }
    const double e = nooki_tensor_exp(2.0 * z);
    return (e - 1.0) / (e + 1.0);
}

static double nooki_gen_potencia(double base, long long exp) {
    double resultado = 1.0;
    while (exp > 0) {
        if ((exp & 1) != 0) {
            resultado *= base;
        }
        base *= base;
        exp >>= 1;
    }
    return resultado;
}

static unsigned int nooki_gen_azar_entero(unsigned int* estado) {
    if (estado == NULL) {
        return 0;
    }
    unsigned int x = *estado;
    if (x == 0) {
        x = 0x6d2b79f5u;
    }
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *estado = x;
    return x;
}

static double nooki_gen_azar(unsigned int* estado) {
    return (double)(nooki_gen_azar_entero(estado) >> 8) / 16777216.0;
}

static unsigned int nooki_gen_semilla(unsigned int semilla, unsigned int sal) {
    unsigned int x = semilla * 2654435761u + 0x9e3779b9u + sal * 2246822519u;
    if (x == 0) {
        x = 0x6d2b79f5u;
    }
    return x;
}

static int nooki_gen_activacion_de(const char* nombre) {
    if (nombre == NULL) {
        return -1;
    }
    if (strcmp(nombre, "lineal") == 0) {
        return NOOKI_GEN_LINEAL;
    }
    if (strcmp(nombre, "sigmoide") == 0) {
        return NOOKI_GEN_SIGMOIDE;
    }
    if (strcmp(nombre, "tanh") == 0) {
        return NOOKI_GEN_TANH;
    }
    if (strcmp(nombre, "relu") == 0) {
        return NOOKI_GEN_RELU;
    }
    if (strcmp(nombre, "softmax") == 0) {
        return NOOKI_GEN_SOFTMAX;
    }
    return -1;
}

static int nooki_gen_perdida_de(const char* nombre) {
    if (nombre == NULL) {
        return -1;
    }
    if (strcmp(nombre, "entropia") == 0) {
        return NOOKI_GEN_ENTROPIA;
    }
    if (strcmp(nombre, "binaria") == 0) {
        return NOOKI_GEN_BINARIA;
    }
    if (strcmp(nombre, "mse") == 0) {
        return NOOKI_GEN_MSE;
    }
    return -1;
}

static int nooki_gen_optimizador_de(const char* nombre) {
    if (nombre == NULL) {
        return -1;
    }
    if (strcmp(nombre, "sgd") == 0) {
        return NOOKI_GEN_SGD;
    }
    if (strcmp(nombre, "momento") == 0) {
        return NOOKI_GEN_MOMENTO;
    }
    if (strcmp(nombre, "rmsprop") == 0) {
        return NOOKI_GEN_RMSPROP;
    }
    if (strcmp(nombre, "adam") == 0) {
        return NOOKI_GEN_ADAM;
    }
    return -1;
}

static double nooki_gen_activacion(int activacion, double z) {
    switch (activacion) {
    case NOOKI_GEN_LINEAL:
        return z;
    case NOOKI_GEN_SIGMOIDE:
        return 1.0 / (1.0 + nooki_tensor_exp(-z));
    case NOOKI_GEN_TANH:
        return nooki_gen_tanh(z);
    case NOOKI_GEN_RELU:
        return z > 0.0 ? z : 0.0;
    default:
        return z;
    }
}

static double nooki_gen_derivada(int activacion, double z) {
    switch (activacion) {
    case NOOKI_GEN_LINEAL:
        return 1.0;
    case NOOKI_GEN_SIGMOIDE: {
        const double s = 1.0 / (1.0 + nooki_tensor_exp(-z));
        return s * (1.0 - s);
    }
    case NOOKI_GEN_TANH: {
        const double t = nooki_gen_tanh(z);
        return 1.0 - t * t;
    }
    case NOOKI_GEN_RELU:
        return z > 0.0 ? 1.0 : 0.0;
    default:
        return 1.0;
    }
}

static void nooki_gen_capa_libre(nooki_gen_capa* c) {
    if (c == NULL) {
        return;
    }
    free(c->pesos);
    free(c->sesgos);
    free(c->vel_w);
    free(c->vel_b);
    free(c->m_w);
    free(c->m_b);
    free(c->v_w);
    free(c->v_b);
    memset(c, 0, sizeof(*c));
}

static int nooki_gen_capa_crear(nooki_gen_capa* c, int entradas, int salidas, int activacion,
                                unsigned int* rng) {
    memset(c, 0, sizeof(*c));
    if (entradas < 1 || salidas < 1 || entradas > 1000000 || salidas > 1000000) {
        return 0;
    }
    const size_t total = (size_t)entradas * (size_t)salidas;
    if (total == 0 || total > (size_t)200000000) {
        return 0;
    }
    c->entradas = entradas;
    c->salidas = salidas;
    c->activacion = activacion;
    c->pesos = (double*)malloc(total * sizeof(double));
    c->sesgos = (double*)calloc((size_t)salidas, sizeof(double));
    c->vel_w = (double*)calloc(total, sizeof(double));
    c->vel_b = (double*)calloc((size_t)salidas, sizeof(double));
    c->m_w = (double*)calloc(total, sizeof(double));
    c->m_b = (double*)calloc((size_t)salidas, sizeof(double));
    c->v_w = (double*)calloc(total, sizeof(double));
    c->v_b = (double*)calloc((size_t)salidas, sizeof(double));
    if (c->pesos == NULL || c->sesgos == NULL || c->vel_w == NULL || c->vel_b == NULL ||
        c->m_w == NULL || c->m_b == NULL || c->v_w == NULL || c->v_b == NULL) {
        nooki_gen_capa_libre(c);
        return 0;
    }
    const double limite = nooki_gen_raiz(6.0 / (double)(entradas + salidas));
    for (size_t i = 0; i < total; ++i) {
        c->pesos[i] = (2.0 * nooki_gen_azar(rng) - 1.0) * limite;
    }
    return 1;
}

static nooki_gen_red* nooki_gen_de(long long manejador) {
    return (nooki_gen_red*)(intptr_t)manejador;
}

static nooki_gen_conjunto* nooki_gen_conj_de(long long manejador) {
    return (nooki_gen_conjunto*)(intptr_t)manejador;
}

static int nooki_gen_finalizar(nooki_gen_red* red) {
    if (red == NULL) {
        return 0;
    }
    if (red->bloqueada) {
        return 1;
    }
    const int prev =
)nooki"
           R"nooki(        red->n_ocultas > 0 ? red->ocultas[red->n_ocultas - 1].salidas : red->entradas;
    if (!nooki_gen_capa_crear(&red->salida, prev, red->salidas, red->activacion_salida,
                              &red->rng_inicial)) {
        return 0;
    }
    red->bloqueada = 1;
    return 1;
}

static long long nooki_gen_nueva_base(long long entradas, long long salidas, long long semilla,
                                      int regresion) {
    if (entradas < 1 || salidas < 1 || entradas > 1000000 || salidas > 1000000) {
        return 0;
    }
    if (!regresion && salidas < 2) {
        return 0;
    }
    nooki_gen_red* red = (nooki_gen_red*)calloc(1, sizeof(nooki_gen_red));
    if (red == NULL) {
        return 0;
    }
    red->entradas = (int)entradas;
    red->salidas = (int)salidas;
    red->activacion_salida = regresion ? NOOKI_GEN_LINEAL : NOOKI_GEN_SOFTMAX;
    red->perdida = regresion ? NOOKI_GEN_MSE : NOOKI_GEN_ENTROPIA;
    red->optimizador = NOOKI_GEN_SGD;
    red->tasa = 0.01;
    red->lote = 1;
    red->semilla = (unsigned int)semilla;
    red->rng_inicial = nooki_gen_semilla(red->semilla, 1u);
    red->rng_entrenamiento = nooki_gen_semilla(red->semilla, 2u);
    return (long long)(intptr_t)red;
}

long long nooki_ia_gen_clasificador(long long entradas, long long clases, long long semilla) {
    return nooki_gen_nueva_base(entradas, clases, semilla, 0);
}

long long nooki_ia_gen_regresor(long long entradas, long long salidas, long long semilla) {
    return nooki_gen_nueva_base(entradas, salidas, semilla, 1);
}

static int nooki_gen_agregar_oculta(nooki_gen_red* red, int neuronas, int activacion) {
    if (red == NULL || red->bloqueada || neuronas < 1 || neuronas > 1000000) {
        return 0;
    }
    if (activacion < 0 || activacion > NOOKI_GEN_RELU) {
        return 0;
    }
    const int prev =
        red->n_ocultas > 0 ? red->ocultas[red->n_ocultas - 1].salidas : red->entradas;
    if (red->n_ocultas >= red->capacidad_ocultas) {
        const int nueva = red->capacidad_ocultas == 0 ? 4 : red->capacidad_ocultas * 2;
        nooki_gen_capa* capas =
            (nooki_gen_capa*)realloc(red->ocultas, (size_t)nueva * sizeof(nooki_gen_capa));
        if (capas == NULL) {
            return 0;
        }
        memset(capas + red->capacidad_ocultas, 0,
               (size_t)(nueva - red->capacidad_ocultas) * sizeof(nooki_gen_capa));
        red->ocultas = capas;
        red->capacidad_ocultas = nueva;
    }
    if (!nooki_gen_capa_crear(&red->ocultas[red->n_ocultas], prev, neuronas, activacion,
                              &red->rng_inicial)) {
        return 0;
    }
    red->n_ocultas += 1;
    return 1;
}

long long nooki_ia_gen_agregar_capa(long long manejador, long long neuronas,
                                    const char* activacion) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL) {
        return 0;
    }
    const int act = nooki_gen_activacion_de(activacion);
    if (act < 0) {
        return 0;
    }
    if (act == NOOKI_GEN_SOFTMAX) {
        return 0;
    }
    return nooki_gen_agregar_oculta(red, (int)neuronas, act);
}

long long nooki_ia_gen_salida(long long manejador, const char* activacion) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL) {
        return 0;
    }
    const int act = nooki_gen_activacion_de(activacion);
    if (act < 0) {
        return 0;
    }
    red->activacion_salida = act;
    if (red->salida.pesos != NULL) {
        red->salida.activacion = act;
    }
    return 1;
}

long long nooki_ia_gen_perdida(long long manejador, const char* nombre) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL) {
        return 0;
    }
    const int perdida = nooki_gen_perdida_de(nombre);
    if (perdida < 0) {
        return 0;
    }
    red->perdida = perdida;
    return 1;
}

long long nooki_ia_gen_optimizador(long long manejador, const char* nombre, double tasa) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL) {
        return 0;
    }
    const int optimizador = nooki_gen_optimizador_de(nombre);
    if (optimizador < 0 || tasa <= 0.0 || tasa > 1.0e9) {
        return 0;
    }
    red->optimizador = optimizador;
    red->tasa = tasa;
    return 1;
}

long long nooki_ia_gen_lotes(long long manejador, long long lote) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL || lote < 1 || lote > 100000000) {
        return 0;
    }
    red->lote = (int)lote;
    return 1;
}

long long nooki_ia_gen_regularizacion(long long manejador, double l2, double dropout) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL || l2 < 0.0 || dropout < 0.0 || dropout >= 1.0) {
        return 0;
    }
    red->l2 = l2;
    red->dropout = dropout;
    return 1;
}

long long nooki_ia_gen_parada(long long manejador, long long paciencia, double mejora) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL || paciencia < 0 || mejora < 0.0) {
        return 0;
    }
    red->paciencia = (int)paciencia;
    red->mejora = mejora;
    return 1;
}

long long nooki_ia_gen_pesos_clase(long long manejador, const nooki_vector_flotante* pesos) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL || pesos == NULL) {
        return 0;
    }
    if (pesos->largo == 0) {
        free(red->pesos_clase);
        red->pesos_clase = NULL;
        red->hay_pesos_clase = 0;
        return 1;
    }
    if (pesos->largo != (long long)red->salidas) {
        return 0;
    }
    double* copia = (double*)malloc((size_t)red->salidas * sizeof(double));
    if (copia == NULL) {
        return 0;
    }
    memcpy(copia, pesos->datos, (size_t)red->salidas * sizeof(double));
    free(red->pesos_clase);
    red->pesos_clase = copia;
    red->hay_pesos_clase = 1;
    return 1;
}

long long nooki_ia_gen_capas(long long manejador) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    return red == NULL ? 0 : (long long)red->n_ocultas + 1;
}

long long nooki_ia_gen_salidas(long long manejador) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    return red == NULL ? 0 : (long long)red->salidas;
}

long long nooki_ia_gen_parametros(long long manejador) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL) {
        return 0;
    }
    long long total = 0;
    int prev = red->entradas;
    for (int h = 0; h < red->n_ocultas; ++h) {
        total += (long long)prev * red->ocultas[h].salidas + red->ocultas[h].salidas;
        prev = red->ocultas[h].salidas;
    }
    total += (long long)prev * red->salidas + red->salidas;
    return total;
}

/* --- Conjuntos de datos --- */

long long nooki_ia_gen_conjunto(long long entradas, long long salidas) {
    if (entradas < 1 || salidas < 1 || entradas > 1000000 || salidas > 1000000) {
        return 0;
    }
    nooki_gen_conjunto* c = (nooki_gen_conjunto*)calloc(1, sizeof(nooki_gen_conjunto));
    if (c == NULL) {
        return 0;
    }
    c->entradas = (int)entradas;
    c->salidas = (int)salidas;
    return (long long)(intptr_t)c;
}

static int nooki_gen_conjunto_agregar(nooki_gen_conjunto* c, const double* x, const double* y) {
    if (c == NULL) {
        return 0;
    }
    if (c->cuantas >= c->capacidad) {
        const int nueva = c->capacidad == 0 ? 16 : c->capacidad * 2;
        const size_t total_x = (size_t)nueva * (size_t)c->entradas;
        const size_t total_y = (size_t)nueva * (size_t)c->salidas;
        double* xs = (double*)realloc(c->xs, total_x * sizeof(double));
        if (xs == NULL) {
            return 0;
        }
        c->xs = xs;
        double* ys = (double*)realloc(c->ys, total_y * sizeof(double));
        if (ys == NULL) {
            return 0;
        }
        c->ys = ys;
        c->capacidad = nueva;
    }
    memcpy(c->xs + (size_t)c->cuantas * (size_t)c->entradas, x,
           (size_t)c->entradas * sizeof(double));
    memcpy(c->ys + (size_t)c->cuantas * (size_t)c->salidas, y,
           (size_t)c->salidas * sizeof(double));
    c->cuantas += 1;
    return 1;
}

long long nooki_ia_gen_conjunto_clase(long long manejador, const nooki_vector_flotante* x,
                                      long long clase) {
    nooki_gen_conjunto* c = nooki_gen_conj_de(manejador);
    if (c == NULL || x == NULL || x->datos == NULL || x->largo != (long long)c->entradas ||
        clase < 0 || clase >= (long long)c->salidas) {
        return 0;
    }
    double* y = (double*)calloc((size_t)c->salidas, sizeof(double));
    if (y == NULL) {
        return 0;
    }
    y[clase] = 1.0;
    const int bien = nooki_gen_conjunto_agregar(c, x->datos, y);
    free(y);
    return bien;
}

long long nooki_ia_gen_conjunto_fila(long long manejador, const nooki_vector_flotante* x,
                                     const nooki_vector_flotante* y) {
    nooki_gen_conjunto* c = nooki_gen_conj_de(manejador);
    if (c == NULL || x == NULL || y == NULL || x->datos == NULL || y->datos == NULL ||
        x->largo != (long long)c->entradas || y->largo != (long long)c->salidas) {
        return 0;
    }
    return nooki_gen_conjunto_agregar(c, x->datos, y->datos);
}

long long nooki_ia_gen_conjunto_filas(long long manejador) {
    nooki_gen_conjunto* c = nooki_gen_conj_de(manejador);
    return c == NULL ? 0 : (long long)c->cuantas;
}

void nooki_ia_gen_conjunto_liberar(long long manejador) {
    nooki_gen_conjunto* c = nooki_gen_conj_de(manejador);
    if (c == NULL) {
        return;
    }
    free(c->xs);
    free(c->ys);
    free(c);
}

/* --- Lienzo de calculo (una vez por entrenamiento) --- */

static void nooki_gen_lienzo_libre(nooki_gen_lienzo* L) {
    if (L == NULL) {
        return;
    }
    if (L->a != NULL) {
        for (int i = 0; i <= L->n; ++i) {
            free(L->a[i]);
        }
    }
    if (L->z != NULL) {
        for (int i = 0; i <= L->n; ++i) {
            free(L->z[i]);
        }
    }
    if (L->mascara != NULL) {
        for (int i = 0; i <= L->n; ++i) {
)nooki"
           R"nooki(            free(L->mascara[i]);
        }
    }
    if (L->gw != NULL) {
        for (int i = 0; i <= L->n; ++i) {
            free(L->gw[i]);
        }
    }
    if (L->gb != NULL) {
        for (int i = 0; i <= L->n; ++i) {
            free(L->gb[i]);
        }
    }
    free(L->a);
    free(L->z);
    free(L->mascara);
    free(L->gw);
    free(L->gb);
    free(L->anchos);
    free(L->delta_a);
    free(L->delta_b);
    memset(L, 0, sizeof(*L));
}

static int nooki_gen_lienzo_crear(const nooki_gen_red* red, nooki_gen_lienzo* L) {
    memset(L, 0, sizeof(*L));
    const int n = red->n_ocultas + 1;
    L->n = n;
    L->anchos = (int*)calloc((size_t)n + 1, sizeof(int));
    L->a = (double**)calloc((size_t)n + 1, sizeof(double*));
    L->z = (double**)calloc((size_t)n + 1, sizeof(double*));
    L->mascara = (unsigned char**)calloc((size_t)n + 1, sizeof(unsigned char*));
    L->gw = (double**)calloc((size_t)n + 1, sizeof(double*));
    L->gb = (double**)calloc((size_t)n + 1, sizeof(double*));
    if (L->anchos == NULL || L->a == NULL || L->z == NULL || L->mascara == NULL ||
        L->gw == NULL || L->gb == NULL) {
        nooki_gen_lienzo_libre(L);
        return 0;
    }
    L->anchos[0] = red->entradas;
    for (int h = 0; h < red->n_ocultas; ++h) {
        L->anchos[h + 1] = red->ocultas[h].salidas;
    }
    L->anchos[n] = red->salida.salidas;
    int maximo = L->anchos[0];
    for (int l = 0; l <= n; ++l) {
        if (L->anchos[l] > maximo) {
            maximo = L->anchos[l];
        }
    }
    int bien = 1;
    for (int l = 0; l <= n && bien; ++l) {
        L->a[l] = (double*)malloc((size_t)L->anchos[l] * sizeof(double));
        if (L->a[l] == NULL) {
            bien = 0;
            break;
        }
        if (l >= 1) {
            L->z[l] = (double*)malloc((size_t)L->anchos[l] * sizeof(double));
            const size_t entradas = (size_t)L->anchos[l - 1];
            const size_t salidas = (size_t)L->anchos[l];
            L->gw[l] = (double*)calloc(entradas * salidas, sizeof(double));
            L->gb[l] = (double*)calloc(salidas, sizeof(double));
            if (L->z[l] == NULL || L->gw[l] == NULL || L->gb[l] == NULL) {
                bien = 0;
                break;
            }
        }
    }
    for (int l = 1; l <= red->n_ocultas && bien; ++l) {
        L->mascara[l] = (unsigned char*)malloc((size_t)L->anchos[l] * sizeof(unsigned char));
        if (L->mascara[l] == NULL) {
            bien = 0;
        }
    }
    L->delta_a = (double*)malloc((size_t)maximo * sizeof(double));
    L->delta_b = (double*)malloc((size_t)maximo * sizeof(double));
    if (L->delta_a == NULL || L->delta_b == NULL) {
        bien = 0;
    }
    if (!bien) {
        nooki_gen_lienzo_libre(L);
        return 0;
    }
    return 1;
}

static void nooki_gen_lienzo_cero(nooki_gen_lienzo* L) {
    for (int l = 1; l <= L->n; ++l) {
        const size_t entradas = (size_t)L->anchos[l - 1];
        const size_t salidas = (size_t)L->anchos[l];
        memset(L->gw[l], 0, entradas * salidas * sizeof(double));
        memset(L->gb[l], 0, salidas * sizeof(double));
    }
}

static nooki_gen_capa* nooki_gen_capa_de(nooki_gen_red* red, int l) {
    const int n = red->n_ocultas + 1;
    return l < n ? &red->ocultas[l - 1] : &red->salida;
}

static int nooki_gen_config_valida(const nooki_gen_red* red) {
    if (red->tasa <= 0.0 || red->tasa > 1.0e9) {
        return 0;
    }
    if (red->lote < 1 || red->l2 < 0.0 || red->dropout < 0.0 || red->dropout >= 1.0) {
        return 0;
    }
    if (red->perdida < 0 || red->perdida > 2 || red->optimizador < 0 ||
        red->optimizador > 3) {
        return 0;
    }
    const int act = red->salida.activacion;
    if (red->perdida == NOOKI_GEN_ENTROPIA) {
        if (act != NOOKI_GEN_SOFTMAX) {
            return 0;
        }
    } else if (red->perdida == NOOKI_GEN_BINARIA) {
        if (act != NOOKI_GEN_SIGMOIDE) {
            return 0;
        }
    } else {
        if (act == NOOKI_GEN_SOFTMAX) {
            return 0;
        }
    }
    if (red->hay_pesos_clase && red->perdida != NOOKI_GEN_ENTROPIA) {
        return 0;
    }
    return 1;
}

static void nooki_gen_adelante(const nooki_gen_red* red, const double* x, nooki_gen_lienzo* L,
                               int con_dropout, unsigned int* rng) {
    const int n = L->n;
    if (L->anchos[0] > 0) {
        memcpy(L->a[0], x, (size_t)L->anchos[0] * sizeof(double));
    }
    for (int l = 1; l <= n; ++l) {
        const nooki_gen_capa* c = (l < n) ? &red->ocultas[l - 1] : &red->salida;
        const int entradas = L->anchos[l - 1];
        const int salidas = L->anchos[l];
        for (int j = 0; j < salidas; ++j) {
            double z = c->sesgos[j];
            for (int i = 0; i < entradas; ++i) {
                z += c->pesos[(size_t)i * (size_t)salidas + (size_t)j] * L->a[l - 1][i];
            }
            L->z[l][j] = z;
            L->a[l][j] = nooki_gen_activacion(c->activacion, z);
        }
        if (l == n && c->activacion == NOOKI_GEN_SOFTMAX) {
            double maximo = L->z[l][0];
            for (int j = 1; j < salidas; ++j) {
                if (L->z[l][j] > maximo) {
                    maximo = L->z[l][j];
                }
            }
            double suma = 0.0;
            for (int j = 0; j < salidas; ++j) {
                L->a[l][j] = nooki_tensor_exp(L->z[l][j] - maximo);
                suma += L->a[l][j];
            }
            if (suma <= 0.0) {
                suma = 1.0;
            }
            for (int j = 0; j < salidas; ++j) {
                L->a[l][j] /= suma;
            }
        }
        if (l <= red->n_ocultas && con_dropout && red->dropout > 0.0) {
            const double p = red->dropout;
            const double escala = 1.0 / (1.0 - p);
            for (int j = 0; j < salidas; ++j) {
                const double r = nooki_gen_azar(rng);
                if (r < p) {
                    L->mascara[l][j] = 0;
                    L->a[l][j] = 0.0;
                } else {
                    L->mascara[l][j] = 1;
                    L->a[l][j] *= escala;
                }
            }
        }
    }
}

static double nooki_gen_perdida_calculo(const nooki_gen_red* red, const double* y,
                                        const nooki_gen_lienzo* L) {
    const int n = L->n;
    const int salidas = L->anchos[n];
    double perdida = 0.0;
    if (red->perdida == NOOKI_GEN_ENTROPIA) {
        for (int j = 0; j < salidas; ++j) {
            double p = L->a[n][j];
            if (p < 1e-15) {
                p = 1e-15;
            }
            if (y[j] > 0.0) {
                perdida -= y[j] * nooki_gen_log(p);
            }
        }
    } else if (red->perdida == NOOKI_GEN_BINARIA) {
        for (int j = 0; j < salidas; ++j) {
            double p = L->a[n][j];
            if (p < 1e-15) {
                p = 1e-15;
            }
            if (p > 1.0 - 1e-15) {
                p = 1.0 - 1e-15;
            }
            perdida -= y[j] * nooki_gen_log(p) + (1.0 - y[j]) * nooki_gen_log(1.0 - p);
        }
        perdida /= (double)salidas;
    } else {
        for (int j = 0; j < salidas; ++j) {
            const double d = L->a[n][j] - y[j];
            perdida += d * d;
        }
        perdida /= (double)salidas;
    }
    return perdida;
}

static double nooki_gen_retro(nooki_gen_red* red, const double* y, double peso, nooki_gen_lienzo* L,
                              int con_dropout) {
    const int n = L->n;
    const int salidas = L->anchos[n];
    const int activ_salida = red->salida.activacion;
    const double perdida = nooki_gen_perdida_calculo(red, y, L);
    double* delta = L->delta_a;
    double* otro = L->delta_b;
    if (red->perdida == NOOKI_GEN_ENTROPIA) {
        for (int j = 0; j < salidas; ++j) {
            delta[j] = (L->a[n][j] - y[j]) * peso;
        }
    } else if (red->perdida == NOOKI_GEN_BINARIA) {
        for (int j = 0; j < salidas; ++j) {
            delta[j] = (L->a[n][j] - y[j]) * peso / (double)salidas;
        }
    } else {
        for (int j = 0; j < salidas; ++j) {
            delta[j] = (2.0 / (double)salidas) * (L->a[n][j] - y[j]) *
                       nooki_gen_derivada(activ_salida, L->z[n][j]) * peso;
        }
    }
    for (int j = 0; j < salidas; ++j) {
        L->gb[n][j] += delta[j];
    }
    for (int i = 0; i < L->anchos[n - 1]; ++i) {
        for (int j = 0; j < salidas; ++j) {
            L->gw[n][(size_t)i * (size_t)salidas + (size_t)j] += delta[j] * L->a[n - 1][i];
        }
    }
    for (int l = n - 1; l >= 1; --l) {
        const nooki_gen_capa* c = &red->ocultas[l - 1];
        const nooki_gen_capa* sig = (l + 1 == n) ? &red->salida : &red->ocultas[l];
        const int ancho = L->anchos[l];
        const int sig_ancho = L->anchos[l + 1];
        for (int j = 0; j < ancho; ++j) {
            double suma = 0.0;
            for (int k = 0; k < sig_ancho; ++k) {
                suma += sig->pesos[(size_t)j * (size_t)sig_ancho + (size_t)k] * delta[k];
            }
            double d = suma * nooki_gen_derivada(c->activacion, L->z[l][j]);
            if (con_dropout && red->dropout > 0.0) {
                if (L->mascara[l][j] == 0) {
                    d = 0.0;
                } else {
                    d /= (1.0 - red->dropout);
                }
            }
            otro[j] = d;
        }
        double* temp = delta;
        delta = otro;
        otro = temp;
        for (int j = 0; j < ancho; ++j) {
            L->gb[l][j] += delta[j];
        }
        for (int i = 0; i < L->anchos[l - 1]; ++i) {
            for (int j = 0; j < ancho; ++j) {
                L->gw[l][(size_t)i * (size_t)ancho + (size_t)j] +=
                    delta[j] * L->a[l - 1][i];
            }
        }
    }
    return perdida * peso;
}

static void nooki_gen_paso_optimizador(nooki_gen_red* red, double* w, double* vel, double* m,
                                       double* v, double g, double b1t, double b2t) {
)nooki"
           R"nooki(    switch (red->optimizador) {
    case NOOKI_GEN_SGD:
        *w -= red->tasa * g;
        break;
    case NOOKI_GEN_MOMENTO:
        *vel = 0.9 * (*vel) + g;
        *w -= red->tasa * (*vel);
        break;
    case NOOKI_GEN_RMSPROP:
        *v = 0.9 * (*v) + 0.1 * g * g;
        *w -= red->tasa * g / (nooki_gen_raiz(*v) + 1e-8);
        break;
    default: {
        *m = 0.9 * (*m) + 0.1 * g;
        *v = 0.999 * (*v) + 0.001 * g * g;
        const double mhat = (*m) / (1.0 - b1t);
        const double vhat = (*v) / (1.0 - b2t);
        *w -= red->tasa * mhat / (nooki_gen_raiz(vhat) + 1e-8);
        break;
    }
    }
}

static void nooki_gen_aplicar(nooki_gen_red* red, nooki_gen_lienzo* L, int n_muestras) {
    const int n = L->n;
    const double inv = n_muestras > 0 ? 1.0 / (double)n_muestras : 1.0;
    const long long paso = red->paso + 1;
    double b1t = 1.0;
    double b2t = 1.0;
    if (red->optimizador == NOOKI_GEN_ADAM) {
        b1t = nooki_gen_potencia(0.9, paso);
        b2t = nooki_gen_potencia(0.999, paso);
    }
    for (int l = 1; l <= n; ++l) {
        nooki_gen_capa* c = nooki_gen_capa_de(red, l);
        const int entradas = L->anchos[l - 1];
        const int salidas = L->anchos[l];
        for (int i = 0; i < entradas; ++i) {
            for (int j = 0; j < salidas; ++j) {
                const size_t k = (size_t)i * (size_t)salidas + (size_t)j;
                const double g = L->gw[l][k] * inv + red->l2 * c->pesos[k];
                nooki_gen_paso_optimizador(red, &c->pesos[k], &c->vel_w[k], &c->m_w[k],
                                           &c->v_w[k], g, b1t, b2t);
            }
        }
        for (int j = 0; j < salidas; ++j) {
            const double g = L->gb[l][j] * inv;
            nooki_gen_paso_optimizador(red, &c->sesgos[j], &c->vel_b[j], &c->m_b[j],
                                       &c->v_b[j], g, b1t, b2t);
        }
    }
    red->paso += 1;
}

static int nooki_gen_conjunto_compatible(const nooki_gen_red* red, const nooki_gen_conjunto* c) {
    return c != NULL && c->entradas == red->entradas && c->salidas == red->salidas &&
           c->cuantas > 0;
}

static void nooki_gen_una_epoca(nooki_gen_red* red, const nooki_gen_conjunto* c,
                                nooki_gen_lienzo* L, int* indices) {
    for (int i = 0; i < c->cuantas; ++i) {
        indices[i] = i;
    }
    for (int i = c->cuantas - 1; i > 0; --i) {
        const unsigned int r = nooki_gen_azar_entero(&red->rng_entrenamiento);
        const int j = (int)(r % (unsigned int)(i + 1));
        const int tmp = indices[i];
        indices[i] = indices[j];
        indices[j] = tmp;
    }
    int lote = red->lote;
    if (lote < 1) {
        lote = 1;
    }
    if (lote > c->cuantas) {
        lote = c->cuantas;
    }
    for (int inicio = 0; inicio < c->cuantas; inicio += lote) {
        const int fin = inicio + lote <= c->cuantas ? inicio + lote : c->cuantas;
        nooki_gen_lienzo_cero(L);
        for (int b = inicio; b < fin; ++b) {
            const int m = indices[b];
            const double* x = c->xs + (size_t)m * (size_t)c->entradas;
            const double* y = c->ys + (size_t)m * (size_t)c->salidas;
            double peso = 1.0;
            if (red->hay_pesos_clase && red->perdida == NOOKI_GEN_ENTROPIA) {
                int clase = 0;
                for (int j = 1; j < c->salidas; ++j) {
                    if (y[j] > y[clase]) {
                        clase = j;
                    }
                }
                peso = red->pesos_clase[clase];
            }
            nooki_gen_adelante(red, x, L, 1, &red->rng_entrenamiento);
            nooki_gen_retro(red, y, peso, L, 1);
        }
        nooki_gen_aplicar(red, L, fin - inicio);
    }
}

static long long nooki_gen_cuantos_pesos(const nooki_gen_red* red) {
    long long total = 0;
    int prev = red->entradas;
    for (int h = 0; h < red->n_ocultas; ++h) {
        total += (long long)prev * red->ocultas[h].salidas + red->ocultas[h].salidas;
        prev = red->ocultas[h].salidas;
    }
    total += (long long)prev * red->salidas + red->salidas;
    return total;
}

static void nooki_gen_copiar_pesos(nooki_gen_red* red, double* destino) {
    const int n = red->n_ocultas + 1;
    size_t pos = 0;
    for (int l = 1; l <= n; ++l) {
        nooki_gen_capa* c = nooki_gen_capa_de(red, l);
        const size_t total = (size_t)c->entradas * (size_t)c->salidas;
        if (total > 0) {
            memcpy(destino + pos, c->pesos, total * sizeof(double));
            pos += total;
        }
        if (c->salidas > 0) {
            memcpy(destino + pos, c->sesgos, (size_t)c->salidas * sizeof(double));
            pos += (size_t)c->salidas;
        }
    }
}

static void nooki_gen_restaurar_pesos(nooki_gen_red* red, const double* origen) {
    const int n = red->n_ocultas + 1;
    size_t pos = 0;
    for (int l = 1; l <= n; ++l) {
        nooki_gen_capa* c = nooki_gen_capa_de(red, l);
        const size_t total = (size_t)c->entradas * (size_t)c->salidas;
        if (total > 0) {
            memcpy(c->pesos, origen + pos, total * sizeof(double));
            pos += total;
        }
        if (c->salidas > 0) {
            memcpy(c->sesgos, origen + pos, (size_t)c->salidas * sizeof(double));
            pos += (size_t)c->salidas;
        }
    }
}

static double nooki_gen_perdida_conjunto_sin_dropout(nooki_gen_red* red,
                                                     const nooki_gen_conjunto* c,
                                                     nooki_gen_lienzo* L) {
    unsigned int rng = 1;
    double total = 0.0;
    for (int m = 0; m < c->cuantas; ++m) {
        const double* x = c->xs + (size_t)m * (size_t)c->entradas;
        const double* y = c->ys + (size_t)m * (size_t)c->salidas;
        nooki_gen_adelante(red, x, L, 0, &rng);
        total += nooki_gen_perdida_calculo(red, y, L);
    }
    return c->cuantas > 0 ? total / (double)c->cuantas : 0.0;
}

long long nooki_ia_gen_entrenar_conjunto_capas(long long manejador, long long conjunto,
                                                  long long vueltas);
long long nooki_ia_gen_entrenar_validando_capas(long long manejador, long long conjunto,
                                                 long long validacion, long long vueltas);
double nooki_gen_capas_perdida_val(nooki_gen_red* red, const nooki_gen_conjunto* c,
                                   long long modelo);

long long nooki_ia_gen_entrenar_conjunto(long long manejador, long long conjunto,
                                         long long vueltas) {
    return nooki_ia_gen_entrenar_conjunto_capas(manejador, conjunto, vueltas);
}

long long nooki_ia_gen_entrenar_validando(long long manejador, long long conjunto,
                                          long long validacion, long long vueltas) {
    return nooki_ia_gen_entrenar_validando_capas(manejador, conjunto, validacion, vueltas);
}

long long nooki_ia_gen_inferir_capas(long long manejador, const double* x, double* p);
void nooki_gen_capas_cache_libre(nooki_gen_red* red);
long long nooki_gen_capas_cache_build(nooki_gen_red* red);
double nooki_ia_gen_comprobar_gradiente_capas(long long manejador, long long conjunto);
int nooki_gen_capas_sincronizar_red(nooki_gen_red* red);
long long nooki_ia_gen_int8_crear_capas(long long manejador);

double nooki_ia_gen_error_conjunto(long long manejador, long long conjunto) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    nooki_gen_conjunto* c = nooki_gen_conj_de(conjunto);
    if (red == NULL || c == NULL || !nooki_gen_finalizar(red) ||
        !nooki_gen_config_valida(red) || !nooki_gen_conjunto_compatible(red, c)) {
        return -1.0;
    }
    double* p = (double*)malloc((size_t)red->salidas * sizeof(double));
    if (p == NULL) {
        return -1.0;
    }
    double total = 0.0;
    for (int m = 0; m < c->cuantas; ++m) {
        const double* x = c->xs + (size_t)m * (size_t)c->entradas;
        const double* y = c->ys + (size_t)m * (size_t)c->salidas;
        if (!nooki_ia_gen_inferir_capas(manejador, x, p)) {
            free(p);
            return -1.0;
        }
        if (red->perdida == NOOKI_GEN_ENTROPIA) {
            for (int j = 0; j < red->salidas; ++j) {
                const double v = p[j] < 1e-15 ? 1e-15 : p[j];
                if (y[j] > 0.0) {
                    total -= y[j] * nooki_gen_log(v);
                }
            }
        } else if (red->perdida == NOOKI_GEN_BINARIA) {
            double perdida = 0.0;
            for (int j = 0; j < red->salidas; ++j) {
                double v = p[j];
                if (v < 1e-15) {
                    v = 1e-15;
                }
                if (v > 1.0 - 1e-15) {
                    v = 1.0 - 1e-15;
                }
                perdida -= y[j] * nooki_gen_log(v) + (1.0 - y[j]) * nooki_gen_log(1.0 - v);
            }
            total += perdida / (double)red->salidas;
        } else {
            double perdida = 0.0;
            for (int j = 0; j < red->salidas; ++j) {
                const double d = p[j] - y[j];
                perdida += d * d;
            }
            total += perdida / (double)red->salidas;
        }
    }
    free(p);
    return total / (double)c->cuantas;
}

double nooki_ia_gen_exactitud(long long manejador, long long conjunto) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    nooki_gen_conjunto* c = nooki_gen_conj_de(conjunto);
    if (red == NULL || c == NULL || !nooki_gen_finalizar(red) ||
        !nooki_gen_config_valida(red) || !nooki_gen_conjunto_compatible(red, c) ||
        red->perdida == NOOKI_GEN_MSE) {
        return -1.0;
    }
    double* p = (double*)malloc((size_t)red->salidas * sizeof(double));
    if (p == NULL) {
        return -1.0;
    }
    long long bien = 0;
    for (int m = 0; m < c->cuantas; ++m) {
        const double* x = c->xs + (size_t)m * (size_t)c->entradas;
        const double* y = c->ys + (size_t)m * (size_t)c->salidas;
)nooki"
           R"nooki(        if (!nooki_ia_gen_inferir_capas(manejador, x, p)) {
            free(p);
            return -1.0;
        }
        int acierta = 1;
        if (red->perdida == NOOKI_GEN_ENTROPIA) {
            int mejor = 0;
            int esperado = 0;
            for (int j = 1; j < red->salidas; ++j) {
                if (p[j] > p[mejor]) {
                    mejor = j;
                }
                if (y[j] > y[esperado]) {
                    esperado = j;
                }
            }
            acierta = mejor == esperado;
        } else {
            for (int j = 0; j < red->salidas; ++j) {
                const int dicho = p[j] >= 0.5 ? 1 : 0;
                const int quiero = y[j] >= 0.5 ? 1 : 0;
                if (dicho != quiero) {
                    acierta = 0;
                    break;
                }
            }
        }
        if (acierta) {
            bien += 1;
        }
    }
    free(p);
    return (double)bien / (double)c->cuantas;
}

static double nooki_gen_perdida_muestra(nooki_gen_red* red, const double* x, const double* y,
                                        nooki_gen_lienzo* L, double peso) {
    unsigned int rng = 1;
    nooki_gen_adelante(red, x, L, 0, &rng);
    return nooki_gen_perdida_calculo(red, y, L) * peso;
}

double nooki_ia_gen_comprobar_gradiente(long long manejador, long long conjunto) {
    return nooki_ia_gen_comprobar_gradiente_capas(manejador, conjunto);
}

long long nooki_ia_gen_clasificar(long long manejador, const nooki_vector_flotante* x) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL || x == NULL || x->datos == NULL || !nooki_gen_finalizar(red) ||
        !nooki_gen_config_valida(red) || x->largo != (long long)red->entradas) {
        return -1;
    }
    double* p = (double*)malloc((size_t)red->salidas * sizeof(double));
    if (p == NULL) {
        return -1;
    }
    long long respuesta = -1;
    if (nooki_ia_gen_inferir_capas(manejador, x->datos, p)) {
        if (red->perdida == NOOKI_GEN_ENTROPIA) {
            int mejor = 0;
            for (int j = 1; j < red->salidas; ++j) {
                if (p[j] > p[mejor]) {
                    mejor = j;
                }
            }
            respuesta = mejor;
        } else if (red->perdida == NOOKI_GEN_BINARIA && red->salidas == 1) {
            respuesta = p[0] >= 0.5 ? 1 : 0;
        }
    }
    free(p);
    return respuesta;
}

double nooki_ia_gen_salida_indice(long long manejador, const nooki_vector_flotante* x,
                                  long long indice) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL || x == NULL || x->datos == NULL || !nooki_gen_finalizar(red) ||
        !nooki_gen_config_valida(red) || x->largo != (long long)red->entradas ||
        indice < 0 || indice >= (long long)red->salidas) {
        return 0.0;
    }
    double* p = (double*)malloc((size_t)red->salidas * sizeof(double));
    if (p == NULL) {
        return 0.0;
    }
    const double valor = nooki_ia_gen_inferir_capas(manejador, x->datos, p) ? p[indice] : 0.0;
    free(p);
    return valor;
}

/* --- Guardar y cargar modelos (formato nuevo NOOKIGEN) --- */

void nooki_ia_gen_liberar(long long manejador);

static int nooki_gen_escribir(FILE* f, const void* datos, size_t bytes) {
    return bytes == 0 || fwrite(datos, 1, bytes, f) == bytes;
}

static int nooki_gen_leer(FILE* f, void* datos, size_t bytes) {
    return bytes == 0 || fread(datos, 1, bytes, f) == bytes;
}

static int nooki_gen_guardar_comun(long long manejador, long long conjunto, const char* ruta) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    nooki_gen_conjunto* c = conjunto != 0 ? nooki_gen_conj_de(conjunto) : NULL;
    if (red == NULL || ruta == NULL) {
        return 0;
    }
    if (!nooki_gen_finalizar(red) || !nooki_gen_config_valida(red)) {
        return 0;
    }
    if (c != NULL && !nooki_gen_conjunto_compatible(red, c)) {
        return 0;
    }
    FILE* f = fopen(ruta, "wb");
    if (f == NULL) {
        return 0;
    }
    int bien = nooki_gen_escribir(f, "NOOKIGEN", 8);
    const int32_t version = 1;
    bien = bien && nooki_gen_escribir(f, &version, sizeof(version));
    const int32_t cabecera[8] = {red->entradas,          red->salidas,
                                 red->n_ocultas,          red->activacion_salida,
                                 red->perdida,            red->optimizador,
                                 red->lote,               red->paciencia};
    bien = bien && nooki_gen_escribir(f, cabecera, sizeof(cabecera));
    const double reales[4] = {red->tasa, red->l2, red->dropout, red->mejora};
    bien = bien && nooki_gen_escribir(f, reales, sizeof(reales));
    const uint32_t enteros[2] = {red->semilla, red->rng_entrenamiento};
    bien = bien && nooki_gen_escribir(f, enteros, sizeof(enteros));
    const int32_t hay_pesos = (red->hay_pesos_clase && red->pesos_clase != NULL) ? 1 : 0;
    const int32_t con_datos = c != NULL ? 1 : 0;
    bien = bien && nooki_gen_escribir(f, &hay_pesos, sizeof(hay_pesos));
    bien = bien && nooki_gen_escribir(f, &con_datos, sizeof(con_datos));
    if (red->n_ocultas > 0) {
        int32_t* anchos = (int32_t*)malloc((size_t)red->n_ocultas * sizeof(int32_t));
        int32_t* activaciones = (int32_t*)malloc((size_t)red->n_ocultas * sizeof(int32_t));
        if (anchos == NULL || activaciones == NULL) {
            free(anchos);
            free(activaciones);
            fclose(f);
            return 0;
        }
        for (int h = 0; h < red->n_ocultas; ++h) {
            anchos[h] = red->ocultas[h].salidas;
            activaciones[h] = red->ocultas[h].activacion;
        }
        bien = bien && nooki_gen_escribir(f, anchos, (size_t)red->n_ocultas * sizeof(int32_t));
        bien = bien &&
               nooki_gen_escribir(f, activaciones, (size_t)red->n_ocultas * sizeof(int32_t));
        free(anchos);
        free(activaciones);
    }
    const int capas = red->n_ocultas + 1;
    for (int l = 1; l <= capas && bien; ++l) {
        nooki_gen_capa* capa = nooki_gen_capa_de(red, l);
        const size_t total_w = (size_t)capa->entradas * (size_t)capa->salidas;
        bien = bien && nooki_gen_escribir(f, capa->pesos, total_w * sizeof(double));
        bien = bien && nooki_gen_escribir(f, capa->sesgos, (size_t)capa->salidas * sizeof(double));
    }
    if (bien && hay_pesos) {
        bien = bien &&
               nooki_gen_escribir(f, red->pesos_clase, (size_t)red->salidas * sizeof(double));
    }
    if (bien && con_datos) {
        const int32_t datos[3] = {c->entradas, c->salidas, c->cuantas};
        bien = bien && nooki_gen_escribir(f, datos, sizeof(datos));
        for (int m = 0; m < c->cuantas && bien; ++m) {
            bien = bien &&
                   nooki_gen_escribir(f, c->xs + (size_t)m * (size_t)c->entradas,
                                      (size_t)c->entradas * sizeof(double));
            bien = bien &&
                   nooki_gen_escribir(f, c->ys + (size_t)m * (size_t)c->salidas,
                                      (size_t)c->salidas * sizeof(double));
        }
    }
    if (fclose(f) != 0) {
        bien = 0;
    }
    return bien;
}

long long nooki_ia_gen_guardar(long long manejador, const char* ruta) {
    return nooki_gen_guardar_comun(manejador, 0, ruta) ? 1 : 0;
}

long long nooki_ia_gen_guardar_con_datos(long long manejador, long long conjunto,
                                         const char* ruta) {
    if (conjunto == 0) {
        return 0;
    }
    return nooki_gen_guardar_comun(manejador, conjunto, ruta) ? 1 : 0;
}

long long nooki_ia_gen_cargar(const char* ruta) {
    if (ruta == NULL) {
        return 0;
    }
    FILE* f = fopen(ruta, "rb");
    if (f == NULL) {
        return 0;
    }
    char magia[8];
    int32_t version = 0;
    if (fread(magia, 1, 8, f) != 8 || memcmp(magia, "NOOKIGEN", 8) != 0 ||
        fread(&version, sizeof(version), 1, f) != 1 || version != 1) {
        fclose(f);
        return 0;
    }
    int32_t cabecera[8];
    double reales[4];
    uint32_t enteros[2];
    int32_t hay_pesos = 0;
    int32_t con_datos = 0;
    if (fread(cabecera, sizeof(cabecera), 1, f) != 1 ||
        fread(reales, sizeof(reales), 1, f) != 1 ||
        fread(enteros, sizeof(enteros), 1, f) != 1 ||
        fread(&hay_pesos, sizeof(hay_pesos), 1, f) != 1 ||
        fread(&con_datos, sizeof(con_datos), 1, f) != 1) {
        fclose(f);
        return 0;
    }
    const int entradas = cabecera[0];
    const int salidas = cabecera[1];
    const int n_ocultas = cabecera[2];
    const int activacion_salida = cabecera[3];
    const int perdida = cabecera[4];
    const int optimizador = cabecera[5];
    const int lote = cabecera[6];
    const int paciencia = cabecera[7];
    if (entradas < 1 || entradas > 1000000 || salidas < 1 || salidas > 1000000 ||
        n_ocultas < 0 || n_ocultas > 1000 || activacion_salida < 0 ||
        activacion_salida > NOOKI_GEN_SOFTMAX || perdida < 0 || perdida > 2 ||
        optimizador < 0 || optimizador > 3 || lote < 1 || paciencia < 0 ||
        reales[0] <= 0.0 || reales[0] > 1.0e9 || reales[1] < 0.0 || reales[2] < 0.0 ||
        reales[2] >= 1.0 || reales[3] < 0.0 || (hay_pesos != 0 && hay_pesos != 1) ||
        (con_datos != 0 && con_datos != 1) ||
        (perdida == NOOKI_GEN_ENTROPIA && salidas < 2)) {
        fclose(f);
        return 0;
    }
    int32_t* anchos = NULL;
    int32_t* activaciones = NULL;
    if (n_ocultas > 0) {
        anchos = (int32_t*)malloc((size_t)n_ocultas * sizeof(int32_t));
        activaciones = (int32_t*)malloc((size_t)n_ocultas * sizeof(int32_t));
        if (anchos == NULL || activaciones == NULL) {
            free(anchos);
            free(activaciones);
            fclose(f);
            return 0;
        }
        if (fread(anchos, sizeof(int32_t), (size_t)n_ocultas, f) != (size_t)n_ocultas ||
            fread(activaciones, sizeof(int32_t), (size_t)n_ocultas, f) !=
)nooki"
           R"nooki(                (size_t)n_ocultas) {
            free(anchos);
            free(activaciones);
            fclose(f);
            return 0;
        }
        for (int h = 0; h < n_ocultas; ++h) {
            if (anchos[h] < 1 || anchos[h] > 1000000 || activaciones[h] < 0 ||
                activaciones[h] > NOOKI_GEN_RELU) {
                free(anchos);
                free(activaciones);
                fclose(f);
                return 0;
            }
        }
    }
    const int es_regresion = perdida == NOOKI_GEN_ENTROPIA ? 0 : 1;
    long long manejador = nooki_gen_nueva_base(entradas, salidas, (long long)enteros[0],
                                               es_regresion);
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL) {
        free(anchos);
        free(activaciones);
        fclose(f);
        return 0;
    }
    red->activacion_salida = activacion_salida;
    red->perdida = perdida;
    red->optimizador = optimizador;
    red->lote = lote;
    red->paciencia = paciencia;
    red->tasa = reales[0];
    red->l2 = reales[1];
    red->dropout = reales[2];
    red->mejora = reales[3];
    red->rng_entrenamiento = enteros[1];
    int bien = 1;
    for (int h = 0; h < n_ocultas && bien; ++h) {
        bien = nooki_gen_agregar_oculta(red, anchos[h], activaciones[h]);
    }
    if (bien && !nooki_gen_finalizar(red)) {
        bien = 0;
    }
    if (bien) {
        red->salida.activacion = activacion_salida;
        for (int l = 1; l <= red->n_ocultas + 1 && bien; ++l) {
            nooki_gen_capa* capa = nooki_gen_capa_de(red, l);
            const size_t total_w = (size_t)capa->entradas * (size_t)capa->salidas;
            bien = bien &&
                   nooki_gen_leer(f, capa->pesos, total_w * sizeof(double)) &&
                   nooki_gen_leer(f, capa->sesgos, (size_t)capa->salidas * sizeof(double));
        }
    }
    if (bien && hay_pesos) {
        red->pesos_clase = (double*)malloc((size_t)salidas * sizeof(double));
        if (red->pesos_clase == NULL) {
            bien = 0;
        } else {
            bien = nooki_gen_leer(f, red->pesos_clase, (size_t)salidas * sizeof(double));
            red->hay_pesos_clase = bien ? 1 : 0;
        }
    }
    long long datos = 0;
    if (bien && con_datos) {
        int32_t datos_cabecera[3];
        if (fread(datos_cabecera, sizeof(datos_cabecera), 1, f) != 1) {
            bien = 0;
        } else if (datos_cabecera[0] != entradas || datos_cabecera[1] != salidas ||
                   datos_cabecera[2] < 0) {
            bien = 0;
        } else {
            datos = nooki_ia_gen_conjunto(datos_cabecera[0], datos_cabecera[1]);
            if (datos == 0) {
                bien = 0;
            } else {
                double* x = (double*)malloc((size_t)entradas * sizeof(double));
                double* y = (double*)malloc((size_t)salidas * sizeof(double));
                if (x == NULL || y == NULL) {
                    bien = 0;
                } else {
                    for (int m = 0; m < datos_cabecera[2] && bien; ++m) {
                        bien = nooki_gen_leer(f, x, (size_t)entradas * sizeof(double)) &&
                               nooki_gen_leer(f, y, (size_t)salidas * sizeof(double));
                        if (bien && !nooki_gen_conjunto_agregar(nooki_gen_conj_de(datos), x, y)) {
                            bien = 0;
                        }
                    }
                }
                free(x);
                free(y);
                if (!bien) {
                    nooki_ia_gen_conjunto_liberar(datos);
                    datos = 0;
                }
            }
        }
    }
    free(anchos);
    free(activaciones);
    fclose(f);
    if (!bien || !nooki_gen_config_valida(red)) {
        nooki_ia_gen_liberar(manejador);
        return 0;
    }
    red->datos_guardados = datos;
    return manejador;
}

long long nooki_ia_gen_datos_de_modelo(long long manejador) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    return red == NULL ? 0 : red->datos_guardados;
}

void nooki_ia_gen_liberar(long long manejador) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL) {
        return;
    }
    nooki_gen_capas_cache_libre(red);
    for (int h = 0; h < red->n_ocultas; ++h) {
        nooki_gen_capa_libre(&red->ocultas[h]);
    }
    free(red->ocultas);
    nooki_gen_capa_libre(&red->salida);
    free(red->pesos_clase);
    if (red->datos_guardados != 0) {
        nooki_ia_gen_conjunto_liberar(red->datos_guardados);
    }
    free(red);
}

/* --- Accesos por fila, subconjuntos y clonado para ml (v1.36) --- */

long long nooki_ia_gen_conjunto_entradas(long long manejador) {
    nooki_gen_conjunto* c = nooki_gen_conj_de(manejador);
    return c == NULL ? 0 : (long long)c->entradas;
}

long long nooki_ia_gen_conjunto_salidas(long long manejador) {
    nooki_gen_conjunto* c = nooki_gen_conj_de(manejador);
    return c == NULL ? 0 : (long long)c->salidas;
}

double nooki_ia_gen_conjunto_entrada(long long manejador, long long fila, long long indice) {
    nooki_gen_conjunto* c = nooki_gen_conj_de(manejador);
    if (c == NULL || fila < 0 || fila >= (long long)c->cuantas || indice < 0 ||
        indice >= (long long)c->entradas) {
        return 0.0;
    }
    return c->xs[(size_t)fila * (size_t)c->entradas + (size_t)indice];
}

double nooki_ia_gen_conjunto_salida(long long manejador, long long fila, long long indice) {
    nooki_gen_conjunto* c = nooki_gen_conj_de(manejador);
    if (c == NULL || fila < 0 || fila >= (long long)c->cuantas || indice < 0 ||
        indice >= (long long)c->salidas) {
        return 0.0;
    }
    return c->ys[(size_t)fila * (size_t)c->salidas + (size_t)indice];
}

long long nooki_ia_gen_conjunto_clase_de(long long manejador, long long fila) {
    nooki_gen_conjunto* c = nooki_gen_conj_de(manejador);
    if (c == NULL || fila < 0 || fila >= (long long)c->cuantas) {
        return -1;
    }
    const double* y = c->ys + (size_t)fila * (size_t)c->salidas;
    if (c->salidas == 1) {
        return y[0] >= 0.5 ? 1 : 0;
    }
    int mejor = 0;
    for (int j = 1; j < c->salidas; ++j) {
        if (y[j] > y[mejor]) {
            mejor = j;
        }
    }
    return mejor;
}

long long nooki_ia_gen_conjunto_subconjunto(long long manejador,
                                            const nooki_vector_entero* indices) {
    nooki_gen_conjunto* c = nooki_gen_conj_de(manejador);
    if (c == NULL || indices == NULL || indices->datos == NULL || indices->largo < 0) {
        return 0;
    }
    const long long nuevo = nooki_ia_gen_conjunto(c->entradas, c->salidas);
    if (nuevo == 0) {
        return 0;
    }
    nooki_gen_conjunto* d = nooki_gen_conj_de(nuevo);
    for (long long k = 0; k < indices->largo; ++k) {
        const long long fila = indices->datos[k];
        if (fila < 0 || fila >= (long long)c->cuantas) {
            nooki_ia_gen_conjunto_liberar(nuevo);
            return 0;
        }
        if (!nooki_gen_conjunto_agregar(d, c->xs + (size_t)fila * (size_t)c->entradas,
                                        c->ys + (size_t)fila * (size_t)c->salidas)) {
            nooki_ia_gen_conjunto_liberar(nuevo);
            return 0;
        }
    }
    return nuevo;
}

long long nooki_ia_gen_clasificar_fila(long long manejador, long long conjunto,
                                       long long fila) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    nooki_gen_conjunto* c = nooki_gen_conj_de(conjunto);
    if (red == NULL || c == NULL || fila < 0 || fila >= (long long)c->cuantas ||
        c->entradas != red->entradas || c->salidas != red->salidas ||
        !nooki_gen_finalizar(red) || !nooki_gen_config_valida(red)) {
        return -1;
    }
    double* p = (double*)malloc((size_t)red->salidas * sizeof(double));
    if (p == NULL) {
        return -1;
    }
    long long respuesta = -1;
    if (nooki_ia_gen_inferir_capas(manejador, c->xs + (size_t)fila * (size_t)c->entradas, p)) {
        if (red->perdida == NOOKI_GEN_ENTROPIA) {
            int mejor = 0;
            for (int j = 1; j < red->salidas; ++j) {
                if (p[j] > p[mejor]) {
                    mejor = j;
                }
            }
            respuesta = mejor;
        } else if (red->perdida == NOOKI_GEN_BINARIA && red->salidas == 1) {
            respuesta = p[0] >= 0.5 ? 1 : 0;
        }
    }
    free(p);
    return respuesta;
}

double nooki_ia_gen_salida_fila(long long manejador, long long conjunto, long long fila,
                                long long salida) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    nooki_gen_conjunto* c = nooki_gen_conj_de(conjunto);
    if (red == NULL || c == NULL || fila < 0 || fila >= (long long)c->cuantas ||
        salida < 0 || salida >= (long long)red->salidas || c->entradas != red->entradas ||
        c->salidas != red->salidas || !nooki_gen_finalizar(red) ||
        !nooki_gen_config_valida(red)) {
        return 0.0;
    }
    double* p = (double*)malloc((size_t)red->salidas * sizeof(double));
    if (p == NULL) {
        return 0.0;
    }
    const double valor = nooki_ia_gen_inferir_capas(
                             manejador, c->xs + (size_t)fila * (size_t)c->entradas, p)
                             ? p[salida]
                             : 0.0;
    free(p);
    return valor;
}

long long nooki_ia_gen_clonar(long long manejador) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL || !nooki_gen_finalizar(red)) {
        return 0;
    }
    const int es_regresion = red->perdida == NOOKI_GEN_ENTROPIA ? 0 : 1;
    const long long copia = nooki_gen_nueva_base(red->entradas, red->salidas,
                                                 (long long)red->semilla, es_regresion);
    if (copia == 0) {
        return 0;
    }
    nooki_gen_red* d = nooki_gen_de(copia);
    d->activacion_salida = red->activacion_salida;
    d->perdida = red->perdida;
    d->optimizador = red->optimizador;
)nooki"
           R"nooki(    d->tasa = red->tasa;
    d->lote = red->lote;
    d->l2 = red->l2;
    d->dropout = red->dropout;
    d->paciencia = red->paciencia;
    d->mejora = red->mejora;
    d->semilla = red->semilla;
    d->rng_entrenamiento = red->rng_entrenamiento;
    d->paso = red->paso;
    int bien = 1;
    for (int h = 0; h < red->n_ocultas && bien; ++h) {
        bien = nooki_gen_agregar_oculta(d, red->ocultas[h].salidas,
                                        red->ocultas[h].activacion);
    }
    if (bien) {
        bien = nooki_gen_finalizar(d);
    }
    if (bien) {
        d->salida.activacion = red->salida.activacion;
        const int capas = red->n_ocultas + 1;
        for (int l = 1; l <= capas && bien; ++l) {
            nooki_gen_capa* a = nooki_gen_capa_de(red, l);
            nooki_gen_capa* b = nooki_gen_capa_de(d, l);
            const size_t total = (size_t)a->entradas * (size_t)a->salidas;
            memcpy(b->pesos, a->pesos, total * sizeof(double));
            memcpy(b->sesgos, a->sesgos, (size_t)a->salidas * sizeof(double));
            memcpy(b->vel_w, a->vel_w, total * sizeof(double));
            memcpy(b->vel_b, a->vel_b, (size_t)a->salidas * sizeof(double));
            memcpy(b->m_w, a->m_w, total * sizeof(double));
            memcpy(b->m_b, a->m_b, (size_t)a->salidas * sizeof(double));
            memcpy(b->v_w, a->v_w, total * sizeof(double));
            memcpy(b->v_b, a->v_b, (size_t)a->salidas * sizeof(double));
        }
        if (bien && red->hay_pesos_clase && red->pesos_clase != NULL) {
            d->pesos_clase = (double*)malloc((size_t)red->salidas * sizeof(double));
            if (d->pesos_clase == NULL) {
                bien = 0;
            } else {
                memcpy(d->pesos_clase, red->pesos_clase,
                       (size_t)red->salidas * sizeof(double));
                d->hay_pesos_clase = 1;
            }
        }
    }
    if (!bien) {
        nooki_ia_gen_liberar(copia);
        return 0;
    }
    return copia;
}

double nooki_ia_gen_faltante(void) {
    const char* texto = "nan";
    return strtod(texto, NULL);
}

/* --- Aleatorio reproducible (v1.36) --- */

static unsigned long long nooki_aleatorio_estado = 0x9e3779b97f4a7c15ULL;

static unsigned long long nooki_aleatorio_siguiente(void) {
    unsigned long long x = nooki_aleatorio_estado;
    x ^= x >> 12;
    x ^= x << 25;
    x ^= x >> 27;
    nooki_aleatorio_estado = x;
    return x * 2685821657736338717ULL;
}

void nooki_ia_aleatorio_semilla(long long semilla) {
    unsigned long long x =
        (unsigned long long)semilla * 0x9e3779b97f4a7c15ULL + 0x2545f4914f6cdd1dULL;
    if (x == 0) {
        x = 0x9e3779b97f4a7c15ULL;
    }
    nooki_aleatorio_estado = x;
    for (int i = 0; i < 4; ++i) {
        (void)nooki_aleatorio_siguiente();
    }
}

long long nooki_ia_aleatorio_entero(long long desde, long long hasta) {
    if (hasta < desde) {
        const long long cambio = desde;
        desde = hasta;
        hasta = cambio;
    }
    const unsigned long long rango = (unsigned long long)(hasta - desde) + 1ULL;
    if (rango == 0) {
        return desde;
    }
    return desde + (long long)(nooki_aleatorio_siguiente() % rango);
}

double nooki_ia_aleatorio_flotante(void) {
    return (double)(nooki_aleatorio_siguiente() >> 11) * (1.0 / 9007199254740992.0);
}

double nooki_ia_aleatorio_normal(double media, double desviacion) {
    double suma = 0.0;
    for (int i = 0; i < 12; ++i) {
        suma += nooki_ia_aleatorio_flotante();
    }
    return media + (suma - 6.0) * desviacion;
}

long long nooki_ia_gen_tipo_perdida(long long manejador) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL) {
        return -1;
    }
    return (long long)red->perdida;
}
/* === TENSOR FLOTANTE (v1.37) === */
#define NOOKI_TF_MAX_RANGO 16
#define NOOKI_TF_MAX_TOTAL 100000000LL

typedef struct {
    int precision;
    int rango;
    long long* forma;
    long long total;
    void* datos;
} nooki_tf;

static nooki_tf* nooki_tf_de(long long manejador) {
    if (manejador <= 0) {
        return NULL;
    }
    return (nooki_tf*)(intptr_t)manejador;
}

static int nooki_tf_precision_valida(long long precision) {
    return precision == 32 || precision == 64;
}

static int nooki_tf_calcular_total(const long long* forma, int rango, long long* total) {
    if (rango < 0 || rango > NOOKI_TF_MAX_RANGO) {
        return 0;
    }
    long long t = 1;
    for (int i = 0; i < rango; ++i) {
        const long long d = forma[i];
        if (d <= 0 || d > NOOKI_TF_MAX_TOTAL) {
            return 0;
        }
        if (t > NOOKI_TF_MAX_TOTAL / d) {
            return 0;
        }
        t *= d;
    }
    *total = t;
    return 1;
}

static long long nooki_tf_crear(const long long* forma, int rango, long long precision,
                                double inicial) {
    if (!nooki_tf_precision_valida(precision)) {
        return 0;
    }
    long long total = 0;
    if (!nooki_tf_calcular_total(forma, rango, &total)) {
        return 0;
    }
    nooki_tf* t = (nooki_tf*)malloc(sizeof(nooki_tf));
    if (t == NULL) {
        return 0;
    }
    t->precision = (int)precision;
    t->rango = rango;
    t->total = total;
    t->forma = NULL;
    if (rango > 0) {
        t->forma = (long long*)malloc((size_t)rango * sizeof(long long));
        if (t->forma == NULL) {
            free(t);
            return 0;
        }
        for (int i = 0; i < rango; ++i) {
            t->forma[i] = forma[i];
        }
    }
    const size_t bytes =
        (size_t)total * (precision == 32 ? sizeof(float) : sizeof(double));
    t->datos = malloc(bytes);
    if (t->datos == NULL) {
        free(t->forma);
        free(t);
        return 0;
    }
    if (precision == 32) {
        float* p = (float*)t->datos;
        for (long long i = 0; i < total; ++i) {
            p[i] = (float)inicial;
        }
    } else {
        double* p = (double*)t->datos;
        for (long long i = 0; i < total; ++i) {
            p[i] = inicial;
        }
    }
    return (long long)(intptr_t)t;
}

static double nooki_tf_leer(const nooki_tf* t, long long indice) {
    if (t->precision == 32) {
        return (double)((const float*)t->datos)[indice];
    }
    return ((const double*)t->datos)[indice];
}

static void nooki_tf_escribir(nooki_tf* t, long long indice, double valor) {
    if (t->precision == 32) {
        ((float*)t->datos)[indice] = (float)valor;
    } else {
        ((double*)t->datos)[indice] = valor;
    }
}

long long nooki_ia_tf_ceros(const nooki_vector_entero* forma, long long precision) {
    if (forma == NULL) {
        return 0;
    }
    return nooki_tf_crear(forma->datos, (int)forma->largo, precision, 0.0);
}

long long nooki_ia_tf_lleno(const nooki_vector_entero* forma, double valor,
                            long long precision) {
    if (forma == NULL) {
        return 0;
    }
    return nooki_tf_crear(forma->datos, (int)forma->largo, precision, valor);
}

long long nooki_ia_tf_identidad(long long lado, long long precision) {
    if (lado <= 0) {
        return 0;
    }
    const long long forma[2] = {lado, lado};
    const long long h = nooki_tf_crear(forma, 2, precision, 0.0);
    if (h == 0) {
        return 0;
    }
    nooki_tf* t = nooki_tf_de(h);
    for (long long i = 0; i < lado; ++i) {
        nooki_tf_escribir(t, i * lado + i, 1.0);
    }
    return h;
}

long long nooki_ia_tf_desde(const nooki_vector_flotante* datos,
                            const nooki_vector_entero* forma, long long precision) {
    if (datos == NULL || forma == NULL) {
        return 0;
    }
    long long total = 0;
    if (!nooki_tf_calcular_total(forma->datos, (int)forma->largo, &total) ||
        total != datos->largo) {
        return 0;
    }
    const long long h = nooki_tf_crear(forma->datos, (int)forma->largo, precision, 0.0);
    if (h == 0) {
        return 0;
    }
    nooki_tf* t = nooki_tf_de(h);
    for (long long i = 0; i < total; ++i) {
        nooki_tf_escribir(t, i, datos->datos[i]);
    }
    return h;
}

void nooki_ia_tf_liberar(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL) {
        return;
    }
    free(t->forma);
    free(t->datos);
    free(t);
}

long long nooki_ia_tf_rango(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    return t == NULL ? 0 : t->rango;
}

long long nooki_ia_tf_total(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    return t == NULL ? 0 : t->total;
}

long long nooki_ia_tf_precision(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    return t == NULL ? 0 : t->precision;
}

long long nooki_ia_tf_dim(long long manejador, long long indice) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || indice < 0 || indice >= t->rango) {
        return 0;
    }
    return t->forma[indice];
}

double nooki_ia_tf_leer_plano(long long manejador, long long indice) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || indice < 0 || indice >= t->total) {
        return 0.0;
    }
    return nooki_tf_leer(t, indice);
}

void nooki_ia_tf_poner_plano(long long manejador, long long indice, double valor) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || indice < 0 || indice >= t->total) {
        return;
    }
    nooki_tf_escribir(t, indice, valor);
}

static long long nooki_tf_indice_de(const nooki_tf* t, const nooki_vector_entero* indices) {
    if (t == NULL || indices == NULL || indices->largo != t->rango) {
        return -1;
    }
    long long indice = 0;
    for (int i = 0; i < t->rango; ++i) {
        const long long c = indices->datos[i];
        if (c < 0 || c >= t->forma[i]) {
            return -1;
        }
        indice = indice * t->forma[i] + c;
    }
    return indice;
}

double nooki_ia_tf_leer(long long manejador, const nooki_vector_entero* indices) {
    nooki_tf* t = nooki_tf_de(manejador);
    const long long indice = nooki_tf_indice_de(t, indices);
)nooki"
           R"nooki(    if (indice < 0) {
        return 0.0;
    }
    return nooki_tf_leer(t, indice);
}

void nooki_ia_tf_poner(long long manejador, const nooki_vector_entero* indices,
                       double valor) {
    nooki_tf* t = nooki_tf_de(manejador);
    const long long indice = nooki_tf_indice_de(t, indices);
    if (indice < 0) {
        return;
    }
    nooki_tf_escribir(t, indice, valor);
}

double nooki_ia_tf_a_escalar(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || t->total != 1) {
        return 0.0;
    }
    return nooki_tf_leer(t, 0);
}

long long nooki_ia_tf_reformar(long long manejador, const nooki_vector_entero* forma) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || forma == NULL) {
        return 0;
    }
    long long total = 0;
    if (!nooki_tf_calcular_total(forma->datos, (int)forma->largo, &total) ||
        total != t->total) {
        return 0;
    }
    const long long h =
        nooki_tf_crear(forma->datos, (int)forma->largo, t->precision, 0.0);
    if (h == 0) {
        return 0;
    }
    nooki_tf* r = nooki_tf_de(h);
    for (long long i = 0; i < t->total; ++i) {
        nooki_tf_escribir(r, i, nooki_tf_leer(t, i));
    }
    return h;
}

long long nooki_ia_tf_transpuesta(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL) {
        return 0;
    }
    long long forma[NOOKI_TF_MAX_RANGO];
    for (int i = 0; i < t->rango; ++i) {
        forma[i] = t->forma[t->rango - 1 - i];
    }
    const long long h = nooki_tf_crear(forma, t->rango, t->precision, 0.0);
    if (h == 0) {
        return 0;
    }
    nooki_tf* r = nooki_tf_de(h);
    long long coords[NOOKI_TF_MAX_RANGO];
    for (long long idx = 0; idx < t->total; ++idx) {
        long long resto = idx;
        for (int d = t->rango - 1; d >= 0; --d) {
            coords[d] = resto % t->forma[d];
            resto /= t->forma[d];
        }
        long long nuevo = 0;
        for (int k = 0; k < t->rango; ++k) {
            nuevo = nuevo * r->forma[k] + coords[t->rango - 1 - k];
        }
        nooki_tf_escribir(r, nuevo, nooki_tf_leer(t, idx));
    }
    return h;
}

long long nooki_ia_tf_a_precision(long long manejador, long long precision) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || !nooki_tf_precision_valida(precision)) {
        return 0;
    }
    const long long h = nooki_tf_crear(t->forma, t->rango, precision, 0.0);
    if (h == 0) {
        return 0;
    }
    nooki_tf* r = nooki_tf_de(h);
    for (long long i = 0; i < t->total; ++i) {
        nooki_tf_escribir(r, i, nooki_tf_leer(t, i));
    }
    return h;
}
static int nooki_tf_forma_broadcast(const nooki_tf* a, const nooki_tf* b,
                                    long long* forma, int* rango) {
    const int r = a->rango > b->rango ? a->rango : b->rango;
    if (r > NOOKI_TF_MAX_RANGO) {
        return 0;
    }
    for (int k = 0; k < r; ++k) {
        const int ia = a->rango - r + k;
        const int ib = b->rango - r + k;
        const long long da = ia >= 0 ? a->forma[ia] : 1;
        const long long db = ib >= 0 ? b->forma[ib] : 1;
        if (da == db) {
            forma[k] = da;
        } else if (da == 1) {
            forma[k] = db;
        } else if (db == 1) {
            forma[k] = da;
        } else {
            return 0;
        }
    }
    *rango = r;
    return 1;
}

static long long nooki_tf_indice_broadcast(const nooki_tf* t, const long long* forma_salida,
                                           int rango_salida, long long indice) {
    if (t->rango == 0) {
        return 0;
    }
    long long coords[NOOKI_TF_MAX_RANGO];
    long long resto = indice;
    for (int k = rango_salida - 1; k >= 0; --k) {
        coords[k] = resto % forma_salida[k];
        resto /= forma_salida[k];
    }
    long long dentro = 0;
    const int desplazamiento = rango_salida - t->rango;
    for (int k = 0; k < t->rango; ++k) {
        const long long c = (t->forma[k] == 1) ? 0 : coords[desplazamiento + k];
        dentro = dentro * t->forma[k] + c;
    }
    return dentro;
}

static long long nooki_tf_binaria(long long ha, long long hb, int operacion) {
    nooki_tf* a = nooki_tf_de(ha);
    nooki_tf* b = nooki_tf_de(hb);
    if (a == NULL || b == NULL) {
        return 0;
    }
    long long forma[NOOKI_TF_MAX_RANGO];
    int rango = 0;
    if (!nooki_tf_forma_broadcast(a, b, forma, &rango)) {
        return 0;
    }
    long long total = 0;
    if (!nooki_tf_calcular_total(forma, rango, &total)) {
        return 0;
    }
    const long long precision = (a->precision == 64 || b->precision == 64) ? 64 : 32;
    const long long h = nooki_tf_crear(forma, rango, precision, 0.0);
    if (h == 0) {
        return 0;
    }
    nooki_tf* r = nooki_tf_de(h);
    for (long long i = 0; i < total; ++i) {
        const double x =
            nooki_tf_leer(a, nooki_tf_indice_broadcast(a, forma, rango, i));
        const double y =
            nooki_tf_leer(b, nooki_tf_indice_broadcast(b, forma, rango, i));
        double z;
        if (operacion == 0) {
            z = x + y;
        } else if (operacion == 1) {
            z = x - y;
        } else if (operacion == 2) {
            z = x * y;
        } else {
            z = x / y;
        }
        nooki_tf_escribir(r, i, z);
    }
    return h;
}

long long nooki_ia_tf_suma(long long ha, long long hb) {
    return nooki_tf_binaria(ha, hb, 0);
}

long long nooki_ia_tf_resta(long long ha, long long hb) {
    return nooki_tf_binaria(ha, hb, 1);
}

long long nooki_ia_tf_multiplicacion(long long ha, long long hb) {
    return nooki_tf_binaria(ha, hb, 2);
}

long long nooki_ia_tf_division(long long ha, long long hb) {
    return nooki_tf_binaria(ha, hb, 3);
}

long long nooki_ia_tf_escalar(long long manejador, double factor) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL) {
        return 0;
    }
    const long long h = nooki_tf_crear(t->forma, t->rango, t->precision, 0.0);
    if (h == 0) {
        return 0;
    }
    nooki_tf* r = nooki_tf_de(h);
    for (long long i = 0; i < t->total; ++i) {
        nooki_tf_escribir(r, i, nooki_tf_leer(t, i) * factor);
    }
    return h;
}

long long nooki_ia_tf_sumar_escalar(long long manejador, double valor) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL) {
        return 0;
    }
    const long long h = nooki_tf_crear(t->forma, t->rango, t->precision, 0.0);
    if (h == 0) {
        return 0;
    }
    nooki_tf* r = nooki_tf_de(h);
    for (long long i = 0; i < t->total; ++i) {
        nooki_tf_escribir(r, i, nooki_tf_leer(t, i) + valor);
    }
    return h;
}

long long nooki_ia_tf_relu(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL) {
        return 0;
    }
    const long long h = nooki_tf_crear(t->forma, t->rango, t->precision, 0.0);
    if (h == 0) {
        return 0;
    }
    nooki_tf* r = nooki_tf_de(h);
    for (long long i = 0; i < t->total; ++i) {
        const double x = nooki_tf_leer(t, i);
        nooki_tf_escribir(r, i, x > 0.0 ? x : (x == x ? 0.0 : x));
    }
    return h;
}

long long nooki_ia_tf_sigmoide(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL) {
        return 0;
    }
    const long long h = nooki_tf_crear(t->forma, t->rango, t->precision, 0.0);
    if (h == 0) {
        return 0;
    }
    nooki_tf* r = nooki_tf_de(h);
    for (long long i = 0; i < t->total; ++i) {
        const double x = nooki_tf_leer(t, i);
        nooki_tf_escribir(r, i, x == x ? 0.5 * (1.0 + nooki_gen_tanh(0.5 * x)) : x);
    }
    return h;
}

long long nooki_ia_tf_tanh(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL) {
        return 0;
    }
    const long long h = nooki_tf_crear(t->forma, t->rango, t->precision, 0.0);
    if (h == 0) {
        return 0;
    }
    nooki_tf* r = nooki_tf_de(h);
    for (long long i = 0; i < t->total; ++i) {
        const double x = nooki_tf_leer(t, i);
        nooki_tf_escribir(r, i, x == x ? nooki_gen_tanh(x) : x);
    }
    return h;
}

long long nooki_ia_tf_softmax(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || t->rango == 0) {
        return 0;
    }
    const long long n = t->forma[t->rango - 1];
    const long long trozos = t->total / n;
    const long long h = nooki_tf_crear(t->forma, t->rango, t->precision, 0.0);
    if (h == 0) {
        return 0;
    }
    nooki_tf* r = nooki_tf_de(h);
    for (long long s = 0; s < trozos; ++s) {
        const long long base = s * n;
        double maximo = nooki_tf_leer(t, base);
        for (long long j = 1; j < n; ++j) {
            const double v = nooki_tf_leer(t, base + j);
            if (v > maximo) {
                maximo = v;
            }
        }
        double suma = 0.0;
        for (long long j = 0; j < n; ++j) {
            const double e = nooki_tensor_exp(nooki_tf_leer(t, base + j) - maximo);
            nooki_tf_escribir(r, base + j, e);
            suma += e;
        }
        if (suma > 0.0) {
            for (long long j = 0; j < n; ++j) {
                nooki_tf_escribir(r, base + j, nooki_tf_leer(r, base + j) / suma);
            }
        }
    }
    return h;
}

double nooki_ia_tf_suma_total(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL) {
        return 0.0;
    }
    double suma = 0.0;
    for (long long i = 0; i < t->total; ++i) {
        suma += nooki_tf_leer(t, i);
    }
    return suma;
}

double nooki_ia_tf_media(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || t->total == 0) {
        return 0.0;
    }
    return nooki_ia_tf_suma_total(manejador) / (double)t->total;
}

double nooki_ia_tf_minimo(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || t->total == 0) {
        return 0.0;
    }
    double minimo = nooki_tf_leer(t, 0);
    for (long long i = 1; i < t->total; ++i) {
)nooki"
           R"nooki(        const double v = nooki_tf_leer(t, i);
        if (v < minimo) {
            minimo = v;
        }
    }
    return minimo;
}

double nooki_ia_tf_maximo(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || t->total == 0) {
        return 0.0;
    }
    double maximo = nooki_tf_leer(t, 0);
    for (long long i = 1; i < t->total; ++i) {
        const double v = nooki_tf_leer(t, i);
        if (v > maximo) {
            maximo = v;
        }
    }
    return maximo;
}

double nooki_ia_tf_varianza(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || t->total == 0) {
        return 0.0;
    }
    const double media = nooki_ia_tf_media(manejador);
    double suma = 0.0;
    for (long long i = 0; i < t->total; ++i) {
        const double d = nooki_tf_leer(t, i) - media;
        suma += d * d;
    }
    return suma / (double)t->total;
}

double nooki_ia_tf_desviacion(long long manejador) {
    return nooki_gen_raiz(nooki_ia_tf_varianza(manejador));
}

static long long nooki_tf_reducir_eje(long long manejador, long long eje, int operacion) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || t->rango == 0) {
        return 0;
    }
    long long axis = eje;
    if (axis < 0) {
        axis += t->rango;
    }
    if (axis < 0 || axis >= t->rango) {
        return 0;
    }
    const int rango = t->rango;
    long long forma[NOOKI_TF_MAX_RANGO];
    int fuera_rango = 0;
    for (int i = 0; i < rango; ++i) {
        if (i != (int)axis) {
            forma[fuera_rango++] = t->forma[i];
        }
    }
    const long long dim = t->forma[axis];
    const long long total = t->total / dim;
    const long long h = nooki_tf_crear(forma, fuera_rango, t->precision, 0.0);
    if (h == 0) {
        return 0;
    }
    nooki_tf* r = nooki_tf_de(h);
    long long stride = 1;
    for (int i = (int)axis + 1; i < rango; ++i) {
        stride *= t->forma[i];
    }
    long long coords[NOOKI_TF_MAX_RANGO];
    for (long long out = 0; out < total; ++out) {
        long long resto = out;
        for (int k = fuera_rango - 1; k >= 0; --k) {
            coords[k] = resto % forma[k];
            resto /= forma[k];
        }
        long long base = 0;
        int oi = 0;
        for (int d = 0; d < rango; ++d) {
            base *= t->forma[d];
            if (d != (int)axis) {
                base += coords[oi++];
            }
        }
        double resultado;
        if (operacion == 2 || operacion == 3) {
            resultado = nooki_tf_leer(t, base);
            for (long long k = 1; k < dim; ++k) {
                const double v = nooki_tf_leer(t, base + k * stride);
                if (operacion == 2) {
                    if (v > resultado) {
                        resultado = v;
                    }
                } else if (v < resultado) {
                    resultado = v;
                }
            }
        } else {
            double suma = 0.0;
            for (long long k = 0; k < dim; ++k) {
                suma += nooki_tf_leer(t, base + k * stride);
            }
            resultado = operacion == 1 ? suma / (double)dim : suma;
        }
        nooki_tf_escribir(r, out, resultado);
    }
    return h;
}

long long nooki_ia_tf_suma_eje(long long manejador, long long eje) {
    return nooki_tf_reducir_eje(manejador, eje, 0);
}

long long nooki_ia_tf_media_eje(long long manejador, long long eje) {
    return nooki_tf_reducir_eje(manejador, eje, 1);
}

long long nooki_ia_tf_maximo_eje(long long manejador, long long eje) {
    return nooki_tf_reducir_eje(manejador, eje, 2);
}

long long nooki_ia_tf_minimo_eje(long long manejador, long long eje) {
    return nooki_tf_reducir_eje(manejador, eje, 3);
}
/* Producto matricial con las convenciones de NumPy: vectores, lotes y
 * broadcasting de las dimensiones de lote. */
/* === PRODUCTO DE TENSORES EN PARALELO (v1.46) === */
#include <pthread.h>
#ifdef _WIN32
#include <stdlib.h>
#else
#include <unistd.h>
#endif

static int nooki_tf_paralelo_activo = 1;

typedef struct {
    const nooki_tf* a;
    const nooki_tf* b;
    nooki_tf* r;
    long long m;
    long long k;
    long long n;
    int a_uno;
    int b_uno;
    long long inicio;
    long long fin;
} nooki_tf_paralelo_ctx;

static void nooki_tf_paralelo_trabajo(const nooki_tf_paralelo_ctx* ctx) {
    for (long long indice = ctx->inicio; indice < ctx->fin; ++indice) {
        const long long i = ctx->a_uno ? 0 : indice / ctx->n;
        const long long j = ctx->a_uno ? indice : indice % ctx->n;
        double suma = 0.0;
        for (long long p = 0; p < ctx->k; ++p) {
            suma += nooki_tf_leer(ctx->a, i * ctx->k + p) *
                    nooki_tf_leer(ctx->b, p * ctx->n + j);
        }
        long long local;
        if (ctx->a_uno && ctx->b_uno) {
            local = 0;
        } else if (ctx->a_uno) {
            local = j;
        } else if (ctx->b_uno) {
            local = i;
        } else {
            local = i * ctx->n + j;
        }
        nooki_tf_escribir(ctx->r, local, suma);
    }
}

static void* nooki_tf_paralelo_hilo(void* parametro) {
    nooki_tf_paralelo_trabajo((const nooki_tf_paralelo_ctx*)parametro);
    return NULL;
}

static int nooki_tf_procesadores(void) {
#ifdef _WIN32
    const char* texto = getenv("NUMBER_OF_PROCESSORS");
    const int cuantos = texto == NULL ? 1 : atoi(texto);
    return cuantos > 0 ? cuantos : 1;
#else
    const long cuantos = sysconf(_SC_NPROCESSORS_ONLN);
    return cuantos > 0 ? (int)cuantos : 1;
#endif
}

static int nooki_tf_producto_paralelo(const nooki_tf* a, const nooki_tf* b, nooki_tf* r,
                                      long long m, long long k, long long n, int a_uno,
                                      int b_uno) {
    if (!nooki_tf_paralelo_activo) {
        return 0;
    }
    const long long trabajo = m * n;
    if (trabajo < 2) {
        return 0;
    }
    long long operaciones = trabajo;
    if (k > 0) {
        if (operaciones > 1000000000000LL / k) {
            return 0;
        }
        operaciones *= k;
    }
    if (operaciones < 500000) {
        return 0;
    }
    int hilos = nooki_tf_procesadores();
    if (hilos > 16) {
        hilos = 16;
    }
    if ((long long)hilos > trabajo) {
        hilos = (int)trabajo;
    }
    if (hilos < 2) {
        return 0;
    }
    nooki_tf_paralelo_ctx contextos[16];
    const long long bloque = (trabajo + hilos - 1) / hilos;
    for (int i = 0; i < hilos; ++i) {
        contextos[i].a = a;
        contextos[i].b = b;
        contextos[i].r = r;
        contextos[i].m = m;
        contextos[i].k = k;
        contextos[i].n = n;
        contextos[i].a_uno = a_uno;
        contextos[i].b_uno = b_uno;
        contextos[i].inicio = (long long)i * bloque;
        const long long fin = (long long)(i + 1) * bloque;
        contextos[i].fin = fin < trabajo ? fin : trabajo;
    }
    pthread_t identificadores[16];
    int creados = 0;
    int bien = 1;
    for (int i = 0; i < hilos - 1; ++i) {
        if (pthread_create(&identificadores[i], NULL, nooki_tf_paralelo_hilo, &contextos[i]) !=
            0) {
            bien = 0;
            break;
        }
        creados += 1;
    }
    if (bien) {
        nooki_tf_paralelo_trabajo(&contextos[hilos - 1]);
    }
    for (int i = 0; i < creados; ++i) {
        pthread_join(identificadores[i], NULL);
    }
    return bien;
}

long long nooki_ia_tf_paralelo(long long activo) {
    const long long anterior = nooki_tf_paralelo_activo;
    nooki_tf_paralelo_activo = activo != 0 ? 1 : 0;
    return anterior;
}

/* === PRODUCTO DE TENSORES CON SSE2 (v1.52) === */
#if defined(__SSE2__) || defined(_M_X64)
#include <emmintrin.h>
#define NOOKI_TF_SIMD_DISPONIBLE 1
#else
#define NOOKI_TF_SIMD_DISPONIBLE 0
#endif

static int nooki_tf_simd_activo = 1;

typedef struct {
    const nooki_tf* a;
    const nooki_tf* b;
    nooki_tf* r;
    long long m;
    long long k;
    long long n;
    long long inicio;
    long long fin;
} nooki_tf_simd_ctx;

static void nooki_tf_simd_rango(const nooki_tf_simd_ctx* ctx) {
#if NOOKI_TF_SIMD_DISPONIBLE
    const double* a = (const double*)ctx->a->datos;
    const double* b = (const double*)ctx->b->datos;
    double* r = (double*)ctx->r->datos;
    for (long long i = ctx->inicio; i < ctx->fin; ++i) {
        long long j = 0;
        for (; j + 7 < ctx->n; j += 8) {
            __m128d c0 = _mm_setzero_pd();
            __m128d c1 = _mm_setzero_pd();
            __m128d c2 = _mm_setzero_pd();
            __m128d c3 = _mm_setzero_pd();
            for (long long p = 0; p < ctx->k; ++p) {
                const __m128d av = _mm_set1_pd(a[i * ctx->k + p]);
                const double* fila = b + p * ctx->n + j;
                c0 = _mm_add_pd(c0, _mm_mul_pd(av, _mm_loadu_pd(fila)));
                c1 = _mm_add_pd(c1, _mm_mul_pd(av, _mm_loadu_pd(fila + 2)));
                c2 = _mm_add_pd(c2, _mm_mul_pd(av, _mm_loadu_pd(fila + 4)));
                c3 = _mm_add_pd(c3, _mm_mul_pd(av, _mm_loadu_pd(fila + 6)));
            }
            double* destino = r + i * ctx->n + j;
            _mm_storeu_pd(destino, c0);
            _mm_storeu_pd(destino + 2, c1);
            _mm_storeu_pd(destino + 4, c2);
            _mm_storeu_pd(destino + 6, c3);
        }
        for (; j < ctx->n; ++j) {
            double suma = 0.0;
            for (long long p = 0; p < ctx->k; ++p) {
                suma += a[i * ctx->k + p] * b[p * ctx->n + j];
            }
            r[i * ctx->n + j] = suma;
        }
    }
#else
    (void)ctx;
#endif
}

static void* nooki_tf_simd_hilo(void* parametro) {
    nooki_tf_simd_rango((const nooki_tf_simd_ctx*)parametro);
    return NULL;
}

static int nooki_tf_producto_simd(const nooki_tf* a, const nooki_tf* b, nooki_tf* r,
                                  long long m, long long k, long long n, int a_uno, int b_uno) {
    if (!nooki_tf_simd_activo || !NOOKI_TF_SIMD_DISPONIBLE || a_uno || b_uno ||
)nooki"
           R"nooki(        a->precision != 64 || b->precision != 64 || r->precision != 64 || m < 1 || n < 1) {
        return 0;
    }
    int hilos = 1;
    if (nooki_tf_paralelo_activo && m > 1) {
        long long operaciones = m * k;
        if (k > 0 && operaciones > 1000000000000LL / n) {
            operaciones = 1000000000001LL;
        } else {
            operaciones *= n;
        }
        if (operaciones >= 500000) {
            hilos = nooki_tf_procesadores();
            if (hilos > 16) {
                hilos = 16;
            }
            if ((long long)hilos > m) {
                hilos = (int)m;
            }
        }
    }
    if (hilos < 2) {
        nooki_tf_simd_ctx ctx;
        ctx.a = a;
        ctx.b = b;
        ctx.r = r;
        ctx.m = m;
        ctx.k = k;
        ctx.n = n;
        ctx.inicio = 0;
        ctx.fin = m;
        nooki_tf_simd_rango(&ctx);
        return 1;
    }
    nooki_tf_simd_ctx contextos[16];
    const long long bloque = (m + hilos - 1) / hilos;
    for (int i = 0; i < hilos; ++i) {
        contextos[i].a = a;
        contextos[i].b = b;
        contextos[i].r = r;
        contextos[i].m = m;
        contextos[i].k = k;
        contextos[i].n = n;
        contextos[i].inicio = (long long)i * bloque;
        const long long fin = (long long)(i + 1) * bloque;
        contextos[i].fin = fin < m ? fin : m;
    }
    pthread_t identificadores[16];
    int creados = 0;
    int bien = 1;
    for (int i = 0; i < hilos - 1; ++i) {
        if (pthread_create(&identificadores[i], NULL, nooki_tf_simd_hilo, &contextos[i]) != 0) {
            bien = 0;
            break;
        }
        creados += 1;
    }
    if (bien) {
        nooki_tf_simd_rango(&contextos[hilos - 1]);
    }
    for (int i = 0; i < creados; ++i) {
        pthread_join(identificadores[i], NULL);
    }
    return bien;
}

long long nooki_ia_tf_simd(long long activo) {
    const long long anterior = nooki_tf_simd_activo;
    nooki_tf_simd_activo = activo != 0 ? 1 : 0;
    return anterior;
}

/* === BLAS CPU OPCIONAL (v1.57) === */
#if defined(_WIN32)
__declspec(dllimport) void* __stdcall LoadLibraryA(const char* ruta);
__declspec(dllimport) void* __stdcall GetProcAddress(void* modulo, const char* nombre);
__declspec(dllimport) int __stdcall FreeLibrary(void* modulo);
#else
#include <dlfcn.h>
#endif

typedef void (*nooki_tf_cblas_dgemm)(int, int, int, int, int, int, double, const double*, int,
                                     const double*, int, double, double*, int);

static int nooki_tf_blas_activo = 0;
static int nooki_tf_blas_estado = 0; /* 0 sin probar, 1 lista, -1 no */
static void* nooki_tf_blas_biblioteca = NULL;
static void* nooki_tf_blas_dgemm = NULL;

static int nooki_tf_blas_probar(const char* ruta) {
    if (ruta == NULL || ruta[0] == '\0') {
        return 0;
    }
#if defined(_WIN32)
    void* modulo = LoadLibraryA(ruta);
#else
    void* modulo = dlopen(ruta, RTLD_NOW | RTLD_LOCAL);
#endif
    if (modulo == NULL) {
        return 0;
    }
#if defined(_WIN32)
    void* simbolo = (void*)GetProcAddress(modulo, "cblas_dgemm");
#else
    void* simbolo = dlsym(modulo, "cblas_dgemm");
#endif
    if (simbolo == NULL) {
#if defined(_WIN32)
        FreeLibrary(modulo);
#else
        dlclose(modulo);
#endif
        return 0;
    }
    nooki_tf_blas_biblioteca = modulo;
    nooki_tf_blas_dgemm = simbolo;
    return 1;
}

static int nooki_tf_blas_cargar(void) {
    if (nooki_tf_blas_estado != 0) {
        return nooki_tf_blas_estado > 0;
    }
    nooki_tf_blas_estado = -1;
    const char* ruta = getenv("NOOKI_BLAS");
    if (ruta != NULL && ruta[0] != '\0' && nooki_tf_blas_probar(ruta)) {
        nooki_tf_blas_estado = 1;
        return 1;
    }
    static const char* const nombres[] = {
#if defined(_WIN32)
        "libopenblas.dll", "openblas.dll", "libcblas.dll", "cblas.dll", "mkl_rt.dll",
#else
        "libopenblas.so.0", "libopenblas.so", "libcblas.so.3",
        "libcblas.so",      "libblas.so.3",  "libblas.so",
        "libopenblas.dylib", "libcblas.dylib",
#endif
    };
    const int cuantos = (int)(sizeof(nombres) / sizeof(nombres[0]));
    for (int i = 0; i < cuantos; ++i) {
        if (nooki_tf_blas_probar(nombres[i])) {
            nooki_tf_blas_estado = 1;
            return 1;
        }
    }
    return 0;
}

static int nooki_tf_producto_blas(const nooki_tf* a, const nooki_tf* b, nooki_tf* r,
                                  long long m, long long k, long long n, int a_uno, int b_uno) {
    if (!nooki_tf_blas_activo || a_uno || b_uno || a->precision != 64 || b->precision != 64 ||
        r->precision != 64 || m < 1 || k < 1 || n < 1) {
        return 0;
    }
    if (m > 2000000000LL || k > 2000000000LL || n > 2000000000LL) {
        return 0;
    }
    long long operaciones = m * k;
    if (n > 0 && operaciones > 1000000000LL / n) {
        operaciones = 1000000001LL;
    } else {
        operaciones *= n;
    }
    if (operaciones < 250000) {
        return 0;
    }
    if (!nooki_tf_blas_cargar()) {
        return 0;
    }
    nooki_tf_cblas_dgemm dgemm = (nooki_tf_cblas_dgemm)nooki_tf_blas_dgemm;
    if (dgemm == NULL) {
        return 0;
    }
    dgemm(101, 111, 111, (int)m, (int)n, (int)k, 1.0, (const double*)a->datos, (int)k,
          (const double*)b->datos, (int)n, 0.0, (double*)r->datos, (int)n);
    return 1;
}

long long nooki_ia_tf_blas(long long activo) {
    const long long anterior = nooki_tf_blas_activo;
    nooki_tf_blas_activo = activo != 0 ? 1 : 0;
    return anterior;
}

long long nooki_ia_tf_blas_disponible(void) {
    return nooki_tf_blas_cargar() ? 1 : 0;
}

/* === GPU OPCIONAL CON CUBLAS (v1.58) === */
static int nooki_tf_gpu_activo = 0;
#if defined(_WIN32)
__declspec(dllimport) void* __stdcall LoadLibraryA(const char* ruta);
__declspec(dllimport) void* __stdcall GetProcAddress(void* modulo, const char* nombre);
__declspec(dllimport) int __stdcall FreeLibrary(void* modulo);

typedef int (*nooki_tf_cuda_malloc)(void**, size_t);
typedef int (*nooki_tf_cuda_memcpy)(void*, const void*, size_t, int);
typedef int (*nooki_tf_cuda_free)(void*);
typedef int (*nooki_tf_cuda_sync)(void);
typedef int (*nooki_tf_cuda_cuenta)(int*);
typedef int (*nooki_tf_cublas_create)(void**);
typedef int (*nooki_tf_cublas_destroy)(void*);
typedef int (*nooki_tf_cublas_dgemm)(void*, int, int, int, int, int, const double*, const double*,
                                     int, const double*, int, const double*, double*, int);

static int nooki_tf_gpu_estado = 0;
static void* nooki_tf_gpu_cudart = NULL;
static void* nooki_tf_gpu_cublas = NULL;
static nooki_tf_cuda_malloc nooki_tf_gpu_malloc = NULL;
static nooki_tf_cuda_memcpy nooki_tf_gpu_memcpy = NULL;
static nooki_tf_cuda_free nooki_tf_gpu_free = NULL;
static nooki_tf_cuda_sync nooki_tf_gpu_sync = NULL;
static nooki_tf_cuda_cuenta nooki_tf_gpu_cuenta = NULL;
static nooki_tf_cublas_create nooki_tf_gpu_create = NULL;
static nooki_tf_cublas_destroy nooki_tf_gpu_destroy = NULL;
static nooki_tf_cublas_dgemm nooki_tf_gpu_dgemm = NULL;

static int nooki_tf_gpu_simbolo(void* modulo, const char* nombre, void** destino) {
    *destino = (void*)GetProcAddress(modulo, nombre);
    return *destino != NULL;
}

static int nooki_tf_gpu_cargar(void) {
    if (nooki_tf_gpu_estado != 0) {
        return nooki_tf_gpu_estado > 0;
    }
    nooki_tf_gpu_estado = -1;
    const char* rutas_cudart[] = {
        getenv("NOOKI_CUDART"), "cudart64_12.dll", "cudart64_11.dll",
        "cudart64_10.dll",      "cudart64_13.dll",
    };
    const char* rutas_cublas[] = {
        getenv("NOOKI_CUBLAS"), "cublas64_12.dll", "cublas64_11.dll",
        "cublas64_10.dll",      "cublas64_13.dll",
    };
    for (int i = 0; i < 5 && nooki_tf_gpu_cudart == NULL; ++i) {
        if (rutas_cudart[i] != NULL && rutas_cudart[i][0] != '\0') {
            nooki_tf_gpu_cudart = LoadLibraryA(rutas_cudart[i]);
        }
    }
    if (nooki_tf_gpu_cudart == NULL) {
        return 0;
    }
    for (int i = 0; i < 5 && nooki_tf_gpu_cublas == NULL; ++i) {
        if (rutas_cublas[i] != NULL && rutas_cublas[i][0] != '\0') {
            nooki_tf_gpu_cublas = LoadLibraryA(rutas_cublas[i]);
        }
    }
    if (nooki_tf_gpu_cublas == NULL) {
        return 0;
    }
    if (!nooki_tf_gpu_simbolo(nooki_tf_gpu_cudart, "cudaMalloc", (void**)&nooki_tf_gpu_malloc) ||
        !nooki_tf_gpu_simbolo(nooki_tf_gpu_cudart, "cudaMemcpy", (void**)&nooki_tf_gpu_memcpy) ||
        !nooki_tf_gpu_simbolo(nooki_tf_gpu_cudart, "cudaFree", (void**)&nooki_tf_gpu_free) ||
        !nooki_tf_gpu_simbolo(nooki_tf_gpu_cudart, "cudaDeviceSynchronize",
                              (void**)&nooki_tf_gpu_sync) ||
        !nooki_tf_gpu_simbolo(nooki_tf_gpu_cudart, "cudaGetDeviceCount",
                              (void**)&nooki_tf_gpu_cuenta) ||
        !nooki_tf_gpu_simbolo(nooki_tf_gpu_cublas, "cublasCreate_v2",
                              (void**)&nooki_tf_gpu_create) ||
        !nooki_tf_gpu_simbolo(nooki_tf_gpu_cublas, "cublasDestroy_v2",
                              (void**)&nooki_tf_gpu_destroy) ||
        !nooki_tf_gpu_simbolo(nooki_tf_gpu_cublas, "cublasDgemm_v2",
                              (void**)&nooki_tf_gpu_dgemm)) {
        return 0;
    }
    int dispositivos = 0;
    if (nooki_tf_gpu_cuenta(&dispositivos) != 0 || dispositivos <= 0) {
        return 0;
    }
    nooki_tf_gpu_estado = 1;
    return 1;
}
#endif

static int nooki_tf_producto_gpu(const nooki_tf* a, const nooki_tf* b, nooki_tf* r, long long m,
                                 long long k, long long n, int a_uno, int b_uno) {
#if defined(_WIN32)
    if (!nooki_tf_gpu_activo || a_uno || b_uno || a->precision != 64 || b->precision != 64 ||
        r->precision != 64 || m < 1 || k < 1 || n < 1) {
        return 0;
    }
    if (m > 2000000000LL || k > 2000000000LL || n > 2000000000LL) {
        return 0;
    }
    long long operaciones = m * k;
    if (n > 0 && operaciones > 1000000000LL / n) {
        operaciones = 1000000001LL;
    } else {
)nooki"
           R"nooki(        operaciones *= n;
    }
    if (operaciones < 500000) {
        return 0;
    }
    if (!nooki_tf_gpu_cargar()) {
        return 0;
    }
    void* dA = NULL;
    void* dB = NULL;
    void* dC = NULL;
    void* manejador = NULL;
    int bien = 0;
    if (nooki_tf_gpu_malloc(&dA, (size_t)(m * k) * sizeof(double)) == 0 &&
        nooki_tf_gpu_malloc(&dB, (size_t)(k * n) * sizeof(double)) == 0 &&
        nooki_tf_gpu_malloc(&dC, (size_t)(m * n) * sizeof(double)) == 0 &&
        nooki_tf_gpu_memcpy(dA, a->datos, (size_t)(m * k) * sizeof(double), 1) == 0 &&
        nooki_tf_gpu_memcpy(dB, b->datos, (size_t)(k * n) * sizeof(double), 1) == 0 &&
        nooki_tf_gpu_create(&manejador) == 0) {
        const double alfa = 1.0;
        const double beta = 0.0;
        bien = nooki_tf_gpu_dgemm(manejador, 0, 0, (int)n, (int)m, (int)k, &alfa, dB, (int)n, dA,
                                  (int)k, &beta, dC, (int)n) == 0 &&
               nooki_tf_gpu_sync() == 0 &&
               nooki_tf_gpu_memcpy(r->datos, dC, (size_t)(m * n) * sizeof(double), 2) == 0;
    }
    if (manejador != NULL) {
        nooki_tf_gpu_destroy(manejador);
    }
    if (dA != NULL) {
        nooki_tf_gpu_free(dA);
    }
    if (dB != NULL) {
        nooki_tf_gpu_free(dB);
    }
    if (dC != NULL) {
        nooki_tf_gpu_free(dC);
    }
    return bien;
#else
    (void)a;
    (void)b;
    (void)r;
    (void)m;
    (void)k;
    (void)n;
    (void)a_uno;
    (void)b_uno;
    return 0;
#endif
}

long long nooki_ia_tf_gpu(long long activo) {
    const long long anterior = nooki_tf_gpu_activo;
    nooki_tf_gpu_activo = activo != 0 ? 1 : 0;
    return anterior;
}

long long nooki_ia_tf_gpu_disponible(void) {
#if defined(_WIN32)
    return nooki_tf_gpu_cargar() ? 1 : 0;
#else
    return 0;
#endif
}

/* === oneDNN OPCIONAL (v1.59) === */
#if defined(_WIN32)
__declspec(dllimport) void* __stdcall LoadLibraryA(const char* ruta);
__declspec(dllimport) void* __stdcall GetProcAddress(void* modulo, const char* nombre);
__declspec(dllimport) int __stdcall FreeLibrary(void* modulo);
#else
#include <dlfcn.h>
#endif

typedef int (*nooki_tf_dnnl_sgemm)(char, char, long long, long long, long long, float,
                                   const float*, long long, const float*, long long, float,
                                   float*, long long);

static int nooki_tf_onednn_activo = 0;
static int nooki_tf_onednn_estado = 0;
static void* nooki_tf_onednn_biblioteca = NULL;
static void* nooki_tf_onednn_sgemm = NULL;

static int nooki_tf_onednn_probar(const char* ruta) {
    if (ruta == NULL || ruta[0] == '\0') {
        return 0;
    }
#if defined(_WIN32)
    void* modulo = LoadLibraryA(ruta);
#else
    void* modulo = dlopen(ruta, RTLD_NOW | RTLD_LOCAL);
#endif
    if (modulo == NULL) {
        return 0;
    }
#if defined(_WIN32)
    void* simbolo = (void*)GetProcAddress(modulo, "dnnl_sgemm");
#else
    void* simbolo = dlsym(modulo, "dnnl_sgemm");
#endif
    if (simbolo == NULL) {
#if defined(_WIN32)
        FreeLibrary(modulo);
#else
        dlclose(modulo);
#endif
        return 0;
    }
    nooki_tf_onednn_biblioteca = modulo;
    nooki_tf_onednn_sgemm = simbolo;
    return 1;
}

static int nooki_tf_onednn_cargar(void) {
    if (nooki_tf_onednn_estado != 0) {
        return nooki_tf_onednn_estado > 0;
    }
    nooki_tf_onednn_estado = -1;
    const char* ruta = getenv("NOOKI_ONEDNN");
    if (ruta != NULL && ruta[0] != '\0' && nooki_tf_onednn_probar(ruta)) {
        nooki_tf_onednn_estado = 1;
        return 1;
    }
    static const char* const nombres[] = {
#if defined(_WIN32)
        "dnnl.dll", "dnnl_cpu.dll", "mkldnn.dll",
#else
        "libdnnl.so.3", "libdnnl.so.2", "libdnnl.so", "libmkldnn.so.1", "libmkldnn.so",
        "libdnnl.dylib",
#endif
    };
    const int cuantos = (int)(sizeof(nombres) / sizeof(nombres[0]));
    for (int i = 0; i < cuantos; ++i) {
        if (nooki_tf_onednn_probar(nombres[i])) {
            nooki_tf_onednn_estado = 1;
            return 1;
        }
    }
    return 0;
}

static int nooki_tf_producto_onednn(const nooki_tf* a, const nooki_tf* b, nooki_tf* r,
                                    long long m, long long k, long long n, int a_uno, int b_uno) {
    if (!nooki_tf_onednn_activo || a_uno || b_uno || a->precision != 32 ||
        b->precision != 32 || r->precision != 32 || m < 1 || k < 1 || n < 1) {
        return 0;
    }
    if (m > 2000000000LL || k > 2000000000LL || n > 2000000000LL) {
        return 0;
    }
    long long operaciones = m * k;
    if (n > 0 && operaciones > 1000000000LL / n) {
        operaciones = 1000000001LL;
    } else {
        operaciones *= n;
    }
    if (operaciones < 250000) {
        return 0;
    }
    if (!nooki_tf_onednn_cargar()) {
        return 0;
    }
    nooki_tf_dnnl_sgemm sgemm = (nooki_tf_dnnl_sgemm)nooki_tf_onednn_sgemm;
    if (sgemm == NULL) {
        return 0;
    }
    return sgemm('N', 'N', m, n, k, 1.0f, (const float*)a->datos, k, (const float*)b->datos, n,
                 0.0f, (float*)r->datos, n) == 0;
}

long long nooki_ia_tf_onednn(long long activo) {
    const long long anterior = nooki_tf_onednn_activo;
    nooki_tf_onednn_activo = activo != 0 ? 1 : 0;
    return anterior;
}

long long nooki_ia_tf_onednn_disponible(void) {
    return nooki_tf_onednn_cargar() ? 1 : 0;
}

long long nooki_ia_tf_producto(long long ha, long long hb) {
    nooki_tf* a = nooki_tf_de(ha);
    nooki_tf* b = nooki_tf_de(hb);
    if (a == NULL || b == NULL || a->rango == 0 || b->rango == 0) {
        return 0;
    }
    long long ea[NOOKI_TF_MAX_RANGO];
    long long eb[NOOKI_TF_MAX_RANGO];
    const int ra = a->rango;
    const int rb = b->rango;
    const int a_uno = (ra == 1);
    const int b_uno = (rb == 1);
    int rae;
    int rbe;
    long long m;
    long long k;
    long long n;
    if (a_uno) {
        ea[0] = 1;
        ea[1] = a->forma[0];
        rae = 2;
        m = 1;
        k = a->forma[0];
    } else {
        if (ra > NOOKI_TF_MAX_RANGO) {
            return 0;
        }
        for (int i = 0; i < ra; ++i) {
            ea[i] = a->forma[i];
        }
        rae = ra;
        m = ea[rae - 2];
        k = ea[rae - 1];
    }
    if (b_uno) {
        if (b->forma[0] != k) {
            return 0;
        }
        eb[0] = b->forma[0];
        eb[1] = 1;
        rbe = 2;
        n = 1;
    } else {
        if (rb > NOOKI_TF_MAX_RANGO) {
            return 0;
        }
        for (int i = 0; i < rb; ++i) {
            eb[i] = b->forma[i];
        }
        rbe = rb;
        if (eb[rbe - 2] != k) {
            return 0;
        }
        n = eb[rbe - 1];
    }
    const int ba = rae - 2;
    const int bb = rbe - 2;
    const int ob = ba > bb ? ba : bb;
    if (ob > NOOKI_TF_MAX_RANGO) {
        return 0;
    }
    long long lote[NOOKI_TF_MAX_RANGO];
    for (int d = 0; d < ob; ++d) {
        const int ia = d - (ob - ba);
        const int ib = d - (ob - bb);
        const long long da = ia >= 0 ? ea[ia] : 1;
        const long long db = ib >= 0 ? eb[ib] : 1;
        if (da == db) {
            lote[d] = da;
        } else if (da == 1) {
            lote[d] = db;
        } else if (db == 1) {
            lote[d] = da;
        } else {
            return 0;
        }
    }
    long long total_lote = 1;
    for (int d = 0; d < ob; ++d) {
        if (lote[d] > NOOKI_TF_MAX_TOTAL / total_lote) {
            return 0;
        }
        total_lote *= lote[d];
    }
    long long forma[NOOKI_TF_MAX_RANGO];
    int rango = 0;
    for (int d = 0; d < ob; ++d) {
        forma[rango++] = lote[d];
    }
    if (!a_uno) {
        forma[rango++] = m;
    }
    if (!b_uno) {
        forma[rango++] = n;
    }
    if (rango > NOOKI_TF_MAX_RANGO) {
        return 0;
    }
    const long long precision = (a->precision == 64 || b->precision == 64) ? 64 : 32;
    const long long h = nooki_tf_crear(forma, rango, precision, 0.0);
    if (h == 0) {
        return 0;
    }
    nooki_tf* r = nooki_tf_de(h);
    if (total_lote == 1 &&
        nooki_tf_producto_gpu(a, b, r, m, k, n, a_uno, b_uno)) {
        return h;
    }
    if (total_lote == 1 &&
        nooki_tf_producto_blas(a, b, r, m, k, n, a_uno, b_uno)) {
        return h;
    }
    if (total_lote == 1 &&
        nooki_tf_producto_onednn(a, b, r, m, k, n, a_uno, b_uno)) {
        return h;
    }
    if (total_lote == 1 &&
        nooki_tf_producto_simd(a, b, r, m, k, n, a_uno, b_uno)) {
        return h;
    }
    if (total_lote == 1 &&
        nooki_tf_producto_paralelo(a, b, r, m, k, n, a_uno, b_uno)) {
        return h;
    }
    const long long por_lote = (a_uno ? 1 : m) * (b_uno ? 1 : n);
    long long coords[NOOKI_TF_MAX_RANGO];
    for (long long bi = 0; bi < total_lote; ++bi) {
        long long resto = bi;
        for (int kk = ob - 1; kk >= 0; --kk) {
            coords[kk] = resto % lote[kk];
            resto /= lote[kk];
        }
        long long lote_a = 0;
        for (int d = 0; d < ba; ++d) {
            const long long c = (ea[d] == 1) ? 0 : coords[ob - ba + d];
            lote_a = lote_a * ea[d] + c;
        }
        long long lote_b = 0;
        for (int d = 0; d < bb; ++d) {
            const long long c = (eb[d] == 1) ? 0 : coords[ob - bb + d];
            lote_b = lote_b * eb[d] + c;
        }
        const long long base_a = lote_a * (m * k);
        const long long base_b = lote_b * (k * n);
        for (long long i = 0; i < m; ++i) {
            for (long long j = 0; j < n; ++j) {
                double suma = 0.0;
                for (long long p = 0; p < k; ++p) {
                    suma += nooki_tf_leer(a, base_a + i * k + p) *
                            nooki_tf_leer(b, base_b + p * n + j);
                }
                long long local;
                if (a_uno && b_uno) {
                    local = 0;
                } else if (a_uno) {
                    local = j;
                } else if (b_uno) {
                    local = i;
                } else {
                    local = i * n + j;
)nooki"
           R"nooki(                }
                nooki_tf_escribir(r, bi * por_lote + local, suma);
            }
        }
    }
    return h;
}
/* === AUTOGRAD SOBRE TENSORES (v1.38) === */

enum {
    NOOKI_AG_HOJA = 0,
    NOOKI_AG_SUMA = 1,
    NOOKI_AG_RESTA = 2,
    NOOKI_AG_MULTIPLICACION = 3,
    NOOKI_AG_DIVISION = 4,
    NOOKI_AG_PRODUCTO = 5,
    NOOKI_AG_RELU = 6,
    NOOKI_AG_SIGMOIDE = 7,
    NOOKI_AG_TANH = 8,
    NOOKI_AG_SOFTMAX = 9,
    NOOKI_AG_ESCALAR = 10,
    NOOKI_AG_SUMAR_ESCALAR = 11,
    NOOKI_AG_SUMA_TOTAL = 12,
    NOOKI_AG_MEDIA = 13,
    NOOKI_AG_SUMA_EJE = 14,
    NOOKI_AG_MEDIA_EJE = 15,
    NOOKI_AG_MAXIMO_EJE = 16,
    NOOKI_AG_MINIMO_EJE = 17,
    NOOKI_AG_REFORMAR = 18,
    NOOKI_AG_TRANSPUESTA = 19,
    NOOKI_AG_PRECISION = 20,
    NOOKI_AG_MAXIMO_TOTAL = 21,
    NOOKI_AG_MINIMO_TOTAL = 22,
    NOOKI_AG_REBANAR = 23,
    NOOKI_AG_TOMAR = 24,
    NOOKI_AG_CONCATENAR = 25,
    NOOKI_AG_REUNIR = 26,
    NOOKI_AG_IM2COL = 27,
    NOOKI_AG_TRANSPUESTA_ULTIMOS = 28,
    NOOKI_AG_LOG = 29
};

typedef struct nooki_ag_nodo {
    long long valor;
    long long grad;
    int operacion;
    double factor;
    long long eje;
    long long extra[6];
    struct nooki_ag_nodo* izquierda;
    struct nooki_ag_nodo* derecha;
    struct nooki_ag_nodo* siguiente_global;
    int visitado;
} nooki_ag_nodo;

static nooki_ag_nodo* nooki_ag_todos = NULL;

static nooki_ag_nodo* nooki_ag_de(long long manejador) {
    if (manejador <= 0) {
        return NULL;
    }
    return (nooki_ag_nodo*)(intptr_t)manejador;
}

static long long nooki_ag_manejador(nooki_ag_nodo* nodo) {
    return (long long)(intptr_t)nodo;
}

static nooki_ag_nodo* nooki_ag_crear(long long valor, int operacion,
                                     nooki_ag_nodo* izquierda, nooki_ag_nodo* derecha,
                                     double factor, long long eje) {
    if (valor == 0) {
        return NULL;
    }
    nooki_ag_nodo* nodo = (nooki_ag_nodo*)malloc(sizeof(nooki_ag_nodo));
    if (nodo == NULL) {
        nooki_ia_tf_liberar(valor);
        return NULL;
    }
    nodo->valor = valor;
    nodo->grad = 0;
    nodo->operacion = operacion;
    nodo->factor = factor;
    nodo->eje = eje;
    for (int i = 0; i < 6; ++i) {
        nodo->extra[i] = 0;
    }
    nodo->izquierda = izquierda;
    nodo->derecha = derecha;
    nodo->siguiente_global = nooki_ag_todos;
    nodo->visitado = 0;
    nooki_ag_todos = nodo;
    return nodo;
}

static long long nooki_ag_copiar_tensor(long long h) {
    nooki_tf* t = nooki_tf_de(h);
    if (t == NULL) {
        return 0;
    }
    const long long r = nooki_tf_crear(t->forma, t->rango, t->precision, 0.0);
    nooki_tf* tr = nooki_tf_de(r);
    if (tr == NULL) {
        return 0;
    }
    for (long long i = 0; i < t->total; ++i) {
        nooki_tf_escribir(tr, i, nooki_tf_leer(t, i));
    }
    return r;
}

/* Reduce un gradiente a la forma y precision del valor de un padre. Toma
 * posesion de `g` y devuelve un tensor nuevo (o el mismo `g` si ya cuadra). */
static long long nooki_ag_reducir_a(long long g, const nooki_tf* objetivo) {
    nooki_tf* tg = nooki_tf_de(g);
    if (tg == NULL || objetivo == NULL || tg->rango < objetivo->rango) {
        if (g != 0) {
            nooki_ia_tf_liberar(g);
        }
        return 0;
    }
    const int desplazamiento = tg->rango - objetivo->rango;
    int iguales = (tg->rango == objetivo->rango && tg->precision == objetivo->precision);
    for (int k = 0; k < objetivo->rango; ++k) {
        const long long gd = tg->forma[desplazamiento + k];
        const long long od = objetivo->forma[k];
        if (od != gd && od != 1) {
            nooki_ia_tf_liberar(g);
            return 0;
        }
        if (iguales && od != gd) {
            iguales = 0;
        }
    }
    if (iguales) {
        return g;
    }
    const long long r =
        nooki_tf_crear(objetivo->forma, objetivo->rango, objetivo->precision, 0.0);
    nooki_tf* tr = nooki_tf_de(r);
    if (tr == NULL) {
        nooki_ia_tf_liberar(g);
        return 0;
    }
    long long coords[NOOKI_TF_MAX_RANGO];
    for (long long i = 0; i < tg->total; ++i) {
        long long resto = i;
        for (int k = tg->rango - 1; k >= 0; --k) {
            coords[k] = resto % tg->forma[k];
            resto /= tg->forma[k];
        }
        long long out = 0;
        for (int k = 0; k < objetivo->rango; ++k) {
            const long long c = (objetivo->forma[k] == 1) ? 0 : coords[desplazamiento + k];
            out = out * objetivo->forma[k] + c;
        }
        nooki_tf_escribir(tr, out, nooki_tf_leer(tr, out) + nooki_tf_leer(tg, i));
    }
    nooki_ia_tf_liberar(g);
    return r;
}

/* Suma una contribucion al gradiente de un padre; toma posesion de `g`. */
static void nooki_ag_sumar(nooki_ag_nodo* padre, long long g) {
    if (padre == NULL) {
        if (g != 0) {
            nooki_ia_tf_liberar(g);
        }
        return;
    }
    nooki_tf* tv = nooki_tf_de(padre->valor);
    if (tv == NULL) {
        if (g != 0) {
            nooki_ia_tf_liberar(g);
        }
        return;
    }
    const long long reducido = nooki_ag_reducir_a(g, tv);
    if (reducido == 0) {
        return;
    }
    if (padre->grad == 0) {
        padre->grad = reducido;
        return;
    }
    const long long suma = nooki_ia_tf_suma(padre->grad, reducido);
    nooki_ia_tf_liberar(padre->grad);
    nooki_ia_tf_liberar(reducido);
    padre->grad = suma;
}

static long long nooki_ag_lleno_como(const nooki_tf* t, double valor) {
    if (t == NULL) {
        return 0;
    }
    return nooki_tf_crear(t->forma, t->rango, t->precision, valor);
}

long long nooki_ia_ag_hoja(long long manejador) {
    if (nooki_tf_de(manejador) == NULL) {
        return 0;
    }
    const long long copia = nooki_ag_copiar_tensor(manejador);
    if (copia == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(copia, NOOKI_AG_HOJA, NULL, NULL, 0.0, 0);
    return nodo == NULL ? 0 : nooki_ag_manejador(nodo);
}

long long nooki_ia_ag_fijar(long long manejador, long long tensor) {
    nooki_ag_nodo* nodo = nooki_ag_de(manejador);
    if (nodo == NULL || nodo->operacion != NOOKI_AG_HOJA || nooki_tf_de(tensor) == NULL) {
        return 0;
    }
    const long long copia = nooki_ag_copiar_tensor(tensor);
    if (copia == 0) {
        return 0;
    }
    nooki_ia_tf_liberar(nodo->valor);
    if (nodo->grad != 0) {
        nooki_ia_tf_liberar(nodo->grad);
        nodo->grad = 0;
    }
    nodo->valor = copia;
    return 1;
}

long long nooki_ia_ag_valor(long long manejador) {
    nooki_ag_nodo* nodo = nooki_ag_de(manejador);
    return nodo == NULL ? 0 : nooki_ag_copiar_tensor(nodo->valor);
}

long long nooki_ia_ag_gradiente(long long manejador) {
    nooki_ag_nodo* nodo = nooki_ag_de(manejador);
    if (nodo == NULL || nodo->grad == 0) {
        return 0;
    }
    return nooki_ag_copiar_tensor(nodo->grad);
}

double nooki_ia_ag_valor_escalar(long long manejador) {
    nooki_ag_nodo* nodo = nooki_ag_de(manejador);
    nooki_tf* t = nodo == NULL ? NULL : nooki_tf_de(nodo->valor);
    if (t == NULL || t->total != 1) {
        return 0.0;
    }
    return nooki_tf_leer(t, 0);
}

long long nooki_ia_ag_es_hoja(long long manejador) {
    nooki_ag_nodo* nodo = nooki_ag_de(manejador);
    return nodo != NULL && nodo->operacion == NOOKI_AG_HOJA ? 1 : 0;
}

long long nooki_ia_ag_marca(void) {
    return (long long)(intptr_t)nooki_ag_todos;
}

void nooki_ia_ag_soltar_hasta(long long marca) {
    nooki_ag_nodo* limite = (nooki_ag_nodo*)(intptr_t)marca;
    while (nooki_ag_todos != NULL && nooki_ag_todos != limite) {
        nooki_ag_nodo* siguiente = nooki_ag_todos->siguiente_global;
        nooki_ia_tf_liberar(nooki_ag_todos->valor);
        if (nooki_ag_todos->grad != 0) {
            nooki_ia_tf_liberar(nooki_ag_todos->grad);
        }
        free(nooki_ag_todos);
        nooki_ag_todos = siguiente;
    }
}

void nooki_ia_ag_liberar(long long manejador) {
    (void)manejador;
    nooki_ia_ag_soltar_hasta(0);
}
static long long nooki_ag_binario(long long ha, long long hb, int operacion) {
    nooki_ag_nodo* a = nooki_ag_de(ha);
    nooki_ag_nodo* b = nooki_ag_de(hb);
    if (a == NULL || b == NULL) {
        return 0;
    }
    long long v = 0;
    if (operacion == NOOKI_AG_SUMA) {
        v = nooki_ia_tf_suma(a->valor, b->valor);
    } else if (operacion == NOOKI_AG_RESTA) {
        v = nooki_ia_tf_resta(a->valor, b->valor);
    } else if (operacion == NOOKI_AG_MULTIPLICACION) {
        v = nooki_ia_tf_multiplicacion(a->valor, b->valor);
    } else if (operacion == NOOKI_AG_DIVISION) {
        v = nooki_ia_tf_division(a->valor, b->valor);
    } else if (operacion == NOOKI_AG_PRODUCTO) {
        v = nooki_ia_tf_producto(a->valor, b->valor);
    }
    if (v == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(v, operacion, a, b, 0.0, 0);
    return nodo == NULL ? 0 : nooki_ag_manejador(nodo);
}

static long long nooki_ag_unario(long long h, int operacion) {
    nooki_ag_nodo* a = nooki_ag_de(h);
    if (a == NULL) {
        return 0;
    }
    long long v = 0;
    if (operacion == NOOKI_AG_RELU) {
        v = nooki_ia_tf_relu(a->valor);
    } else if (operacion == NOOKI_AG_SIGMOIDE) {
        v = nooki_ia_tf_sigmoide(a->valor);
    } else if (operacion == NOOKI_AG_TANH) {
        v = nooki_ia_tf_tanh(a->valor);
    } else if (operacion == NOOKI_AG_SOFTMAX) {
        v = nooki_ia_tf_softmax(a->valor);
    } else if (operacion == NOOKI_AG_TRANSPUESTA) {
        v = nooki_ia_tf_transpuesta(a->valor);
    }
    if (v == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(v, operacion, a, NULL, 0.0, 0);
    return nodo == NULL ? 0 : nooki_ag_manejador(nodo);
}

long long nooki_ia_ag_suma(long long a, long long b) {
    return nooki_ag_binario(a, b, NOOKI_AG_SUMA);
}

long long nooki_ia_ag_resta(long long a, long long b) {
    return nooki_ag_binario(a, b, NOOKI_AG_RESTA);
}

)nooki"
           R"nooki(long long nooki_ia_ag_multiplicacion(long long a, long long b) {
    return nooki_ag_binario(a, b, NOOKI_AG_MULTIPLICACION);
}

long long nooki_ia_ag_division(long long a, long long b) {
    return nooki_ag_binario(a, b, NOOKI_AG_DIVISION);
}

long long nooki_ia_ag_producto(long long a, long long b) {
    return nooki_ag_binario(a, b, NOOKI_AG_PRODUCTO);
}

long long nooki_ia_ag_relu(long long a) {
    return nooki_ag_unario(a, NOOKI_AG_RELU);
}

long long nooki_ia_ag_sigmoide(long long a) {
    return nooki_ag_unario(a, NOOKI_AG_SIGMOIDE);
}

long long nooki_ia_ag_tanh(long long a) {
    return nooki_ag_unario(a, NOOKI_AG_TANH);
}

long long nooki_ia_ag_softmax(long long a) {
    return nooki_ag_unario(a, NOOKI_AG_SOFTMAX);
}

long long nooki_ia_ag_transpuesta(long long a) {
    return nooki_ag_unario(a, NOOKI_AG_TRANSPUESTA);
}

static long long nooki_ag_con_factor(long long h, double factor, int operacion) {
    nooki_ag_nodo* a = nooki_ag_de(h);
    if (a == NULL) {
        return 0;
    }
    long long v = 0;
    if (operacion == NOOKI_AG_ESCALAR) {
        v = nooki_ia_tf_escalar(a->valor, factor);
    } else {
        v = nooki_ia_tf_sumar_escalar(a->valor, factor);
    }
    if (v == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(v, operacion, a, NULL, factor, 0);
    return nodo == NULL ? 0 : nooki_ag_manejador(nodo);
}

long long nooki_ia_ag_escalar(long long a, double factor) {
    return nooki_ag_con_factor(a, factor, NOOKI_AG_ESCALAR);
}

long long nooki_ia_ag_sumar_escalar(long long a, double factor) {
    return nooki_ag_con_factor(a, factor, NOOKI_AG_SUMAR_ESCALAR);
}

static long long nooki_ag_escalar_reduccion(long long h, int operacion) {
    nooki_ag_nodo* a = nooki_ag_de(h);
    if (a == NULL) {
        return 0;
    }
    const double valor = operacion == NOOKI_AG_SUMA_TOTAL
                             ? nooki_ia_tf_suma_total(a->valor)
                             : nooki_ia_tf_media(a->valor);
    const long long v = nooki_tf_crear(NULL, 0, 64, valor);
    if (v == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(v, operacion, a, NULL, 0.0, 0);
    return nodo == NULL ? 0 : nooki_ag_manejador(nodo);
}

long long nooki_ia_ag_suma_total(long long a) {
    return nooki_ag_escalar_reduccion(a, NOOKI_AG_SUMA_TOTAL);
}

long long nooki_ia_ag_media(long long a) {
    return nooki_ag_escalar_reduccion(a, NOOKI_AG_MEDIA);
}

static long long nooki_ag_extremo_global(long long h, int operacion) {
    nooki_ag_nodo* a = nooki_ag_de(h);
    if (a == NULL) {
        return 0;
    }
    const double valor = operacion == NOOKI_AG_MAXIMO_TOTAL
                             ? nooki_ia_tf_maximo(a->valor)
                             : nooki_ia_tf_minimo(a->valor);
    const long long v = nooki_tf_crear(NULL, 0, 64, valor);
    if (v == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(v, operacion, a, NULL, 0.0, 0);
    return nodo == NULL ? 0 : nooki_ag_manejador(nodo);
}

long long nooki_ia_ag_maximo(long long a) {
    return nooki_ag_extremo_global(a, NOOKI_AG_MAXIMO_TOTAL);
}

long long nooki_ia_ag_minimo(long long a) {
    return nooki_ag_extremo_global(a, NOOKI_AG_MINIMO_TOTAL);
}

static long long nooki_ag_reduccion_eje(long long h, long long eje, int operacion) {
    nooki_ag_nodo* a = nooki_ag_de(h);
    if (a == NULL) {
        return 0;
    }
    long long v = 0;
    if (operacion == NOOKI_AG_SUMA_EJE) {
        v = nooki_ia_tf_suma_eje(a->valor, eje);
    } else if (operacion == NOOKI_AG_MEDIA_EJE) {
        v = nooki_ia_tf_media_eje(a->valor, eje);
    } else if (operacion == NOOKI_AG_MAXIMO_EJE) {
        v = nooki_ia_tf_maximo_eje(a->valor, eje);
    } else {
        v = nooki_ia_tf_minimo_eje(a->valor, eje);
    }
    if (v == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(v, operacion, a, NULL, 0.0, eje);
    return nodo == NULL ? 0 : nooki_ag_manejador(nodo);
}

long long nooki_ia_ag_suma_eje(long long a, long long eje) {
    return nooki_ag_reduccion_eje(a, eje, NOOKI_AG_SUMA_EJE);
}

long long nooki_ia_ag_media_eje(long long a, long long eje) {
    return nooki_ag_reduccion_eje(a, eje, NOOKI_AG_MEDIA_EJE);
}

long long nooki_ia_ag_maximo_eje(long long a, long long eje) {
    return nooki_ag_reduccion_eje(a, eje, NOOKI_AG_MAXIMO_EJE);
}

long long nooki_ia_ag_minimo_eje(long long a, long long eje) {
    return nooki_ag_reduccion_eje(a, eje, NOOKI_AG_MINIMO_EJE);
}

long long nooki_ia_ag_reformar(long long a, const nooki_vector_entero* forma) {
    nooki_ag_nodo* na = nooki_ag_de(a);
    if (na == NULL || forma == NULL) {
        return 0;
    }
    const long long v = nooki_ia_tf_reformar(na->valor, forma);
    if (v == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(v, NOOKI_AG_REFORMAR, na, NULL, 0.0, 0);
    return nodo == NULL ? 0 : nooki_ag_manejador(nodo);
}

long long nooki_ia_ag_a_precision(long long a, long long precision) {
    nooki_ag_nodo* na = nooki_ag_de(a);
    if (na == NULL) {
        return 0;
    }
    const long long v = nooki_ia_tf_a_precision(na->valor, precision);
    if (v == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(v, NOOKI_AG_PRECISION, na, NULL, 0.0, 0);
    return nodo == NULL ? 0 : nooki_ag_manejador(nodo);
}
typedef struct {
    nooki_ag_nodo** datos;
    int cuantos;
    int capacidad;
} nooki_ag_pila;

static void nooki_ag_empujar(nooki_ag_pila* pila, nooki_ag_nodo* nodo) {
    if (pila->cuantos >= pila->capacidad) {
        const int nueva = pila->capacidad == 0 ? 16 : pila->capacidad * 2;
        nooki_ag_nodo** datos = (nooki_ag_nodo**)realloc(
            pila->datos, (size_t)nueva * sizeof(nooki_ag_nodo*));
        if (datos == NULL) {
            return;
        }
        pila->datos = datos;
        pila->capacidad = nueva;
    }
    pila->datos[pila->cuantos++] = nodo;
}

static void nooki_ag_orden(nooki_ag_nodo* nodo, nooki_ag_pila* pila) {
    if (nodo == NULL || nodo->visitado) {
        return;
    }
    nodo->visitado = 1;
    if (nodo->izquierda != NULL) {
        nooki_ag_orden(nodo->izquierda, pila);
    }
    if (nodo->derecha != NULL) {
        nooki_ag_orden(nodo->derecha, pila);
    }
    nooki_ag_empujar(pila, nodo);
}

static void nooki_ag_limpiar_gradientes(void) {
    for (nooki_ag_nodo* nodo = nooki_ag_todos; nodo != NULL;
         nodo = nodo->siguiente_global) {
        if (nodo->grad != 0) {
            nooki_ia_tf_liberar(nodo->grad);
            nodo->grad = 0;
        }
        nodo->visitado = 0;
    }
}

static long long nooki_ag_retro_relu(nooki_ag_nodo* nodo, long long g) {
    nooki_tf* x = nooki_tf_de(nodo->izquierda->valor);
    nooki_tf* tg = nooki_tf_de(g);
    if (x == NULL || tg == NULL || x->total != tg->total) {
        return 0;
    }
    const long long h = nooki_tf_crear(x->forma, x->rango, x->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    for (long long i = 0; i < x->total; ++i) {
        const double xv = nooki_tf_leer(x, i);
        const double gv = nooki_tf_leer(tg, i);
        nooki_tf_escribir(r, i, xv > 0.0 ? gv : 0.0);
    }
    return h;
}

static long long nooki_ag_retro_sigmoide(nooki_ag_nodo* nodo, long long g) {
    nooki_tf* y = nooki_tf_de(nodo->valor);
    nooki_tf* tg = nooki_tf_de(g);
    if (y == NULL || tg == NULL || y->total != tg->total) {
        return 0;
    }
    const long long h = nooki_tf_crear(y->forma, y->rango, y->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    for (long long i = 0; i < y->total; ++i) {
        const double yv = nooki_tf_leer(y, i);
        nooki_tf_escribir(r, i, nooki_tf_leer(tg, i) * yv * (1.0 - yv));
    }
    return h;
}

static long long nooki_ag_retro_tanh(nooki_ag_nodo* nodo, long long g) {
    nooki_tf* y = nooki_tf_de(nodo->valor);
    nooki_tf* tg = nooki_tf_de(g);
    if (y == NULL || tg == NULL || y->total != tg->total) {
        return 0;
    }
    const long long h = nooki_tf_crear(y->forma, y->rango, y->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    for (long long i = 0; i < y->total; ++i) {
        const double yv = nooki_tf_leer(y, i);
        nooki_tf_escribir(r, i, nooki_tf_leer(tg, i) * (1.0 - yv * yv));
    }
    return h;
}

static long long nooki_ag_retro_softmax(nooki_ag_nodo* nodo, long long g) {
    nooki_tf* y = nooki_tf_de(nodo->valor);
    nooki_tf* tg = nooki_tf_de(g);
    if (y == NULL || tg == NULL || y->rango == 0 || y->total != tg->total) {
        return 0;
    }
    const long long n = y->forma[y->rango - 1];
    const long long trozos = y->total / n;
    const long long h = nooki_tf_crear(y->forma, y->rango, y->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    for (long long s = 0; s < trozos; ++s) {
        const long long base = s * n;
        double suma = 0.0;
        for (long long j = 0; j < n; ++j) {
            suma += nooki_tf_leer(tg, base + j) * nooki_tf_leer(y, base + j);
        }
        for (long long j = 0; j < n; ++j) {
            const double yv = nooki_tf_leer(y, base + j);
            nooki_tf_escribir(r, base + j, yv * (nooki_tf_leer(tg, base + j) - suma));
        }
    }
    return h;
}

static long long nooki_ag_retro_eje(const nooki_tf* padre, long long g, long long eje,
                                    int modo) {
    if (padre == NULL || padre->rango == 0) {
        return 0;
    }
    long long axis = eje;
    if (axis < 0) {
        axis += padre->rango;
    }
    if (axis < 0 || axis >= padre->rango) {
        return 0;
    }
    nooki_tf* tg = nooki_tf_de(g);
    if (tg == NULL) {
        return 0;
    }
    const int rango = padre->rango;
    const long long dim = padre->forma[axis];
    long long forma[NOOKI_TF_MAX_RANGO];
    int fuera_rango = 0;
    for (int i = 0; i < rango; ++i) {
        if (i != (int)axis) {
)nooki"
           R"nooki(            forma[fuera_rango++] = padre->forma[i];
        }
    }
    const long long total = padre->total / dim;
    const long long h = nooki_tf_crear(padre->forma, rango, padre->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    long long coords[NOOKI_TF_MAX_RANGO];
    if (modo == 0 || modo == 1) {
        const double escala = modo == 1 ? 1.0 / (double)dim : 1.0;
        for (long long i = 0; i < padre->total; ++i) {
            long long resto = i;
            for (int k = rango - 1; k >= 0; --k) {
                coords[k] = resto % padre->forma[k];
                resto /= padre->forma[k];
            }
            long long out = 0;
            for (int k = 0; k < rango; ++k) {
                if (k == (int)axis) {
                    continue;
                }
                out = out * padre->forma[k] + coords[k];
            }
            nooki_tf_escribir(r, i, nooki_tf_leer(tg, out) * escala);
        }
        return h;
    }
    long long stride = 1;
    for (int i = (int)axis + 1; i < rango; ++i) {
        stride *= padre->forma[i];
    }
    for (long long out = 0; out < total; ++out) {
        long long resto = out;
        for (int k = fuera_rango - 1; k >= 0; --k) {
            coords[k] = resto % forma[k];
            resto /= forma[k];
        }
        long long base = 0;
        int oi = 0;
        for (int d = 0; d < rango; ++d) {
            base *= padre->forma[d];
            if (d != (int)axis) {
                base += coords[oi++];
            }
        }
        long long mejor = 0;
        double mejor_valor = nooki_tf_leer(padre, base);
        for (long long k = 1; k < dim; ++k) {
            const double v = nooki_tf_leer(padre, base + k * stride);
            if (modo == 2 ? v > mejor_valor : v < mejor_valor) {
                mejor = k;
                mejor_valor = v;
            }
        }
        nooki_tf_escribir(r, base + mejor * stride, nooki_tf_leer(tg, out));
    }
    return h;
}

static long long nooki_ag_retro_reformar(const nooki_tf* padre, long long g) {
    nooki_tf* tg = nooki_tf_de(g);
    if (padre == NULL || tg == NULL || padre->total != tg->total) {
        return 0;
    }
    const long long h = nooki_tf_crear(padre->forma, padre->rango, padre->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    for (long long i = 0; i < tg->total; ++i) {
        nooki_tf_escribir(r, i, nooki_tf_leer(tg, i));
    }
    return h;
}

static void nooki_ag_retro_producto(nooki_ag_nodo* nodo, long long gh) {
    nooki_ag_nodo* na = nodo->izquierda;
    nooki_ag_nodo* nb = nodo->derecha;
    nooki_tf* A = na == NULL ? NULL : nooki_tf_de(na->valor);
    nooki_tf* B = nb == NULL ? NULL : nooki_tf_de(nb->valor);
    nooki_tf* G = nooki_tf_de(gh);
    if (A == NULL || B == NULL || G == NULL || A->rango == 0 || B->rango == 0) {
        return;
    }
    const int a_uno = (A->rango == 1);
    const int b_uno = (B->rango == 1);
    long long ea[NOOKI_TF_MAX_RANGO];
    long long eb[NOOKI_TF_MAX_RANGO];
    int rae;
    int rbe;
    long long m;
    long long k;
    long long n;
    if (a_uno) {
        ea[0] = 1;
        ea[1] = A->forma[0];
        rae = 2;
        m = 1;
        k = A->forma[0];
    } else {
        if (A->rango > NOOKI_TF_MAX_RANGO) {
            return;
        }
        for (int i = 0; i < A->rango; ++i) {
            ea[i] = A->forma[i];
        }
        rae = A->rango;
        m = ea[rae - 2];
        k = ea[rae - 1];
    }
    if (b_uno) {
        if (B->forma[0] != k) {
            return;
        }
        eb[0] = B->forma[0];
        eb[1] = 1;
        rbe = 2;
        n = 1;
    } else {
        if (B->rango > NOOKI_TF_MAX_RANGO) {
            return;
        }
        for (int i = 0; i < B->rango; ++i) {
            eb[i] = B->forma[i];
        }
        rbe = B->rango;
        if (eb[rbe - 2] != k) {
            return;
        }
        n = eb[rbe - 1];
    }
    const int ba = rae - 2;
    const int bb = rbe - 2;
    const int extras = (a_uno ? 0 : 1) + (b_uno ? 0 : 1);
    const int ob = G->rango - extras;
    if (ob < 0 || ob < ba || ob < bb) {
        return;
    }
    long long lote[NOOKI_TF_MAX_RANGO];
    long long total_lote = 1;
    for (int d = 0; d < ob; ++d) {
        lote[d] = G->forma[d];
        if (lote[d] <= 0 || lote[d] > NOOKI_TF_MAX_TOTAL / total_lote) {
            return;
        }
        total_lote *= lote[d];
    }
    const long long por_lote = (a_uno ? 1 : m) * (b_uno ? 1 : n);
    if (G->total != total_lote * por_lote) {
        return;
    }
    long long forma_a[NOOKI_TF_MAX_RANGO];
    long long forma_b[NOOKI_TF_MAX_RANGO];
    int ra = ob;
    int rb = ob;
    for (int d = 0; d < ob; ++d) {
        forma_a[d] = lote[d];
        forma_b[d] = lote[d];
    }
    if (a_uno) {
        forma_a[ra++] = k;
    } else {
        forma_a[ra++] = m;
        forma_a[ra++] = k;
    }
    if (b_uno) {
        forma_b[rb++] = k;
    } else {
        forma_b[rb++] = k;
        forma_b[rb++] = n;
    }
    if (ra > NOOKI_TF_MAX_RANGO || rb > NOOKI_TF_MAX_RANGO) {
        return;
    }
    const long long ha = nooki_tf_crear(forma_a, ra, G->precision, 0.0);
    const long long hb = nooki_tf_crear(forma_b, rb, G->precision, 0.0);
    if (ha == 0 || hb == 0) {
        if (ha != 0) {
            nooki_ia_tf_liberar(ha);
        }
        if (hb != 0) {
            nooki_ia_tf_liberar(hb);
        }
        return;
    }
    nooki_tf* gA = nooki_tf_de(ha);
    nooki_tf* gB = nooki_tf_de(hb);
    long long coords[NOOKI_TF_MAX_RANGO];
    for (long long bi = 0; bi < total_lote; ++bi) {
        long long resto = bi;
        for (int d = ob - 1; d >= 0; --d) {
            coords[d] = resto % lote[d];
            resto /= lote[d];
        }
        long long lote_a = 0;
        for (int d = 0; d < ba; ++d) {
            const long long c = (ea[d] == 1) ? 0 : coords[ob - ba + d];
            lote_a = lote_a * ea[d] + c;
        }
        long long lote_b = 0;
        for (int d = 0; d < bb; ++d) {
            const long long c = (eb[d] == 1) ? 0 : coords[ob - bb + d];
            lote_b = lote_b * eb[d] + c;
        }
        const long long base_a = lote_a * (m * k);
        const long long base_b = lote_b * (k * n);
        for (long long i = 0; i < m; ++i) {
            for (long long j = 0; j < n; ++j) {
                long long gi;
                if (a_uno && b_uno) {
                    gi = 0;
                } else if (a_uno) {
                    gi = bi * n + j;
                } else if (b_uno) {
                    gi = bi * m + i;
                } else {
                    gi = bi * (m * n) + i * n + j;
                }
                const double gv = nooki_tf_leer(G, gi);
                for (long long p = 0; p < k; ++p) {
                    const double av = nooki_tf_leer(A, base_a + i * k + p);
                    const double bv = nooki_tf_leer(B, base_b + p * n + j);
                    const long long ia =
                        a_uno ? (bi * k + p) : (bi * (m * k) + i * k + p);
                    const long long ib =
                        b_uno ? (bi * k + p) : (bi * (k * n) + p * n + j);
                    nooki_tf_escribir(gA, ia, nooki_tf_leer(gA, ia) + gv * bv);
                    nooki_tf_escribir(gB, ib, nooki_tf_leer(gB, ib) + av * gv);
                }
            }
        }
    }
    nooki_ag_sumar(na, ha);
    nooki_ag_sumar(nb, hb);
}

static long long nooki_ag_retro_extremo_global(const nooki_tf* padre, long long g, int esmax) {
    if (padre == NULL || padre->total <= 0) {
        return 0;
    }
    nooki_tf* tg = nooki_tf_de(g);
    if (tg == NULL || tg->total <= 0) {
        return 0;
    }
    const long long h = nooki_tf_crear(padre->forma, padre->rango, padre->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    long long mejor = 0;
    double mejor_valor = nooki_tf_leer(padre, 0);
    for (long long i = 1; i < padre->total; ++i) {
        const double v = nooki_tf_leer(padre, i);
        if (esmax ? v > mejor_valor : v < mejor_valor) {
            mejor = i;
            mejor_valor = v;
        }
    }
    nooki_tf_escribir(r, mejor, nooki_tf_leer(tg, 0));
    return h;
}

static void nooki_ag_atras_operacion_nueva(nooki_ag_nodo* nodo, long long g);

void nooki_ia_ag_atras(long long manejador) {
    nooki_ag_nodo* raiz = nooki_ag_de(manejador);
    if (raiz == NULL) {
        return;
    }
    nooki_ag_limpiar_gradientes();
    nooki_ag_pila pila;
    pila.datos = NULL;
    pila.cuantos = 0;
    pila.capacidad = 0;
    nooki_ag_orden(raiz, &pila);
    if (pila.datos == NULL) {
        return;
    }
    nooki_ag_nodo* izq = raiz->izquierda;
    nooki_ag_nodo* der = raiz->derecha;
    const nooki_tf* rv = nooki_tf_de(raiz->valor);
    raiz->grad = nooki_ag_lleno_como(rv, 1.0);
    for (int i = pila.cuantos - 1; i >= 0; --i) {
        nooki_ag_nodo* nodo = pila.datos[i];
        const long long g = nodo->grad;
        if (g == 0) {
            continue;
        }
        nooki_ag_nodo* a = nodo->izquierda;
        nooki_ag_nodo* b = nodo->derecha;
        switch (nodo->operacion) {
            case NOOKI_AG_SUMA:
                if (a != NULL) {
                    nooki_ag_sumar(a, nooki_ag_copiar_tensor(g));
                }
                if (b != NULL) {
                    nooki_ag_sumar(b, nooki_ag_copiar_tensor(g));
                }
                break;
            case NOOKI_AG_RESTA:
                if (a != NULL) {
                    nooki_ag_sumar(a, nooki_ag_copiar_tensor(g));
                }
                if (b != NULL) {
                    nooki_ag_sumar(b, nooki_ia_tf_escalar(g, -1.0));
                }
                break;
            case NOOKI_AG_MULTIPLICACION:
                if (a != NULL && b != NULL) {
                    nooki_ag_sumar(a, nooki_ia_tf_multiplicacion(g, b->valor));
)nooki"
           R"nooki(                    nooki_ag_sumar(b, nooki_ia_tf_multiplicacion(g, a->valor));
                }
                break;
            case NOOKI_AG_DIVISION:
                if (a != NULL && b != NULL) {
                    nooki_ag_sumar(a, nooki_ia_tf_division(g, b->valor));
                    const long long num = nooki_ia_tf_multiplicacion(g, a->valor);
                    const long long den =
                        nooki_ia_tf_multiplicacion(b->valor, b->valor);
                    const long long coc =
                        (num != 0 && den != 0) ? nooki_ia_tf_division(num, den) : 0;
                    if (num != 0) {
                        nooki_ia_tf_liberar(num);
                    }
                    if (den != 0) {
                        nooki_ia_tf_liberar(den);
                    }
                    if (coc != 0) {
                        const long long neg = nooki_ia_tf_escalar(coc, -1.0);
                        nooki_ia_tf_liberar(coc);
                        if (neg != 0) {
                            nooki_ag_sumar(b, neg);
                        }
                    }
                }
                break;
            case NOOKI_AG_PRODUCTO:
                nooki_ag_retro_producto(nodo, g);
                break;
            case NOOKI_AG_RELU:
                if (a != NULL) {
                    nooki_ag_sumar(a, nooki_ag_retro_relu(nodo, g));
                }
                break;
            case NOOKI_AG_SIGMOIDE:
                if (a != NULL) {
                    nooki_ag_sumar(a, nooki_ag_retro_sigmoide(nodo, g));
                }
                break;
            case NOOKI_AG_TANH:
                if (a != NULL) {
                    nooki_ag_sumar(a, nooki_ag_retro_tanh(nodo, g));
                }
                break;
            case NOOKI_AG_SOFTMAX:
                if (a != NULL) {
                    nooki_ag_sumar(a, nooki_ag_retro_softmax(nodo, g));
                }
                break;
            case NOOKI_AG_ESCALAR:
                if (a != NULL) {
                    nooki_ag_sumar(a, nooki_ia_tf_escalar(g, nodo->factor));
                }
                break;
            case NOOKI_AG_SUMAR_ESCALAR:
                if (a != NULL) {
                    nooki_ag_sumar(a, nooki_ag_copiar_tensor(g));
                }
                break;
            case NOOKI_AG_SUMA_TOTAL:
            case NOOKI_AG_MEDIA:
                if (a != NULL) {
                    const nooki_tf* tv = nooki_tf_de(a->valor);
                    const nooki_tf* tg = nooki_tf_de(g);
                    if (tv != NULL && tg != NULL) {
                        double valor = nooki_tf_leer(tg, 0);
                        if (nodo->operacion == NOOKI_AG_MEDIA) {
                            valor /= (double)tv->total;
                        }
                        nooki_ag_sumar(a, nooki_ag_lleno_como(tv, valor));
                    }
                }
                break;
            case NOOKI_AG_SUMA_EJE:
            case NOOKI_AG_MEDIA_EJE:
            case NOOKI_AG_MAXIMO_EJE:
            case NOOKI_AG_MINIMO_EJE:
                if (a != NULL) {
                    int modo = 0;
                    if (nodo->operacion == NOOKI_AG_MEDIA_EJE) {
                        modo = 1;
                    } else if (nodo->operacion == NOOKI_AG_MAXIMO_EJE) {
                        modo = 2;
                    } else if (nodo->operacion == NOOKI_AG_MINIMO_EJE) {
                        modo = 3;
                    }
                    nooki_ag_sumar(
                        a, nooki_ag_retro_eje(nooki_tf_de(a->valor), g, nodo->eje, modo));
                }
                break;
            case NOOKI_AG_REFORMAR:
                if (a != NULL) {
                    nooki_ag_sumar(a, nooki_ag_retro_reformar(nooki_tf_de(a->valor), g));
                }
                break;
            case NOOKI_AG_TRANSPUESTA:
                if (a != NULL) {
                    nooki_ag_sumar(a, nooki_ia_tf_transpuesta(g));
                }
                break;
            case NOOKI_AG_PRECISION:
                if (a != NULL) {
                    const nooki_tf* tv = nooki_tf_de(a->valor);
                    if (tv != NULL) {
                        nooki_ag_sumar(a, nooki_ia_tf_a_precision(g, tv->precision));
                    }
                }
                break;
            case NOOKI_AG_MAXIMO_TOTAL:
            case NOOKI_AG_MINIMO_TOTAL:
                if (a != NULL) {
                    nooki_ag_sumar(
                        a, nooki_ag_retro_extremo_global(
                               nooki_tf_de(a->valor), g,
                               nodo->operacion == NOOKI_AG_MAXIMO_TOTAL));
                }
                break;
            case NOOKI_AG_REBANAR:
            case NOOKI_AG_TOMAR:
            case NOOKI_AG_CONCATENAR:
            case NOOKI_AG_REUNIR:
            case NOOKI_AG_IM2COL:
            case NOOKI_AG_TRANSPUESTA_ULTIMOS:
            case NOOKI_AG_LOG:
                nooki_ag_atras_operacion_nueva(nodo, g);
                break;
            default:
                break;
        }
    }
    (void)izq;
    (void)der;
    free(pila.datos);
}
/* === CAPAS GENERICAS (v1.39) === */

#define NOOKI_CAP_DENSA 1
#define NOOKI_CAP_RELU 2
#define NOOKI_CAP_SIGMOIDE 3
#define NOOKI_CAP_TANH 4
#define NOOKI_CAP_SOFTMAX 5
#define NOOKI_CAP_DROPOUT 6
#define NOOKI_CAP_EMBEDDING 8
#define NOOKI_CAP_CONV2D 9
#define NOOKI_CAP_RNN 10
#define NOOKI_CAP_LSTM 11
#define NOOKI_CAP_GRU 12
#define NOOKI_CAP_ATENCION 13
#define NOOKI_CAP_TRANSFORMER 14
#define NOOKI_CAP_MAXPOOL2D 15
#define NOOKI_CAP_AVGPOOL2D 16
#define NOOKI_CAP_FLATTEN 17
#define NOOKI_CAP_SUMA_CONST 18
#define NOOKI_CAP_BATCHNORM 19
#define NOOKI_CAP_PAD 20
#define NOOKI_CAP_RESHAPE 21
#define NOOKI_CAP_SECUENCIAL 100
#define NOOKI_CAP_GRAFO 101

#define NOOKI_CAP_NODO_ENTRADA 0
#define NOOKI_CAP_NODO_CAPA 1
#define NOOKI_CAP_NODO_SUMA 2
#define NOOKI_CAP_NODO_RESTA 3
#define NOOKI_CAP_NODO_MULTIPLICACION 4
#define NOOKI_CAP_NODO_RESHAPE 5

typedef struct {
    int tipo;
    long long capa;
    int entrada0;
    int entrada1;
    int extra;
} nooki_cap_grafo_nodo;

typedef struct nooki_capa {
    int tipo;
    int entradas;
    int salidas;
    int precision;
    long long* params;
    int nparams;
    int kh;
    int kw;
    int paso;
    int relleno;
    int ocultas;
    int cabezas;
    double tasa;
    unsigned long long rng;
    int entrenando;
    struct nooki_capa** piezas;
    int cuantas;
    int capacidad;
    nooki_cap_grafo_nodo* grafo_nodos;
    int grafo_n_nodos;
    int grafo_entradas;
    int* grafo_salidas;
    int grafo_n_salidas;
    int nchw;
    int eje;
    long long constante;
    long long constante2;
    int incluir_relleno;
    long long mascara;
    int mascara_h;
    int mascara_w;
    int mascara_c;
    int pad_begin[8];
    int pad_end[8];
    int pad_rango;
    double pad_valor;
    int reshape_forma[8];
    int reshape_rango;
    int reshape_allowzero;
} nooki_capa;

static nooki_capa* nooki_cap_de(long long manejador) {
    if (manejador <= 0) {
        return NULL;
    }
    return (nooki_capa*)(intptr_t)manejador;
}

static long long nooki_cap_manejador(nooki_capa* capa) {
    return (long long)(intptr_t)capa;
}

static nooki_capa* nooki_cap_nueva(int tipo) {
    nooki_capa* capa = (nooki_capa*)calloc(1, sizeof(nooki_capa));
    if (capa == NULL) {
        return NULL;
    }
    capa->tipo = tipo;
    return capa;
}

static void nooki_cap_semilla(unsigned long long* estado, long long semilla) {
    unsigned long long x =
        (unsigned long long)semilla * 0x9e3779b97f4a7c15ULL + 0x2545f4914f6cdd1dULL;
    if (x == 0) {
        x = 0x9e3779b97f4a7c15ULL;
    }
    *estado = x;
    for (int i = 0; i < 2; ++i) {
        x = *estado;
        x ^= x >> 12;
        x ^= x << 25;
        x ^= x >> 27;
        *estado = x;
    }
}

static unsigned long long nooki_cap_siguiente(unsigned long long* estado) {
    unsigned long long x = *estado;
    x ^= x >> 12;
    x ^= x << 25;
    x ^= x >> 27;
    *estado = x;
    return x * 2685821657736338717ULL;
}

static double nooki_cap_uniforme(unsigned long long* estado) {
    return (double)(nooki_cap_siguiente(estado) >> 11) * (1.0 / 9007199254740992.0);
}

static long long nooki_cap_hoja_uniforme(const long long* forma, int rango, int precision,
                                         double limite, unsigned long long* estado) {
    const long long h = nooki_tf_crear(forma, rango, precision, 0.0);
    nooki_tf* t = nooki_tf_de(h);
    if (t == NULL) {
        return 0;
    }
    for (long long i = 0; i < t->total; ++i) {
        const double u = nooki_cap_uniforme(estado);
        nooki_tf_escribir(t, i, (2.0 * u - 1.0) * limite);
    }
    const long long nodo = nooki_ia_ag_hoja(h);
    nooki_ia_tf_liberar(h);
    return nodo;
}

static long long nooki_cap_hoja_ceros(const long long* forma, int rango, int precision) {
    const long long h = nooki_tf_crear(forma, rango, precision, 0.0);
    if (h == 0) {
        return 0;
    }
    const long long nodo = nooki_ia_ag_hoja(h);
    nooki_ia_tf_liberar(h);
    return nodo;
}

static long long nooki_cap_reformar_a(long long nodo, const long long* forma, int rango) {
    nooki_vector_entero v;
    v.datos = (long long*)forma;
    v.largo = rango;
    v.capacidad = rango;
    return nooki_ia_ag_reformar(nodo, &v);
}

static int nooki_cap_params(nooki_capa* capa, int cuantos) {
    capa->params = (long long*)calloc((size_t)cuantos, sizeof(long long));
    if (capa->params == NULL) {
        return 0;
    }
    capa->nparams = cuantos;
    return 1;
}

static int nooki_cap_es_capa(int tipo) {
    return tipo >= NOOKI_CAP_DENSA && tipo < NOOKI_CAP_SECUENCIAL;
}

static long long nooki_cap_densa_con_precision(long long entradas, long long salidas,
                                               long long semilla, long long precision) {
)nooki"
           R"nooki(    if (entradas <= 0 || salidas <= 0 || entradas > 1000000 || salidas > 1000000) {
        return 0;
    }
    nooki_capa* capa = nooki_cap_nueva(NOOKI_CAP_DENSA);
    if (capa == NULL) {
        return 0;
    }
    if (!nooki_cap_params(capa, 2)) {
        free(capa);
        return 0;
    }
    const long long marca = nooki_ia_ag_marca();
    unsigned long long estado = 0;
    nooki_cap_semilla(&estado, semilla);
    const long long forma_peso[2] = {entradas, salidas};
    const long long forma_sesgo[1] = {salidas};
    const double limite = nooki_gen_raiz(6.0 / ((double)entradas + (double)salidas));
    const long long peso =
        nooki_cap_hoja_uniforme(forma_peso, 2, (int)precision, limite, &estado);
    const long long sesgo = nooki_cap_hoja_ceros(forma_sesgo, 1, (int)precision);
    if (peso == 0 || sesgo == 0) {
        nooki_ia_ag_soltar_hasta(marca);
        free(capa->params);
        free(capa);
        return 0;
    }
    capa->entradas = (int)entradas;
    capa->salidas = (int)salidas;
    capa->precision = (int)precision;
    capa->params[0] = peso;
    capa->params[1] = sesgo;
    return nooki_cap_manejador(capa);
}

long long nooki_ia_cap_densa(long long entradas, long long salidas, long long semilla) {
    return nooki_cap_densa_con_precision(entradas, salidas, semilla, 64);
}

long long nooki_ia_cap_densa_precision(long long entradas, long long salidas, long long semilla,
                                       long long precision) {
    if (precision != 32 && precision != 64) {
        return 0;
    }
    return nooki_cap_densa_con_precision(entradas, salidas, semilla, precision);
}

static long long nooki_cap_simple(int tipo) {
    nooki_capa* capa = nooki_cap_nueva(tipo);
    return capa == NULL ? 0 : nooki_cap_manejador(capa);
}

long long nooki_ia_cap_relu(void) {
    return nooki_cap_simple(NOOKI_CAP_RELU);
}

long long nooki_ia_cap_sigmoide(void) {
    return nooki_cap_simple(NOOKI_CAP_SIGMOIDE);
}

long long nooki_ia_cap_tanh(void) {
    return nooki_cap_simple(NOOKI_CAP_TANH);
}

long long nooki_ia_cap_softmax(void) {
    return nooki_cap_simple(NOOKI_CAP_SOFTMAX);
}

long long nooki_ia_cap_dropout(double tasa, long long semilla) {
    if (tasa < 0.0 || tasa >= 1.0) {
        return 0;
    }
    nooki_capa* capa = nooki_cap_nueva(NOOKI_CAP_DROPOUT);
    if (capa == NULL) {
        return 0;
    }
    capa->tasa = tasa;
    capa->entrenando = 1;
    nooki_cap_semilla(&capa->rng, semilla);
    return nooki_cap_manejador(capa);
}

long long nooki_ia_cap_secuencial(void) {
    return nooki_cap_simple(NOOKI_CAP_SECUENCIAL);
}

long long nooki_ia_cap_agregar(long long modelo, long long capa_manejador) {
    nooki_capa* m = nooki_cap_de(modelo);
    nooki_capa* c = nooki_cap_de(capa_manejador);
    if (m == NULL || m->tipo != NOOKI_CAP_SECUENCIAL || c == NULL ||
        !nooki_cap_es_capa(c->tipo)) {
        return 0;
    }
    for (int i = 0; i < m->cuantas; ++i) {
        if (m->piezas[i] == c) {
            return 0;
        }
    }
    if (m->cuantas >= m->capacidad) {
        const int nueva = m->capacidad == 0 ? 4 : m->capacidad * 2;
        nooki_capa** piezas =
            (nooki_capa**)realloc(m->piezas, (size_t)nueva * sizeof(nooki_capa*));
        if (piezas == NULL) {
            return 0;
        }
        m->piezas = piezas;
        m->capacidad = nueva;
    }
    m->piezas[m->cuantas++] = c;
    return 1;
}

static void nooki_cap_liberar_rec(nooki_capa* capa) {
    if (capa == NULL) {
        return;
    }
    if (capa->tipo == NOOKI_CAP_SECUENCIAL) {
        for (int i = 0; i < capa->cuantas; ++i) {
            nooki_cap_liberar_rec(capa->piezas[i]);
        }
        free(capa->piezas);
    } else if (capa->tipo == NOOKI_CAP_GRAFO) {
        for (int i = 0; i < capa->grafo_n_nodos; ++i) {
            if (capa->grafo_nodos[i].tipo == NOOKI_CAP_NODO_CAPA) {
                nooki_cap_liberar_rec(nooki_cap_de(capa->grafo_nodos[i].capa));
            }
        }
        free(capa->grafo_nodos);
        free(capa->grafo_salidas);
    }
    free(capa->params);
    free(capa);
}

void nooki_ia_cap_liberar(long long manejador) {
    nooki_cap_liberar_rec(nooki_cap_de(manejador));
}

static long long nooki_cap_embedding_adelante(nooki_capa* capa, long long x);
static long long nooki_cap_reformar_ag(long long x, const long long* forma, int rango);
static long long nooki_cap_conv2d_adelante(nooki_capa* capa, long long x);
static long long nooki_cap_pad_adelante(nooki_capa* capa, long long x);
static long long nooki_cap_reshape_adelante(nooki_capa* capa, long long x);
static long long nooki_cap_pool2d_adelante(nooki_capa* capa, long long x, int maximo);
static long long nooki_cap_flatten_adelante(nooki_capa* capa, long long x);
static long long nooki_cap_nchw_a_nhwc(long long x);
static long long nooki_cap_nhwc_a_nchw(long long x);
long long nooki_ia_ag_transpuesta_ultimos(long long h);
static long long nooki_cap_recurrente_adelante(nooki_capa* capa, long long x);
static long long nooki_cap_atencion_adelante(nooki_capa* capa, long long x);
static long long nooki_cap_transformer_adelante(nooki_capa* capa, long long x);

static int nooki_cap_grafo_evaluar(nooki_capa* capa, const long long* entradas,
                                  int n_entradas, long long* salidas, int n_salidas);

static long long nooki_cap_adelante_rec(nooki_capa* capa, long long x) {
    if (capa == NULL) {
        return 0;
    }
    switch (capa->tipo) {
        case NOOKI_CAP_DENSA: {
            long long entrada = x;
            nooki_ag_nodo* xn = nooki_ag_de(x);
            nooki_tf* xv = xn == NULL ? NULL : nooki_tf_de(xn->valor);
            if (xv != NULL && xv->precision != capa->precision) {
                entrada = nooki_ia_ag_a_precision(x, capa->precision);
                if (entrada == 0) {
                    return 0;
                }
            }
            const long long producto = nooki_ia_ag_producto(entrada, capa->params[0]);
            if (producto == 0) {
                return 0;
            }
            return nooki_ia_ag_suma(producto, capa->params[1]);
        }
        case NOOKI_CAP_RELU:
            return nooki_ia_ag_relu(x);
        case NOOKI_CAP_SIGMOIDE:
            return nooki_ia_ag_sigmoide(x);
        case NOOKI_CAP_TANH:
            return nooki_ia_ag_tanh(x);
        case NOOKI_CAP_SOFTMAX:
            return nooki_ia_ag_softmax(x);
        case NOOKI_CAP_DROPOUT: {
            if (!capa->entrenando || capa->tasa <= 0.0) {
                return x;
            }
            nooki_ag_nodo* xn = nooki_ag_de(x);
            if (xn == NULL) {
                return 0;
            }
            nooki_tf* xv = nooki_tf_de(xn->valor);
            if (xv == NULL) {
                return 0;
            }
            const long long hm = nooki_tf_crear(xv->forma, xv->rango, xv->precision, 1.0);
            nooki_tf* m = nooki_tf_de(hm);
            if (m == NULL) {
                return 0;
            }
            const double escala = 1.0 / (1.0 - capa->tasa);
            for (long long i = 0; i < m->total; ++i) {
                const double u = nooki_cap_uniforme(&capa->rng);
                nooki_tf_escribir(m, i, u < capa->tasa ? 0.0 : escala);
            }
            const long long nodo = nooki_ia_ag_hoja(hm);
            nooki_ia_tf_liberar(hm);
            if (nodo == 0) {
                return 0;
            }
            return nooki_ia_ag_multiplicacion(x, nodo);
        }
        case NOOKI_CAP_EMBEDDING:
            return nooki_cap_embedding_adelante(capa, x);
        case NOOKI_CAP_CONV2D:
            return nooki_cap_conv2d_adelante(capa, x);
        case NOOKI_CAP_MAXPOOL2D:
            return nooki_cap_pool2d_adelante(capa, x, 1);
        case NOOKI_CAP_AVGPOOL2D:
            return nooki_cap_pool2d_adelante(capa, x, 0);
        case NOOKI_CAP_FLATTEN:
            return nooki_cap_flatten_adelante(capa, x);
        case NOOKI_CAP_SUMA_CONST:
            return capa->constante == 0 ? 0 : nooki_ia_ag_suma(x, capa->constante);
        case NOOKI_CAP_BATCHNORM:
            return capa->constante == 0 || capa->constante2 == 0
                       ? 0
                       : nooki_ia_ag_suma(nooki_ia_ag_multiplicacion(x, capa->constante),
                                          capa->constante2);
        case NOOKI_CAP_PAD:
            return nooki_cap_pad_adelante(capa, x);
        case NOOKI_CAP_RESHAPE:
            return nooki_cap_reshape_adelante(capa, x);
        case NOOKI_CAP_RNN:
        case NOOKI_CAP_LSTM:
        case NOOKI_CAP_GRU:
            return nooki_cap_recurrente_adelante(capa, x);
        case NOOKI_CAP_ATENCION:
            return nooki_cap_atencion_adelante(capa, x);
        case NOOKI_CAP_TRANSFORMER:
            return nooki_cap_transformer_adelante(capa, x);
        case NOOKI_CAP_GRAFO: {
            if (capa->grafo_entradas != 1) {
                return 0;
            }
            long long salida = 0;
            if (!nooki_cap_grafo_evaluar(capa, &x, 1, &salida, 1)) {
                return 0;
            }
            return salida;
        }
        case NOOKI_CAP_SECUENCIAL: {
            long long actual = x;
            for (int i = 0; i < capa->cuantas; ++i) {
                actual = nooki_cap_adelante_rec(capa->piezas[i], actual);
                if (actual == 0) {
                    return 0;
                }
            }
            return actual;
        }
        default:
            return 0;
    }
}

long long nooki_ia_cap_adelante(long long objeto, long long x) {
    return nooki_cap_adelante_rec(nooki_cap_de(objeto), x);
}

static int nooki_cap_grafo_evaluar(nooki_capa* capa, const long long* entradas,
                                  int n_entradas, long long* salidas, int n_salidas) {
    if (capa == NULL || capa->tipo != NOOKI_CAP_GRAFO || entradas == NULL ||
        salidas == NULL || n_entradas != capa->grafo_entradas || n_salidas < 1 ||
)nooki"
           R"nooki(        n_salidas > capa->grafo_n_salidas || capa->grafo_n_nodos <= 0) {
        return 0;
    }
    long long* valores = (long long*)calloc((size_t)capa->grafo_n_nodos, sizeof(long long));
    if (valores == NULL) {
        return 0;
    }
    int bien = 1;
    for (int i = 0; i < n_entradas; ++i) {
        valores[i] = entradas[i];
    }
    for (int i = n_entradas; i < capa->grafo_n_nodos && bien; ++i) {
        const nooki_cap_grafo_nodo* nodo = &capa->grafo_nodos[i];
        if (nodo->tipo == NOOKI_CAP_NODO_CAPA) {
            if (nodo->capa == 0 || nodo->entrada0 < 0 || nodo->entrada0 >= i) {
                bien = 0;
                break;
            }
            valores[i] = nooki_cap_adelante_rec(nooki_cap_de(nodo->capa),
                                                valores[nodo->entrada0]);
        } else if (nodo->tipo == NOOKI_CAP_NODO_SUMA) {
            if (nodo->entrada0 < 0 || nodo->entrada0 >= i || nodo->entrada1 < 0 ||
                nodo->entrada1 >= i) {
                bien = 0;
                break;
            }
            valores[i] = nooki_ia_ag_suma(valores[nodo->entrada0], valores[nodo->entrada1]);
        } else if (nodo->tipo == NOOKI_CAP_NODO_RESTA) {
            if (nodo->entrada0 < 0 || nodo->entrada0 >= i || nodo->entrada1 < 0 ||
                nodo->entrada1 >= i) {
                bien = 0;
                break;
            }
            valores[i] = nooki_ia_ag_resta(valores[nodo->entrada0], valores[nodo->entrada1]);
        } else if (nodo->tipo == NOOKI_CAP_NODO_MULTIPLICACION) {
            if (nodo->entrada0 < 0 || nodo->entrada0 >= i || nodo->entrada1 < 0 ||
                nodo->entrada1 >= i) {
                bien = 0;
                break;
            }
            valores[i] =
                nooki_ia_ag_multiplicacion(valores[nodo->entrada0], valores[nodo->entrada1]);
        } else if (nodo->tipo == NOOKI_CAP_NODO_RESHAPE) {
            if (nodo->entrada0 < 0 || nodo->entrada0 >= i || nodo->entrada1 < 0 ||
                nodo->entrada1 >= i) {
                bien = 0;
                break;
            }
            nooki_ag_nodo* sn = nooki_ag_de(valores[nodo->entrada1]);
            nooki_tf* sv = sn == NULL ? NULL : nooki_tf_de(sn->valor);
            nooki_ag_nodo* dn = nooki_ag_de(valores[nodo->entrada0]);
            nooki_tf* dv = dn == NULL ? NULL : nooki_tf_de(dn->valor);
            if (sv == NULL || dv == NULL || sv->rango != 1 || sv->total < 1 ||
                sv->total > 8) {
                bien = 0;
                break;
            }
            long long forma[8];
            int negativo = -1;
            long long conocido = 1;
            for (long long k = 0; k < sv->total; ++k) {
                long long d = (long long)nooki_tf_leer(sv, k);
                if (d == 0 && !nodo->extra) {
                    if (k >= dv->rango) {
                        bien = 0;
                        break;
                    }
                    d = dv->forma[k];
                } else if (d == -1) {
                    if (negativo >= 0) {
                        bien = 0;
                        break;
                    }
                    negativo = (int)k;
                } else if (d < 0) {
                    bien = 0;
                    break;
                }
                forma[k] = d;
                if (d > 0 && negativo != k) {
                    conocido *= d;
                }
            }
            if (!bien) {
                break;
            }
            if (negativo >= 0) {
                if (conocido <= 0 || dv->total % conocido != 0) {
                    bien = 0;
                    break;
                }
                forma[negativo] = dv->total / conocido;
            }
            valores[i] = nooki_cap_reformar_ag(valores[nodo->entrada0], forma,
                                               (int)sv->total);
        } else {
            bien = 0;
            break;
        }
        if (valores[i] == 0) {
            bien = 0;
        }
    }
    for (int i = 0; i < n_salidas && bien; ++i) {
        const int indice = capa->grafo_salidas[i];
        if (indice < 0 || indice >= capa->grafo_n_nodos || valores[indice] == 0) {
            bien = 0;
        } else {
            salidas[i] = valores[indice];
        }
    }
    free(valores);
    return bien;
}

long long nooki_ia_cap_salidas_modelo(long long objeto) {
    nooki_capa* capa = nooki_cap_de(objeto);
    if (capa == NULL) {
        return 0;
    }
    if (capa->tipo == NOOKI_CAP_GRAFO) {
        return capa->grafo_n_salidas;
    }
    if (capa->tipo == NOOKI_CAP_SECUENCIAL) {
        return 1;
    }
    return 1;
}

long long nooki_ia_cap_adelante_varias_uno(long long objeto, const nooki_vector_entero* entradas,
                                           long long indice) {
    nooki_capa* capa = nooki_cap_de(objeto);
    if (capa == NULL || entradas == NULL || entradas->datos == NULL || indice < 0) {
        return 0;
    }
    if (capa->tipo == NOOKI_CAP_GRAFO) {
        if (entradas->largo != capa->grafo_entradas || indice >= capa->grafo_n_salidas) {
            return 0;
        }
        long long* salidas = (long long*)calloc((size_t)capa->grafo_n_salidas, sizeof(long long));
        if (salidas == NULL) {
            return 0;
        }
        const int bien = nooki_cap_grafo_evaluar(capa, entradas->datos, (int)entradas->largo,
                                                 salidas, capa->grafo_n_salidas);
        const long long resultado = bien ? salidas[indice] : 0;
        free(salidas);
        return resultado;
    }
    if (entradas->largo == 1 && indice == 0) {
        return nooki_cap_adelante_rec(capa, entradas->datos[0]);
    }
    return 0;
}

static long long nooki_cap_parametros_total_rec(const nooki_capa* capa) {
    if (capa == NULL) {
        return 0;
    }
    if (capa->tipo == NOOKI_CAP_GRAFO) {
        long long total = 0;
        for (int i = 0; i < capa->grafo_n_nodos; ++i) {
            if (capa->grafo_nodos[i].tipo == NOOKI_CAP_NODO_CAPA) {
                total += nooki_cap_parametros_total_rec(nooki_cap_de(capa->grafo_nodos[i].capa));
            }
        }
        return total;
    }
    if (capa->tipo != NOOKI_CAP_SECUENCIAL) {
        return capa->nparams;
    }
    long long total = 0;
    for (int i = 0; i < capa->cuantas; ++i) {
        total += nooki_cap_parametros_total_rec(capa->piezas[i]);
    }
    return total;
}

static long long nooki_cap_parametro_rec(const nooki_capa* capa, long long indice) {
    if (capa == NULL || indice < 0) {
        return 0;
    }
    if (capa->tipo == NOOKI_CAP_GRAFO) {
        for (int i = 0; i < capa->grafo_n_nodos; ++i) {
            if (capa->grafo_nodos[i].tipo == NOOKI_CAP_NODO_CAPA) {
                const long long n =
                    nooki_cap_parametros_total_rec(nooki_cap_de(capa->grafo_nodos[i].capa));
                if (indice < n) {
                    return nooki_cap_parametro_rec(nooki_cap_de(capa->grafo_nodos[i].capa),
                                                   indice);
                }
                indice -= n;
            }
        }
        return 0;
    }
    if (capa->tipo != NOOKI_CAP_SECUENCIAL) {
        if (indice < capa->nparams) {
            return capa->params[indice];
        }
        return 0;
    }
    for (int i = 0; i < capa->cuantas; ++i) {
        const long long n = nooki_cap_parametros_total_rec(capa->piezas[i]);
        if (indice < n) {
            return nooki_cap_parametro_rec(capa->piezas[i], indice);
        }
        indice -= n;
    }
    return 0;
}

long long nooki_ia_cap_parametros_total(long long objeto) {
    return nooki_cap_parametros_total_rec(nooki_cap_de(objeto));
}

long long nooki_ia_cap_parametro(long long objeto, long long indice) {
    return nooki_cap_parametro_rec(nooki_cap_de(objeto), indice);
}

static int nooki_cap_actualizar_hoja(long long hoja, double tasa) {
    const long long g = nooki_ia_ag_gradiente(hoja);
    if (g == 0) {
        return 0;
    }
    const long long v = nooki_ia_ag_valor(hoja);
    if (v == 0) {
        nooki_ia_tf_liberar(g);
        return 0;
    }
    const long long escalado = nooki_ia_tf_escalar(g, tasa);
    const long long nuevo = escalado == 0 ? 0 : nooki_ia_tf_resta(v, escalado);
    int hecho = 0;
    if (nuevo != 0) {
        if (nooki_ia_ag_fijar(hoja, nuevo)) {
            hecho = 1;
        }
        nooki_ia_tf_liberar(nuevo);
    }
    if (escalado != 0) {
        nooki_ia_tf_liberar(escalado);
    }
    nooki_ia_tf_liberar(v);
    nooki_ia_tf_liberar(g);
    return hecho;
}

static long long nooki_cap_descenso_rec(nooki_capa* capa, double tasa) {
    if (capa == NULL) {
        return 0;
    }
    if (capa->tipo == NOOKI_CAP_GRAFO) {
        long long actualizados = 0;
        for (int i = 0; i < capa->grafo_n_nodos; ++i) {
            if (capa->grafo_nodos[i].tipo == NOOKI_CAP_NODO_CAPA) {
                actualizados += nooki_cap_descenso_rec(nooki_cap_de(capa->grafo_nodos[i].capa),
                                                       tasa);
            }
        }
        return actualizados;
    }
    if (capa->tipo != NOOKI_CAP_SECUENCIAL) {
        long long actualizados = 0;
        for (int i = 0; i < capa->nparams; ++i) {
            actualizados += nooki_cap_actualizar_hoja(capa->params[i], tasa);
        }
        return actualizados;
    }
    long long actualizados = 0;
    for (int i = 0; i < capa->cuantas; ++i) {
        actualizados += nooki_cap_descenso_rec(capa->piezas[i], tasa);
    }
    return actualizados;
}

long long nooki_ia_cap_descenso(long long objeto, double tasa) {
    return nooki_cap_descenso_rec(nooki_cap_de(objeto), tasa);
}

static void nooki_cap_modo_rec(nooki_capa* capa, int entrenando) {
    if (capa == NULL) {
        return;
    }
    if (capa->tipo == NOOKI_CAP_DROPOUT) {
        capa->entrenando = entrenando;
    } else if (capa->tipo == NOOKI_CAP_SECUENCIAL) {
)nooki"
           R"nooki(        for (int i = 0; i < capa->cuantas; ++i) {
            nooki_cap_modo_rec(capa->piezas[i], entrenando);
        }
    } else if (capa->tipo == NOOKI_CAP_GRAFO) {
        for (int i = 0; i < capa->grafo_n_nodos; ++i) {
            if (capa->grafo_nodos[i].tipo == NOOKI_CAP_NODO_CAPA) {
                nooki_cap_modo_rec(nooki_cap_de(capa->grafo_nodos[i].capa), entrenando);
            }
        }
    }
}

void nooki_ia_cap_modo(long long objeto, long long entrenando) {
    nooki_cap_modo_rec(nooki_cap_de(objeto), entrenando != 0 ? 1 : 0);
}
/* === OPERACIONES DE TENSOR (v1.41) === */

static long long nooki_tf_eje_normalizado(long long eje, int rango) {
    if (rango <= 0) {
        return -1;
    }
    long long axis = eje;
    if (axis < 0) {
        axis += rango;
    }
    if (axis < 0 || axis >= rango) {
        return -1;
    }
    return axis;
}

long long nooki_ia_tf_rebanar(long long manejador, long long eje, long long inicio,
                              long long fin) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || t->rango == 0) {
        return 0;
    }
    const long long axis = nooki_tf_eje_normalizado(eje, t->rango);
    if (axis < 0 || inicio < 0 || fin <= inicio || fin > t->forma[axis]) {
        return 0;
    }
    long long forma[NOOKI_TF_MAX_RANGO];
    for (int i = 0; i < t->rango; ++i) {
        forma[i] = t->forma[i];
    }
    forma[axis] = fin - inicio;
    const long long h = nooki_tf_crear(forma, t->rango, t->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    long long coords[NOOKI_TF_MAX_RANGO];
    for (long long out = 0; out < r->total; ++out) {
        long long resto = out;
        for (int d = r->rango - 1; d >= 0; --d) {
            coords[d] = resto % r->forma[d];
            resto /= r->forma[d];
        }
        coords[axis] += inicio;
        long long in = 0;
        for (int d = 0; d < t->rango; ++d) {
            in = in * t->forma[d] + coords[d];
        }
        nooki_tf_escribir(r, out, nooki_tf_leer(t, in));
    }
    return h;
}

long long nooki_ia_tf_tomar(long long manejador, long long eje, long long indice) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || t->rango == 0) {
        return 0;
    }
    const long long axis = nooki_tf_eje_normalizado(eje, t->rango);
    if (axis < 0 || indice < 0 || indice >= t->forma[axis]) {
        return 0;
    }
    long long forma[NOOKI_TF_MAX_RANGO];
    int fuera = 0;
    for (int i = 0; i < t->rango; ++i) {
        if (i != (int)axis) {
            forma[fuera++] = t->forma[i];
        }
    }
    const long long h = nooki_tf_crear(forma, fuera, t->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    long long coords[NOOKI_TF_MAX_RANGO];
    for (long long out = 0; out < r->total; ++out) {
        long long resto = out;
        for (int d = fuera - 1; d >= 0; --d) {
            coords[d] = resto % forma[d];
            resto /= forma[d];
        }
        long long in = 0;
        int oi = 0;
        for (int d = 0; d < t->rango; ++d) {
            in *= t->forma[d];
            if (d == (int)axis) {
                in += indice;
            } else {
                in += coords[oi++];
            }
        }
        nooki_tf_escribir(r, out, nooki_tf_leer(t, in));
    }
    return h;
}

long long nooki_ia_tf_concatenar(long long ha, long long hb, long long eje) {
    nooki_tf* a = nooki_tf_de(ha);
    nooki_tf* b = nooki_tf_de(hb);
    if (a == NULL || b == NULL || a->rango == 0 || a->rango != b->rango) {
        return 0;
    }
    const long long axis = nooki_tf_eje_normalizado(eje, a->rango);
    if (axis < 0) {
        return 0;
    }
    long long forma[NOOKI_TF_MAX_RANGO];
    for (int i = 0; i < a->rango; ++i) {
        if (i != (int)axis && a->forma[i] != b->forma[i]) {
            return 0;
        }
        forma[i] = a->forma[i];
    }
    forma[axis] = a->forma[axis] + b->forma[axis];
    const long long precision = a->precision > b->precision ? a->precision : b->precision;
    const long long h = nooki_tf_crear(forma, a->rango, precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    long long coords[NOOKI_TF_MAX_RANGO];
    for (long long out = 0; out < r->total; ++out) {
        long long resto = out;
        for (int d = r->rango - 1; d >= 0; --d) {
            coords[d] = resto % r->forma[d];
            resto /= r->forma[d];
        }
        const nooki_tf* src;
        if (coords[axis] < a->forma[axis]) {
            src = a;
        } else {
            coords[axis] -= a->forma[axis];
            src = b;
        }
        long long in = 0;
        for (int d = 0; d < src->rango; ++d) {
            in = in * src->forma[d] + coords[d];
        }
        nooki_tf_escribir(r, out, nooki_tf_leer(src, in));
    }
    return h;
}

long long nooki_ia_tf_reunir(long long tabla_h, long long indices_h) {
    nooki_tf* tabla = nooki_tf_de(tabla_h);
    nooki_tf* indices = nooki_tf_de(indices_h);
    if (tabla == NULL || indices == NULL || tabla->rango == 0) {
        return 0;
    }
    const int out_rank = indices->rango + tabla->rango - 1;
    if (out_rank > NOOKI_TF_MAX_RANGO) {
        return 0;
    }
    const long long row_size = tabla->total / tabla->forma[0];
    long long forma[NOOKI_TF_MAX_RANGO];
    for (int i = 0; i < indices->rango; ++i) {
        forma[i] = indices->forma[i];
    }
    for (int i = 1; i < tabla->rango; ++i) {
        forma[indices->rango + i - 1] = tabla->forma[i];
    }
    const long long h = nooki_tf_crear(forma, out_rank, tabla->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    const long long vocab = tabla->forma[0];
    for (long long i = 0; i < indices->total; ++i) {
        const double iv = nooki_tf_leer(indices, i);
        if (!(iv >= 0.0) || iv >= (double)vocab) {
            nooki_ia_tf_liberar(h);
            return 0;
        }
        const long long fila = (long long)iv;
        if ((double)fila != iv) {
            nooki_ia_tf_liberar(h);
            return 0;
        }
        for (long long k = 0; k < row_size; ++k) {
            nooki_tf_escribir(r, i * row_size + k, nooki_tf_leer(tabla, fila * row_size + k));
        }
    }
    return h;
}

long long nooki_ia_tf_im2col_relleno(long long manejador, long long kh, long long kw,
                                     long long paso_h, long long paso_w, long long relleno_h,
                                     long long relleno_w, double relleno_valor) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || t->rango != 4) {
        return 0;
    }
    if (kh <= 0 || kw <= 0 || paso_h <= 0 || paso_w <= 0 || relleno_h < 0 || relleno_w < 0) {
        return 0;
    }
    if (kh > 1000000 || kw > 1000000 || paso_h > 1000000 || paso_w > 1000000 ||
        relleno_h > 1000000 || relleno_w > 1000000) {
        return 0;
    }
    const long long n = t->forma[0];
    const long long h_in = t->forma[1];
    const long long w_in = t->forma[2];
    const long long canales = t->forma[3];
    const long long h_pad = h_in + 2 * relleno_h;
    const long long w_pad = w_in + 2 * relleno_w;
    if (h_pad < kh || w_pad < kw) {
        return 0;
    }
    const long long out_h = (h_pad - kh) / paso_h + 1;
    const long long out_w = (w_pad - kw) / paso_w + 1;
    const long long filas = out_h * out_w;
    if (kh > NOOKI_TF_MAX_TOTAL / kw) {
        return 0;
    }
    const long long khkw = kh * kw;
    if (khkw > NOOKI_TF_MAX_TOTAL / canales) {
        return 0;
    }
    const long long columnas = khkw * canales;
    if (filas > NOOKI_TF_MAX_TOTAL / n) {
        return 0;
    }
    const long long n_filas = n * filas;
    if (n_filas > NOOKI_TF_MAX_TOTAL / columnas) {
        return 0;
    }
    const long long forma[3] = {n, filas, columnas};
    const long long h = nooki_tf_crear(forma, 3, t->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    for (long long bn = 0; bn < n; ++bn) {
        for (long long oh = 0; oh < out_h; ++oh) {
            for (long long ow = 0; ow < out_w; ++ow) {
                for (long long ki = 0; ki < kh; ++ki) {
                    const long long ih = oh * paso_h + ki - relleno_h;
                    for (long long kj = 0; kj < kw; ++kj) {
                        const long long iw = ow * paso_w + kj - relleno_w;
                        for (long long c = 0; c < canales; ++c) {
                            const long long out =
                                ((bn * filas + (oh * out_w + ow)) * columnas) +
                                ((ki * kw + kj) * canales + c);
                            double valor = relleno_valor;
                            if (ih >= 0 && ih < h_in && iw >= 0 && iw < w_in) {
                                const long long in = ((bn * h_in + ih) * w_in + iw) * canales + c;
                                valor = nooki_tf_leer(t, in);
                            }
                            nooki_tf_escribir(r, out, valor);
                        }
                    }
                }
            }
        }
    }
    return h;
}

long long nooki_ia_tf_im2col(long long manejador, long long kh, long long kw, long long paso_h,
                             long long paso_w, long long relleno_h, long long relleno_w) {
    return nooki_ia_tf_im2col_relleno(manejador, kh, kw, paso_h, paso_w, relleno_h, relleno_w,
                                      0.0);
}

long long nooki_ia_ag_rebanar(long long h, long long eje, long long inicio, long long fin) {
    nooki_ag_nodo* a = nooki_ag_de(h);
    if (a == NULL) {
        return 0;
    }
    const long long v = nooki_ia_tf_rebanar(a->valor, eje, inicio, fin);
    if (v == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(v, NOOKI_AG_REBANAR, a, NULL, 0.0, eje);
    if (nodo == NULL) {
        return 0;
    }
)nooki"
           R"nooki(    nodo->extra[0] = inicio;
    nodo->extra[1] = fin;
    return nooki_ag_manejador(nodo);
}

long long nooki_ia_ag_tomar(long long h, long long eje, long long indice) {
    nooki_ag_nodo* a = nooki_ag_de(h);
    if (a == NULL) {
        return 0;
    }
    const long long v = nooki_ia_tf_tomar(a->valor, eje, indice);
    if (v == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(v, NOOKI_AG_TOMAR, a, NULL, 0.0, eje);
    if (nodo == NULL) {
        return 0;
    }
    nodo->extra[0] = indice;
    return nooki_ag_manejador(nodo);
}

long long nooki_ia_ag_concatenar(long long ha, long long hb, long long eje) {
    nooki_ag_nodo* a = nooki_ag_de(ha);
    nooki_ag_nodo* b = nooki_ag_de(hb);
    if (a == NULL || b == NULL) {
        return 0;
    }
    const long long v = nooki_ia_tf_concatenar(a->valor, b->valor, eje);
    if (v == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(v, NOOKI_AG_CONCATENAR, a, b, 0.0, eje);
    return nodo == NULL ? 0 : nooki_ag_manejador(nodo);
}

long long nooki_ia_ag_reunir(long long tabla_h, long long indices_h) {
    nooki_ag_nodo* tabla = nooki_ag_de(tabla_h);
    nooki_ag_nodo* indices = nooki_ag_de(indices_h);
    if (tabla == NULL || indices == NULL) {
        return 0;
    }
    const long long v = nooki_ia_tf_reunir(tabla->valor, indices->valor);
    if (v == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(v, NOOKI_AG_REUNIR, tabla, indices, 0.0, 0);
    return nodo == NULL ? 0 : nooki_ag_manejador(nodo);
}

long long nooki_ia_ag_im2col_relleno(long long h, long long kh, long long kw, long long paso_h,
                                     long long paso_w, long long relleno_h, long long relleno_w,
                                     double relleno_valor) {
    nooki_ag_nodo* a = nooki_ag_de(h);
    if (a == NULL) {
        return 0;
    }
    const long long v = nooki_ia_tf_im2col_relleno(a->valor, kh, kw, paso_h, paso_w, relleno_h,
                                                   relleno_w, relleno_valor);
    if (v == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(v, NOOKI_AG_IM2COL, a, NULL, 0.0, 0);
    if (nodo == NULL) {
        return 0;
    }
    nodo->extra[0] = kh;
    nodo->extra[1] = kw;
    nodo->extra[2] = paso_h;
    nodo->extra[3] = paso_w;
    nodo->extra[4] = relleno_h;
    nodo->extra[5] = relleno_w;
    return nooki_ag_manejador(nodo);
}

long long nooki_ia_ag_im2col(long long h, long long kh, long long kw, long long paso_h,
                             long long paso_w, long long relleno_h, long long relleno_w) {
    return nooki_ia_ag_im2col_relleno(h, kh, kw, paso_h, paso_w, relleno_h, relleno_w, 0.0);
}

static long long nooki_ag_retro_rebanar(const nooki_tf* padre, long long g, long long eje,
                                        long long inicio, long long fin) {
    nooki_tf* tg = nooki_tf_de(g);
    if (padre == NULL || tg == NULL || tg->rango != padre->rango) {
        return 0;
    }
    const long long axis = nooki_tf_eje_normalizado(eje, padre->rango);
    if (axis < 0) {
        return 0;
    }
    const long long h = nooki_tf_crear(padre->forma, padre->rango, padre->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    long long coords[NOOKI_TF_MAX_RANGO];
    for (long long out = 0; out < tg->total; ++out) {
        long long resto = out;
        for (int d = tg->rango - 1; d >= 0; --d) {
            coords[d] = resto % tg->forma[d];
            resto /= tg->forma[d];
        }
        coords[axis] += inicio;
        long long in = 0;
        for (int d = 0; d < padre->rango; ++d) {
            in = in * padre->forma[d] + coords[d];
        }
        nooki_tf_escribir(r, in, nooki_tf_leer(tg, out));
    }
    return h;
}

static long long nooki_ag_retro_tomar(const nooki_tf* padre, long long g, long long eje,
                                      long long indice) {
    nooki_tf* tg = nooki_tf_de(g);
    if (padre == NULL || tg == NULL || tg->rango != padre->rango - 1) {
        return 0;
    }
    const long long axis = nooki_tf_eje_normalizado(eje, padre->rango);
    if (axis < 0) {
        return 0;
    }
    const long long h = nooki_tf_crear(padre->forma, padre->rango, padre->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    long long coords[NOOKI_TF_MAX_RANGO];
    for (long long out = 0; out < tg->total; ++out) {
        long long resto = out;
        for (int d = tg->rango - 1; d >= 0; --d) {
            coords[d] = resto % tg->forma[d];
            resto /= tg->forma[d];
        }
        long long in = 0;
        int oi = 0;
        for (int d = 0; d < padre->rango; ++d) {
            in *= padre->forma[d];
            if (d == (int)axis) {
                in += indice;
            } else {
                in += coords[oi++];
            }
        }
        nooki_tf_escribir(r, in, nooki_tf_leer(tg, out));
    }
    return h;
}

static void nooki_ag_retro_concatenar(nooki_ag_nodo* nodo, long long g) {
    nooki_ag_nodo* na = nodo->izquierda;
    nooki_ag_nodo* nb = nodo->derecha;
    if (na == NULL || nb == NULL) {
        return;
    }
    nooki_tf* ta = nooki_tf_de(na->valor);
    nooki_tf* tb = nooki_tf_de(nb->valor);
    nooki_tf* tg = nooki_tf_de(g);
    if (ta == NULL || tb == NULL || tg == NULL || ta->rango == 0 || ta->rango != tb->rango ||
        tg->rango != ta->rango) {
        return;
    }
    const long long axis = nooki_tf_eje_normalizado(nodo->eje, ta->rango);
    if (axis < 0) {
        return;
    }
    const long long ha = nooki_tf_crear(ta->forma, ta->rango, ta->precision, 0.0);
    const long long hb = nooki_tf_crear(tb->forma, tb->rango, tb->precision, 0.0);
    if (ha == 0 || hb == 0) {
        if (ha != 0) {
            nooki_ia_tf_liberar(ha);
        }
        if (hb != 0) {
            nooki_ia_tf_liberar(hb);
        }
        return;
    }
    nooki_tf* ga = nooki_tf_de(ha);
    nooki_tf* gb = nooki_tf_de(hb);
    long long coords[NOOKI_TF_MAX_RANGO];
    for (long long out = 0; out < tg->total; ++out) {
        long long resto = out;
        for (int d = tg->rango - 1; d >= 0; --d) {
            coords[d] = resto % tg->forma[d];
            resto /= tg->forma[d];
        }
        const nooki_tf* destino_t;
        nooki_tf* destino_g;
        if (coords[axis] < ta->forma[axis]) {
            destino_t = ta;
            destino_g = ga;
        } else {
            coords[axis] -= ta->forma[axis];
            destino_t = tb;
            destino_g = gb;
        }
        long long in = 0;
        for (int d = 0; d < destino_t->rango; ++d) {
            in = in * destino_t->forma[d] + coords[d];
        }
        nooki_tf_escribir(destino_g, in, nooki_tf_leer(tg, out));
    }
    nooki_ag_sumar(na, ha);
    nooki_ag_sumar(nb, hb);
}

static void nooki_ag_retro_reunir(nooki_ag_nodo* nodo, long long g) {
    nooki_ag_nodo* na = nodo->izquierda;
    nooki_ag_nodo* nb = nodo->derecha;
    if (na == NULL || nb == NULL) {
        return;
    }
    nooki_tf* tabla = nooki_tf_de(na->valor);
    nooki_tf* indices = nooki_tf_de(nb->valor);
    nooki_tf* tg = nooki_tf_de(g);
    if (tabla == NULL || indices == NULL || tg == NULL || tabla->rango == 0) {
        return;
    }
    const long long row_size = tabla->total / tabla->forma[0];
    const long long h = nooki_tf_crear(tabla->forma, tabla->rango, tabla->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return;
    }
    for (long long i = 0; i < indices->total; ++i) {
        const double iv = nooki_tf_leer(indices, i);
        if (!(iv >= 0.0) || iv >= (double)tabla->forma[0]) {
            continue;
        }
        const long long fila = (long long)iv;
        if ((double)fila != iv) {
            continue;
        }
        for (long long k = 0; k < row_size; ++k) {
            const long long destino = fila * row_size + k;
            nooki_tf_escribir(r, destino,
                              nooki_tf_leer(r, destino) + nooki_tf_leer(tg, i * row_size + k));
        }
    }
    nooki_ag_sumar(na, h);
}

static long long nooki_ag_retro_im2col(const nooki_tf* padre, long long g, long long kh,
                                       long long kw, long long paso_h, long long paso_w,
                                       long long relleno_h, long long relleno_w) {
    nooki_tf* tg = nooki_tf_de(g);
    if (padre == NULL || tg == NULL || padre->rango != 4 || tg->rango != 3) {
        return 0;
    }
    if (kh <= 0 || kw <= 0 || paso_h <= 0 || paso_w <= 0 || relleno_h < 0 || relleno_w < 0) {
        return 0;
    }
    const long long n = padre->forma[0];
    const long long h_in = padre->forma[1];
    const long long w_in = padre->forma[2];
    const long long canales = padre->forma[3];
    const long long h_pad = h_in + 2 * relleno_h;
    const long long w_pad = w_in + 2 * relleno_w;
    if (h_pad < kh || w_pad < kw) {
        return 0;
    }
    const long long out_h = (h_pad - kh) / paso_h + 1;
    const long long out_w = (w_pad - kw) / paso_w + 1;
    const long long filas = out_h * out_w;
    const long long columnas = kh * kw * canales;
    const long long h = nooki_tf_crear(padre->forma, padre->rango, padre->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    for (long long bn = 0; bn < n; ++bn) {
        for (long long oh = 0; oh < out_h; ++oh) {
            for (long long ow = 0; ow < out_w; ++ow) {
                for (long long ki = 0; ki < kh; ++ki) {
                    const long long ih = oh * paso_h + ki - relleno_h;
                    for (long long kj = 0; kj < kw; ++kj) {
                        const long long iw = ow * paso_w + kj - relleno_w;
                        for (long long c = 0; c < canales; ++c) {
                            if (ih < 0 || ih >= h_in || iw < 0 || iw >= w_in) {
                                continue;
                            }
)nooki"
           R"nooki(                            const long long out =
                                ((bn * filas + (oh * out_w + ow)) * columnas) +
                                ((ki * kw + kj) * canales + c);
                            const long long in = ((bn * h_in + ih) * w_in + iw) * canales + c;
                            nooki_tf_escribir(r, in,
                                              nooki_tf_leer(r, in) + nooki_tf_leer(tg, out));
                        }
                    }
                }
            }
        }
    }
    return h;
}

long long nooki_ia_tf_transpuesta_ultimos(long long manejador);

static void nooki_ag_atras_operacion_nueva(nooki_ag_nodo* nodo, long long g) {
    nooki_ag_nodo* a = nodo->izquierda;
    if (a == NULL) {
        return;
    }
    const nooki_tf* tv = nooki_tf_de(a->valor);
    switch (nodo->operacion) {
        case NOOKI_AG_REBANAR:
            nooki_ag_sumar(a, nooki_ag_retro_rebanar(tv, g, nodo->eje, nodo->extra[0],
                                                     nodo->extra[1]));
            break;
        case NOOKI_AG_TOMAR:
            nooki_ag_sumar(a, nooki_ag_retro_tomar(tv, g, nodo->eje, nodo->extra[0]));
            break;
        case NOOKI_AG_CONCATENAR:
            nooki_ag_retro_concatenar(nodo, g);
            break;
        case NOOKI_AG_REUNIR:
            nooki_ag_retro_reunir(nodo, g);
            break;
        case NOOKI_AG_IM2COL:
            nooki_ag_sumar(a, nooki_ag_retro_im2col(tv, g, nodo->extra[0], nodo->extra[1],
                                                    nodo->extra[2], nodo->extra[3],
                                                    nodo->extra[4], nodo->extra[5]));
            break;
        case NOOKI_AG_TRANSPUESTA_ULTIMOS:
            nooki_ag_sumar(a, nooki_ia_tf_transpuesta_ultimos(g));
            break;
        case NOOKI_AG_LOG: {
            const long long div = nooki_ia_tf_division(g, a->valor);
            if (div != 0) {
                nooki_ag_sumar(a, div);
            }
            break;
        }
        default:
            break;
    }
}
/* === CAPAS AVANZADAS (v1.42) === */

static void nooki_cap_abortar(nooki_capa* capa, long long marca) {
    nooki_ia_ag_soltar_hasta(marca);
    free(capa->params);
    free(capa);
}

long long nooki_ia_cap_embedding(long long vocabulario, long long dimension, long long semilla) {
    if (vocabulario <= 0 || dimension <= 0 || vocabulario > 1000000 || dimension > 1000000) {
        return 0;
    }
    nooki_capa* capa = nooki_cap_nueva(NOOKI_CAP_EMBEDDING);
    if (capa == NULL) {
        return 0;
    }
    if (!nooki_cap_params(capa, 1)) {
        free(capa);
        return 0;
    }
    const long long marca = nooki_ia_ag_marca();
    unsigned long long estado = 0;
    nooki_cap_semilla(&estado, semilla);
    const long long forma[2] = {vocabulario, dimension};
    const double limite =
        nooki_gen_raiz(6.0 / ((double)vocabulario + (double)dimension));
    capa->params[0] = nooki_cap_hoja_uniforme(forma, 2, 64, limite, &estado);
    if (capa->params[0] == 0) {
        nooki_cap_abortar(capa, marca);
        return 0;
    }
    capa->entradas = (int)vocabulario;
    capa->salidas = (int)dimension;
    capa->precision = 64;
    return nooki_cap_manejador(capa);
}

long long nooki_ia_cap_convolucion2d(long long entradas, long long salidas, long long kh,
                                     long long kw, long long paso, long long relleno,
                                     long long semilla) {
    if (entradas <= 0 || salidas <= 0 || kh <= 0 || kw <= 0 || paso <= 0 || relleno < 0 ||
        entradas > 1000000 || salidas > 1000000 || kh > 1000000 || kw > 1000000 ||
        paso > 1000000 || relleno > 1000000) {
        return 0;
    }
    nooki_capa* capa = nooki_cap_nueva(NOOKI_CAP_CONV2D);
    if (capa == NULL) {
        return 0;
    }
    if (!nooki_cap_params(capa, 2)) {
        free(capa);
        return 0;
    }
    const long long marca = nooki_ia_ag_marca();
    unsigned long long estado = 0;
    nooki_cap_semilla(&estado, semilla);
    const long long forma_peso[4] = {kh, kw, entradas, salidas};
    const long long forma_sesgo[1] = {salidas};
    const double limite = nooki_gen_raiz(
        6.0 / ((double)kh * (double)kw * (double)entradas + (double)salidas));
    capa->params[0] = nooki_cap_hoja_uniforme(forma_peso, 4, 64, limite, &estado);
    capa->params[1] = nooki_cap_hoja_ceros(forma_sesgo, 1, 64);
    if (capa->params[0] == 0 || capa->params[1] == 0) {
        nooki_cap_abortar(capa, marca);
        return 0;
    }
    capa->entradas = (int)entradas;
    capa->salidas = (int)salidas;
    capa->precision = 64;
    capa->kh = (int)kh;
    capa->kw = (int)kw;
    capa->paso = (int)paso;
    capa->relleno = (int)relleno;
    return nooki_cap_manejador(capa);
}

static long long nooki_cap_recurrente_crear(int tipo, long long entradas, long long ocultas,
                                            long long semilla) {
    if (entradas <= 0 || ocultas <= 0 || entradas > 1000000 || ocultas > 1000000) {
        return 0;
    }
    nooki_capa* capa = nooki_cap_nueva(tipo);
    if (capa == NULL) {
        return 0;
    }
    const int nparams = tipo == NOOKI_CAP_GRU ? 6 : 2;
    if (!nooki_cap_params(capa, nparams)) {
        free(capa);
        return 0;
    }
    const long long marca = nooki_ia_ag_marca();
    unsigned long long estado = 0;
    nooki_cap_semilla(&estado, semilla);
    const long long entrada_total = entradas + ocultas;
    long long grupos = ocultas;
    if (tipo == NOOKI_CAP_LSTM) {
        grupos = ocultas * 4;
    }
    const long long forma_peso[2] = {entrada_total, grupos};
    const long long forma_sesgo[1] = {grupos};
    const double limite =
        nooki_gen_raiz(6.0 / ((double)entrada_total + (double)grupos));
    if (tipo == NOOKI_CAP_GRU) {
        const long long forma_gru[2] = {entrada_total, ocultas};
        const long long forma_bgru[1] = {ocultas};
        const double limite_gru =
            nooki_gen_raiz(6.0 / ((double)entrada_total + (double)ocultas));
        capa->params[0] = nooki_cap_hoja_uniforme(forma_gru, 2, 64, limite_gru, &estado);
        capa->params[1] = nooki_cap_hoja_ceros(forma_bgru, 1, 64);
        capa->params[2] = nooki_cap_hoja_uniforme(forma_gru, 2, 64, limite_gru, &estado);
        capa->params[3] = nooki_cap_hoja_ceros(forma_bgru, 1, 64);
        capa->params[4] = nooki_cap_hoja_uniforme(forma_gru, 2, 64, limite_gru, &estado);
        capa->params[5] = nooki_cap_hoja_ceros(forma_bgru, 1, 64);
        for (int i = 0; i < 6; ++i) {
            if (capa->params[i] == 0) {
                nooki_cap_abortar(capa, marca);
                return 0;
            }
        }
    } else {
        capa->params[0] = nooki_cap_hoja_uniforme(forma_peso, 2, 64, limite, &estado);
        capa->params[1] = nooki_cap_hoja_ceros(forma_sesgo, 1, 64);
        if (capa->params[0] == 0 || capa->params[1] == 0) {
            nooki_cap_abortar(capa, marca);
            return 0;
        }
    }
    capa->entradas = (int)entradas;
    capa->salidas = (int)ocultas;
    capa->ocultas = (int)ocultas;
    capa->precision = 64;
    return nooki_cap_manejador(capa);
}

long long nooki_ia_cap_rnn(long long entradas, long long ocultas, long long semilla) {
    return nooki_cap_recurrente_crear(NOOKI_CAP_RNN, entradas, ocultas, semilla);
}

long long nooki_ia_cap_lstm(long long entradas, long long ocultas, long long semilla) {
    return nooki_cap_recurrente_crear(NOOKI_CAP_LSTM, entradas, ocultas, semilla);
}

long long nooki_ia_cap_gru(long long entradas, long long ocultas, long long semilla) {
    return nooki_cap_recurrente_crear(NOOKI_CAP_GRU, entradas, ocultas, semilla);
}

static long long nooki_cap_embedding_adelante(nooki_capa* capa, long long x) {
    return nooki_ia_ag_reunir(capa->params[0], x);
}

static long long nooki_cap_reformar_ag(long long x, const long long* forma, int rango) {
    nooki_vector_entero v;
    v.datos = (long long*)forma;
    v.largo = rango;
    v.capacidad = rango;
    return nooki_ia_ag_reformar(x, &v);
}

static long long nooki_cap_nchw_a_nhwc(long long x) {
    nooki_ag_nodo* xn = nooki_ag_de(x);
    nooki_tf* xv = xn == NULL ? NULL : nooki_tf_de(xn->valor);
    if (xv == NULL || xv->rango != 4) {
        return 0;
    }
    const long long n = xv->forma[0];
    const long long c = xv->forma[1];
    const long long h = xv->forma[2];
    const long long w = xv->forma[3];
    const long long f3[3] = {n, c, h * w};
    const long long f4[4] = {n, h, w, c};
    long long y = nooki_cap_reformar_ag(x, f3, 3);
    if (y == 0) {
        return 0;
    }
    y = nooki_ia_ag_transpuesta_ultimos(y);
    if (y == 0) {
        return 0;
    }
    return nooki_cap_reformar_ag(y, f4, 4);
}

static long long nooki_cap_nhwc_a_nchw(long long x) {
    nooki_ag_nodo* xn = nooki_ag_de(x);
    nooki_tf* xv = xn == NULL ? NULL : nooki_tf_de(xn->valor);
    if (xv == NULL || xv->rango != 4) {
        return 0;
    }
    const long long n = xv->forma[0];
    const long long h = xv->forma[1];
    const long long w = xv->forma[2];
    const long long c = xv->forma[3];
    const long long f3[3] = {n, h * w, c};
    const long long f4[4] = {n, c, h, w};
    long long y = nooki_cap_reformar_ag(x, f3, 3);
    if (y == 0) {
        return 0;
    }
    y = nooki_ia_ag_transpuesta_ultimos(y);
    if (y == 0) {
        return 0;
    }
    return nooki_cap_reformar_ag(y, f4, 4);
}

static long long nooki_cap_conv2d_adelante_nhwc(nooki_capa* capa, long long x) {
    nooki_ag_nodo* xn = nooki_ag_de(x);
    if (xn == NULL) {
        return 0;
    }
    nooki_tf* xv = nooki_tf_de(xn->valor);
    if (xv == NULL || xv->rango != 4 || xv->forma[3] != capa->entradas) {
        return 0;
    }
    const long long n = xv->forma[0];
    const long long h_in = xv->forma[1];
    const long long w_in = xv->forma[2];
    const long long canales = xv->forma[3];
    const long long h_pad = h_in + 2 * capa->relleno;
)nooki"
           R"nooki(    const long long w_pad = w_in + 2 * capa->relleno;
    if (h_pad < capa->kh || w_pad < capa->kw) {
        return 0;
    }
    const long long out_h = (h_pad - capa->kh) / capa->paso + 1;
    const long long out_w = (w_pad - capa->kw) / capa->paso + 1;
    const long long patches =
        nooki_ia_ag_im2col(x, capa->kh, capa->kw, capa->paso, capa->paso, capa->relleno,
                           capa->relleno);
    if (patches == 0) {
        return 0;
    }
    const long long forma_peso[2] = {(long long)capa->kh * capa->kw * canales, capa->salidas};
    const long long peso = nooki_cap_reformar_a(capa->params[0], forma_peso, 2);
    if (peso == 0) {
        return 0;
    }
    const long long producto = nooki_ia_ag_producto(patches, peso);
    if (producto == 0) {
        return 0;
    }
    const long long sumado = nooki_ia_ag_suma(producto, capa->params[1]);
    if (sumado == 0) {
        return 0;
    }
    const long long forma_salida[4] = {n, out_h, out_w, capa->salidas};
    return nooki_cap_reformar_a(sumado, forma_salida, 4);
}

static long long nooki_cap_conv2d_adelante(nooki_capa* capa, long long x) {
    if (capa->nchw) {
        long long nhwc = nooki_cap_nchw_a_nhwc(x);
        if (nhwc == 0) {
            return 0;
        }
        long long salida = nooki_cap_conv2d_adelante_nhwc(capa, nhwc);
        if (salida == 0) {
            return 0;
        }
        return nooki_cap_nhwc_a_nchw(salida);
    }
    return nooki_cap_conv2d_adelante_nhwc(capa, x);
}

static long long nooki_cap_pool2d_adelante(nooki_capa* capa, long long x, int maximo) {
    nooki_ag_nodo* xn = nooki_ag_de(x);
    nooki_tf* xv = xn == NULL ? NULL : nooki_tf_de(xn->valor);
    if (xv == NULL || xv->rango != 4) {
        return 0;
    }
    const long long n = xv->forma[0];
    const long long c = xv->forma[1];
    const long long h = xv->forma[2];
    const long long w = xv->forma[3];
    const long long h_pad = h + 2 * capa->relleno;
    const long long w_pad = w + 2 * capa->relleno;
    if (h_pad < capa->kh || w_pad < capa->kw) {
        return 0;
    }
    const long long out_h = (h_pad - capa->kh) / capa->paso + 1;
    const long long out_w = (w_pad - capa->kw) / capa->paso + 1;
    const long long filas = out_h * out_w;
    long long nhwc = nooki_cap_nchw_a_nhwc(x);
    if (nhwc == 0) {
        return 0;
    }
    const double relleno_valor = maximo ? -1.0e300 : 0.0;
    long long parches = nooki_ia_ag_im2col_relleno(nhwc, capa->kh, capa->kw, capa->paso,
                                                  capa->paso, capa->relleno, capa->relleno,
                                                  relleno_valor);
    if (parches == 0) {
        return 0;
    }
    const long long f4[4] = {n, filas, (long long)capa->kh * capa->kw, c};
    long long almacen = nooki_cap_reformar_ag(parches, f4, 4);
    if (almacen == 0) {
        return 0;
    }
    const long long f3[3] = {n, filas, c};
    const long long f4out[4] = {n, out_h, out_w, c};
    if (maximo) {
        long long reducido = nooki_ia_ag_maximo_eje(almacen, 2);
        if (reducido == 0) {
            return 0;
        }
        long long salida = nooki_cap_reformar_ag(reducido, f3, 3);
        if (salida == 0) {
            return 0;
        }
        salida = nooki_cap_reformar_ag(salida, f4out, 4);
        if (salida == 0) {
            return 0;
        }
        return nooki_cap_nhwc_a_nchw(salida);
    }
    if (capa->relleno == 0 || capa->incluir_relleno) {
        long long reducido = nooki_ia_ag_media_eje(almacen, 2);
        if (reducido == 0) {
            return 0;
        }
        long long salida = nooki_cap_reformar_ag(reducido, f3, 3);
        if (salida == 0) {
            return 0;
        }
        salida = nooki_cap_reformar_ag(salida, f4out, 4);
        if (salida == 0) {
            return 0;
        }
        return nooki_cap_nhwc_a_nchw(salida);
    }
    const long long forma[4] = {1, h, w, c};
    const long long t = nooki_tf_crear(forma, 4, 64, 1.0);
    if (t == 0) {
        return 0;
    }
    const long long mascara_hoja = nooki_ia_ag_hoja(t);
    nooki_ia_tf_liberar(t);
    if (mascara_hoja == 0) {
        return 0;
    }
    long long mascara = nooki_ia_ag_im2col_relleno(mascara_hoja, capa->kh, capa->kw,
                                                   capa->paso, capa->paso, capa->relleno,
                                                   capa->relleno, 0.0);
    if (mascara == 0) {
        return 0;
    }
    const long long fm4[4] = {1, filas, (long long)capa->kh * capa->kw, c};
    mascara = nooki_cap_reformar_ag(mascara, fm4, 4);
    if (mascara == 0) {
        return 0;
    }
    long long cuenta = nooki_ia_ag_suma_eje(mascara, 2);
    if (cuenta == 0) {
        return 0;
    }
    const long long fm3[3] = {1, filas, c};
    cuenta = nooki_cap_reformar_ag(cuenta, fm3, 3);
    if (cuenta == 0) {
        return 0;
    }
    const long long fmout[4] = {1, out_h, out_w, c};
    cuenta = nooki_cap_reformar_ag(cuenta, fmout, 4);
    if (cuenta == 0) {
        return 0;
    }
    long long suma = nooki_ia_ag_suma_eje(almacen, 2);
    if (suma == 0) {
        return 0;
    }
    suma = nooki_cap_reformar_ag(suma, f3, 3);
    if (suma == 0) {
        return 0;
    }
    suma = nooki_cap_reformar_ag(suma, f4out, 4);
    if (suma == 0) {
        return 0;
    }
    long long salida = nooki_ia_ag_division(suma, cuenta);
    if (salida == 0) {
        return 0;
    }
    return nooki_cap_nhwc_a_nchw(salida);
}

static long long nooki_cap_flatten_adelante(nooki_capa* capa, long long x) {
    nooki_ag_nodo* xn = nooki_ag_de(x);
    nooki_tf* xv = xn == NULL ? NULL : nooki_tf_de(xn->valor);
    if (xv == NULL) {
        return 0;
    }
    long long eje = capa->eje;
    if (eje < 0) {
        eje += xv->rango;
    }
    if (eje < 0 || eje > xv->rango) {
        return 0;
    }
    long long izquierda = 1;
    for (long long i = 0; i < eje; ++i) {
        izquierda *= xv->forma[i];
    }
    long long derecha = 1;
    for (long long i = eje; i < xv->rango; ++i) {
        derecha *= xv->forma[i];
    }
    const long long f2[2] = {izquierda, derecha};
    return nooki_cap_reformar_ag(x, f2, 2);
}

static long long nooki_cap_pad_adelante(nooki_capa* capa, long long x) {
    nooki_ag_nodo* xn = nooki_ag_de(x);
    nooki_tf* xv = xn == NULL ? NULL : nooki_tf_de(xn->valor);
    if (xv == NULL || xv->rango < 1 || xv->rango > 8 || capa->pad_rango != xv->rango) {
        return 0;
    }
    long long actual = x;
    for (int eje = 0; eje < capa->pad_rango; ++eje) {
        if (capa->pad_begin[eje] < 0 || capa->pad_end[eje] < 0) {
            return 0;
        }
        nooki_ag_nodo* an = nooki_ag_de(actual);
        nooki_tf* av = an == NULL ? NULL : nooki_tf_de(an->valor);
        if (av == NULL || av->rango != xv->rango) {
            return 0;
        }
        long long forma[8];
        for (int d = 0; d < av->rango; ++d) {
            forma[d] = av->forma[d];
        }
        if (capa->pad_begin[eje] > 0) {
            forma[eje] = capa->pad_begin[eje];
            const long long t = nooki_tf_crear(forma, av->rango, 64, capa->pad_valor);
            if (t == 0) {
                return 0;
            }
            const long long hoja = nooki_ia_ag_hoja(t);
            nooki_ia_tf_liberar(t);
            if (hoja == 0) {
                return 0;
            }
            actual = nooki_ia_ag_concatenar(hoja, actual, eje);
            if (actual == 0) {
                return 0;
            }
        }
        an = nooki_ag_de(actual);
        av = an == NULL ? NULL : nooki_tf_de(an->valor);
        if (av == NULL) {
            return 0;
        }
        if (capa->pad_end[eje] > 0) {
            for (int d = 0; d < av->rango; ++d) {
                forma[d] = av->forma[d];
            }
            forma[eje] = capa->pad_end[eje];
            const long long t = nooki_tf_crear(forma, av->rango, 64, capa->pad_valor);
            if (t == 0) {
                return 0;
            }
            const long long hoja = nooki_ia_ag_hoja(t);
            nooki_ia_tf_liberar(t);
            if (hoja == 0) {
                return 0;
            }
            actual = nooki_ia_ag_concatenar(actual, hoja, eje);
            if (actual == 0) {
                return 0;
            }
        }
    }
    return actual;
}

static long long nooki_cap_reshape_adelante(nooki_capa* capa, long long x) {
    nooki_ag_nodo* xn = nooki_ag_de(x);
    nooki_tf* xv = xn == NULL ? NULL : nooki_tf_de(xn->valor);
    if (xv == NULL || capa->reshape_rango < 1 || capa->reshape_rango > 8) {
        return 0;
    }
    long long forma[8];
    int negativo = -1;
    long long conocido = 1;
    for (int i = 0; i < capa->reshape_rango; ++i) {
        long long d = (long long)capa->reshape_forma[i];
        if (d == 0 && !capa->reshape_allowzero) {
            if (i >= xv->rango) {
                return 0;
            }
            d = xv->forma[i];
        } else if (d == -1) {
            if (negativo >= 0) {
                return 0;
            }
            negativo = i;
        } else if (d < 0) {
            return 0;
        }
        forma[i] = d;
        if (d > 0 && negativo != i) {
            conocido *= d;
        }
    }
    if (negativo >= 0) {
        if (conocido <= 0 || xv->total % conocido != 0) {
            return 0;
        }
        forma[negativo] = xv->total / conocido;
    }
    return nooki_cap_reformar_ag(x, forma, capa->reshape_rango);
}

static long long nooki_cap_recurrente_adelante(nooki_capa* capa, long long x) {
    nooki_ag_nodo* xn = nooki_ag_de(x);
    if (xn == NULL) {
        return 0;
    }
    nooki_tf* xv = nooki_tf_de(xn->valor);
)nooki"
           R"nooki(    if (xv == NULL || xv->rango != 3 || xv->forma[2] != capa->entradas) {
        return 0;
    }
    const long long batch = xv->forma[0];
    const long long tiempo = xv->forma[1];
    const long long ocultas = capa->ocultas;
    const long long forma_h[2] = {batch, ocultas};
    const long long forma_h3[3] = {batch, 1, ocultas};
    long long h = nooki_cap_hoja_ceros(forma_h, 2, 64);
    if (h == 0) {
        return 0;
    }
    long long celda = 0;
    if (capa->tipo == NOOKI_CAP_LSTM) {
        celda = nooki_cap_hoja_ceros(forma_h, 2, 64);
        if (celda == 0) {
            return 0;
        }
    }
    long long secuencia = 0;
    for (long long t = 0; t < tiempo; ++t) {
        const long long xt = nooki_ia_ag_tomar(x, 1, t);
        if (xt == 0) {
            return 0;
        }
        if (capa->tipo == NOOKI_CAP_RNN) {
            const long long hcat = nooki_ia_ag_concatenar(h, xt, 1);
            if (hcat == 0) {
                return 0;
            }
            const long long producto = nooki_ia_ag_producto(hcat, capa->params[0]);
            if (producto == 0) {
                return 0;
            }
            const long long sumado = nooki_ia_ag_suma(producto, capa->params[1]);
            if (sumado == 0) {
                return 0;
            }
            h = nooki_ia_ag_tanh(sumado);
            if (h == 0) {
                return 0;
            }
        } else if (capa->tipo == NOOKI_CAP_LSTM) {
            const long long hcat = nooki_ia_ag_concatenar(h, xt, 1);
            if (hcat == 0) {
                return 0;
            }
            const long long producto = nooki_ia_ag_producto(hcat, capa->params[0]);
            if (producto == 0) {
                return 0;
            }
            const long long puertas = nooki_ia_ag_suma(producto, capa->params[1]);
            if (puertas == 0) {
                return 0;
            }
            const long long gi = nooki_ia_ag_rebanar(puertas, 1, 0, ocultas);
            const long long gf = nooki_ia_ag_rebanar(puertas, 1, ocultas, 2 * ocultas);
            const long long gg = nooki_ia_ag_rebanar(puertas, 1, 2 * ocultas, 3 * ocultas);
            const long long go = nooki_ia_ag_rebanar(puertas, 1, 3 * ocultas, 4 * ocultas);
            if (gi == 0 || gf == 0 || gg == 0 || go == 0) {
                return 0;
            }
            const long long entrada = nooki_ia_ag_sigmoide(gi);
            const long long olvido = nooki_ia_ag_sigmoide(gf);
            const long long candidato = nooki_ia_ag_tanh(gg);
            const long long salida = nooki_ia_ag_sigmoide(go);
            if (entrada == 0 || olvido == 0 || candidato == 0 || salida == 0) {
                return 0;
            }
            const long long a = nooki_ia_ag_multiplicacion(olvido, celda);
            const long long b = nooki_ia_ag_multiplicacion(entrada, candidato);
            const long long nueva = nooki_ia_ag_suma(a, b);
            if (nueva == 0) {
                return 0;
            }
            const long long tanh_c = nooki_ia_ag_tanh(nueva);
            if (tanh_c == 0) {
                return 0;
            }
            h = nooki_ia_ag_multiplicacion(salida, tanh_c);
            if (h == 0) {
                return 0;
            }
            celda = nueva;
        } else if (capa->tipo == NOOKI_CAP_GRU) {
            const long long hcat = nooki_ia_ag_concatenar(h, xt, 1);
            if (hcat == 0) {
                return 0;
            }
            const long long pz = nooki_ia_ag_producto(hcat, capa->params[0]);
            const long long pz2 = pz == 0 ? 0 : nooki_ia_ag_suma(pz, capa->params[1]);
            const long long pr = nooki_ia_ag_producto(hcat, capa->params[2]);
            const long long pr2 = pr == 0 ? 0 : nooki_ia_ag_suma(pr, capa->params[3]);
            if (pz2 == 0 || pr2 == 0) {
                return 0;
            }
            const long long z = nooki_ia_ag_sigmoide(pz2);
            const long long r = nooki_ia_ag_sigmoide(pr2);
            if (z == 0 || r == 0) {
                return 0;
            }
            const long long rh = nooki_ia_ag_multiplicacion(r, h);
            if (rh == 0) {
                return 0;
            }
            const long long hcat2 = nooki_ia_ag_concatenar(rh, xt, 1);
            if (hcat2 == 0) {
                return 0;
            }
            const long long ph = nooki_ia_ag_producto(hcat2, capa->params[4]);
            const long long ph2 = ph == 0 ? 0 : nooki_ia_ag_suma(ph, capa->params[5]);
            if (ph2 == 0) {
                return 0;
            }
            const long long ht = nooki_ia_ag_tanh(ph2);
            if (ht == 0) {
                return 0;
            }
            const long long dif = nooki_ia_ag_resta(ht, h);
            if (dif == 0) {
                return 0;
            }
            const long long paso = nooki_ia_ag_multiplicacion(z, dif);
            if (paso == 0) {
                return 0;
            }
            h = nooki_ia_ag_suma(h, paso);
            if (h == 0) {
                return 0;
            }
        }
        const long long h3 = nooki_cap_reformar_a(h, forma_h3, 3);
        if (h3 == 0) {
            return 0;
        }
        if (secuencia == 0) {
            secuencia = h3;
        } else {
            const long long unida = nooki_ia_ag_concatenar(secuencia, h3, 1);
            if (unida == 0) {
                return 0;
            }
            secuencia = unida;
        }
    }
    return secuencia;
}

long long nooki_ia_cap_residual(long long objeto, long long x) {
    const long long y = nooki_ia_cap_adelante(objeto, x);
    if (y == 0) {
        return 0;
    }
    return nooki_ia_ag_suma(x, y);
}
/* === ATENCION Y TRANSFORMER (v1.42) === */

long long nooki_ia_tf_transpuesta_ultimos(long long manejador) {
    nooki_tf* t = nooki_tf_de(manejador);
    if (t == NULL || t->rango < 2) {
        return 0;
    }
    long long forma[NOOKI_TF_MAX_RANGO];
    for (int i = 0; i < t->rango; ++i) {
        forma[i] = t->forma[i];
    }
    const long long ultimo = forma[t->rango - 1];
    forma[t->rango - 1] = forma[t->rango - 2];
    forma[t->rango - 2] = ultimo;
    const long long h = nooki_tf_crear(forma, t->rango, t->precision, 0.0);
    nooki_tf* r = nooki_tf_de(h);
    if (r == NULL) {
        return 0;
    }
    long long coords[NOOKI_TF_MAX_RANGO];
    for (long long out = 0; out < r->total; ++out) {
        long long resto = out;
        for (int d = r->rango - 1; d >= 0; --d) {
            coords[d] = resto % r->forma[d];
            resto /= r->forma[d];
        }
        const long long tmp = coords[t->rango - 1];
        coords[t->rango - 1] = coords[t->rango - 2];
        coords[t->rango - 2] = tmp;
        long long in = 0;
        for (int d = 0; d < t->rango; ++d) {
            in = in * t->forma[d] + coords[d];
        }
        nooki_tf_escribir(r, out, nooki_tf_leer(t, in));
    }
    return h;
}

long long nooki_ia_ag_transpuesta_ultimos(long long h) {
    nooki_ag_nodo* a = nooki_ag_de(h);
    if (a == NULL) {
        return 0;
    }
    const long long v = nooki_ia_tf_transpuesta_ultimos(a->valor);
    if (v == 0) {
        return 0;
    }
    nooki_ag_nodo* nodo =
        nooki_ag_crear(v, NOOKI_AG_TRANSPUESTA_ULTIMOS, a, NULL, 0.0, 0);
    return nodo == NULL ? 0 : nooki_ag_manejador(nodo);
}

long long nooki_ia_cap_atencion(long long dimension, long long cabezas, long long semilla) {
    if (dimension <= 0 || cabezas <= 0 || dimension > 1000000 || cabezas > 1000000 ||
        dimension % cabezas != 0) {
        return 0;
    }
    nooki_capa* capa = nooki_cap_nueva(NOOKI_CAP_ATENCION);
    if (capa == NULL) {
        return 0;
    }
    if (!nooki_cap_params(capa, 8)) {
        free(capa);
        return 0;
    }
    const long long marca = nooki_ia_ag_marca();
    unsigned long long estado = 0;
    nooki_cap_semilla(&estado, semilla);
    const long long forma_peso[2] = {dimension, dimension};
    const long long forma_sesgo[1] = {dimension};
    const double limite = nooki_gen_raiz(6.0 / (2.0 * (double)dimension));
    for (int i = 0; i < 4; ++i) {
        capa->params[2 * i] =
            nooki_cap_hoja_uniforme(forma_peso, 2, 64, limite, &estado);
        capa->params[2 * i + 1] = nooki_cap_hoja_ceros(forma_sesgo, 1, 64);
    }
    for (int i = 0; i < 8; ++i) {
        if (capa->params[i] == 0) {
            nooki_cap_abortar(capa, marca);
            return 0;
        }
    }
    capa->entradas = (int)dimension;
    capa->salidas = (int)dimension;
    capa->precision = 64;
    capa->cabezas = (int)cabezas;
    return nooki_cap_manejador(capa);
}

long long nooki_ia_cap_transformer(long long dimension, long long cabezas, long long ocultas,
                                   long long semilla) {
    if (dimension <= 0 || cabezas <= 0 || ocultas <= 0 || dimension > 1000000 ||
        cabezas > 1000000 || ocultas > 1000000 || dimension % cabezas != 0) {
        return 0;
    }
    nooki_capa* capa = nooki_cap_nueva(NOOKI_CAP_TRANSFORMER);
    if (capa == NULL) {
        return 0;
    }
    if (!nooki_cap_params(capa, 12)) {
        free(capa);
        return 0;
    }
    const long long marca = nooki_ia_ag_marca();
    unsigned long long estado = 0;
    nooki_cap_semilla(&estado, semilla);
    const long long forma_peso[2] = {dimension, dimension};
    const long long forma_sesgo[1] = {dimension};
    const double limite = nooki_gen_raiz(6.0 / (2.0 * (double)dimension));
    for (int i = 0; i < 4; ++i) {
        capa->params[2 * i] =
            nooki_cap_hoja_uniforme(forma_peso, 2, 64, limite, &estado);
        capa->params[2 * i + 1] = nooki_cap_hoja_ceros(forma_sesgo, 1, 64);
    }
    const long long forma_w1[2] = {dimension, ocultas};
    const long long forma_b1[1] = {ocultas};
    const long long forma_w2[2] = {ocultas, dimension};
    const long long forma_b2[1] = {dimension};
)nooki"
           R"nooki(    const double limite_ff = nooki_gen_raiz(6.0 / ((double)dimension + (double)ocultas));
    capa->params[8] = nooki_cap_hoja_uniforme(forma_w1, 2, 64, limite_ff, &estado);
    capa->params[9] = nooki_cap_hoja_ceros(forma_b1, 1, 64);
    capa->params[10] = nooki_cap_hoja_uniforme(forma_w2, 2, 64, limite_ff, &estado);
    capa->params[11] = nooki_cap_hoja_ceros(forma_b2, 1, 64);
    for (int i = 0; i < 12; ++i) {
        if (capa->params[i] == 0) {
            nooki_cap_abortar(capa, marca);
            return 0;
        }
    }
    capa->entradas = (int)dimension;
    capa->salidas = (int)dimension;
    capa->precision = 64;
    capa->cabezas = (int)cabezas;
    capa->ocultas = (int)ocultas;
    return nooki_cap_manejador(capa);
}

static long long nooki_cap_atencion_nucleo(nooki_capa* capa, long long x) {
    nooki_ag_nodo* xn = nooki_ag_de(x);
    if (xn == NULL) {
        return 0;
    }
    nooki_tf* xv = nooki_tf_de(xn->valor);
    if (xv == NULL || xv->rango != 3 || xv->forma[2] != capa->entradas) {
        return 0;
    }
    const long long dimension = capa->entradas;
    const long long cabezas = capa->cabezas;
    if (cabezas <= 0 || dimension % cabezas != 0) {
        return 0;
    }
    const long long cabeza_dim = dimension / cabezas;
    const long long qp = nooki_ia_ag_producto(x, capa->params[0]);
    const long long q = qp == 0 ? 0 : nooki_ia_ag_suma(qp, capa->params[1]);
    const long long kp = nooki_ia_ag_producto(x, capa->params[2]);
    const long long k = kp == 0 ? 0 : nooki_ia_ag_suma(kp, capa->params[3]);
    const long long vp = nooki_ia_ag_producto(x, capa->params[4]);
    const long long v = vp == 0 ? 0 : nooki_ia_ag_suma(vp, capa->params[5]);
    if (q == 0 || k == 0 || v == 0) {
        return 0;
    }
    long long unida = 0;
    for (long long h = 0; h < cabezas; ++h) {
        const long long inicio = h * cabeza_dim;
        const long long fin = inicio + cabeza_dim;
        const long long qh = nooki_ia_ag_rebanar(q, 2, inicio, fin);
        const long long kh = nooki_ia_ag_rebanar(k, 2, inicio, fin);
        const long long vh = nooki_ia_ag_rebanar(v, 2, inicio, fin);
        if (qh == 0 || kh == 0 || vh == 0) {
            return 0;
        }
        const long long kht = nooki_ia_ag_transpuesta_ultimos(kh);
        if (kht == 0) {
            return 0;
        }
        const long long puntos = nooki_ia_ag_producto(qh, kht);
        if (puntos == 0) {
            return 0;
        }
        const long long pesos = nooki_ia_ag_softmax(puntos);
        if (pesos == 0) {
            return 0;
        }
        const long long salida = nooki_ia_ag_producto(pesos, vh);
        if (salida == 0) {
            return 0;
        }
        if (unida == 0) {
            unida = salida;
        } else {
            unida = nooki_ia_ag_concatenar(unida, salida, 2);
            if (unida == 0) {
                return 0;
            }
        }
    }
    if (unida == 0) {
        return 0;
    }
    const long long proyecto = nooki_ia_ag_producto(unida, capa->params[6]);
    if (proyecto == 0) {
        return 0;
    }
    return nooki_ia_ag_suma(proyecto, capa->params[7]);
}

static long long nooki_cap_atencion_adelante(nooki_capa* capa, long long x) {
    return nooki_cap_atencion_nucleo(capa, x);
}

static long long nooki_cap_transformer_adelante(nooki_capa* capa, long long x) {
    const long long atencion = nooki_cap_atencion_nucleo(capa, x);
    if (atencion == 0) {
        return 0;
    }
    const long long h = nooki_ia_ag_suma(x, atencion);
    if (h == 0) {
        return 0;
    }
    const long long p1 = nooki_ia_ag_producto(h, capa->params[8]);
    if (p1 == 0) {
        return 0;
    }
    const long long b1 = nooki_ia_ag_suma(p1, capa->params[9]);
    if (b1 == 0) {
        return 0;
    }
    const long long activacion = nooki_ia_ag_relu(b1);
    if (activacion == 0) {
        return 0;
    }
    const long long p2 = nooki_ia_ag_producto(activacion, capa->params[10]);
    if (p2 == 0) {
        return 0;
    }
    const long long ff = nooki_ia_ag_suma(p2, capa->params[11]);
    if (ff == 0) {
        return 0;
    }
    return nooki_ia_ag_suma(h, ff);
}
/* === PUENTE DE MIGRACION DE REDES (v1.43) === */

static int nooki_mig_fijar_hoja(long long hoja, const double* datos, const long long* forma,
                                int rango) {
    if (hoja == 0 || datos == NULL) {
        return 0;
    }
    const long long h = nooki_tf_crear(forma, rango, 64, 0.0);
    nooki_tf* t = nooki_tf_de(h);
    if (t == NULL) {
        return 0;
    }
    for (long long i = 0; i < t->total; ++i) {
        nooki_tf_escribir(t, i, datos[i]);
    }
    const int bien = nooki_ia_ag_fijar(hoja, h) != 0;
    nooki_ia_tf_liberar(h);
    return bien;
}

static int nooki_mig_agregar_densa(long long modelo, int entradas, int salidas,
                                   const double* pesos, const double* sesgos, long long semilla) {
    const long long capa = nooki_ia_cap_densa(entradas, salidas, semilla);
    if (capa == 0) {
        return 0;
    }
    const long long forma_peso[2] = {entradas, salidas};
    const long long forma_sesgo[1] = {salidas};
    const long long peso = nooki_ia_cap_parametro(capa, 0);
    const long long sesgo = nooki_ia_cap_parametro(capa, 1);
    const int bien = nooki_mig_fijar_hoja(peso, pesos, forma_peso, 2) &&
                     nooki_mig_fijar_hoja(sesgo, sesgos, forma_sesgo, 1);
    if (!bien) {
        nooki_ia_cap_liberar(capa);
        return 0;
    }
    if (!nooki_ia_cap_agregar(modelo, capa)) {
        nooki_ia_cap_liberar(capa);
        return 0;
    }
    return 1;
}

static int nooki_mig_agregar_activacion(long long modelo, int activacion) {
    long long capa = 0;
    if (activacion == NOOKI_GEN_SIGMOIDE) {
        capa = nooki_ia_cap_sigmoide();
    } else if (activacion == NOOKI_GEN_TANH) {
        capa = nooki_ia_cap_tanh();
    } else if (activacion == NOOKI_GEN_RELU) {
        capa = nooki_ia_cap_relu();
    } else if (activacion == NOOKI_GEN_SOFTMAX) {
        capa = nooki_ia_cap_softmax();
    } else if (activacion == NOOKI_GEN_LINEAL) {
        return 1;
    } else {
        return 0;
    }
    if (capa == 0) {
        return 0;
    }
    if (!nooki_ia_cap_agregar(modelo, capa)) {
        nooki_ia_cap_liberar(capa);
        return 0;
    }
    return 1;
}

static long long nooki_mig_semilla(unsigned int semilla, int indice) {
    return (long long)(semilla * 2654435761u + (unsigned int)indice * 2246822519u);
}

long long nooki_ia_red_a_capas_simple(long long manejador) {
    nooki_red* red = nooki_red_de(manejador);
    if (red == NULL || red->tipo != 1) {
        return 0;
    }
    const int entradas = red->entradas;
    const int ocultas = red->ocultas;
    double* w1 = (double*)malloc((size_t)entradas * (size_t)ocultas * sizeof(double));
    double* b1 = (double*)malloc((size_t)ocultas * sizeof(double));
    double* w2 = (double*)malloc((size_t)ocultas * sizeof(double));
    if (w1 == NULL || b1 == NULL || w2 == NULL) {
        free(w1);
        free(b1);
        free(w2);
        return 0;
    }
    for (int i = 0; i < entradas * ocultas; ++i) {
        w1[i] = red->pesos1[i]->valor;
    }
    for (int h = 0; h < ocultas; ++h) {
        b1[h] = red->sesgos1[h]->valor;
        w2[h] = red->pesos2[h]->valor;
    }
    const double b2 = red->sesgo2->valor;
    const long long modelo = nooki_ia_cap_secuencial();
    int bien = modelo != 0;
    bien = bien && nooki_mig_agregar_densa(modelo, entradas, ocultas, w1, b1, 1);
    bien = bien && nooki_mig_agregar_activacion(modelo, NOOKI_GEN_SIGMOIDE);
    bien = bien && nooki_mig_agregar_densa(modelo, ocultas, 1, w2, &b2, 2);
    bien = bien && nooki_mig_agregar_activacion(modelo, NOOKI_GEN_SIGMOIDE);
    free(w1);
    free(b1);
    free(w2);
    if (!bien) {
        if (modelo != 0) {
            nooki_ia_cap_liberar(modelo);
        }
        return 0;
    }
    return modelo;
}

long long nooki_ia_red_a_capas_clase(long long manejador) {
    nooki_red_clases* red = nooki_clases_de(manejador);
    if (red == NULL) {
        return 0;
    }
    const long long modelo = nooki_ia_cap_secuencial();
    int bien = modelo != 0;
    bien = bien && nooki_mig_agregar_densa(modelo, red->entradas, red->ocultas, red->w1,
                                            red->b1, 1);
    bien = bien && nooki_mig_agregar_activacion(modelo, NOOKI_GEN_SIGMOIDE);
    bien = bien && nooki_mig_agregar_densa(modelo, red->ocultas, red->clases, red->w2,
                                            red->b2, 2);
    bien = bien && nooki_mig_agregar_activacion(modelo, NOOKI_GEN_SOFTMAX);
    if (!bien) {
        if (modelo != 0) {
            nooki_ia_cap_liberar(modelo);
        }
        return 0;
    }
    return modelo;
}

long long nooki_ia_red_a_capas_profunda(long long manejador) {
    nooki_red_profunda* red = nooki_profunda_de(manejador);
    if (red == NULL) {
        return 0;
    }
    const long long modelo = nooki_ia_cap_secuencial();
    int bien = modelo != 0;
    bien = bien && nooki_mig_agregar_densa(modelo, red->entradas, red->ocultas, red->w1,
                                            red->b1, 1);
    bien = bien && nooki_mig_agregar_activacion(modelo, NOOKI_GEN_SIGMOIDE);
    bien = bien && nooki_mig_agregar_densa(modelo, red->ocultas, red->ocultas, red->w2,
                                            red->b2, 2);
    bien = bien && nooki_mig_agregar_activacion(modelo, NOOKI_GEN_SIGMOIDE);
    bien = bien && nooki_mig_agregar_densa(modelo, red->ocultas, red->clases, red->w3,
                                            red->b3, 3);
    bien = bien && nooki_mig_agregar_activacion(modelo, NOOKI_GEN_SOFTMAX);
    if (!bien) {
        if (modelo != 0) {
            nooki_ia_cap_liberar(modelo);
        }
        return 0;
    }
    return modelo;
}

long long nooki_ia_red_a_capas(long long manejador) {
    nooki_gen_red* red = nooki_gen_de(manejador);
)nooki"
           R"nooki(    if (red == NULL || !nooki_gen_finalizar(red) || !nooki_gen_config_valida(red)) {
        return 0;
    }
    const long long modelo = nooki_ia_cap_secuencial();
    if (modelo == 0) {
        return 0;
    }
    int bien = 1;
    for (int i = 0; i < red->n_ocultas && bien; ++i) {
        const nooki_gen_capa* c = &red->ocultas[i];
        bien = nooki_mig_agregar_densa(modelo, c->entradas, c->salidas, c->pesos, c->sesgos,
                                       nooki_mig_semilla(red->semilla, i));
        if (bien) {
            bien = nooki_mig_agregar_activacion(modelo, c->activacion);
        }
        if (bien && red->dropout > 0.0) {
            const long long capa =
                nooki_ia_cap_dropout(red->dropout, nooki_mig_semilla(red->semilla, 100 + i));
            if (capa == 0 || !nooki_ia_cap_agregar(modelo, capa)) {
                if (capa != 0) {
                    nooki_ia_cap_liberar(capa);
                }
                bien = 0;
            }
        }
    }
    if (bien) {
        const nooki_gen_capa* c = &red->salida;
        bien = nooki_mig_agregar_densa(modelo, c->entradas, c->salidas, c->pesos, c->sesgos,
                                       nooki_mig_semilla(red->semilla, 200));
        if (bien) {
            bien = nooki_mig_agregar_activacion(modelo, red->activacion_salida);
        }
    }
    if (!bien) {
        nooki_ia_cap_liberar(modelo);
        return 0;
    }
    nooki_ia_cap_modo(modelo, 0);
    return modelo;
}
/* === EXPORTACION ONNX (v1.45) === */

typedef struct {
    unsigned char* datos;
    size_t largo;
    size_t capacidad;
} nooki_onnx_buf;

typedef struct {
    int entradas;
    int salidas;
    int activacion;
    const double* pesos;
    const double* sesgos;
    double* memoria_pesos;
    double* memoria_sesgos;
} nooki_onnx_capa;

static void nooki_onnx_libre(nooki_onnx_buf* b) {
    free(b->datos);
    b->datos = NULL;
    b->largo = 0;
    b->capacidad = 0;
}

static int nooki_onnx_agregar(nooki_onnx_buf* b, const void* datos, size_t cuantos) {
    if (cuantos == 0) {
        return 1;
    }
    if (b->largo + cuantos > b->capacidad) {
        size_t nueva = b->capacidad == 0 ? 256 : b->capacidad;
        while (nueva < b->largo + cuantos) {
            if (nueva > (size_t)-1 / 2) {
                return 0;
            }
            nueva *= 2;
        }
        unsigned char* p = (unsigned char*)realloc(b->datos, nueva);
        if (p == NULL) {
            return 0;
        }
        b->datos = p;
        b->capacidad = nueva;
    }
    memcpy(b->datos + b->largo, datos, cuantos);
    b->largo += cuantos;
    return 1;
}

static int nooki_onnx_varint(nooki_onnx_buf* b, unsigned long long valor) {
    unsigned char bytes[10];
    int n = 0;
    do {
        unsigned char byte = (unsigned char)(valor & 0x7Fu);
        valor >>= 7;
        if (valor != 0) {
            byte |= 0x80u;
        }
        bytes[n++] = byte;
    } while (valor != 0);
    return nooki_onnx_agregar(b, bytes, (size_t)n);
}

static int nooki_onnx_clave(nooki_onnx_buf* b, int campo, int cable) {
    return nooki_onnx_varint(b, ((unsigned long long)campo << 3) | (unsigned long long)cable);
}

static int nooki_onnx_campo_varint(nooki_onnx_buf* b, int campo, unsigned long long valor) {
    return nooki_onnx_clave(b, campo, 0) && nooki_onnx_varint(b, valor);
}

static int nooki_onnx_campo_bytes(nooki_onnx_buf* b, int campo, const void* datos,
                                  size_t cuantos) {
    return nooki_onnx_clave(b, campo, 2) && nooki_onnx_varint(b, cuantos) &&
           nooki_onnx_agregar(b, datos, cuantos);
}

static int nooki_onnx_campo_cadena(nooki_onnx_buf* b, int campo, const char* texto) {
    return nooki_onnx_campo_bytes(b, campo, texto, strlen(texto));
}

static int nooki_onnx_campo_mensaje(nooki_onnx_buf* b, int campo, const nooki_onnx_buf* mensaje) {
    return nooki_onnx_campo_bytes(b, campo, mensaje->datos, mensaje->largo);
}

static int nooki_onnx_tensor(nooki_onnx_buf* grafo, const char* nombre, const long long* dims,
                             int rango, const double* datos, long long total) {
    nooki_onnx_buf tensor = {0};
    nooki_onnx_buf crudo = {0};
    int bien = 1;
    for (int i = 0; i < rango && bien; ++i) {
        bien = nooki_onnx_campo_varint(&tensor, 1, (unsigned long long)dims[i]);
    }
    bien = bien && nooki_onnx_campo_varint(&tensor, 2, 1);
    bien = bien && nooki_onnx_campo_cadena(&tensor, 8, nombre);
    for (long long i = 0; i < total && bien; ++i) {
        const float valor = (float)datos[i];
        bien = nooki_onnx_agregar(&crudo, &valor, sizeof(valor));
    }
    bien = bien && nooki_onnx_campo_bytes(&tensor, 9, crudo.datos, crudo.largo);
    bien = bien && nooki_onnx_campo_mensaje(grafo, 5, &tensor);
    nooki_onnx_libre(&tensor);
    nooki_onnx_libre(&crudo);
    return bien;
}

static int nooki_onnx_valor(nooki_onnx_buf* grafo, int campo, const char* nombre,
                            int caracteristicas) {
    nooki_onnx_buf forma = {0};
    nooki_onnx_buf dimension = {0};
    nooki_onnx_buf tensor_tipo = {0};
    nooki_onnx_buf tipo = {0};
    nooki_onnx_buf valor = {0};
    int bien = nooki_onnx_campo_cadena(&dimension, 2, "lote") &&
               nooki_onnx_campo_mensaje(&forma, 1, &dimension);
    nooki_onnx_libre(&dimension);
    bien = bien && nooki_onnx_campo_varint(&dimension, 1, (unsigned long long)caracteristicas) &&
           nooki_onnx_campo_mensaje(&forma, 1, &dimension);
    bien = bien && nooki_onnx_campo_varint(&tensor_tipo, 1, 1) &&
           nooki_onnx_campo_mensaje(&tensor_tipo, 2, &forma);
    bien = bien && nooki_onnx_campo_mensaje(&tipo, 1, &tensor_tipo);
    bien = bien && nooki_onnx_campo_cadena(&valor, 1, nombre) &&
           nooki_onnx_campo_mensaje(&valor, 2, &tipo);
    bien = bien && nooki_onnx_campo_mensaje(grafo, campo, &valor);
    nooki_onnx_libre(&forma);
    nooki_onnx_libre(&dimension);
    nooki_onnx_libre(&tensor_tipo);
    nooki_onnx_libre(&tipo);
    nooki_onnx_libre(&valor);
    return bien;
}

static int nooki_onnx_nodo(nooki_onnx_buf* grafo, const char* operacion, const char* entrada1,
                           const char* entrada2, const char* salida, const char* nombre,
                           int softmax) {
    nooki_onnx_buf nodo = {0};
    int bien = nooki_onnx_campo_cadena(&nodo, 1, entrada1);
    if (entrada2 != NULL) {
        bien = bien && nooki_onnx_campo_cadena(&nodo, 1, entrada2);
    }
    bien = bien && nooki_onnx_campo_cadena(&nodo, 2, salida) &&
           nooki_onnx_campo_cadena(&nodo, 3, nombre) &&
           nooki_onnx_campo_cadena(&nodo, 4, operacion);
    if (bien && softmax) {
        nooki_onnx_buf atributo = {0};
        bien = nooki_onnx_campo_cadena(&atributo, 1, "axis") &&
               nooki_onnx_campo_varint(&atributo, 3, 1) &&
               nooki_onnx_campo_varint(&atributo, 20, 2) &&
               nooki_onnx_campo_mensaje(&nodo, 5, &atributo);
        nooki_onnx_libre(&atributo);
    }
    bien = bien && nooki_onnx_campo_mensaje(grafo, 1, &nodo);
    nooki_onnx_libre(&nodo);
    return bien;
}

static const char* nooki_onnx_activacion(int activacion, int* softmax) {
    *softmax = 0;
    switch (activacion) {
        case NOOKI_GEN_SIGMOIDE:
            return "Sigmoid";
        case NOOKI_GEN_TANH:
            return "Tanh";
        case NOOKI_GEN_RELU:
            return "Relu";
        case NOOKI_GEN_SOFTMAX:
            *softmax = 1;
            return "Softmax";
        default:
            return NULL;
    }
}

static int nooki_onnx_exportar(const nooki_onnx_capa* capas, int n, int entradas, int salidas,
                               const char* ruta) {
    if (ruta == NULL || capas == NULL || n < 1 || entradas < 1 || salidas < 1) {
        return 0;
    }
    nooki_onnx_buf grafo = {0};
    nooki_onnx_buf modelo = {0};
    int bien = nooki_onnx_campo_cadena(&grafo, 2, "nooki");
    char previo[64];
    strcpy(previo, "entrada");
    for (int i = 0; i < n && bien; ++i) {
        const nooki_onnx_capa* capa = &capas[i];
        char peso[32];
        char sesgo[32];
        char pre[32];
        char zeta[32];
        char salida_capa[64];
        char nombre_nodo[64];
        snprintf(peso, sizeof(peso), "W%d", i);
        snprintf(sesgo, sizeof(sesgo), "B%d", i);
        const long long dims_peso[2] = {capa->entradas, capa->salidas};
        const long long dims_sesgo[1] = {capa->salidas};
        bien = nooki_onnx_tensor(&grafo, peso, dims_peso, 2, capa->pesos,
                                 (long long)capa->entradas * (long long)capa->salidas) &&
               nooki_onnx_tensor(&grafo, sesgo, dims_sesgo, 1, capa->sesgos, capa->salidas);
        if (!bien) {
            break;
        }
        if (i == n - 1) {
            strcpy(salida_capa, "salida");
        } else {
            snprintf(salida_capa, sizeof(salida_capa), "h%d", i);
        }
        snprintf(zeta, sizeof(zeta), "z%d", i);
        snprintf(nombre_nodo, sizeof(nombre_nodo), "matmul%d", i);
        bien = nooki_onnx_nodo(&grafo, "MatMul", previo, peso, zeta, nombre_nodo, 0);
        int softmax = 0;
        const char* activacion = nooki_onnx_activacion(capa->activacion, &softmax);
        if (bien && capa->activacion == NOOKI_GEN_LINEAL) {
            snprintf(nombre_nodo, sizeof(nombre_nodo), "add%d", i);
            bien = nooki_onnx_nodo(&grafo, "Add", zeta, sesgo, salida_capa, nombre_nodo, 0);
        } else if (bien && activacion != NULL) {
            snprintf(pre, sizeof(pre), "a%d", i);
            snprintf(nombre_nodo, sizeof(nombre_nodo), "add%d", i);
            bien = nooki_onnx_nodo(&grafo, "Add", zeta, sesgo, pre, nombre_nodo, 0);
            if (bien) {
                snprintf(nombre_nodo, sizeof(nombre_nodo), "activacion%d", i);
                bien = nooki_onnx_nodo(&grafo, activacion, pre, NULL, salida_capa, nombre_nodo,
                                       softmax);
            }
        } else {
            bien = 0;
)nooki"
           R"nooki(        }
        strcpy(previo, salida_capa);
    }
    bien = bien && nooki_onnx_valor(&grafo, 11, "entrada", entradas);
    bien = bien && nooki_onnx_valor(&grafo, 12, "salida", salidas);
    if (bien) {
        bien = nooki_onnx_campo_varint(&modelo, 1, 8) &&
               nooki_onnx_campo_cadena(&modelo, 2, "nooki") &&
               nooki_onnx_campo_cadena(&modelo, 3, "1.45.0") &&
               nooki_onnx_campo_mensaje(&modelo, 7, &grafo);
    }
    if (bien) {
        nooki_onnx_buf opset = {0};
        bien = nooki_onnx_campo_varint(&opset, 2, 13) &&
               nooki_onnx_campo_mensaje(&modelo, 8, &opset);
        nooki_onnx_libre(&opset);
    }
    if (bien) {
        FILE* flujo = fopen(ruta, "wb");
        if (flujo == NULL) {
            bien = 0;
        } else {
            bien = fwrite(modelo.datos, 1, modelo.largo, flujo) == modelo.largo;
            if (fclose(flujo) != 0) {
                bien = 0;
            }
        }
    }
    nooki_onnx_libre(&grafo);
    nooki_onnx_libre(&modelo);
    return bien;
}

static double* nooki_onnx_hoja_dobles(long long hoja, long long* total) {
    if (hoja == 0) {
        return NULL;
    }
    const long long copia = nooki_ia_ag_valor(hoja);
    if (copia == 0) {
        return NULL;
    }
    nooki_tf* tensor = nooki_tf_de(copia);
    if (tensor == NULL) {
        nooki_ia_tf_liberar(copia);
        return NULL;
    }
    double* datos = (double*)malloc((size_t)tensor->total * sizeof(double));
    if (datos == NULL) {
        nooki_ia_tf_liberar(copia);
        return NULL;
    }
    for (long long i = 0; i < tensor->total; ++i) {
        datos[i] = nooki_tf_leer(tensor, i);
    }
    if (total != NULL) {
        *total = tensor->total;
    }
    nooki_ia_tf_liberar(copia);
    return datos;
}

static int nooki_onnx_hoja_forma(long long hoja, long long* dims, int* rango) {
    if (hoja == 0 || dims == NULL || rango == NULL) {
        return 0;
    }
    const long long copia = nooki_ia_ag_valor(hoja);
    nooki_tf* t = nooki_tf_de(copia);
    if (t == NULL || t->rango < 1 || t->rango > 8) {
        if (copia != 0) {
            nooki_ia_tf_liberar(copia);
        }
        return 0;
    }
    for (int i = 0; i < t->rango; ++i) {
        dims[i] = t->forma[i];
    }
    *rango = t->rango;
    nooki_ia_tf_liberar(copia);
    return 1;
}

static int nooki_onnx_tensor_int64(nooki_onnx_buf* grafo, const char* nombre,
                                   const long long* dims, int rango, const long long* datos,
                                   long long total) {
    nooki_onnx_buf tensor = {0};
    nooki_onnx_buf crudo = {0};
    int bien = 1;
    for (int i = 0; i < rango && bien; ++i) {
        bien = nooki_onnx_campo_varint(&tensor, 1, (unsigned long long)dims[i]);
    }
    bien = bien && nooki_onnx_campo_varint(&tensor, 2, 7);
    bien = bien && nooki_onnx_campo_cadena(&tensor, 8, nombre);
    for (long long i = 0; i < total && bien; ++i) {
        bien = nooki_onnx_agregar(&crudo, &datos[i], sizeof(long long));
    }
    bien = bien && nooki_onnx_campo_bytes(&tensor, 9, crudo.datos, crudo.largo);
    bien = bien && nooki_onnx_campo_mensaje(grafo, 5, &tensor);
    nooki_onnx_libre(&tensor);
    nooki_onnx_libre(&crudo);
    return bien;
}

static int nooki_onnx_valor_sin_forma(nooki_onnx_buf* grafo, int campo, const char* nombre) {
    nooki_onnx_buf tensor_tipo = {0};
    nooki_onnx_buf tipo = {0};
    nooki_onnx_buf valor = {0};
    int bien = nooki_onnx_campo_varint(&tensor_tipo, 1, 1) &&
               nooki_onnx_campo_mensaje(&tipo, 1, &tensor_tipo) &&
               nooki_onnx_campo_cadena(&valor, 1, nombre) &&
               nooki_onnx_campo_mensaje(&valor, 2, &tipo) &&
               nooki_onnx_campo_mensaje(grafo, campo, &valor);
    nooki_onnx_libre(&tensor_tipo);
    nooki_onnx_libre(&tipo);
    nooki_onnx_libre(&valor);
    return bien;
}

static int nooki_onnx_nodo_abrir(nooki_onnx_buf* nodo, const char* op, const char* nombre,
                                 const char* salida, const char* const* entradas, int n) {
    int bien = 1;
    for (int i = 0; i < n && bien; ++i) {
        bien = nooki_onnx_campo_cadena(nodo, 1, entradas[i]);
    }
    bien = bien && nooki_onnx_campo_cadena(nodo, 2, salida) &&
           nooki_onnx_campo_cadena(nodo, 3, nombre) &&
           nooki_onnx_campo_cadena(nodo, 4, op);
    return bien;
}

static int nooki_onnx_nodo_cerrar(nooki_onnx_buf* grafo, nooki_onnx_buf* nodo) {
    return nooki_onnx_campo_mensaje(grafo, 1, nodo);
}

static int nooki_onnx_nodo_attr_int(nooki_onnx_buf* nodo, const char* nombre,
                                    long long valor) {
    nooki_onnx_buf attr = {0};
    const int bien = nooki_onnx_campo_cadena(&attr, 1, nombre) &&
                     nooki_onnx_campo_varint(&attr, 3, (unsigned long long)valor) &&
                     nooki_onnx_campo_varint(&attr, 20, 2) &&
                     nooki_onnx_campo_mensaje(nodo, 5, &attr);
    nooki_onnx_libre(&attr);
    return bien;
}

static int nooki_onnx_nodo_attr_ints(nooki_onnx_buf* nodo, const char* nombre,
                                     const long long* valores, int n) {
    nooki_onnx_buf empaquetado = {0};
    int bien = 1;
    for (int i = 0; i < n && bien; ++i) {
        bien = nooki_onnx_varint(&empaquetado, (unsigned long long)valores[i]);
    }
    nooki_onnx_buf attr = {0};
    bien = bien && nooki_onnx_campo_cadena(&attr, 1, nombre) &&
           nooki_onnx_campo_bytes(&attr, 8, empaquetado.datos, empaquetado.largo) &&
           nooki_onnx_campo_varint(&attr, 20, 7) &&
           nooki_onnx_campo_mensaje(nodo, 5, &attr);
    nooki_onnx_libre(&attr);
    nooki_onnx_libre(&empaquetado);
    return bien;
}

static int nooki_onnx_grafo_densa(nooki_onnx_buf* grafo, nooki_capa* c, int idx,
                                  const char* entrada, const char* salida) {
    const long long tw = (long long)c->entradas * c->salidas;
    long long leido = 0;
    double* w = nooki_onnx_hoja_dobles(c->params[0], &leido);
    if (w == NULL || leido != tw) {
        free(w);
        return 0;
    }
    double* b = nooki_onnx_hoja_dobles(c->params[1], &leido);
    if (b == NULL || leido != c->salidas) {
        free(w);
        free(b);
        return 0;
    }
    char wn[32], bn[32], mn[32], nn[64];
    snprintf(wn, sizeof(wn), "w%d", idx);
    snprintf(bn, sizeof(bn), "b%d", idx);
    snprintf(mn, sizeof(mn), "m%d", idx);
    const long long wd[2] = {c->entradas, c->salidas};
    const long long bd[1] = {c->salidas};
    int bien = nooki_onnx_tensor(grafo, wn, wd, 2, w, tw) &&
               nooki_onnx_tensor(grafo, bn, bd, 1, b, c->salidas);
    if (bien) {
        const char* ent[2] = {entrada, wn};
        nooki_onnx_buf nodo = {0};
        snprintf(nn, sizeof(nn), "matmul%d", idx);
        bien = nooki_onnx_nodo_abrir(&nodo, "MatMul", nn, mn, ent, 2) &&
               nooki_onnx_nodo_cerrar(grafo, &nodo);
        nooki_onnx_libre(&nodo);
    }
    if (bien) {
        const char* ent[2] = {mn, bn};
        nooki_onnx_buf nodo = {0};
        snprintf(nn, sizeof(nn), "add%d", idx);
        bien = nooki_onnx_nodo_abrir(&nodo, "Add", nn, salida, ent, 2) &&
               nooki_onnx_nodo_cerrar(grafo, &nodo);
        nooki_onnx_libre(&nodo);
    }
    free(w);
    free(b);
    return bien;
}

static const char* nooki_onnx_grafo_activacion(int tipo) {
    switch (tipo) {
        case NOOKI_CAP_RELU:
            return "Relu";
        case NOOKI_CAP_SIGMOIDE:
            return "Sigmoid";
        case NOOKI_CAP_TANH:
            return "Tanh";
        case NOOKI_CAP_SOFTMAX:
            return "Softmax";
        default:
            return NULL;
    }
}

static int nooki_onnx_grafo_activacion_nodo(nooki_onnx_buf* grafo, nooki_capa* c, int idx,
                                            const char* entrada, const char* salida) {
    const char* op = nooki_onnx_grafo_activacion(c->tipo);
    if (op == NULL) {
        return 0;
    }
    char nn[64];
    snprintf(nn, sizeof(nn), "act%d", idx);
    const char* ent[1] = {entrada};
    nooki_onnx_buf nodo = {0};
    int bien = nooki_onnx_nodo_abrir(&nodo, op, nn, salida, ent, 1);
    if (bien && c->tipo == NOOKI_CAP_SOFTMAX) {
        bien = nooki_onnx_nodo_attr_int(&nodo, "axis", -1);
    }
    bien = bien && nooki_onnx_nodo_cerrar(grafo, &nodo);
    nooki_onnx_libre(&nodo);
    return bien;
}

static int nooki_onnx_grafo_conv(nooki_onnx_buf* grafo, nooki_capa* c, int idx,
                                 const char* entrada, const char* salida) {
    const long long tw = (long long)c->kh * c->kw * c->entradas * c->salidas;
    long long leido = 0;
    double* w = nooki_onnx_hoja_dobles(c->params[0], &leido);
    if (w == NULL || leido != tw || !c->nchw) {
        free(w);
        return 0;
    }
    double* b = nooki_onnx_hoja_dobles(c->params[1], &leido);
    if (b == NULL || leido != c->salidas) {
        free(w);
        free(b);
        return 0;
    }
    double* oihw = (double*)malloc((size_t)tw * sizeof(double));
    if (oihw == NULL) {
        free(w);
        free(b);
        return 0;
    }
    for (long long o = 0; o < c->salidas; ++o) {
        for (long long ii = 0; ii < c->entradas; ++ii) {
            for (long long ki = 0; ki < c->kh; ++ki) {
                for (long long kj = 0; kj < c->kw; ++kj) {
                    const long long origen =
                        ((ki * c->kw + kj) * c->entradas + ii) * c->salidas + o;
                    const long long destino =
                        (((o * c->entradas + ii) * c->kh + ki) * c->kw + kj);
                    oihw[destino] = w[origen];
                }
            }
        }
    }
    free(w);
    char wn[32], bn[32], nn[64];
    snprintf(wn, sizeof(wn), "w%d", idx);
    snprintf(bn, sizeof(bn), "b%d", idx);
    const long long wd[4] = {c->salidas, c->entradas, c->kh, c->kw};
    const long long bd[1] = {c->salidas};
    const long long kernel[2] = {c->kh, c->kw};
)nooki"
           R"nooki(    const long long strides[2] = {c->paso, c->paso};
    const long long pads[4] = {c->relleno, c->relleno, c->relleno, c->relleno};
    int bien = nooki_onnx_tensor(grafo, wn, wd, 4, oihw, tw) &&
               nooki_onnx_tensor(grafo, bn, bd, 1, b, c->salidas);
    free(oihw);
    free(b);
    if (bien) {
        const char* ent[3] = {entrada, wn, bn};
        nooki_onnx_buf nodo = {0};
        snprintf(nn, sizeof(nn), "conv%d", idx);
        bien = nooki_onnx_nodo_abrir(&nodo, "Conv", nn, salida, ent, 3) &&
               nooki_onnx_nodo_attr_ints(&nodo, "kernel_shape", kernel, 2) &&
               nooki_onnx_nodo_attr_ints(&nodo, "strides", strides, 2) &&
               nooki_onnx_nodo_attr_ints(&nodo, "pads", pads, 4) &&
               nooki_onnx_nodo_cerrar(grafo, &nodo);
        nooki_onnx_libre(&nodo);
    }
    return bien;
}

static int nooki_onnx_grafo_pool(nooki_onnx_buf* grafo, nooki_capa* c, int idx,
                                 const char* entrada, const char* salida) {
    const int maximo = c->tipo == NOOKI_CAP_MAXPOOL2D;
    const long long kernel[2] = {c->kh, c->kw};
    const long long strides[2] = {c->paso, c->paso};
    const long long pads[4] = {c->relleno, c->relleno, c->relleno, c->relleno};
    char nn[64];
    snprintf(nn, sizeof(nn), "pool%d", idx);
    const char* ent[1] = {entrada};
    nooki_onnx_buf nodo = {0};
    int bien = nooki_onnx_nodo_abrir(&nodo, maximo ? "MaxPool" : "AveragePool", nn, salida,
                                     ent, 1) &&
               nooki_onnx_nodo_attr_ints(&nodo, "kernel_shape", kernel, 2) &&
               nooki_onnx_nodo_attr_ints(&nodo, "strides", strides, 2) &&
               nooki_onnx_nodo_attr_ints(&nodo, "pads", pads, 4);
    if (bien && !maximo && c->incluir_relleno) {
        bien = nooki_onnx_nodo_attr_int(&nodo, "count_include_pad", 1);
    }
    bien = bien && nooki_onnx_nodo_cerrar(grafo, &nodo);
    nooki_onnx_libre(&nodo);
    return bien;
}

static int nooki_onnx_grafo_flatten(nooki_onnx_buf* grafo, nooki_capa* c, int idx,
                                    const char* entrada, const char* salida) {
    char nn[64];
    snprintf(nn, sizeof(nn), "flatten%d", idx);
    const char* ent[1] = {entrada};
    nooki_onnx_buf nodo = {0};
    const int bien = nooki_onnx_nodo_abrir(&nodo, "Flatten", nn, salida, ent, 1) &&
                     nooki_onnx_nodo_attr_int(&nodo, "axis", c->eje) &&
                     nooki_onnx_nodo_cerrar(grafo, &nodo);
    nooki_onnx_libre(&nodo);
    return bien;
}

static int nooki_onnx_grafo_batchnorm(nooki_onnx_buf* grafo, nooki_capa* c, int idx,
                                      const char* entrada, const char* salida) {
    long long ta = 0;
    long long tb = 0;
    double* a = nooki_onnx_hoja_dobles(c->constante, &ta);
    double* b = nooki_onnx_hoja_dobles(c->constante2, &tb);
    if (a == NULL || b == NULL || ta != tb || ta < 1) {
        free(a);
        free(b);
        return 0;
    }
    double* media = (double*)calloc((size_t)ta, sizeof(double));
    double* varianza = (double*)malloc((size_t)ta * sizeof(double));
    if (media == NULL || varianza == NULL) {
        free(a);
        free(b);
        free(media);
        free(varianza);
        return 0;
    }
    for (long long i = 0; i < ta; ++i) {
        varianza[i] = 1.0 - 1.0e-5;
    }
    char sn[32], bn[32], mn[32], vn[32], nn[64];
    snprintf(sn, sizeof(sn), "bn_s%d", idx);
    snprintf(bn, sizeof(bn), "bn_b%d", idx);
    snprintf(mn, sizeof(mn), "bn_m%d", idx);
    snprintf(vn, sizeof(vn), "bn_v%d", idx);
    const long long dims[1] = {ta};
    int bien = nooki_onnx_tensor(grafo, sn, dims, 1, a, ta) &&
               nooki_onnx_tensor(grafo, bn, dims, 1, b, ta) &&
               nooki_onnx_tensor(grafo, mn, dims, 1, media, ta) &&
               nooki_onnx_tensor(grafo, vn, dims, 1, varianza, ta);
    free(a);
    free(b);
    free(media);
    free(varianza);
    if (bien) {
        const char* ent[5] = {entrada, sn, bn, mn, vn};
        nooki_onnx_buf nodo = {0};
        snprintf(nn, sizeof(nn), "bn%d", idx);
        bien = nooki_onnx_nodo_abrir(&nodo, "BatchNormalization", nn, salida, ent, 5) &&
               nooki_onnx_nodo_cerrar(grafo, &nodo);
        nooki_onnx_libre(&nodo);
    }
    return bien;
}

static int nooki_onnx_grafo_pad(nooki_onnx_buf* grafo, nooki_capa* c, int idx,
                                const char* entrada, const char* salida) {
    if (c->pad_rango < 1 || c->pad_rango > 8) {
        return 0;
    }
    long long pads[16];
    for (int i = 0; i < c->pad_rango; ++i) {
        pads[i] = c->pad_begin[i];
        pads[c->pad_rango + i] = c->pad_end[i];
    }
    char pn[32], vn[32], nn[64];
    snprintf(pn, sizeof(pn), "pads%d", idx);
    snprintf(vn, sizeof(vn), "pv%d", idx);
    const long long pdims[1] = {2 * c->pad_rango};
    const double valor = c->pad_valor;
    int bien = nooki_onnx_tensor_int64(grafo, pn, pdims, 1, pads, 2 * c->pad_rango) &&
               nooki_onnx_tensor(grafo, vn, NULL, 0, &valor, 1);
    if (bien) {
        const char* ent[3] = {entrada, pn, vn};
        nooki_onnx_buf nodo = {0};
        snprintf(nn, sizeof(nn), "pad%d", idx);
        bien = nooki_onnx_nodo_abrir(&nodo, "Pad", nn, salida, ent, 3) &&
               nooki_onnx_nodo_cerrar(grafo, &nodo);
        nooki_onnx_libre(&nodo);
    }
    return bien;
}

static int nooki_onnx_grafo_reshape(nooki_onnx_buf* grafo, nooki_capa* c, int idx,
                                    const char* entrada, const char* salida) {
    if (c->reshape_rango < 1 || c->reshape_rango > 8) {
        return 0;
    }
    long long forma[8];
    for (int i = 0; i < c->reshape_rango; ++i) {
        forma[i] = c->reshape_forma[i];
    }
    char sn[32], nn[64];
    snprintf(sn, sizeof(sn), "shape%d", idx);
    const long long dims[1] = {c->reshape_rango};
    int bien = nooki_onnx_tensor_int64(grafo, sn, dims, 1, forma, c->reshape_rango);
    if (bien) {
        const char* ent[2] = {entrada, sn};
        nooki_onnx_buf nodo = {0};
        snprintf(nn, sizeof(nn), "reshape%d", idx);
        bien = nooki_onnx_nodo_abrir(&nodo, "Reshape", nn, salida, ent, 2);
        if (bien && c->reshape_allowzero) {
            bien = nooki_onnx_nodo_attr_int(&nodo, "allowzero", 1);
        }
        bien = bien && nooki_onnx_nodo_cerrar(grafo, &nodo);
        nooki_onnx_libre(&nodo);
    }
    return bien;
}

static int nooki_onnx_grafo_suma_const(nooki_onnx_buf* grafo, nooki_capa* c, int idx,
                                       const char* entrada, const char* salida) {
    long long dims[8];
    int rango = 0;
    if (!nooki_onnx_hoja_forma(c->constante, dims, &rango)) {
        return 0;
    }
    long long total = 0;
    double* valores = nooki_onnx_hoja_dobles(c->constante, &total);
    if (valores == NULL) {
        return 0;
    }
    char cn[32], nn[64];
    snprintf(cn, sizeof(cn), "const%d", idx);
    int bien = nooki_onnx_tensor(grafo, cn, dims, rango, valores, total);
    free(valores);
    if (bien) {
        const char* ent[2] = {entrada, cn};
        nooki_onnx_buf nodo = {0};
        snprintf(nn, sizeof(nn), "addc%d", idx);
        bien = nooki_onnx_nodo_abrir(&nodo, "Add", nn, salida, ent, 2) &&
               nooki_onnx_nodo_cerrar(grafo, &nodo);
        nooki_onnx_libre(&nodo);
    }
    return bien;
}

static void nooki_onnx_nombre_grafo(int idx, int n_entradas, char* buf, size_t n) {
    if (idx < n_entradas) {
        snprintf(buf, n, "x%d", idx);
    } else {
        snprintf(buf, n, "v%d", idx);
    }
}

static int nooki_onnx_exportar_grafo(nooki_capa* raiz, const char* ruta) {
    if (raiz == NULL || raiz->tipo != NOOKI_CAP_GRAFO || ruta == NULL ||
        raiz->grafo_entradas < 1 || raiz->grafo_n_salidas < 1 ||
        raiz->grafo_n_nodos < raiz->grafo_entradas) {
        return 0;
    }
    nooki_onnx_buf grafo = {0};
    nooki_onnx_buf modelo = {0};
    int bien = nooki_onnx_campo_cadena(&grafo, 2, "nooki");
    for (int idx = raiz->grafo_entradas; idx < raiz->grafo_n_nodos && bien; ++idx) {
        const nooki_cap_grafo_nodo* nodo = &raiz->grafo_nodos[idx];
        char salida[32];
        char nombre[64];
        snprintf(salida, sizeof(salida), "v%d", idx);
        if (nodo->tipo == NOOKI_CAP_NODO_CAPA) {
            nooki_capa* c = nooki_cap_de(nodo->capa);
            char entrada[32];
            if (c == NULL) {
                bien = 0;
                break;
            }
            nooki_onnx_nombre_grafo(nodo->entrada0, raiz->grafo_entradas, entrada,
                                    sizeof(entrada));
            switch (c->tipo) {
                case NOOKI_CAP_DENSA:
                    bien = nooki_onnx_grafo_densa(&grafo, c, idx, entrada, salida);
                    break;
                case NOOKI_CAP_RELU:
                case NOOKI_CAP_SIGMOIDE:
                case NOOKI_CAP_TANH:
                case NOOKI_CAP_SOFTMAX:
                    bien = nooki_onnx_grafo_activacion_nodo(&grafo, c, idx, entrada, salida);
                    break;
                case NOOKI_CAP_CONV2D:
                    bien = nooki_onnx_grafo_conv(&grafo, c, idx, entrada, salida);
                    break;
                case NOOKI_CAP_MAXPOOL2D:
                case NOOKI_CAP_AVGPOOL2D:
                    bien = nooki_onnx_grafo_pool(&grafo, c, idx, entrada, salida);
                    break;
                case NOOKI_CAP_FLATTEN:
                    bien = nooki_onnx_grafo_flatten(&grafo, c, idx, entrada, salida);
                    break;
                case NOOKI_CAP_BATCHNORM:
                    bien = nooki_onnx_grafo_batchnorm(&grafo, c, idx, entrada, salida);
                    break;
                case NOOKI_CAP_PAD:
                    bien = nooki_onnx_grafo_pad(&grafo, c, idx, entrada, salida);
                    break;
                case NOOKI_CAP_RESHAPE:
                    bien = nooki_onnx_grafo_reshape(&grafo, c, idx, entrada, salida);
                    break;
)nooki"
           R"nooki(                case NOOKI_CAP_SUMA_CONST:
                    bien = nooki_onnx_grafo_suma_const(&grafo, c, idx, entrada, salida);
                    break;
                default:
                    bien = 0;
                    break;
            }
            continue;
        }
        if (nodo->tipo == NOOKI_CAP_NODO_SUMA || nodo->tipo == NOOKI_CAP_NODO_RESTA ||
            nodo->tipo == NOOKI_CAP_NODO_MULTIPLICACION) {
            char a[32];
            char b[32];
            nooki_onnx_nombre_grafo(nodo->entrada0, raiz->grafo_entradas, a, sizeof(a));
            nooki_onnx_nombre_grafo(nodo->entrada1, raiz->grafo_entradas, b, sizeof(b));
            const char* ent[2] = {a, b};
            const char* op = nodo->tipo == NOOKI_CAP_NODO_SUMA
                                 ? "Add"
                                 : (nodo->tipo == NOOKI_CAP_NODO_RESTA ? "Sub" : "Mul");
            snprintf(nombre, sizeof(nombre), "op%d", idx);
            nooki_onnx_buf n = {0};
            bien = nooki_onnx_nodo_abrir(&n, op, nombre, salida, ent, 2) &&
                   nooki_onnx_nodo_cerrar(&grafo, &n);
            nooki_onnx_libre(&n);
            continue;
        }
        if (nodo->tipo == NOOKI_CAP_NODO_RESHAPE) {
            char a[32];
            char b[32];
            nooki_onnx_nombre_grafo(nodo->entrada0, raiz->grafo_entradas, a, sizeof(a));
            nooki_onnx_nombre_grafo(nodo->entrada1, raiz->grafo_entradas, b, sizeof(b));
            const char* ent[2] = {a, b};
            snprintf(nombre, sizeof(nombre), "reshape%d", idx);
            nooki_onnx_buf n = {0};
            bien = nooki_onnx_nodo_abrir(&n, "Reshape", nombre, salida, ent, 2);
            if (bien && nodo->extra) {
                bien = nooki_onnx_nodo_attr_int(&n, "allowzero", 1);
            }
            bien = bien && nooki_onnx_nodo_cerrar(&grafo, &n);
            nooki_onnx_libre(&n);
            continue;
        }
        bien = 0;
    }
    for (int i = 0; i < raiz->grafo_entradas && bien; ++i) {
        char nombre[32];
        snprintf(nombre, sizeof(nombre), "x%d", i);
        bien = nooki_onnx_valor_sin_forma(&grafo, 11, nombre);
    }
    for (int i = 0; i < raiz->grafo_n_salidas && bien; ++i) {
        char nombre[32];
        nooki_onnx_nombre_grafo(raiz->grafo_salidas[i], raiz->grafo_entradas, nombre,
                                sizeof(nombre));
        bien = nooki_onnx_valor_sin_forma(&grafo, 12, nombre);
    }
    if (bien) {
        bien = nooki_onnx_campo_varint(&modelo, 1, 8) &&
               nooki_onnx_campo_cadena(&modelo, 2, "nooki") &&
               nooki_onnx_campo_cadena(&modelo, 3, "1.74.0") &&
               nooki_onnx_campo_mensaje(&modelo, 7, &grafo);
    }
    if (bien) {
        nooki_onnx_buf opset = {0};
        bien = nooki_onnx_campo_varint(&opset, 2, 13) &&
               nooki_onnx_campo_mensaje(&modelo, 8, &opset);
        nooki_onnx_libre(&opset);
    }
    if (bien) {
        FILE* flujo = fopen(ruta, "wb");
        if (flujo == NULL) {
            bien = 0;
        } else {
            bien = fwrite(modelo.datos, 1, modelo.largo, flujo) == modelo.largo;
            if (fclose(flujo) != 0) {
                bien = 0;
            }
        }
    }
    nooki_onnx_libre(&grafo);
    nooki_onnx_libre(&modelo);
    return bien;
}

static void nooki_onnx_capas_libres(nooki_onnx_capa* capas, int n) {
    if (capas == NULL) {
        return;
    }
    for (int i = 0; i < n; ++i) {
        free(capas[i].memoria_pesos);
        free(capas[i].memoria_sesgos);
    }
    free(capas);
}

static int nooki_onnx_activacion_de_capa(int tipo) {
    switch (tipo) {
        case NOOKI_CAP_SIGMOIDE:
            return NOOKI_GEN_SIGMOIDE;
        case NOOKI_CAP_TANH:
            return NOOKI_GEN_TANH;
        case NOOKI_CAP_RELU:
            return NOOKI_GEN_RELU;
        case NOOKI_CAP_SOFTMAX:
            return NOOKI_GEN_SOFTMAX;
        default:
            return -1;
    }
}

long long nooki_ia_cap_exportar_onnx(long long manejador, const char* ruta) {
    nooki_capa* raiz = nooki_cap_de(manejador);
    if (raiz == NULL || ruta == NULL) {
        return 0;
    }
    if (raiz->tipo == NOOKI_CAP_GRAFO) {
        return nooki_onnx_exportar_grafo(raiz, ruta) ? 1 : 0;
    }
    if (raiz->tipo != NOOKI_CAP_SECUENCIAL || raiz->cuantas <= 0) {
        return 0;
    }
    nooki_onnx_capa* capas =
        (nooki_onnx_capa*)calloc((size_t)raiz->cuantas, sizeof(nooki_onnx_capa));
    if (capas == NULL) {
        return 0;
    }
    int n = 0;
    int bien = 1;
    for (int i = 0; i < raiz->cuantas && bien; ++i) {
        nooki_capa* pieza = raiz->piezas[i];
        if (pieza == NULL) {
            bien = 0;
            break;
        }
        if (pieza->tipo == NOOKI_CAP_DENSA) {
            if (n >= raiz->cuantas || pieza->params == NULL) {
                bien = 0;
                break;
            }
            long long total_peso = 0;
            long long total_sesgo = 0;
            double* peso = nooki_onnx_hoja_dobles(pieza->params[0], &total_peso);
            double* sesgo = nooki_onnx_hoja_dobles(pieza->params[1], &total_sesgo);
            if (peso == NULL || sesgo == NULL ||
                total_peso != (long long)pieza->entradas * (long long)pieza->salidas ||
                total_sesgo != (long long)pieza->salidas) {
                free(peso);
                free(sesgo);
                bien = 0;
                break;
            }
            capas[n].entradas = pieza->entradas;
            capas[n].salidas = pieza->salidas;
            capas[n].activacion = NOOKI_GEN_LINEAL;
            capas[n].pesos = peso;
            capas[n].sesgos = sesgo;
            capas[n].memoria_pesos = peso;
            capas[n].memoria_sesgos = sesgo;
            n += 1;
        } else if (pieza->tipo == NOOKI_CAP_DROPOUT) {
            continue;
        } else {
            const int activacion = nooki_onnx_activacion_de_capa(pieza->tipo);
            if (activacion < 0 || n == 0 || capas[n - 1].activacion != NOOKI_GEN_LINEAL) {
                bien = 0;
                break;
            }
            capas[n - 1].activacion = activacion;
        }
    }
    if (bien && n > 0) {
        for (int i = 1; i < n && bien; ++i) {
            if (capas[i].entradas != capas[i - 1].salidas) {
                bien = 0;
            }
        }
    }
    if (bien && n > 0) {
        bien = nooki_onnx_exportar(capas, n, capas[0].entradas, capas[n - 1].salidas, ruta);
    } else {
        bien = 0;
    }
    nooki_onnx_capas_libres(capas, n);
    return bien ? 1 : 0;
}

long long nooki_ia_gen_exportar_onnx(long long manejador, const char* ruta) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL || ruta == NULL || !nooki_gen_finalizar(red) ||
        !nooki_gen_config_valida(red)) {
        return 0;
    }
    const long long modelo = nooki_gen_capas_cache_build(red);
    if (modelo == 0) {
        return 0;
    }
    return nooki_ia_cap_exportar_onnx(modelo, ruta) != 0;
}

/* === CUANTIZACION POST-ENTRENAMIENTO (v1.49) === */

static long long nooki_cuant_niveles(long long bits) {
    if (bits < 2 || bits > 16) {
        return 0;
    }
    return (1LL << (bits - 1)) - 1;
}

static void nooki_cuant_valores(double* datos, long long total, long long niveles) {
    if (datos == NULL || total <= 0 || niveles <= 0) {
        return;
    }
    double maximo = 0.0;
    for (long long i = 0; i < total; ++i) {
        const double v = datos[i];
        const double a = v < 0.0 ? 0.0 - v : v;
        if (a > maximo) {
            maximo = a;
        }
    }
    if (maximo <= 0.0) {
        return;
    }
    const double escala = maximo / (double)niveles;
    for (long long i = 0; i < total; ++i) {
        const double q = datos[i] / escala;
        long long r = (long long)(q >= 0.0 ? q + 0.5 : q - 0.5);
        if (r > niveles) {
            r = niveles;
        }
        if (r < 0 - niveles) {
            r = 0 - niveles;
        }
        datos[i] = (double)r * escala;
    }
}

static void nooki_cuant_hoja(long long hoja, long long niveles) {
    if (hoja == 0) {
        return;
    }
    const long long copia = nooki_ia_ag_valor(hoja);
    if (copia == 0) {
        return;
    }
    nooki_tf* tensor = nooki_tf_de(copia);
    if (tensor != NULL && tensor->total > 0) {
        double* datos = (double*)malloc((size_t)tensor->total * sizeof(double));
        if (datos != NULL) {
            for (long long i = 0; i < tensor->total; ++i) {
                datos[i] = nooki_tf_leer(tensor, i);
            }
            nooki_cuant_valores(datos, tensor->total, niveles);
            for (long long i = 0; i < tensor->total; ++i) {
                nooki_tf_escribir(tensor, i, datos[i]);
            }
            nooki_ia_ag_fijar(hoja, copia);
            free(datos);
        }
    }
    nooki_ia_tf_liberar(copia);
}

static void nooki_cuant_capa(nooki_capa* capa, long long niveles) {
    if (capa == NULL) {
        return;
    }
    if (capa->tipo == NOOKI_CAP_SECUENCIAL) {
        for (int i = 0; i < capa->cuantas; ++i) {
            nooki_cuant_capa(capa->piezas[i], niveles);
        }
        return;
    }
    for (int i = 0; i < capa->nparams; ++i) {
        nooki_cuant_hoja(capa->params[i], niveles);
    }
}

long long nooki_ia_cap_cuantizar(long long manejador, long long bits) {
    nooki_capa* capa = nooki_cap_de(manejador);
    const long long niveles = nooki_cuant_niveles(bits);
    if (capa == NULL || niveles <= 0) {
        return 0;
    }
    nooki_cuant_capa(capa, niveles);
    return 1;
}

long long nooki_ia_gen_cuantizar(long long manejador, long long bits) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    const long long niveles = nooki_cuant_niveles(bits);
    if (red == NULL || niveles <= 0 || !nooki_gen_finalizar(red) ||
        !nooki_gen_config_valida(red)) {
        return 0;
    }
    const long long modelo = nooki_gen_capas_cache_build(red);
)nooki"
           R"nooki(    if (modelo == 0 || !nooki_ia_cap_cuantizar(modelo, bits)) {
        return 0;
    }
    return nooki_gen_capas_sincronizar_red(red);
}

/* === IMPORTACION ONNX (v1.49) === */

typedef struct {
    const unsigned char* datos;
    size_t largo;
    size_t pos;
} nooki_oni_lector;

typedef struct {
    char* nombre;
    int tipo;
    int rango;
    int cap_dims;
    long long* dims;
    double* valores;
    int n_valores;
    int cap_valores;
    const unsigned char* crudo;
    size_t crudo_largo;
    long long total;
} nooki_oni_tensor;

typedef struct {
    char* op;
    char** entradas;
    int n_entradas;
    int cap_entradas;
    char* salida;
    int n_salidas;
    int transA;
    int transB;
    double alpha;
    double beta;
    double epsilon;
    int training_mode;
    int allowzero;
    char* mode;
    int kernel_shape[2];
    int n_kernel;
    int strides[2];
    int n_strides;
    int pads[4];
    int n_pads;
    int dilations[2];
    int n_dilations;
    int group;
    int count_include_pad;
    int ceil_mode;
    int axis;
    char* auto_pad;
} nooki_oni_nodo;

typedef struct {
    nooki_oni_nodo* nodos;
    int n_nodos;
    int cap_nodos;
    nooki_oni_tensor* tensores;
    int n_tensores;
    int cap_tensores;
    char** entradas;
    int n_entradas;
    int cap_entradas;
    char** salidas;
    int n_salidas;
    int cap_salidas;
} nooki_oni_grafo;

typedef struct {
    int entradas;
    int salidas;
    int activacion;
    double* pesos;
    double* sesgos;
} nooki_oni_capa;

static int nooki_oni_varint(nooki_oni_lector* l, unsigned long long* valor) {
    unsigned long long v = 0;
    int desplazamiento = 0;
    while (l->pos < l->largo) {
        const unsigned char byte = l->datos[l->pos++];
        v |= (unsigned long long)(byte & 0x7Fu) << desplazamiento;
        if ((byte & 0x80u) == 0) {
            *valor = v;
            return 1;
        }
        desplazamiento += 7;
        if (desplazamiento >= 64) {
            return 0;
        }
    }
    return 0;
}

static int nooki_oni_campo(nooki_oni_lector* l, int* campo, int* cable) {
    unsigned long long clave;
    if (!nooki_oni_varint(l, &clave)) {
        return 0;
    }
    *campo = (int)(clave >> 3);
    *cable = (int)(clave & 7u);
    return *campo > 0;
}

static int nooki_oni_bytes(nooki_oni_lector* l, const unsigned char** datos, size_t* largo) {
    unsigned long long n;
    if (!nooki_oni_varint(l, &n) || n > (unsigned long long)(l->largo - l->pos)) {
        return 0;
    }
    *datos = l->datos + l->pos;
    *largo = (size_t)n;
    l->pos += (size_t)n;
    return 1;
}

static int nooki_oni_fijo32(nooki_oni_lector* l, unsigned int* valor) {
    if (l->pos + 4 > l->largo) {
        return 0;
    }
    memcpy(valor, l->datos + l->pos, 4);
    l->pos += 4;
    return 1;
}

static int nooki_oni_fijo64(nooki_oni_lector* l, unsigned long long* valor) {
    if (l->pos + 8 > l->largo) {
        return 0;
    }
    memcpy(valor, l->datos + l->pos, 8);
    l->pos += 8;
    return 1;
}

static int nooki_oni_saltar(nooki_oni_lector* l, int cable) {
    if (cable == 0) {
        unsigned long long v;
        return nooki_oni_varint(l, &v);
    }
    if (cable == 1) {
        if (l->pos + 8 > l->largo) {
            return 0;
        }
        l->pos += 8;
        return 1;
    }
    if (cable == 2) {
        const unsigned char* datos;
        size_t largo;
        return nooki_oni_bytes(l, &datos, &largo);
    }
    if (cable == 5) {
        if (l->pos + 4 > l->largo) {
            return 0;
        }
        l->pos += 4;
        return 1;
    }
    return 0;
}

static int nooki_oni_cadena(nooki_oni_lector* l, char** salida) {
    const unsigned char* datos;
    size_t largo;
    if (!nooki_oni_bytes(l, &datos, &largo)) {
        return 0;
    }
    char* texto = (char*)malloc(largo + 1);
    if (texto == NULL) {
        return 0;
    }
    if (largo > 0) {
        memcpy(texto, datos, largo);
    }
    texto[largo] = '\0';
    *salida = texto;
    return 1;
}

static int nooki_oni_mensaje(nooki_oni_lector* l, nooki_oni_lector* sub) {
    const unsigned char* datos;
    size_t largo;
    if (!nooki_oni_bytes(l, &datos, &largo)) {
        return 0;
    }
    sub->datos = datos;
    sub->largo = largo;
    sub->pos = 0;
    return 1;
}

static int nooki_oni_reservar(void** datos, int* capacidad, size_t necesaria, size_t tam) {
    if (necesaria <= (size_t)*capacidad) {
        return 1;
    }
    size_t nueva = *capacidad <= 0 ? 8 : (size_t)*capacidad;
    while (nueva < necesaria) {
        nueva *= 2;
    }
    if (nueva > 100000000u) {
        return 0;
    }
    void* p = realloc(*datos, nueva * tam);
    if (p == NULL) {
        return 0;
    }
    *datos = p;
    *capacidad = (int)nueva;
    return 1;
}

static int nooki_oni_tensor_dim(nooki_oni_tensor* t, long long d) {
    if (!nooki_oni_reservar((void**)&t->dims, &t->cap_dims, (size_t)t->rango + 1,
                            sizeof(long long))) {
        return 0;
    }
    t->dims[t->rango++] = d;
    return 1;
}

static int nooki_oni_tensor_valor(nooki_oni_tensor* t, double valor) {
    if (!nooki_oni_reservar((void**)&t->valores, &t->cap_valores, (size_t)t->n_valores + 1,
                            sizeof(double))) {
        return 0;
    }
    t->valores[t->n_valores++] = valor;
    return 1;
}

static int nooki_oni_tensor_parse(nooki_oni_lector* l, nooki_oni_tensor* t) {
    memset(t, 0, sizeof(*t));
    int bien = 1;
    while (bien && l->pos < l->largo) {
        int campo, cable;
        if (!nooki_oni_campo(l, &campo, &cable)) {
            bien = 0;
            break;
        }
        if (campo == 1 && cable == 0) {
            unsigned long long d;
            bien = nooki_oni_varint(l, &d) && nooki_oni_tensor_dim(t, (long long)d);
        } else if (campo == 1 && cable == 2) {
            nooki_oni_lector sub;
            if (!nooki_oni_mensaje(l, &sub)) {
                bien = 0;
                break;
            }
            while (bien && sub.pos < sub.largo) {
                unsigned long long d;
                bien = nooki_oni_varint(&sub, &d) && nooki_oni_tensor_dim(t, (long long)d);
            }
        } else if (campo == 2 && cable == 0) {
            unsigned long long v;
            bien = nooki_oni_varint(l, &v);
            t->tipo = (int)v;
        } else if (campo == 4 && cable == 5) {
            unsigned int bits;
            float valor;
            bien = nooki_oni_fijo32(l, &bits);
            memcpy(&valor, &bits, 4);
            bien = bien && nooki_oni_tensor_valor(t, (double)valor);
        } else if (campo == 4 && cable == 2) {
            const unsigned char* datos;
            size_t largo;
            bien = nooki_oni_bytes(l, &datos, &largo);
            if (bien && largo % 4 != 0) {
                bien = 0;
            }
            for (size_t i = 0; bien && i < largo; i += 4) {
                float valor;
                memcpy(&valor, datos + i, 4);
                bien = nooki_oni_tensor_valor(t, (double)valor);
            }
        } else if ((campo == 5 || campo == 7) && cable == 2) {
            nooki_oni_lector lista;
            bien = nooki_oni_mensaje(l, &lista);
            while (bien && lista.pos < lista.largo) {
                unsigned long long valor;
                bien = nooki_oni_varint(&lista, &valor) &&
                       nooki_oni_tensor_valor(t, (double)(long long)valor);
            }
        } else if ((campo == 5 || campo == 7) && cable == 0) {
            unsigned long long valor;
            bien = nooki_oni_varint(l, &valor) &&
                   nooki_oni_tensor_valor(t, (double)(long long)valor);
        } else if (campo == 8 && cable == 2) {
            bien = nooki_oni_cadena(l, &t->nombre);
        } else if (campo == 9 && cable == 2) {
            bien = nooki_oni_bytes(l, &t->crudo, &t->crudo_largo);
        } else if (campo == 10 && cable == 1) {
            unsigned long long bits;
            double valor;
            bien = nooki_oni_fijo64(l, &bits);
            memcpy(&valor, &bits, 8);
            bien = bien && nooki_oni_tensor_valor(t, valor);
        } else if (campo == 10 && cable == 2) {
            const unsigned char* datos;
            size_t largo;
            bien = nooki_oni_bytes(l, &datos, &largo);
            if (bien && largo % 8 != 0) {
                bien = 0;
            }
            for (size_t i = 0; bien && i < largo; i += 8) {
                double valor;
                memcpy(&valor, datos + i, 8);
                bien = nooki_oni_tensor_valor(t, valor);
            }
        } else {
            bien = nooki_oni_saltar(l, cable);
        }
    }
    if (!bien || t->nombre == NULL) {
        return 0;
    }
    long long total = 1;
    for (int i = 0; i < t->rango; ++i) {
        if (t->dims[i] <= 0 || total > 100000000LL / t->dims[i]) {
            return 0;
        }
        total *= t->dims[i];
    }
    t->total = total;
    if (t->crudo != NULL) {
        if (t->tipo == 1 && t->crudo_largo == (size_t)total * 4) {
            double* valores = (double*)malloc((size_t)total * sizeof(double));
            if (valores == NULL) {
                return 0;
            }
            for (long long i = 0; i < total; ++i) {
                float v;
                memcpy(&v, t->crudo + (size_t)i * 4, 4);
                valores[i] = (double)v;
            }
            free(t->valores);
            t->valores = valores;
            t->n_valores = (int)total;
            t->cap_valores = (int)total;
        } else if (t->tipo == 11 && t->crudo_largo == (size_t)total * 8) {
            double* valores = (double*)malloc((size_t)total * sizeof(double));
            if (valores == NULL) {
                return 0;
            }
            memcpy(valores, t->crudo, (size_t)total * 8);
            free(t->valores);
            t->valores = valores;
            t->n_valores = (int)total;
            t->cap_valores = (int)total;
)nooki"
           R"nooki(        } else if (t->tipo == 7 && t->crudo_largo == (size_t)total * 8) {
            double* valores = (double*)malloc((size_t)total * sizeof(double));
            if (valores == NULL) {
                return 0;
            }
            for (long long i = 0; i < total; ++i) {
                long long v;
                memcpy(&v, t->crudo + (size_t)i * 8, 8);
                valores[i] = (double)v;
            }
            free(t->valores);
            t->valores = valores;
            t->n_valores = (int)total;
            t->cap_valores = (int)total;
        } else if (t->tipo == 6 && t->crudo_largo == (size_t)total * 4) {
            double* valores = (double*)malloc((size_t)total * sizeof(double));
            if (valores == NULL) {
                return 0;
            }
            for (long long i = 0; i < total; ++i) {
                int v;
                memcpy(&v, t->crudo + (size_t)i * 4, 4);
                valores[i] = (double)v;
            }
            free(t->valores);
            t->valores = valores;
            t->n_valores = (int)total;
            t->cap_valores = (int)total;
        } else {
            return 0;
        }
    } else if (t->n_valores != (int)total) {
        return 0;
    }
    return 1;
}

static int nooki_oni_nodo_entrada(nooki_oni_nodo* n, char* s) {
    if (!nooki_oni_reservar((void**)&n->entradas, &n->cap_entradas,
                            (size_t)n->n_entradas + 1, sizeof(char*))) {
        return 0;
    }
    n->entradas[n->n_entradas++] = s;
    return 1;
}

static int nooki_oni_lista_entero(long long** lista, int* n, int* cap, long long valor) {
    if (!nooki_oni_reservar((void**)lista, cap, (size_t)*n + 1, sizeof(long long))) {
        return 0;
    }
    (*lista)[(*n)++] = valor;
    return 1;
}

static int nooki_oni_atributo(nooki_oni_lector* sub, nooki_oni_nodo* n) {
    char* nombre = NULL;
    char* texto = NULL;
    long long* enteros = NULL;
    int n_enteros = 0;
    int cap_enteros = 0;
    unsigned long long entero = 0;
    unsigned int bits = 0;
    int tiene_entero = 0;
    int tiene_flotante = 0;
    int bien = 1;
    while (bien && sub->pos < sub->largo) {
        int campo, cable;
        if (!nooki_oni_campo(sub, &campo, &cable)) {
            bien = 0;
            break;
        }
        if (campo == 1 && cable == 2) {
            free(nombre);
            nombre = NULL;
            bien = nooki_oni_cadena(sub, &nombre);
        } else if (campo == 2 && cable == 5) {
            bien = nooki_oni_fijo32(sub, &bits);
            tiene_flotante = 1;
        } else if (campo == 3 && cable == 0) {
            bien = nooki_oni_varint(sub, &entero);
            tiene_entero = 1;
        } else if (campo == 4 && cable == 2) {
            free(texto);
            texto = NULL;
            bien = nooki_oni_cadena(sub, &texto);
        } else if (campo == 8 && cable == 2) {
            nooki_oni_lector lista;
            bien = nooki_oni_mensaje(sub, &lista);
            while (bien && lista.pos < lista.largo) {
                unsigned long long valor;
                bien = nooki_oni_varint(&lista, &valor) &&
                       nooki_oni_lista_entero(&enteros, &n_enteros, &cap_enteros,
                                              (long long)valor);
            }
        } else if (campo == 8 && cable == 0) {
            unsigned long long valor;
            bien = nooki_oni_varint(sub, &valor) &&
                   nooki_oni_lista_entero(&enteros, &n_enteros, &cap_enteros,
                                          (long long)valor);
        } else {
            bien = nooki_oni_saltar(sub, cable);
        }
    }
    if (!bien) {
        free(nombre);
        free(texto);
        free(enteros);
        return 0;
    }
    if (nombre != NULL) {
        if (strcmp(nombre, "transA") == 0 && tiene_entero) {
            n->transA = (int)entero;
        } else if (strcmp(nombre, "transB") == 0 && tiene_entero) {
            n->transB = (int)entero;
        } else if (strcmp(nombre, "alpha") == 0 && tiene_flotante) {
            float v;
            memcpy(&v, &bits, 4);
            n->alpha = (double)v;
        } else if (strcmp(nombre, "beta") == 0 && tiene_flotante) {
            float v;
            memcpy(&v, &bits, 4);
            n->beta = (double)v;
        } else if (strcmp(nombre, "epsilon") == 0 && tiene_flotante) {
            float v;
            memcpy(&v, &bits, 4);
            n->epsilon = (double)v;
        } else if (strcmp(nombre, "training_mode") == 0 && tiene_entero) {
            n->training_mode = (int)entero;
        } else if (strcmp(nombre, "allowzero") == 0 && tiene_entero) {
            n->allowzero = (int)entero;
        } else if (strcmp(nombre, "mode") == 0 && texto != NULL) {
            n->mode = texto;
            texto = NULL;
        } else if (strcmp(nombre, "group") == 0 && tiene_entero) {
            n->group = (int)entero;
        } else if (strcmp(nombre, "count_include_pad") == 0 && tiene_entero) {
            n->count_include_pad = (int)entero;
        } else if (strcmp(nombre, "ceil_mode") == 0 && tiene_entero) {
            n->ceil_mode = (int)entero;
        } else if (strcmp(nombre, "axis") == 0 && tiene_entero) {
            n->axis = (int)entero;
        } else if (strcmp(nombre, "kernel_shape") == 0) {
            n->n_kernel = n_enteros < 2 ? n_enteros : 2;
            for (int i = 0; i < n->n_kernel; ++i) {
                n->kernel_shape[i] = (int)enteros[i];
            }
        } else if (strcmp(nombre, "strides") == 0) {
            n->n_strides = n_enteros < 2 ? n_enteros : 2;
            for (int i = 0; i < n->n_strides; ++i) {
                n->strides[i] = (int)enteros[i];
            }
        } else if (strcmp(nombre, "pads") == 0) {
            n->n_pads = n_enteros < 4 ? n_enteros : 4;
            for (int i = 0; i < n->n_pads; ++i) {
                n->pads[i] = (int)enteros[i];
            }
        } else if (strcmp(nombre, "dilations") == 0) {
            n->n_dilations = n_enteros < 2 ? n_enteros : 2;
            for (int i = 0; i < n->n_dilations; ++i) {
                n->dilations[i] = (int)enteros[i];
            }
        } else if (strcmp(nombre, "auto_pad") == 0 && texto != NULL) {
            n->auto_pad = texto;
            texto = NULL;
        }
    }
    free(nombre);
    free(texto);
    free(enteros);
    return 1;
}

static int nooki_oni_nodo_parse(nooki_oni_lector* l, nooki_oni_nodo* n) {
    memset(n, 0, sizeof(*n));
    n->alpha = 1.0;
    n->beta = 1.0;
    n->group = 1;
    n->axis = 1;
    n->epsilon = 1.0e-5;
    int bien = 1;
    while (bien && l->pos < l->largo) {
        int campo, cable;
        if (!nooki_oni_campo(l, &campo, &cable)) {
            bien = 0;
            break;
        }
        if (campo == 1 && cable == 2) {
            char* s = NULL;
            bien = nooki_oni_cadena(l, &s) && nooki_oni_nodo_entrada(n, s);
            if (!bien) {
                free(s);
            }
        } else if (campo == 2 && cable == 2) {
            char* s = NULL;
            bien = nooki_oni_cadena(l, &s);
            if (bien) {
                if (n->n_salidas == 0) {
                    n->salida = s;
                } else {
                    free(s);
                }
                n->n_salidas += 1;
            } else {
                free(s);
            }
        } else if (campo == 4 && cable == 2) {
            bien = nooki_oni_cadena(l, &n->op);
        } else if (campo == 5 && cable == 2) {
            nooki_oni_lector sub;
            bien = nooki_oni_mensaje(l, &sub) && nooki_oni_atributo(&sub, n);
        } else {
            bien = nooki_oni_saltar(l, cable);
        }
    }
    return bien && n->op != NULL && n->salida != NULL;
}

static int nooki_oni_valor_info(nooki_oni_lector* l, char** nombre) {
    int bien = 1;
    while (bien && l->pos < l->largo) {
        int campo, cable;
        if (!nooki_oni_campo(l, &campo, &cable)) {
            bien = 0;
            break;
        }
        if (campo == 1 && cable == 2) {
            bien = nooki_oni_cadena(l, nombre);
        } else {
            bien = nooki_oni_saltar(l, cable);
        }
    }
    return bien && *nombre != NULL;
}

static int nooki_oni_agregar_nodo(nooki_oni_grafo* g, nooki_oni_nodo* n) {
    if (!nooki_oni_reservar((void**)&g->nodos, &g->cap_nodos, (size_t)g->n_nodos + 1,
                            sizeof(nooki_oni_nodo))) {
        return 0;
    }
    g->nodos[g->n_nodos++] = *n;
    return 1;
}

static int nooki_oni_agregar_tensor(nooki_oni_grafo* g, nooki_oni_tensor* t) {
    if (!nooki_oni_reservar((void**)&g->tensores, &g->cap_tensores,
                            (size_t)g->n_tensores + 1, sizeof(nooki_oni_tensor))) {
        return 0;
    }
    g->tensores[g->n_tensores++] = *t;
    return 1;
}

static int nooki_oni_agregar_nombre(char*** lista, int* n, int* cap, char* s) {
    if (!nooki_oni_reservar((void**)lista, cap, (size_t)*n + 1, sizeof(char*))) {
        return 0;
    }
    (*lista)[(*n)++] = s;
    return 1;
}

static void nooki_oni_nodo_libre(nooki_oni_nodo* n) {
    if (n == NULL) {
        return;
    }
    free(n->op);
    for (int i = 0; i < n->n_entradas; ++i) {
        free(n->entradas[i]);
    }
    free(n->entradas);
    free(n->salida);
    free(n->auto_pad);
    free(n->mode);
    memset(n, 0, sizeof(*n));
}

static void nooki_oni_tensor_libre(nooki_oni_tensor* t) {
    if (t == NULL) {
        return;
    }
    free(t->nombre);
    free(t->dims);
    free(t->valores);
    memset(t, 0, sizeof(*t));
}

static void nooki_oni_grafo_libre(nooki_oni_grafo* g) {
    for (int i = 0; i < g->n_nodos; ++i) {
        nooki_oni_nodo_libre(&g->nodos[i]);
    }
    free(g->nodos);
    for (int i = 0; i < g->n_tensores; ++i) {
        nooki_oni_tensor_libre(&g->tensores[i]);
    }
    free(g->tensores);
    for (int i = 0; i < g->n_entradas; ++i) {
        free(g->entradas[i]);
    }
    free(g->entradas);
)nooki"
           R"nooki(    for (int i = 0; i < g->n_salidas; ++i) {
        free(g->salidas[i]);
    }
    free(g->salidas);
    memset(g, 0, sizeof(*g));
}

static int nooki_oni_grafo_parse(nooki_oni_lector* l, nooki_oni_grafo* g) {
    memset(g, 0, sizeof(*g));
    int bien = 1;
    while (bien && l->pos < l->largo) {
        int campo, cable;
        if (!nooki_oni_campo(l, &campo, &cable)) {
            bien = 0;
            break;
        }
        if (campo == 1 && cable == 2) {
            nooki_oni_lector sub;
            nooki_oni_nodo n;
            memset(&n, 0, sizeof(n));
            if (!nooki_oni_mensaje(l, &sub) || !nooki_oni_nodo_parse(&sub, &n)) {
                nooki_oni_nodo_libre(&n);
                bien = 0;
            } else if (!nooki_oni_agregar_nodo(g, &n)) {
                nooki_oni_nodo_libre(&n);
                bien = 0;
            }
        } else if (campo == 5 && cable == 2) {
            nooki_oni_lector sub;
            nooki_oni_tensor t;
            memset(&t, 0, sizeof(t));
            if (!nooki_oni_mensaje(l, &sub) || !nooki_oni_tensor_parse(&sub, &t)) {
                nooki_oni_tensor_libre(&t);
                bien = 0;
            } else if (!nooki_oni_agregar_tensor(g, &t)) {
                nooki_oni_tensor_libre(&t);
                bien = 0;
            }
        } else if (campo == 11 && cable == 2) {
            nooki_oni_lector sub;
            char* nombre = NULL;
            if (!nooki_oni_mensaje(l, &sub) || !nooki_oni_valor_info(&sub, &nombre) ||
                !nooki_oni_agregar_nombre(&g->entradas, &g->n_entradas, &g->cap_entradas,
                                          nombre)) {
                free(nombre);
                bien = 0;
            }
        } else if (campo == 12 && cable == 2) {
            nooki_oni_lector sub;
            char* nombre = NULL;
            if (!nooki_oni_mensaje(l, &sub) || !nooki_oni_valor_info(&sub, &nombre) ||
                !nooki_oni_agregar_nombre(&g->salidas, &g->n_salidas, &g->cap_salidas, nombre)) {
                free(nombre);
                bien = 0;
            }
        } else {
            bien = nooki_oni_saltar(l, cable);
        }
    }
    return bien;
}

static nooki_oni_tensor* nooki_oni_buscar(nooki_oni_grafo* g, const char* nombre) {
    for (int i = 0; i < g->n_tensores; ++i) {
        if (g->tensores[i].nombre != NULL && strcmp(g->tensores[i].nombre, nombre) == 0) {
            return &g->tensores[i];
        }
    }
    return NULL;
}

static int nooki_oni_agregar_capa(nooki_oni_capa** capas, int* n, int* cap, int entradas,
                                  int salidas, double* pesos, double* sesgos) {
    if (!nooki_oni_reservar((void**)capas, cap, (size_t)*n + 1, sizeof(nooki_oni_capa))) {
        return 0;
    }
    (*capas)[*n].entradas = entradas;
    (*capas)[*n].salidas = salidas;
    (*capas)[*n].activacion = 0;
    (*capas)[*n].pesos = pesos;
    (*capas)[*n].sesgos = sesgos;
    *n += 1;
    return 1;
}

static double* nooki_oni_copiar(const double* datos, long long total) {
    double* copia = (double*)malloc((size_t)total * sizeof(double));
    if (copia == NULL) {
        return NULL;
    }
    if (total > 0 && datos != NULL) {
        memcpy(copia, datos, (size_t)total * sizeof(double));
    }
    return copia;
}

static int nooki_oni_transponer(const double* datos, int filas, int columnas, double* destino,
                                double alpha) {
    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            destino[j * filas + i] = alpha * datos[i * columnas + j];
        }
    }
    return 1;
}

static int nooki_oni_cadena_capas(nooki_oni_grafo* g, nooki_oni_capa** salida, int* cuantas) {
    *salida = NULL;
    *cuantas = 0;
    if (g->n_salidas != 1) {
        return 0;
    }
    int indice_entrada = -1;
    for (int i = 0; i < g->n_entradas; ++i) {
        if (nooki_oni_buscar(g, g->entradas[i]) == NULL) {
            if (indice_entrada != -1) {
                return 0;
            }
            indice_entrada = i;
        }
    }
    if (indice_entrada < 0) {
        return 0;
    }
    const char* actual = g->entradas[indice_entrada];
    nooki_oni_capa* capas = NULL;
    int n = 0;
    int cap = 0;
    int bien = 1;
    for (int i = 0; i < g->n_nodos && bien; ++i) {
        nooki_oni_nodo* nodo = &g->nodos[i];
        if (nodo->n_salidas != 1 || nodo->salida == NULL) {
            bien = 0;
            break;
        }
        if (strcmp(nodo->op, "MatMul") == 0) {
            if (nodo->n_entradas < 2 || strcmp(nodo->entradas[0], actual) != 0) {
                bien = 0;
                break;
            }
            nooki_oni_tensor* w = nooki_oni_buscar(g, nodo->entradas[1]);
            if (w == NULL || w->rango != 2) {
                bien = 0;
                break;
            }
            const int entradas = (int)w->dims[0];
            const int salidas = (int)w->dims[1];
            double* pesos = nooki_oni_copiar(w->valores, w->total);
            double* sesgos = (double*)calloc((size_t)salidas, sizeof(double));
            if (pesos == NULL || sesgos == NULL ||
                !nooki_oni_agregar_capa(&capas, &n, &cap, entradas, salidas, pesos, sesgos)) {
                free(pesos);
                free(sesgos);
                bien = 0;
                break;
            }
            actual = nodo->salida;
        } else if (strcmp(nodo->op, "Add") == 0) {
            if (nodo->n_entradas < 2 || n == 0) {
                bien = 0;
                break;
            }
            const char* nombre_b = NULL;
            if (strcmp(nodo->entradas[0], actual) == 0) {
                nombre_b = nodo->entradas[1];
            } else if (strcmp(nodo->entradas[1], actual) == 0) {
                nombre_b = nodo->entradas[0];
            } else {
                bien = 0;
                break;
            }
            nooki_oni_tensor* b = nooki_oni_buscar(g, nombre_b);
            if (b == NULL || b->total != capas[n - 1].salidas || b->valores == NULL) {
                bien = 0;
                break;
            }
            double* copia = nooki_oni_copiar(b->valores, b->total);
            if (copia == NULL) {
                bien = 0;
                break;
            }
            free(capas[n - 1].sesgos);
            capas[n - 1].sesgos = copia;
            actual = nodo->salida;
        } else if (strcmp(nodo->op, "Gemm") == 0) {
            if (nodo->n_entradas < 2 || nodo->transA != 0 ||
                strcmp(nodo->entradas[0], actual) != 0) {
                bien = 0;
                break;
            }
            nooki_oni_tensor* w = nooki_oni_buscar(g, nodo->entradas[1]);
            if (w == NULL || w->rango != 2) {
                bien = 0;
                break;
            }
            const int entradas = nodo->transB == 0 ? (int)w->dims[0] : (int)w->dims[1];
            const int salidas = nodo->transB == 0 ? (int)w->dims[1] : (int)w->dims[0];
            double* pesos = (double*)malloc((size_t)entradas * (size_t)salidas * sizeof(double));
            double* sesgos = (double*)calloc((size_t)salidas, sizeof(double));
            if (pesos == NULL || sesgos == NULL) {
                free(pesos);
                free(sesgos);
                bien = 0;
                break;
            }
            if (nodo->transB == 0) {
                for (int k = 0; k < entradas * salidas; ++k) {
                    pesos[k] = nodo->alpha * w->valores[k];
                }
            } else {
                nooki_oni_transponer(w->valores, salidas, entradas, pesos, nodo->alpha);
            }
            if (nodo->n_entradas >= 3 && nodo->entradas[2] != NULL &&
                nodo->entradas[2][0] != '\0') {
                nooki_oni_tensor* b = nooki_oni_buscar(g, nodo->entradas[2]);
                if (b == NULL || b->total != salidas || b->valores == NULL) {
                    free(pesos);
                    free(sesgos);
                    bien = 0;
                    break;
                }
                for (int k = 0; k < salidas; ++k) {
                    sesgos[k] = nodo->beta * b->valores[k];
                }
            }
            if (!nooki_oni_agregar_capa(&capas, &n, &cap, entradas, salidas, pesos, sesgos)) {
                free(pesos);
                free(sesgos);
                bien = 0;
                break;
            }
            actual = nodo->salida;
        } else if (strcmp(nodo->op, "Relu") == 0 || strcmp(nodo->op, "Sigmoid") == 0 ||
                   strcmp(nodo->op, "Tanh") == 0 || strcmp(nodo->op, "Softmax") == 0) {
            if (nodo->n_entradas < 1 || strcmp(nodo->entradas[0], actual) != 0 || n == 0 ||
                capas[n - 1].activacion != 0) {
                bien = 0;
                break;
            }
            if (strcmp(nodo->op, "Relu") == 0) {
                capas[n - 1].activacion = 3;
            } else if (strcmp(nodo->op, "Sigmoid") == 0) {
                capas[n - 1].activacion = 1;
            } else if (strcmp(nodo->op, "Tanh") == 0) {
                capas[n - 1].activacion = 2;
            } else {
                capas[n - 1].activacion = 4;
            }
            actual = nodo->salida;
        } else if (strcmp(nodo->op, "Identity") == 0 || strcmp(nodo->op, "Dropout") == 0) {
            if (nodo->n_entradas < 1 || strcmp(nodo->entradas[0], actual) != 0) {
                bien = 0;
                break;
            }
            actual = nodo->salida;
        } else {
            bien = 0;
            break;
        }
    }
    if (bien && (n <= 0 || strcmp(actual, g->salidas[0]) != 0)) {
        bien = 0;
    }
    if (bien) {
        for (int i = 1; i < n; ++i) {
            if (capas[i].entradas != capas[i - 1].salidas) {
                bien = 0;
                break;
            }
        }
    }
    if (!bien) {
        for (int i = 0; i < n; ++i) {
            free(capas[i].pesos);
            free(capas[i].sesgos);
)nooki"
           R"nooki(        }
        free(capas);
        return 0;
    }
    *salida = capas;
    *cuantas = n;
    return 1;
}

static int nooki_oni_activacion_capa(int tipo) {
    switch (tipo) {
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        default:
            return 4;
    }
}

static int nooki_oni_fijar_hoja(long long hoja, const double* datos, const long long* forma,
                                int rango) {
    const long long h = nooki_tf_crear(forma, rango, 64, 0.0);
    nooki_tf* t = nooki_tf_de(h);
    if (t == NULL) {
        return 0;
    }
    long long total = 1;
    for (int i = 0; i < rango; ++i) {
        total *= forma[i];
    }
    for (long long i = 0; i < total; ++i) {
        nooki_tf_escribir(t, i, datos[i]);
    }
    const int bien = nooki_ia_ag_fijar(hoja, h) != 0;
    nooki_ia_tf_liberar(h);
    return bien;
}

static long long nooki_oni_modelo(const nooki_oni_capa* capas, int n) {
    const long long modelo = nooki_ia_cap_secuencial();
    if (modelo == 0) {
        return 0;
    }
    for (int i = 0; i < n; ++i) {
        const long long densa = nooki_ia_cap_densa(capas[i].entradas, capas[i].salidas, 1);
        if (densa == 0) {
            nooki_ia_cap_liberar(modelo);
            return 0;
        }
        const long long forma_peso[2] = {capas[i].entradas, capas[i].salidas};
        const long long forma_sesgo[1] = {capas[i].salidas};
        const int bien =
            nooki_oni_fijar_hoja(nooki_ia_cap_parametro(densa, 0), capas[i].pesos, forma_peso,
                                 2) &&
            nooki_oni_fijar_hoja(nooki_ia_cap_parametro(densa, 1), capas[i].sesgos, forma_sesgo,
                                 1);
        if (!bien || !nooki_ia_cap_agregar(modelo, densa)) {
            nooki_ia_cap_liberar(densa);
            nooki_ia_cap_liberar(modelo);
            return 0;
        }
        if (capas[i].activacion != 0) {
            long long activacion = 0;
            const int tipo = nooki_oni_activacion_capa(capas[i].activacion);
            if (tipo == 1) {
                activacion = nooki_ia_cap_sigmoide();
            } else if (tipo == 2) {
                activacion = nooki_ia_cap_tanh();
            } else if (tipo == 3) {
                activacion = nooki_ia_cap_relu();
            } else {
                activacion = nooki_ia_cap_softmax();
            }
            if (activacion == 0 || !nooki_ia_cap_agregar(modelo, activacion)) {
                if (activacion != 0) {
                    nooki_ia_cap_liberar(activacion);
                }
                nooki_ia_cap_liberar(modelo);
                return 0;
            }
        }
    }
    return modelo;
}

static long long nooki_oni_grafo_a_capas(nooki_oni_grafo* g);

long long nooki_ia_cap_cargar_onnx(const char* ruta) {
    if (ruta == NULL) {
        return 0;
    }
    FILE* flujo = fopen(ruta, "rb");
    if (flujo == NULL) {
        return 0;
    }
    if (fseek(flujo, 0, SEEK_END) != 0) {
        fclose(flujo);
        return 0;
    }
    const long tamano = ftell(flujo);
    if (tamano <= 0 || tamano > 536870912L) {
        fclose(flujo);
        return 0;
    }
    if (fseek(flujo, 0, SEEK_SET) != 0) {
        fclose(flujo);
        return 0;
    }
    unsigned char* datos = (unsigned char*)malloc((size_t)tamano);
    if (datos == NULL) {
        fclose(flujo);
        return 0;
    }
    const int leidos = (int)fread(datos, 1, (size_t)tamano, flujo);
    fclose(flujo);
    if (leidos != (int)tamano) {
        free(datos);
        return 0;
    }
    nooki_oni_lector raiz = {datos, (size_t)tamano, 0};
    nooki_oni_grafo grafo;
    memset(&grafo, 0, sizeof(grafo));
    int tiene_grafo = 0;
    int bien = 1;
    while (bien && raiz.pos < raiz.largo) {
        int campo, cable;
        if (!nooki_oni_campo(&raiz, &campo, &cable)) {
            bien = 0;
            break;
        }
        if (campo == 7 && cable == 2) {
            nooki_oni_lector sub;
            if (!nooki_oni_mensaje(&raiz, &sub)) {
                bien = 0;
                break;
            }
            if (!tiene_grafo) {
                bien = nooki_oni_grafo_parse(&sub, &grafo);
                tiene_grafo = 1;
            }
        } else {
            bien = nooki_oni_saltar(&raiz, cable);
        }
    }
    long long modelo = 0;
    if (bien && tiene_grafo) {
        nooki_oni_capa* capas = NULL;
        int cuantas = 0;
        if (nooki_oni_cadena_capas(&grafo, &capas, &cuantas)) {
            modelo = nooki_oni_modelo(capas, cuantas);
            for (int i = 0; i < cuantas; ++i) {
                free(capas[i].pesos);
                free(capas[i].sesgos);
            }
            free(capas);
        }
        if (modelo == 0) {
            modelo = nooki_oni_grafo_a_capas(&grafo);
        }
    }
    nooki_oni_grafo_libre(&grafo);
    free(datos);
    return modelo;
}
/* === DP-SGD (v1.50) === */
// Recorte por ejemplo y ruido gaussiano sobre los gradientes del lote. El
// parametro `ruido` es el multiplicador sigma; la contabilidad del presupuesto
// de privacidad queda fuera de esta funcion.

static double nooki_gen_normal_dp(nooki_gen_red* red) {
    for (int intento = 0; intento < 100; ++intento) {
        const double u = 2.0 * nooki_gen_azar(&red->rng_entrenamiento) - 1.0;
        const double v = 2.0 * nooki_gen_azar(&red->rng_entrenamiento) - 1.0;
        const double s = u * u + v * v;
        if (s > 0.0 && s < 1.0) {
            return u * nooki_gen_raiz(-2.0 * nooki_gen_log(s) / s);
        }
    }
    return 0.0;
}

static double nooki_gen_norma_lienzo(const nooki_gen_lienzo* L) {
    double suma = 0.0;
    for (int l = 1; l <= L->n; ++l) {
        const size_t entradas = (size_t)L->anchos[l - 1];
        const size_t salidas = (size_t)L->anchos[l];
        const size_t pesos = entradas * salidas;
        for (size_t k = 0; k < pesos; ++k) {
            suma += L->gw[l][k] * L->gw[l][k];
        }
        for (size_t j = 0; j < salidas; ++j) {
            suma += L->gb[l][j] * L->gb[l][j];
        }
    }
    return nooki_gen_raiz(suma);
}

static void nooki_gen_acumular_recortado(nooki_gen_lienzo* L, const nooki_gen_lienzo* S,
                                         double recorte) {
    const double norma = nooki_gen_norma_lienzo(S);
    const double factor = norma > recorte ? recorte / norma : 1.0;
    for (int l = 1; l <= L->n; ++l) {
        const size_t entradas = (size_t)L->anchos[l - 1];
        const size_t salidas = (size_t)L->anchos[l];
        const size_t pesos = entradas * salidas;
        for (size_t k = 0; k < pesos; ++k) {
            L->gw[l][k] += factor * S->gw[l][k];
        }
        for (size_t j = 0; j < salidas; ++j) {
            L->gb[l][j] += factor * S->gb[l][j];
        }
    }
}

static void nooki_gen_aplicar_ruido(nooki_gen_red* red, nooki_gen_lienzo* L, double sigma) {
    if (sigma <= 0.0) {
        return;
    }
    for (int l = 1; l <= L->n; ++l) {
        const size_t entradas = (size_t)L->anchos[l - 1];
        const size_t salidas = (size_t)L->anchos[l];
        const size_t pesos = entradas * salidas;
        for (size_t k = 0; k < pesos; ++k) {
            L->gw[l][k] += sigma * nooki_gen_normal_dp(red);
        }
        for (size_t j = 0; j < salidas; ++j) {
            L->gb[l][j] += sigma * nooki_gen_normal_dp(red);
        }
    }
}

long long nooki_ia_gen_entrenar_privado_capas(long long manejador, long long conjunto,
                                               long long vueltas, double recorte, double ruido);
long long nooki_ia_gen_entrenar_privado(long long manejador, long long conjunto, long long vueltas,
                                        double recorte, double ruido) {
    return nooki_ia_gen_entrenar_privado_capas(manejador, conjunto, vueltas, recorte, ruido);
}
/* === MODELO INT8 REAL (v1.53) === */
// Copia de inferencia de una red configurable con pesos en signed char y una
// escala simetrica por capa. Los sesgos se guardan como float. No entrena ni
// guarda archivo; la red original no se modifica.

typedef struct {
    int entradas;
    int salidas;
    int n_capas;
    int perdida;
    int* anchos;
    int* activaciones;
    signed char** pesos;
    double* escalas;
    float** sesgos;
} nooki_gen_int8;

static nooki_gen_int8* nooki_gen_int8_de(long long manejador) {
    return (nooki_gen_int8*)(intptr_t)manejador;
}

static void nooki_gen_int8_libre_interna(nooki_gen_int8* m) {
    if (m == NULL) {
        return;
    }
    if (m->pesos != NULL) {
        for (int i = 0; i < m->n_capas; ++i) {
            free(m->pesos[i]);
        }
    }
    if (m->sesgos != NULL) {
        for (int i = 0; i < m->n_capas; ++i) {
            free(m->sesgos[i]);
        }
    }
    free(m->pesos);
    free(m->sesgos);
    free(m->escalas);
    free(m->activaciones);
    free(m->anchos);
    free(m);
}

long long nooki_ia_gen_int8_crear(long long manejador) {
    return nooki_ia_gen_int8_crear_capas(manejador);
}

long long nooki_ia_gen_int8_salidas(long long manejador) {
    nooki_gen_int8* m = nooki_gen_int8_de(manejador);
    return m == NULL ? 0 : (long long)m->salidas;
}

static int nooki_gen_int8_adelante(const nooki_gen_int8* m, const double* x, double* salida) {
    if (m == NULL || x == NULL) {
        return 0;
    }
    int maximo = m->anchos[0];
    for (int l = 1; l <= m->n_capas; ++l) {
        if (m->anchos[l] > maximo) {
            maximo = m->anchos[l];
        }
    }
    double* actual = (double*)malloc((size_t)maximo * sizeof(double));
    double* siguiente = (double*)malloc((size_t)maximo * sizeof(double));
    if (actual == NULL || siguiente == NULL) {
        free(actual);
        free(siguiente);
        return 0;
    }
    memcpy(actual, x, (size_t)m->anchos[0] * sizeof(double));
    for (int l = 0; l < m->n_capas; ++l) {
        const int entradas = m->anchos[l];
        const int salidas = m->anchos[l + 1];
)nooki"
           R"nooki(        const signed char* q = m->pesos[l];
        const double escala = m->escalas[l];
        const float* b = m->sesgos[l];
        for (int j = 0; j < salidas; ++j) {
            double z = (double)b[j];
            for (int i = 0; i < entradas; ++i) {
                z += actual[i] * ((double)q[(size_t)i * (size_t)salidas + (size_t)j] * escala);
            }
            siguiente[j] = z;
        }
        if (m->activaciones[l] == NOOKI_GEN_SOFTMAX) {
            double maxval = siguiente[0];
            for (int j = 1; j < salidas; ++j) {
                if (siguiente[j] > maxval) {
                    maxval = siguiente[j];
                }
            }
            double suma = 0.0;
            for (int j = 0; j < salidas; ++j) {
                siguiente[j] = nooki_tensor_exp(siguiente[j] - maxval);
                suma += siguiente[j];
            }
            if (suma <= 0.0) {
                suma = 1.0;
            }
            for (int j = 0; j < salidas; ++j) {
                siguiente[j] /= suma;
            }
        } else {
            for (int j = 0; j < salidas; ++j) {
                siguiente[j] = nooki_gen_activacion(m->activaciones[l], siguiente[j]);
            }
        }
        double* tmp = actual;
        actual = siguiente;
        siguiente = tmp;
    }
    memcpy(salida, actual, (size_t)m->salidas * sizeof(double));
    free(actual);
    free(siguiente);
    return 1;
}

double nooki_ia_gen_int8_salida(long long manejador, const nooki_vector_flotante* x,
                                long long indice) {
    nooki_gen_int8* m = nooki_gen_int8_de(manejador);
    if (m == NULL || x == NULL || x->datos == NULL ||
        x->largo != (long long)m->entradas || indice < 0 ||
        indice >= (long long)m->salidas) {
        return 0.0;
    }
    double* salida = (double*)malloc((size_t)m->salidas * sizeof(double));
    if (salida == NULL) {
        return 0.0;
    }
    const int bien = nooki_gen_int8_adelante(m, x->datos, salida);
    const double valor = bien ? salida[indice] : 0.0;
    free(salida);
    return valor;
}

long long nooki_ia_gen_int8_clasificar(long long manejador, const nooki_vector_flotante* x) {
    nooki_gen_int8* m = nooki_gen_int8_de(manejador);
    if (m == NULL || x == NULL || x->datos == NULL ||
        x->largo != (long long)m->entradas) {
        return -1;
    }
    double* salida = (double*)malloc((size_t)m->salidas * sizeof(double));
    if (salida == NULL) {
        return -1;
    }
    const int bien = nooki_gen_int8_adelante(m, x->datos, salida);
    long long respuesta = -1;
    if (bien) {
        if (m->perdida == NOOKI_GEN_ENTROPIA) {
            int mejor = 0;
            for (int j = 1; j < m->salidas; ++j) {
                if (salida[j] > salida[mejor]) {
                    mejor = j;
                }
            }
            respuesta = mejor;
        } else if (m->perdida == NOOKI_GEN_BINARIA && m->salidas == 1) {
            respuesta = salida[0] >= 0.5 ? 1 : 0;
        }
    }
    free(salida);
    return respuesta;
}

void nooki_ia_gen_int8_liberar(long long manejador) {
    nooki_gen_int8_libre_interna(nooki_gen_int8_de(manejador));
}


static int nooki_gen_int8_escribir(FILE* f, const void* datos, size_t bytes) {
    return bytes == 0 || fwrite(datos, 1, bytes, f) == bytes;
}

static int nooki_gen_int8_leer(FILE* f, void* datos, size_t bytes) {
    return bytes == 0 || fread(datos, 1, bytes, f) == bytes;
}

long long nooki_ia_gen_int8_guardar(long long manejador, const char* ruta) {
    nooki_gen_int8* m = nooki_gen_int8_de(manejador);
    if (m == NULL || ruta == NULL || m->n_capas < 1 || m->pesos == NULL ||
        m->sesgos == NULL || m->escalas == NULL || m->anchos == NULL ||
        m->activaciones == NULL) {
        return 0;
    }
    FILE* f = fopen(ruta, "wb");
    if (f == NULL) {
        return 0;
    }
    int bien = nooki_gen_int8_escribir(f, "NOOKIINT", 8);
    const int32_t cabecera[5] = {1, m->entradas, m->salidas, m->n_capas, m->perdida};
    bien = bien && nooki_gen_int8_escribir(f, cabecera, sizeof(cabecera));
    for (int l = 0; l < m->n_capas && bien; ++l) {
        const int32_t capa[3] = {m->anchos[l], m->anchos[l + 1], m->activaciones[l]};
        bien = bien && nooki_gen_int8_escribir(f, capa, sizeof(capa));
        bien = bien && nooki_gen_int8_escribir(f, &m->escalas[l], sizeof(double));
        const size_t total = (size_t)m->anchos[l] * (size_t)m->anchos[l + 1];
        bien = bien && nooki_gen_int8_escribir(f, m->pesos[l], total);
        bien = bien && nooki_gen_int8_escribir(f, m->sesgos[l],
                                               (size_t)m->anchos[l + 1] * sizeof(float));
    }
    if (fclose(f) != 0) {
        bien = 0;
    }
    return bien ? 1 : 0;
}

long long nooki_ia_gen_int8_cargar(const char* ruta) {
    if (ruta == NULL) {
        return 0;
    }
    FILE* f = fopen(ruta, "rb");
    if (f == NULL) {
        return 0;
    }
    char magia[8];
    int32_t cabecera[5] = {0, 0, 0, 0, 0};
    int bien = nooki_gen_int8_leer(f, magia, 8) && memcmp(magia, "NOOKIINT", 8) == 0 &&
               nooki_gen_int8_leer(f, cabecera, sizeof(cabecera)) && cabecera[0] == 1 &&
               cabecera[1] >= 1 && cabecera[1] <= 1000000 &&
               cabecera[2] >= 1 && cabecera[2] <= 1000000 &&
               cabecera[3] >= 1 && cabecera[3] <= 4096 &&
               cabecera[4] >= NOOKI_GEN_ENTROPIA && cabecera[4] <= NOOKI_GEN_MSE;
    nooki_gen_int8* m = NULL;
    if (bien) {
        m = (nooki_gen_int8*)calloc(1, sizeof(nooki_gen_int8));
        if (m == NULL) {
            bien = 0;
        }
    }
    if (bien) {
        m->entradas = cabecera[1];
        m->salidas = cabecera[2];
        m->n_capas = cabecera[3];
        m->perdida = cabecera[4];
        m->anchos = (int*)calloc((size_t)m->n_capas + 1, sizeof(int));
        m->activaciones = (int*)calloc((size_t)m->n_capas, sizeof(int));
        m->pesos = (signed char**)calloc((size_t)m->n_capas, sizeof(signed char*));
        m->escalas = (double*)calloc((size_t)m->n_capas, sizeof(double));
        m->sesgos = (float**)calloc((size_t)m->n_capas, sizeof(float*));
        if (m->anchos == NULL || m->activaciones == NULL || m->pesos == NULL ||
            m->escalas == NULL || m->sesgos == NULL) {
            bien = 0;
        } else {
            m->anchos[0] = m->entradas;
        }
    }
    for (int l = 0; l < (bien ? m->n_capas : 0) && bien; ++l) {
        int32_t capa[3] = {0, 0, 0};
        bien = nooki_gen_int8_leer(f, capa, sizeof(capa));
        if (!bien || capa[0] != m->anchos[l] || capa[1] < 1 || capa[1] > 1000000 ||
            capa[2] < NOOKI_GEN_LINEAL || capa[2] > NOOKI_GEN_SOFTMAX) {
            bien = 0;
            break;
        }
        const size_t total = (size_t)capa[0] * (size_t)capa[1];
        if (total == 0 || total > (size_t)200000000) {
            bien = 0;
            break;
        }
        double escala = 0.0;
        bien = nooki_gen_int8_leer(f, &escala, sizeof(double)) && escala > 0.0;
        if (!bien) {
            break;
        }
        signed char* q = (signed char*)malloc(total);
        float* b = (float*)malloc((size_t)capa[1] * sizeof(float));
        if (q == NULL || b == NULL) {
            free(q);
            free(b);
            bien = 0;
            break;
        }
        bien = nooki_gen_int8_leer(f, q, total) &&
               nooki_gen_int8_leer(f, b, (size_t)capa[1] * sizeof(float));
        if (!bien) {
            free(q);
            free(b);
            break;
        }
        m->anchos[l + 1] = capa[1];
        m->activaciones[l] = capa[2];
        m->pesos[l] = q;
        m->escalas[l] = escala;
        m->sesgos[l] = b;
    }
    if (bien && m->anchos[m->n_capas] != m->salidas) {
        bien = 0;
    }
    if (fclose(f) != 0) {
        bien = 0;
    }
    if (!bien) {
        nooki_gen_int8_libre_interna(m);
        return 0;
    }
    return (long long)(intptr_t)m;
}
/* === RED SIMPLE SOBRE CAPAS (v1.54) === */

typedef struct {
    int entradas;
    int ocultas;
    int cuantas;
    int capacidad;
    double* muestras;
    long long modelo;
    long long params[4];
} nooki_red2;

static nooki_red2* nooki_red2_de(long long manejador) {
    return (nooki_red2*)(intptr_t)manejador;
}

static double nooki_red2_aleatorio(unsigned int* estado) {
    *estado = *estado * 1103515245u + 12345u;
    const double unidad = (double)((*estado >> 16) & 0x7FFF) / 32767.0;
    return (unidad - 0.5) * 1.8;
}

static long long nooki_red2_modelo(int entradas, int ocultas, const double* w1, const double* b1,
                                   const double* w2, double b2) {
    const long long modelo = nooki_ia_cap_secuencial();
    if (modelo == 0) {
        return 0;
    }
    int bien = nooki_mig_agregar_densa(modelo, entradas, ocultas, w1, b1, 1);
    bien = bien && nooki_mig_agregar_activacion(modelo, NOOKI_GEN_SIGMOIDE);
    bien = bien && nooki_mig_agregar_densa(modelo, ocultas, 1, w2, &b2, 2);
    bien = bien && nooki_mig_agregar_activacion(modelo, NOOKI_GEN_SIGMOIDE);
    if (!bien) {
        nooki_ia_cap_liberar(modelo);
        return 0;
    }
    return modelo;
}

static int nooki_red2_recoger_params(nooki_red2* r) {
    if (nooki_ia_cap_parametros_total(r->modelo) != 4) {
        return 0;
    }
    for (int i = 0; i < 4; ++i) {
        r->params[i] = nooki_ia_cap_parametro(r->modelo, i);
        if (r->params[i] == 0) {
            return 0;
        }
    }
    return 1;
}

static void nooki_red2_soltar_hoja(long long h) {
    nooki_ag_nodo* nodo = nooki_ag_de(h);
    if (nodo == NULL || nodo->operacion != NOOKI_AG_HOJA) {
        return;
    }
    nooki_ag_nodo** pp = &nooki_ag_todos;
    while (*pp != NULL) {
        if (*pp == nodo) {
            *pp = nodo->siguiente_global;
            break;
        }
        pp = &(*pp)->siguiente_global;
    }
    if (nodo->valor != 0) {
        nooki_ia_tf_liberar(nodo->valor);
    }
    if (nodo->grad != 0) {
)nooki"
           R"nooki(        nooki_ia_tf_liberar(nodo->grad);
    }
    free(nodo);
}

static long long nooki_red2_armar(int entradas, int ocultas, const double* w1, const double* b1,
                                  const double* w2, double b2, double* muestras, int cuantas,
                                  int capacidad) {
    const long long modelo = nooki_red2_modelo(entradas, ocultas, w1, b1, w2, b2);
    if (modelo == 0) {
        return 0;
    }
    nooki_red2* r = (nooki_red2*)calloc(1, sizeof(nooki_red2));
    if (r == NULL) {
        nooki_ia_cap_liberar(modelo);
        return 0;
    }
    r->entradas = entradas;
    r->ocultas = ocultas;
    r->cuantas = cuantas;
    r->capacidad = capacidad;
    r->muestras = muestras;
    r->modelo = modelo;
    if (!nooki_red2_recoger_params(r)) {
        free(r);
        nooki_ia_cap_liberar(modelo);
        return 0;
    }
    return (long long)(intptr_t)r;
}

long long nooki_ia_red2_nueva(long long entradas, long long ocultas) {
    if (entradas < 1 || entradas > 4 || ocultas < 1 || ocultas > 64) {
        return 0;
    }
    const int e = (int)entradas;
    const int h = (int)ocultas;
    const size_t total1 = (size_t)e * (size_t)h;
    double* w1 = (double*)malloc(total1 * sizeof(double));
    double* b1 = (double*)malloc((size_t)h * sizeof(double));
    double* w2 = (double*)malloc((size_t)h * sizeof(double));
    double* muestras = (double*)malloc(16 * 5 * sizeof(double));
    if (w1 == NULL || b1 == NULL || w2 == NULL || muestras == NULL) {
        free(w1);
        free(b1);
        free(w2);
        free(muestras);
        return 0;
    }
    unsigned int estado = 20261113u;
    for (size_t i = 0; i < total1; ++i) {
        w1[i] = nooki_red2_aleatorio(&estado);
    }
    for (int i = 0; i < h; ++i) {
        b1[i] = nooki_red2_aleatorio(&estado);
        w2[i] = nooki_red2_aleatorio(&estado);
    }
    const double b2 = nooki_red2_aleatorio(&estado);
    const long long manejador = nooki_red2_armar(e, h, w1, b1, w2, b2, muestras, 0, 16);
    free(w1);
    free(b1);
    free(w2);
    if (manejador == 0) {
        free(muestras);
    }
    return manejador;
}

void nooki_ia_red2_ejemplo(long long manejador, double x1, double x2, double x3, double x4,
                           double esperado) {
    nooki_red2* r = nooki_red2_de(manejador);
    if (r == NULL) {
        return;
    }
    if (r->cuantas >= r->capacidad) {
        const int nueva = r->capacidad > 0 ? r->capacidad * 2 : 16;
        double* muestras = (double*)realloc(r->muestras, (size_t)nueva * 5 * sizeof(double));
        if (muestras == NULL) {
            return;
        }
        r->muestras = muestras;
        r->capacidad = nueva;
    }
    double* fila = r->muestras + (size_t)r->cuantas * 5;
    fila[0] = x1;
    fila[1] = x2;
    fila[2] = x3;
    fila[3] = x4;
    fila[4] = esperado;
    r->cuantas += 1;
}

long long nooki_ia_red2_ejemplos(long long manejador) {
    nooki_red2* r = nooki_red2_de(manejador);
    return r == NULL ? 0 : (long long)r->cuantas;
}

static double nooki_red2_predecir_valor(nooki_red2* r, const double* x) {
    if (r == NULL || x == NULL) {
        return 0.0;
    }
    const long long forma[1] = {r->entradas};
    const long long tensor = nooki_tf_crear(forma, 1, 64, 0.0);
    nooki_tf* t = nooki_tf_de(tensor);
    if (t == NULL) {
        return 0.0;
    }
    for (int i = 0; i < r->entradas; ++i) {
        nooki_tf_escribir(t, i, x[i]);
    }
    const long long marca = nooki_ia_ag_marca();
    const long long hoja = nooki_ia_ag_hoja(tensor);
    nooki_ia_tf_liberar(tensor);
    double resultado = 0.0;
    if (hoja != 0) {
        const long long salida = nooki_ia_cap_adelante(r->modelo, hoja);
        if (salida != 0) {
            const long long valor = nooki_ia_ag_valor(salida);
            nooki_tf* v = nooki_tf_de(valor);
            if (v != NULL && v->total > 0) {
                resultado = nooki_tf_leer(v, 0);
            }
            if (valor != 0) {
                nooki_ia_tf_liberar(valor);
            }
        }
    }
    nooki_ia_ag_soltar_hasta(marca);
    return resultado;
}

double nooki_ia_red2_predecir(long long manejador, double x1, double x2, double x3, double x4) {
    nooki_red2* r = nooki_red2_de(manejador);
    if (r == NULL) {
        return 0.0;
    }
    const double entradas[4] = {x1, x2, x3, x4};
    return nooki_red2_predecir_valor(r, entradas);
}

double nooki_ia_red2_error(long long manejador) {
    nooki_red2* r = nooki_red2_de(manejador);
    if (r == NULL || r->cuantas == 0) {
        return 0.0;
    }
    double total = 0.0;
    for (int m = 0; m < r->cuantas; ++m) {
        const double* fila = r->muestras + (size_t)m * 5;
        const double salida = nooki_red2_predecir_valor(r, fila);
        const double diferencia = salida - fila[4];
        total += diferencia * diferencia;
    }
    return total / (double)r->cuantas;
}

void nooki_ia_red2_entrenar(long long manejador, long long vueltas, double tasa) {
    nooki_red2* r = nooki_red2_de(manejador);
    if (r == NULL || r->cuantas == 0 || vueltas <= 0) {
        return;
    }
    const long long forma_entrada[1] = {r->entradas};
    const long long forma_salida[1] = {1};
    for (long long vuelta = 0; vuelta < vueltas; ++vuelta) {
        for (int m = 0; m < r->cuantas; ++m) {
            const double* fila = r->muestras + (size_t)m * 5;
            const long long marca = nooki_ia_ag_marca();
            const long long tx = nooki_tf_crear(forma_entrada, 1, 64, 0.0);
            nooki_tf* txv = nooki_tf_de(tx);
            for (int i = 0; i < r->entradas && txv != NULL; ++i) {
                nooki_tf_escribir(txv, i, fila[i]);
            }
            const long long ty = nooki_tf_crear(forma_salida, 1, 64, fila[4]);
            const long long x = tx != 0 ? nooki_ia_ag_hoja(tx) : 0;
            const long long y = ty != 0 ? nooki_ia_ag_hoja(ty) : 0;
            nooki_ia_tf_liberar(tx);
            nooki_ia_tf_liberar(ty);
            if (x != 0 && y != 0) {
                const long long prediccion = nooki_ia_cap_adelante(r->modelo, x);
                if (prediccion != 0) {
                    const long long diferencia = nooki_ia_ag_resta(prediccion, y);
                    const long long cuadrado =
                        diferencia != 0 ? nooki_ia_ag_multiplicacion(diferencia, diferencia) : 0;
                    const long long perdida =
                        cuadrado != 0 ? nooki_ia_ag_suma_total(cuadrado) : 0;
                    if (perdida != 0) {
                        nooki_ia_ag_atras(perdida);
                        nooki_ia_cap_descenso(r->modelo, tasa);
                    }
                }
            }
            nooki_ia_ag_soltar_hasta(marca);
        }
    }
}

static int nooki_red2_leer_hoja(long long hoja, double* destino, long long total) {
    const long long copia = nooki_ia_ag_valor(hoja);
    if (copia == 0) {
        return 0;
    }
    nooki_tf* t = nooki_tf_de(copia);
    int bien = t != NULL && t->total == total;
    if (bien) {
        for (long long i = 0; i < total; ++i) {
            destino[i] = nooki_tf_leer(t, i);
        }
    }
    nooki_ia_tf_liberar(copia);
    return bien;
}

static int nooki_red2_escribir_hoja(FILE* f, long long hoja, long long total) {
    double* datos = (double*)malloc((size_t)total * sizeof(double));
    if (datos == NULL) {
        return 0;
    }
    const int bien = nooki_red2_leer_hoja(hoja, datos, total) &&
                     fwrite(datos, sizeof(double), (size_t)total, f) == (size_t)total;
    free(datos);
    return bien;
}

long long nooki_ia_red2_guardar(long long manejador, const char* ruta) {
    nooki_red2* r = nooki_red2_de(manejador);
    if (r == NULL || ruta == NULL) {
        return 0;
    }
    FILE* f = fopen(ruta, "wb");
    if (f == NULL) {
        return 0;
    }
    int bien = fwrite("NOOKIRED", 1, 8, f) == 8;
    const int32_t cabecera[4] = {1, r->entradas, r->ocultas, r->cuantas};
    bien = bien && fwrite(cabecera, sizeof(int32_t), 4, f) == 4;
    const long long total1 = (long long)r->entradas * (long long)r->ocultas;
    bien = bien && nooki_red2_escribir_hoja(f, r->params[0], total1);
    bien = bien && nooki_red2_escribir_hoja(f, r->params[1], r->ocultas);
    bien = bien && nooki_red2_escribir_hoja(f, r->params[2], r->ocultas);
    bien = bien && nooki_red2_escribir_hoja(f, r->params[3], 1);
    if (bien && r->cuantas > 0) {
        bien = fwrite(r->muestras, sizeof(double), (size_t)r->cuantas * 5, f) ==
               (size_t)r->cuantas * 5;
    }
    if (fclose(f) != 0) {
        bien = 0;
    }
    return bien ? 1 : 0;
}

long long nooki_ia_red2_cargar(const char* ruta) {
    if (ruta == NULL) {
        return 0;
    }
    FILE* f = fopen(ruta, "rb");
    if (f == NULL) {
        return 0;
    }
    char magia[8];
    int32_t cabecera[4] = {0, 0, 0, 0};
    int bien = fread(magia, 1, 8, f) == 8 && memcmp(magia, "NOOKIRED", 8) == 0 &&
               fread(cabecera, sizeof(int32_t), 4, f) == 4 && cabecera[0] == 1 &&
               cabecera[1] >= 1 && cabecera[1] <= 4 && cabecera[2] >= 1 &&
               cabecera[2] <= 64 && cabecera[3] >= 0;
    long long resultado = 0;
    if (bien) {
        const int e = cabecera[1];
        const int h = cabecera[2];
        const int cuantas = cabecera[3];
        const int capacidad = cuantas > 16 ? cuantas : 16;
        const size_t total1 = (size_t)e * (size_t)h;
        double* w1 = (double*)malloc(total1 * sizeof(double));
        double* b1 = (double*)malloc((size_t)h * sizeof(double));
        double* w2 = (double*)malloc((size_t)h * sizeof(double));
        double* b2 = (double*)malloc(sizeof(double));
        double* muestras = (double*)malloc((size_t)capacidad * 5 * sizeof(double));
        if (w1 == NULL || b1 == NULL || w2 == NULL || b2 == NULL || muestras == NULL) {
            bien = 0;
        }
        if (bien) {
            bien = fread(w1, sizeof(double), total1, f) == total1 &&
)nooki"
           R"nooki(                   fread(b1, sizeof(double), (size_t)h, f) == (size_t)h &&
                   fread(w2, sizeof(double), (size_t)h, f) == (size_t)h &&
                   fread(b2, sizeof(double), 1, f) == 1;
        }
        if (bien && cuantas > 0) {
            bien = fread(muestras, sizeof(double), (size_t)cuantas * 5, f) ==
                   (size_t)cuantas * 5;
        }
        if (bien) {
            resultado = nooki_red2_armar(e, h, w1, b1, w2, *b2, muestras, cuantas, capacidad);
        }
        free(w1);
        free(b1);
        free(w2);
        free(b2);
        if (resultado == 0) {
            free(muestras);
        }
    }
    fclose(f);
    return resultado;
}

void nooki_ia_red2_liberar(long long manejador) {
    nooki_red2* r = nooki_red2_de(manejador);
    if (r == NULL) {
        return;
    }
    if (r->modelo != 0) {
        nooki_ia_cap_liberar(r->modelo);
    }
    for (int i = 0; i < 4; ++i) {
        nooki_red2_soltar_hoja(r->params[i]);
    }
    free(r->muestras);
    free(r);
}

long long nooki_ia_red2_a_capas_simple(long long manejador) {
    nooki_red2* r = nooki_red2_de(manejador);
    if (r == NULL) {
        return 0;
    }
    const long long total1 = (long long)r->entradas * (long long)r->ocultas;
    double* w1 = (double*)malloc((size_t)total1 * sizeof(double));
    double* b1 = (double*)malloc((size_t)r->ocultas * sizeof(double));
    double* w2 = (double*)malloc((size_t)r->ocultas * sizeof(double));
    double* b2 = (double*)malloc(sizeof(double));
    if (w1 == NULL || b1 == NULL || w2 == NULL || b2 == NULL) {
        free(w1);
        free(b1);
        free(w2);
        free(b2);
        return 0;
    }
    int bien = nooki_red2_leer_hoja(r->params[0], w1, total1) &&
               nooki_red2_leer_hoja(r->params[1], b1, r->ocultas) &&
               nooki_red2_leer_hoja(r->params[2], w2, r->ocultas) &&
               nooki_red2_leer_hoja(r->params[3], b2, 1);
    long long modelo = 0;
    if (bien) {
        modelo = nooki_red2_modelo(r->entradas, r->ocultas, w1, b1, w2, *b2);
    }
    free(w1);
    free(b1);
    free(w2);
    free(b2);
    return modelo;
}

/* === LOG EN AUTOGRADF (v1.55) === */
long long nooki_ia_ag_log(long long h) {
    nooki_ag_nodo* a = nooki_ag_de(h);
    if (a == NULL) {
        return 0;
    }
    const nooki_tf* t = nooki_tf_de(a->valor);
    if (t == NULL) {
        return 0;
    }
    const long long v = nooki_tf_crear(t->forma, t->rango, t->precision, 0.0);
    nooki_tf* out = nooki_tf_de(v);
    if (out == NULL) {
        return 0;
    }
    for (long long i = 0; i < t->total; ++i) {
        nooki_tf_escribir(out, i, nooki_gen_log(nooki_tf_leer(t, i)));
    }
    nooki_ag_nodo* nodo = nooki_ag_crear(v, NOOKI_AG_LOG, a, NULL, 0.0, 0);
    if (nodo == NULL) {
        nooki_ia_tf_liberar(v);
        return 0;
    }
    return nooki_ag_manejador(nodo);
}
/* === RED DE CLASES SOBRE CAPAS (v1.55) === */

typedef struct {
    int entradas;
    int ocultas;
    int clases;
    int cuantas;
    int capacidad;
    double* xs;
    int* etiquetas;
    long long modelo;
    long long params[4];
} nooki_clases2;

static nooki_clases2* nooki_clases2_de(long long manejador) {
    return (nooki_clases2*)(intptr_t)manejador;
}

static double nooki_clases2_aleatorio(unsigned int* estado) {
    *estado = *estado * 1103515245u + 12345u;
    const double unidad = (double)((*estado >> 16) & 0x7FFF) / 32767.0;
    return (unidad - 0.5) * 1.8;
}

static long long nooki_clases2_modelo(int entradas, int ocultas, int clases, const double* w1,
                                      const double* b1, const double* w2, const double* b2) {
    const long long modelo = nooki_ia_cap_secuencial();
    if (modelo == 0) {
        return 0;
    }
    int bien = nooki_mig_agregar_densa(modelo, entradas, ocultas, w1, b1, 1);
    bien = bien && nooki_mig_agregar_activacion(modelo, NOOKI_GEN_SIGMOIDE);
    bien = bien && nooki_mig_agregar_densa(modelo, ocultas, clases, w2, b2, 2);
    bien = bien && nooki_mig_agregar_activacion(modelo, NOOKI_GEN_SOFTMAX);
    if (!bien) {
        nooki_ia_cap_liberar(modelo);
        return 0;
    }
    return modelo;
}

static int nooki_clases2_recoger_params(nooki_clases2* r) {
    if (nooki_ia_cap_parametros_total(r->modelo) != 4) {
        return 0;
    }
    for (int i = 0; i < 4; ++i) {
        r->params[i] = nooki_ia_cap_parametro(r->modelo, i);
        if (r->params[i] == 0) {
            return 0;
        }
    }
    return 1;
}

static long long nooki_clases2_armar(int entradas, int ocultas, int clases, const double* w1,
                                     const double* b1, const double* w2, const double* b2,
                                     double* xs, int* etiquetas, int cuantas, int capacidad) {
    const long long modelo = nooki_clases2_modelo(entradas, ocultas, clases, w1, b1, w2, b2);
    if (modelo == 0) {
        return 0;
    }
    nooki_clases2* r = (nooki_clases2*)calloc(1, sizeof(nooki_clases2));
    if (r == NULL) {
        nooki_ia_cap_liberar(modelo);
        return 0;
    }
    r->entradas = entradas;
    r->ocultas = ocultas;
    r->clases = clases;
    r->cuantas = cuantas;
    r->capacidad = capacidad;
    r->xs = xs;
    r->etiquetas = etiquetas;
    r->modelo = modelo;
    if (!nooki_clases2_recoger_params(r)) {
        free(r);
        nooki_ia_cap_liberar(modelo);
        return 0;
    }
    return (long long)(intptr_t)r;
}

long long nooki_ia_clases2_nueva(long long entradas, long long ocultas, long long clases) {
    if (entradas < 1 || entradas > 64 || ocultas < 1 || ocultas > 64 || clases < 2 ||
        clases > 16) {
        return 0;
    }
    const int e = (int)entradas;
    const int h = (int)ocultas;
    const int c = (int)clases;
    double* w1 = (double*)malloc((size_t)e * (size_t)h * sizeof(double));
    double* b1 = (double*)calloc((size_t)h, sizeof(double));
    double* w2 = (double*)malloc((size_t)h * (size_t)c * sizeof(double));
    double* b2 = (double*)calloc((size_t)c, sizeof(double));
    double* xs = (double*)malloc(16 * (size_t)e * sizeof(double));
    int* etiquetas = (int*)malloc(16 * sizeof(int));
    if (w1 == NULL || b1 == NULL || w2 == NULL || b2 == NULL || xs == NULL ||
        etiquetas == NULL) {
        free(w1);
        free(b1);
        free(w2);
        free(b2);
        free(xs);
        free(etiquetas);
        return 0;
    }
    unsigned int estado = 20261114u;
    for (int i = 0; i < e * h; ++i) {
        w1[i] = nooki_clases2_aleatorio(&estado);
    }
    for (int i = 0; i < h * c; ++i) {
        w2[i] = nooki_clases2_aleatorio(&estado);
    }
    const long long manejador =
        nooki_clases2_armar(e, h, c, w1, b1, w2, b2, xs, etiquetas, 0, 16);
    free(w1);
    free(b1);
    free(w2);
    free(b2);
    if (manejador == 0) {
        free(xs);
        free(etiquetas);
    }
    return manejador;
}

static int nooki_clases2_crecer(nooki_clases2* r) {
    if (r->cuantas < r->capacidad) {
        return 1;
    }
    const int nueva = r->capacidad > 0 ? r->capacidad * 2 : 16;
    double* xs = (double*)realloc(r->xs, (size_t)nueva * (size_t)r->entradas * sizeof(double));
    if (xs == NULL) {
        return 0;
    }
    r->xs = xs;
    int* etiquetas = (int*)realloc(r->etiquetas, (size_t)nueva * sizeof(int));
    if (etiquetas == NULL) {
        return 0;
    }
    r->etiquetas = etiquetas;
    r->capacidad = nueva;
    return 1;
}

void nooki_ia_clases2_ejemplo(long long manejador, double x1, double x2, double x3, double x4,
                              long long clase) {
    nooki_clases2* r = nooki_clases2_de(manejador);
    if (r == NULL || clase < 0 || clase >= r->clases || !nooki_clases2_crecer(r)) {
        return;
    }
    double* fila = r->xs + (size_t)r->cuantas * (size_t)r->entradas;
    for (int i = 0; i < r->entradas; ++i) {
        fila[i] = 0.0;
    }
    fila[0] = x1;
    if (r->entradas > 1) {
        fila[1] = x2;
    }
    if (r->entradas > 2) {
        fila[2] = x3;
    }
    if (r->entradas > 3) {
        fila[3] = x4;
    }
    r->etiquetas[r->cuantas] = (int)clase;
    r->cuantas += 1;
}

static const double* nooki_clases2_fila(const nooki_vector_flotante* x, const nooki_clases2* r) {
    if (x == NULL || x->datos == NULL || x->largo != (long long)r->entradas) {
        return NULL;
    }
    return x->datos;
}

long long nooki_ia_clases2_ejemplo_datos(long long manejador, const nooki_vector_flotante* x,
                                         long long cual) {
    nooki_clases2* r = nooki_clases2_de(manejador);
    if (r == NULL || cual < 0 || cual >= r->clases) {
        return 0;
    }
    const double* datos = nooki_clases2_fila(x, r);
    if (datos == NULL || !nooki_clases2_crecer(r)) {
        return 0;
    }
    double* fila = r->xs + (size_t)r->cuantas * (size_t)r->entradas;
    for (int i = 0; i < r->entradas; ++i) {
        fila[i] = datos[i];
    }
    r->etiquetas[r->cuantas] = (int)cual;
    r->cuantas += 1;
    return 1;
}

long long nooki_ia_clases2_total(long long manejador) {
    nooki_clases2* r = nooki_clases2_de(manejador);
    return r == NULL ? 0 : (long long)r->cuantas;
}

static int nooki_clases2_salidas(nooki_clases2* r, const double* x, double* p) {
    if (r == NULL || x == NULL || p == NULL) {
        return 0;
    }
    const long long forma[1] = {r->entradas};
    const long long tx = nooki_tf_crear(forma, 1, 64, 0.0);
    nooki_tf* tv = nooki_tf_de(tx);
    if (tv == NULL) {
        return 0;
    }
    for (int i = 0; i < r->entradas; ++i) {
        nooki_tf_escribir(tv, i, x[i]);
    }
    const long long marca = nooki_ia_ag_marca();
    const long long hoja = nooki_ia_ag_hoja(tx);
    nooki_ia_tf_liberar(tx);
    int bien = 0;
    if (hoja != 0) {
        const long long salida = nooki_ia_cap_adelante(r->modelo, hoja);
        if (salida != 0) {
            const long long valor = nooki_ia_ag_valor(salida);
            nooki_tf* v = nooki_tf_de(valor);
)nooki"
           R"nooki(            if (v != NULL && v->total == (long long)r->clases) {
                for (int j = 0; j < r->clases; ++j) {
                    p[j] = nooki_tf_leer(v, j);
                }
                bien = 1;
            }
            if (valor != 0) {
                nooki_ia_tf_liberar(valor);
            }
        }
    }
    nooki_ia_ag_soltar_hasta(marca);
    return bien;
}

long long nooki_ia_clases2_predecir(long long manejador, double x1, double x2, double x3,
                                    double x4) {
    nooki_clases2* r = nooki_clases2_de(manejador);
    if (r == NULL) {
        return -1;
    }
    double x[64] = {0.0};
    x[0] = x1;
    x[1] = x2;
    x[2] = x3;
    x[3] = x4;
    double p[16];
    if (!nooki_clases2_salidas(r, x, p)) {
        return -1;
    }
    int mejor = 0;
    for (int c = 1; c < r->clases; ++c) {
        if (p[c] > p[mejor]) {
            mejor = c;
        }
    }
    return mejor;
}

long long nooki_ia_clases2_predecir_datos(long long manejador, const nooki_vector_flotante* x) {
    nooki_clases2* r = nooki_clases2_de(manejador);
    if (r == NULL) {
        return -1;
    }
    const double* datos = nooki_clases2_fila(x, r);
    if (datos == NULL) {
        return -1;
    }
    double p[16];
    if (!nooki_clases2_salidas(r, datos, p)) {
        return -1;
    }
    int mejor = 0;
    for (int c = 1; c < r->clases; ++c) {
        if (p[c] > p[mejor]) {
            mejor = c;
        }
    }
    return mejor;
}

double nooki_ia_clases2_probabilidad(long long manejador, double x1, double x2, double x3,
                                     double x4, long long clase) {
    nooki_clases2* r = nooki_clases2_de(manejador);
    if (r == NULL || clase < 0 || clase >= r->clases) {
        return 0.0;
    }
    double x[64] = {0.0};
    x[0] = x1;
    x[1] = x2;
    x[2] = x3;
    x[3] = x4;
    double p[16];
    return nooki_clases2_salidas(r, x, p) ? p[clase] : 0.0;
}

double nooki_ia_clases2_probabilidad_datos(long long manejador, const nooki_vector_flotante* x,
                                           long long cual) {
    nooki_clases2* r = nooki_clases2_de(manejador);
    if (r == NULL || cual < 0 || cual >= r->clases) {
        return 0.0;
    }
    const double* datos = nooki_clases2_fila(x, r);
    if (datos == NULL) {
        return 0.0;
    }
    double p[16];
    return nooki_clases2_salidas(r, datos, p) ? p[cual] : 0.0;
}

long long nooki_ia_clases2_aciertos(long long manejador) {
    nooki_clases2* r = nooki_clases2_de(manejador);
    if (r == NULL) {
        return 0;
    }
    long long bien = 0;
    for (int m = 0; m < r->cuantas; ++m) {
        const double* x = r->xs + (size_t)m * (size_t)r->entradas;
        double p[16];
        if (!nooki_clases2_salidas(r, x, p)) {
            continue;
        }
        int mejor = 0;
        for (int c = 1; c < r->clases; ++c) {
            if (p[c] > p[mejor]) {
                mejor = c;
            }
        }
        if (mejor == r->etiquetas[m]) {
            bien += 1;
        }
    }
    return bien;
}

void nooki_ia_clases2_entrenar(long long manejador, long long vueltas, double tasa) {
    nooki_clases2* r = nooki_clases2_de(manejador);
    if (r == NULL || r->cuantas == 0 || vueltas <= 0) {
        return;
    }
    const long long forma_entrada[1] = {r->entradas};
    const long long forma_salida[1] = {r->clases};
    for (long long vuelta = 0; vuelta < vueltas; ++vuelta) {
        for (int m = 0; m < r->cuantas; ++m) {
            const double* fila = r->xs + (size_t)m * (size_t)r->entradas;
            const long long marca = nooki_ia_ag_marca();
            const long long tx = nooki_tf_crear(forma_entrada, 1, 64, 0.0);
            nooki_tf* txv = nooki_tf_de(tx);
            for (int i = 0; i < r->entradas && txv != NULL; ++i) {
                nooki_tf_escribir(txv, i, fila[i]);
            }
            const long long ty = nooki_tf_crear(forma_salida, 1, 64, 0.0);
            nooki_tf* tyv = nooki_tf_de(ty);
            if (tyv != NULL) {
                nooki_tf_escribir(tyv, r->etiquetas[m], 1.0);
            }
            const long long x = tx != 0 ? nooki_ia_ag_hoja(tx) : 0;
            const long long y = ty != 0 ? nooki_ia_ag_hoja(ty) : 0;
            nooki_ia_tf_liberar(tx);
            nooki_ia_tf_liberar(ty);
            if (x != 0 && y != 0) {
                const long long prediccion = nooki_ia_cap_adelante(r->modelo, x);
                if (prediccion != 0) {
                    const long long logp = nooki_ia_ag_log(prediccion);
                    const long long producto =
                        logp != 0 ? nooki_ia_ag_multiplicacion(logp, y) : 0;
                    const long long suma =
                        producto != 0 ? nooki_ia_ag_suma_total(producto) : 0;
                    const long long perdida =
                        suma != 0 ? nooki_ia_ag_escalar(suma, -1.0) : 0;
                    if (perdida != 0) {
                        nooki_ia_ag_atras(perdida);
                        nooki_ia_cap_descenso(r->modelo, tasa);
                    }
                }
            }
            nooki_ia_ag_soltar_hasta(marca);
        }
    }
}

long long nooki_ia_clases2_guardar(long long manejador, const char* ruta) {
    nooki_clases2* r = nooki_clases2_de(manejador);
    if (r == NULL || ruta == NULL) {
        return 0;
    }
    FILE* f = fopen(ruta, "wb");
    if (f == NULL) {
        return 0;
    }
    int bien = fwrite("NOOKICLS", 1, 8, f) == 8;
    const int32_t cabecera[5] = {1, r->entradas, r->ocultas, r->clases, r->cuantas};
    bien = bien && fwrite(cabecera, sizeof(int32_t), 5, f) == 5;
    bien = bien && nooki_red2_escribir_hoja(f, r->params[0], (long long)r->entradas * r->ocultas);
    bien = bien && nooki_red2_escribir_hoja(f, r->params[1], r->ocultas);
    bien = bien && nooki_red2_escribir_hoja(f, r->params[2], (long long)r->ocultas * r->clases);
    bien = bien && nooki_red2_escribir_hoja(f, r->params[3], r->clases);
    if (bien && r->cuantas > 0) {
        bien = fwrite(r->xs, sizeof(double), (size_t)r->cuantas * (size_t)r->entradas, f) ==
               (size_t)r->cuantas * (size_t)r->entradas;
        int32_t* etiquetas = (int32_t*)malloc((size_t)r->cuantas * sizeof(int32_t));
        if (etiquetas == NULL) {
            bien = 0;
        } else {
            for (int m = 0; m < r->cuantas; ++m) {
                etiquetas[m] = (int32_t)r->etiquetas[m];
            }
            bien = bien && fwrite(etiquetas, sizeof(int32_t), (size_t)r->cuantas, f) ==
                               (size_t)r->cuantas;
            free(etiquetas);
        }
    }
    if (fclose(f) != 0) {
        bien = 0;
    }
    return bien ? 1 : 0;
}

long long nooki_ia_clases2_cargar(const char* ruta) {
    if (ruta == NULL) {
        return 0;
    }
    FILE* f = fopen(ruta, "rb");
    if (f == NULL) {
        return 0;
    }
    char magia[8];
    int32_t cabecera[5] = {0, 0, 0, 0, 0};
    int bien = fread(magia, 1, 8, f) == 8 && memcmp(magia, "NOOKICLS", 8) == 0 &&
               fread(cabecera, sizeof(int32_t), 5, f) == 5 && cabecera[0] == 1 &&
               cabecera[1] >= 1 && cabecera[1] <= 64 && cabecera[2] >= 1 &&
               cabecera[2] <= 64 && cabecera[3] >= 2 && cabecera[3] <= 16 &&
               cabecera[4] >= 0;
    long long resultado = 0;
    if (bien) {
        const int e = cabecera[1];
        const int h = cabecera[2];
        const int c = cabecera[3];
        const int cuantas = cabecera[4];
        const int capacidad = cuantas > 16 ? cuantas : 16;
        double* w1 = (double*)malloc((size_t)e * (size_t)h * sizeof(double));
        double* b1 = (double*)malloc((size_t)h * sizeof(double));
        double* w2 = (double*)malloc((size_t)h * (size_t)c * sizeof(double));
        double* b2 = (double*)malloc((size_t)c * sizeof(double));
        double* xs = (double*)malloc((size_t)capacidad * (size_t)e * sizeof(double));
        int* etiquetas = (int*)malloc((size_t)capacidad * sizeof(int));
        if (w1 == NULL || b1 == NULL || w2 == NULL || b2 == NULL || xs == NULL ||
            etiquetas == NULL) {
            bien = 0;
        }
        if (bien) {
            bien = fread(w1, sizeof(double), (size_t)e * (size_t)h, f) ==
                       (size_t)e * (size_t)h &&
                   fread(b1, sizeof(double), (size_t)h, f) == (size_t)h &&
                   fread(w2, sizeof(double), (size_t)h * (size_t)c, f) ==
                       (size_t)h * (size_t)c &&
                   fread(b2, sizeof(double), (size_t)c, f) == (size_t)c;
        }
        if (bien && cuantas > 0) {
            bien = fread(xs, sizeof(double), (size_t)cuantas * (size_t)e, f) ==
                   (size_t)cuantas * (size_t)e;
            int32_t* leidas = (int32_t*)malloc((size_t)cuantas * sizeof(int32_t));
            if (leidas == NULL) {
                bien = 0;
            } else {
                bien = bien && fread(leidas, sizeof(int32_t), (size_t)cuantas, f) ==
                                   (size_t)cuantas;
                for (int m = 0; bien && m < cuantas; ++m) {
                    if (leidas[m] < 0 || leidas[m] >= c) {
                        bien = 0;
                        break;
                    }
                    etiquetas[m] = (int)leidas[m];
                }
                free(leidas);
            }
        }
        if (bien) {
            resultado = nooki_clases2_armar(e, h, c, w1, b1, w2, b2, xs, etiquetas, cuantas,
                                            capacidad);
        }
        free(w1);
        free(b1);
        free(w2);
        free(b2);
        if (resultado == 0) {
            free(xs);
            free(etiquetas);
        }
    }
    fclose(f);
    return resultado;
}

void nooki_ia_clases2_liberar(long long manejador) {
    nooki_clases2* r = nooki_clases2_de(manejador);
    if (r == NULL) {
        return;
    }
    if (r->modelo != 0) {
        nooki_ia_cap_liberar(r->modelo);
    }
)nooki"
           R"nooki(    for (int i = 0; i < 4; ++i) {
        nooki_red2_soltar_hoja(r->params[i]);
    }
    free(r->xs);
    free(r->etiquetas);
    free(r);
}

long long nooki_ia_clases2_a_capas_clase(long long manejador) {
    nooki_clases2* r = nooki_clases2_de(manejador);
    if (r == NULL) {
        return 0;
    }
    const long long total1 = (long long)r->entradas * (long long)r->ocultas;
    const long long total2 = (long long)r->ocultas * (long long)r->clases;
    double* w1 = (double*)malloc((size_t)total1 * sizeof(double));
    double* b1 = (double*)malloc((size_t)r->ocultas * sizeof(double));
    double* w2 = (double*)malloc((size_t)total2 * sizeof(double));
    double* b2 = (double*)malloc((size_t)r->clases * sizeof(double));
    if (w1 == NULL || b1 == NULL || w2 == NULL || b2 == NULL) {
        free(w1);
        free(b1);
        free(w2);
        free(b2);
        return 0;
    }
    int bien = nooki_red2_leer_hoja(r->params[0], w1, total1) &&
               nooki_red2_leer_hoja(r->params[1], b1, r->ocultas) &&
               nooki_red2_leer_hoja(r->params[2], w2, total2) &&
               nooki_red2_leer_hoja(r->params[3], b2, r->clases);
    long long modelo = 0;
    if (bien) {
        modelo = nooki_clases2_modelo(r->entradas, r->ocultas, r->clases, w1, b1, w2, b2);
    }
    free(w1);
    free(b1);
    free(w2);
    free(b2);
    return modelo;
}
/* === RED PROFUNDA SOBRE CAPAS (v1.56) === */

typedef struct {
    int entradas;
    int ocultas;
    int clases;
    int cuantas;
    int capacidad;
    double* xs;
    int* etiquetas;
    long long modelo;
    long long params[6];
} nooki_profunda2;

static nooki_profunda2* nooki_profunda2_de(long long manejador) {
    return (nooki_profunda2*)(intptr_t)manejador;
}

static double nooki_profunda2_aleatorio(unsigned int* estado, double amplitud) {
    *estado = *estado * 1103515245u + 12345u;
    const double unidad = (double)((*estado >> 16) & 0x7FFF) / 32767.0;
    return (unidad - 0.5) * amplitud;
}

static long long nooki_profunda2_modelo(int entradas, int ocultas, int clases, const double* w1,
                                        const double* b1, const double* w2, const double* b2,
                                        const double* w3, const double* b3) {
    const long long modelo = nooki_ia_cap_secuencial();
    if (modelo == 0) {
        return 0;
    }
    int bien = nooki_mig_agregar_densa(modelo, entradas, ocultas, w1, b1, 1);
    bien = bien && nooki_mig_agregar_activacion(modelo, NOOKI_GEN_SIGMOIDE);
    bien = bien && nooki_mig_agregar_densa(modelo, ocultas, ocultas, w2, b2, 2);
    bien = bien && nooki_mig_agregar_activacion(modelo, NOOKI_GEN_SIGMOIDE);
    bien = bien && nooki_mig_agregar_densa(modelo, ocultas, clases, w3, b3, 3);
    bien = bien && nooki_mig_agregar_activacion(modelo, NOOKI_GEN_SOFTMAX);
    if (!bien) {
        nooki_ia_cap_liberar(modelo);
        return 0;
    }
    return modelo;
}

static int nooki_profunda2_recoger_params(nooki_profunda2* r) {
    if (nooki_ia_cap_parametros_total(r->modelo) != 6) {
        return 0;
    }
    for (int i = 0; i < 6; ++i) {
        r->params[i] = nooki_ia_cap_parametro(r->modelo, i);
        if (r->params[i] == 0) {
            return 0;
        }
    }
    return 1;
}

static long long nooki_profunda2_armar(int entradas, int ocultas, int clases, const double* w1,
                                       const double* b1, const double* w2, const double* b2,
                                       const double* w3, const double* b3, double* xs,
                                       int* etiquetas, int cuantas, int capacidad) {
    const long long modelo = nooki_profunda2_modelo(entradas, ocultas, clases, w1, b1, w2, b2, w3,
                                                    b3);
    if (modelo == 0) {
        return 0;
    }
    nooki_profunda2* r = (nooki_profunda2*)calloc(1, sizeof(nooki_profunda2));
    if (r == NULL) {
        nooki_ia_cap_liberar(modelo);
        return 0;
    }
    r->entradas = entradas;
    r->ocultas = ocultas;
    r->clases = clases;
    r->cuantas = cuantas;
    r->capacidad = capacidad;
    r->xs = xs;
    r->etiquetas = etiquetas;
    r->modelo = modelo;
    if (!nooki_profunda2_recoger_params(r)) {
        free(r);
        nooki_ia_cap_liberar(modelo);
        return 0;
    }
    return (long long)(intptr_t)r;
}

long long nooki_ia_profunda2_nueva(long long entradas, long long ocultas, long long clases) {
    if (entradas < 1 || entradas > 64 || ocultas < 1 || ocultas > 64 || clases < 2 ||
        clases > 16) {
        return 0;
    }
    const int e = (int)entradas;
    const int h = (int)ocultas;
    const int c = (int)clases;
    double* w1 = (double*)malloc((size_t)e * (size_t)h * sizeof(double));
    double* b1 = (double*)calloc((size_t)h, sizeof(double));
    double* w2 = (double*)malloc((size_t)h * (size_t)h * sizeof(double));
    double* b2 = (double*)calloc((size_t)h, sizeof(double));
    double* w3 = (double*)malloc((size_t)h * (size_t)c * sizeof(double));
    double* b3 = (double*)calloc((size_t)c, sizeof(double));
    double* xs = (double*)malloc(16 * (size_t)e * sizeof(double));
    int* etiquetas = (int*)malloc(16 * sizeof(int));
    if (w1 == NULL || b1 == NULL || w2 == NULL || b2 == NULL || w3 == NULL || b3 == NULL ||
        xs == NULL || etiquetas == NULL) {
        free(w1);
        free(b1);
        free(w2);
        free(b2);
        free(w3);
        free(b3);
        free(xs);
        free(etiquetas);
        return 0;
    }
    unsigned int estado = 20261115u;
    const double amplitud1 = 2.0 / (double)e + 0.5;
    const double amplitud2 = 2.0 / (double)h + 0.5;
    for (int i = 0; i < e * h; ++i) {
        w1[i] = nooki_profunda2_aleatorio(&estado, amplitud1);
    }
    for (int i = 0; i < h * h; ++i) {
        w2[i] = nooki_profunda2_aleatorio(&estado, amplitud2);
    }
    for (int i = 0; i < h * c; ++i) {
        w3[i] = nooki_profunda2_aleatorio(&estado, amplitud2);
    }
    const long long manejador = nooki_profunda2_armar(e, h, c, w1, b1, w2, b2, w3, b3, xs,
                                                      etiquetas, 0, 16);
    free(w1);
    free(b1);
    free(w2);
    free(b2);
    free(w3);
    free(b3);
    if (manejador == 0) {
        free(xs);
        free(etiquetas);
    }
    return manejador;
}

static const double* nooki_profunda2_fila(const nooki_vector_flotante* x,
                                          const nooki_profunda2* r) {
    if (x == NULL || x->datos == NULL || x->largo != (long long)r->entradas) {
        return NULL;
    }
    return x->datos;
}

static int nooki_profunda2_crecer(nooki_profunda2* r) {
    if (r->cuantas < r->capacidad) {
        return 1;
    }
    const int nueva = r->capacidad > 0 ? r->capacidad * 2 : 16;
    double* xs = (double*)realloc(r->xs, (size_t)nueva * (size_t)r->entradas * sizeof(double));
    if (xs == NULL) {
        return 0;
    }
    r->xs = xs;
    int* etiquetas = (int*)realloc(r->etiquetas, (size_t)nueva * sizeof(int));
    if (etiquetas == NULL) {
        return 0;
    }
    r->etiquetas = etiquetas;
    r->capacidad = nueva;
    return 1;
}

long long nooki_ia_profunda2_ejemplo(long long manejador, const nooki_vector_flotante* x,
                                     long long cual) {
    nooki_profunda2* r = nooki_profunda2_de(manejador);
    if (r == NULL || cual < 0 || cual >= r->clases) {
        return 0;
    }
    const double* datos = nooki_profunda2_fila(x, r);
    if (datos == NULL || !nooki_profunda2_crecer(r)) {
        return 0;
    }
    double* fila = r->xs + (size_t)r->cuantas * (size_t)r->entradas;
    for (int i = 0; i < r->entradas; ++i) {
        fila[i] = datos[i];
    }
    r->etiquetas[r->cuantas] = (int)cual;
    r->cuantas += 1;
    return 1;
}

long long nooki_ia_profunda2_total(long long manejador) {
    nooki_profunda2* r = nooki_profunda2_de(manejador);
    return r == NULL ? 0 : (long long)r->cuantas;
}

static int nooki_profunda2_salidas(nooki_profunda2* r, const double* x, double* p) {
    if (r == NULL || x == NULL || p == NULL) {
        return 0;
    }
    const long long forma[1] = {r->entradas};
    const long long tx = nooki_tf_crear(forma, 1, 64, 0.0);
    nooki_tf* tv = nooki_tf_de(tx);
    if (tv == NULL) {
        return 0;
    }
    for (int i = 0; i < r->entradas; ++i) {
        nooki_tf_escribir(tv, i, x[i]);
    }
    const long long marca = nooki_ia_ag_marca();
    const long long hoja = nooki_ia_ag_hoja(tx);
    nooki_ia_tf_liberar(tx);
    int bien = 0;
    if (hoja != 0) {
        const long long salida = nooki_ia_cap_adelante(r->modelo, hoja);
        if (salida != 0) {
            const long long valor = nooki_ia_ag_valor(salida);
            nooki_tf* v = nooki_tf_de(valor);
            if (v != NULL && v->total == (long long)r->clases) {
                for (int j = 0; j < r->clases; ++j) {
                    p[j] = nooki_tf_leer(v, j);
                }
                bien = 1;
            }
            if (valor != 0) {
                nooki_ia_tf_liberar(valor);
            }
        }
    }
    nooki_ia_ag_soltar_hasta(marca);
    return bien;
}

long long nooki_ia_profunda2_predecir(long long manejador, const nooki_vector_flotante* x) {
    nooki_profunda2* r = nooki_profunda2_de(manejador);
    if (r == NULL) {
        return -1;
    }
    const double* datos = nooki_profunda2_fila(x, r);
    if (datos == NULL) {
        return -1;
    }
    double p[16];
    if (!nooki_profunda2_salidas(r, datos, p)) {
        return -1;
    }
    int mejor = 0;
    for (int c = 1; c < r->clases; ++c) {
        if (p[c] > p[mejor]) {
            mejor = c;
        }
    }
    return mejor;
}

double nooki_ia_profunda2_confianza(long long manejador, const nooki_vector_flotante* x) {
    nooki_profunda2* r = nooki_profunda2_de(manejador);
    if (r == NULL) {
        return 0.0;
    }
    const double* datos = nooki_profunda2_fila(x, r);
    if (datos == NULL) {
        return 0.0;
    }
    double p[16];
)nooki"
           R"nooki(    if (!nooki_profunda2_salidas(r, datos, p)) {
        return 0.0;
    }
    double maximo = p[0];
    for (int c = 1; c < r->clases; ++c) {
        if (p[c] > maximo) {
            maximo = p[c];
        }
    }
    return maximo;
}

long long nooki_ia_profunda2_aciertos(long long manejador) {
    nooki_profunda2* r = nooki_profunda2_de(manejador);
    if (r == NULL) {
        return 0;
    }
    long long bien = 0;
    for (int m = 0; m < r->cuantas; ++m) {
        const double* x = r->xs + (size_t)m * (size_t)r->entradas;
        double p[16];
        if (!nooki_profunda2_salidas(r, x, p)) {
            continue;
        }
        int mejor = 0;
        for (int c = 1; c < r->clases; ++c) {
            if (p[c] > p[mejor]) {
                mejor = c;
            }
        }
        if (mejor == r->etiquetas[m]) {
            bien += 1;
        }
    }
    return bien;
}

long long nooki_ia_profunda2_evaluar(long long manejador, const nooki_vector_flotante* x,
                                     long long cual) {
    nooki_profunda2* r = nooki_profunda2_de(manejador);
    if (r == NULL || nooki_profunda2_fila(x, r) == NULL) {
        return 0;
    }
    return nooki_ia_profunda2_predecir(manejador, x) == cual ? 1 : 0;
}

static long long nooki_profunda2_perdida(nooki_profunda2* r, const double* fila, int etiqueta,
                                         long long* forma_entrada, long long* forma_salida) {
    const long long tx = nooki_tf_crear(forma_entrada, 1, 64, 0.0);
    nooki_tf* txv = nooki_tf_de(tx);
    for (int i = 0; i < r->entradas && txv != NULL; ++i) {
        nooki_tf_escribir(txv, i, fila[i]);
    }
    const long long ty = nooki_tf_crear(forma_salida, 1, 64, 0.0);
    nooki_tf* tyv = nooki_tf_de(ty);
    if (tyv != NULL) {
        nooki_tf_escribir(tyv, etiqueta, 1.0);
    }
    const long long x = tx != 0 ? nooki_ia_ag_hoja(tx) : 0;
    const long long y = ty != 0 ? nooki_ia_ag_hoja(ty) : 0;
    nooki_ia_tf_liberar(tx);
    nooki_ia_tf_liberar(ty);
    if (x == 0 || y == 0) {
        return 0;
    }
    const long long prediccion = nooki_ia_cap_adelante(r->modelo, x);
    if (prediccion == 0) {
        return 0;
    }
    const long long logp = nooki_ia_ag_log(prediccion);
    if (logp == 0) {
        return 0;
    }
    const long long producto = nooki_ia_ag_multiplicacion(logp, y);
    if (producto == 0) {
        return 0;
    }
    const long long suma = nooki_ia_ag_suma_total(producto);
    if (suma == 0) {
        return 0;
    }
    return nooki_ia_ag_escalar(suma, -1.0);
}

void nooki_ia_profunda2_entrenar(long long manejador, long long vueltas, double tasa) {
    nooki_profunda2* r = nooki_profunda2_de(manejador);
    if (r == NULL || r->cuantas == 0 || vueltas <= 0) {
        return;
    }
    const long long forma_entrada[1] = {r->entradas};
    const long long forma_salida[1] = {r->clases};
    for (long long vuelta = 0; vuelta < vueltas; ++vuelta) {
        for (int m = 0; m < r->cuantas; ++m) {
            const double* fila = r->xs + (size_t)m * (size_t)r->entradas;
            const long long marca = nooki_ia_ag_marca();
            const long long perdida = nooki_profunda2_perdida(
                r, fila, r->etiquetas[m], (long long*)forma_entrada,
                (long long*)forma_salida);
            if (perdida != 0) {
                nooki_ia_ag_atras(perdida);
                nooki_ia_cap_descenso(r->modelo, tasa);
            }
            nooki_ia_ag_soltar_hasta(marca);
        }
    }
}

static void nooki_profunda2_paso_momento(long long param, long long grad, double* velocidad,
                                         double tasa, double momento, double escala) {
    const long long valor = nooki_ia_ag_valor(param);
    nooki_tf* v = nooki_tf_de(valor);
    const nooki_tf* g = nooki_tf_de(grad);
    if (v == NULL || g == NULL || v->total != g->total) {
        if (valor != 0) {
            nooki_ia_tf_liberar(valor);
        }
        return;
    }
    for (long long i = 0; i < v->total; ++i) {
        const double gradiente = nooki_tf_leer(g, i) * escala;
        velocidad[i] = momento * velocidad[i] - tasa * gradiente;
        nooki_tf_escribir(v, i, nooki_tf_leer(v, i) + velocidad[i]);
    }
    nooki_ia_ag_fijar(param, valor);
    nooki_ia_tf_liberar(valor);
}

void nooki_ia_profunda2_entrenar_lote(long long manejador, long long vueltas, double tasa,
                                      long long lote, double momento) {
    nooki_profunda2* r = nooki_profunda2_de(manejador);
    if (r == NULL || r->cuantas == 0) {
        return;
    }
    if (lote < 1) {
        lote = 1;
    }
    if (lote > r->cuantas) {
        lote = r->cuantas;
    }
    if (momento < 0.0 || momento >= 1.0) {
        momento = 0.9;
    }
    const long long totales[6] = {
        (long long)r->entradas * r->ocultas,
        r->ocultas,
        (long long)r->ocultas * r->ocultas,
        r->ocultas,
        (long long)r->ocultas * r->clases,
        r->clases,
    };
    double* velocidades[6] = {NULL, NULL, NULL, NULL, NULL, NULL};
    int bien = 1;
    for (int i = 0; i < 6; ++i) {
        velocidades[i] = (double*)calloc((size_t)totales[i], sizeof(double));
        if (velocidades[i] == NULL) {
            bien = 0;
        }
    }
    if (!bien) {
        for (int i = 0; i < 6; ++i) {
            free(velocidades[i]);
        }
        return;
    }
    const long long forma_entrada[1] = {r->entradas};
    const long long forma_salida[1] = {r->clases};
    for (long long vuelta = 0; vuelta < vueltas; ++vuelta) {
        long long inicio = 0;
        while (inicio < r->cuantas) {
            long long fin = inicio + lote;
            if (fin > r->cuantas) {
                fin = r->cuantas;
            }
            const int en_lote = (int)(fin - inicio);
            const long long marca = nooki_ia_ag_marca();
            long long total = 0;
            for (long long m = inicio; m < fin; ++m) {
                const double* fila = r->xs + (size_t)m * (size_t)r->entradas;
                long long perdida = nooki_profunda2_perdida(
                    r, fila, r->etiquetas[m], (long long*)forma_entrada,
                    (long long*)forma_salida);
                if (perdida == 0) {
                    continue;
                }
                if (total == 0) {
                    total = perdida;
                } else {
                    total = nooki_ia_ag_suma(total, perdida);
                }
            }
            if (total != 0) {
                nooki_ia_ag_atras(total);
                const double escala = 1.0 / (double)en_lote;
                for (int i = 0; i < 6; ++i) {
                    const long long grad = nooki_ia_ag_gradiente(r->params[i]);
                    if (grad != 0) {
                        nooki_profunda2_paso_momento(r->params[i], grad, velocidades[i], tasa,
                                                     momento, escala);
                        nooki_ia_tf_liberar(grad);
                    }
                }
            }
            nooki_ia_ag_soltar_hasta(marca);
            inicio = fin;
        }
    }
    for (int i = 0; i < 6; ++i) {
        free(velocidades[i]);
    }
}

long long nooki_ia_profunda2_guardar(long long manejador, const char* ruta) {
    nooki_profunda2* r = nooki_profunda2_de(manejador);
    if (r == NULL || ruta == NULL) {
        return 0;
    }
    FILE* f = fopen(ruta, "wb");
    if (f == NULL) {
        return 0;
    }
    int bien = fwrite("NOOKIPRF", 1, 8, f) == 8;
    const int32_t cabecera[5] = {1, r->entradas, r->ocultas, r->clases, r->cuantas};
    bien = bien && fwrite(cabecera, sizeof(int32_t), 5, f) == 5;
    bien = bien && nooki_red2_escribir_hoja(f, r->params[0], (long long)r->entradas * r->ocultas);
    bien = bien && nooki_red2_escribir_hoja(f, r->params[1], r->ocultas);
    bien = bien && nooki_red2_escribir_hoja(f, r->params[2], (long long)r->ocultas * r->ocultas);
    bien = bien && nooki_red2_escribir_hoja(f, r->params[3], r->ocultas);
    bien = bien && nooki_red2_escribir_hoja(f, r->params[4], (long long)r->ocultas * r->clases);
    bien = bien && nooki_red2_escribir_hoja(f, r->params[5], r->clases);
    if (bien && r->cuantas > 0) {
        bien = fwrite(r->xs, sizeof(double), (size_t)r->cuantas * (size_t)r->entradas, f) ==
               (size_t)r->cuantas * (size_t)r->entradas;
        int32_t* etiquetas = (int32_t*)malloc((size_t)r->cuantas * sizeof(int32_t));
        if (etiquetas == NULL) {
            bien = 0;
        } else {
            for (int m = 0; m < r->cuantas; ++m) {
                etiquetas[m] = (int32_t)r->etiquetas[m];
            }
            bien = bien && fwrite(etiquetas, sizeof(int32_t), (size_t)r->cuantas, f) ==
                               (size_t)r->cuantas;
            free(etiquetas);
        }
    }
    if (fclose(f) != 0) {
        bien = 0;
    }
    return bien ? 1 : 0;
}

long long nooki_ia_profunda2_cargar(const char* ruta) {
    if (ruta == NULL) {
        return 0;
    }
    FILE* f = fopen(ruta, "rb");
    if (f == NULL) {
        return 0;
    }
    char magia[8];
    int32_t cabecera[5] = {0, 0, 0, 0, 0};
    int bien = fread(magia, 1, 8, f) == 8 && memcmp(magia, "NOOKIPRF", 8) == 0 &&
               fread(cabecera, sizeof(int32_t), 5, f) == 5 && cabecera[0] == 1 &&
               cabecera[1] >= 1 && cabecera[1] <= 64 && cabecera[2] >= 1 &&
               cabecera[2] <= 64 && cabecera[3] >= 2 && cabecera[3] <= 16 &&
               cabecera[4] >= 0;
    long long resultado = 0;
    if (bien) {
        const int e = cabecera[1];
        const int h = cabecera[2];
        const int c = cabecera[3];
        const int cuantas = cabecera[4];
        const int capacidad = cuantas > 16 ? cuantas : 16;
        double* w1 = (double*)malloc((size_t)e * (size_t)h * sizeof(double));
        double* b1 = (double*)malloc((size_t)h * sizeof(double));
        double* w2 = (double*)malloc((size_t)h * (size_t)h * sizeof(double));
)nooki"
           R"nooki(        double* b2 = (double*)malloc((size_t)h * sizeof(double));
        double* w3 = (double*)malloc((size_t)h * (size_t)c * sizeof(double));
        double* b3 = (double*)malloc((size_t)c * sizeof(double));
        double* xs = (double*)malloc((size_t)capacidad * (size_t)e * sizeof(double));
        int* etiquetas = (int*)malloc((size_t)capacidad * sizeof(int));
        if (w1 == NULL || b1 == NULL || w2 == NULL || b2 == NULL || w3 == NULL || b3 == NULL ||
            xs == NULL || etiquetas == NULL) {
            bien = 0;
        }
        if (bien) {
            bien = fread(w1, sizeof(double), (size_t)e * (size_t)h, f) ==
                       (size_t)e * (size_t)h &&
                   fread(b1, sizeof(double), (size_t)h, f) == (size_t)h &&
                   fread(w2, sizeof(double), (size_t)h * (size_t)h, f) ==
                       (size_t)h * (size_t)h &&
                   fread(b2, sizeof(double), (size_t)h, f) == (size_t)h &&
                   fread(w3, sizeof(double), (size_t)h * (size_t)c, f) ==
                       (size_t)h * (size_t)c &&
                   fread(b3, sizeof(double), (size_t)c, f) == (size_t)c;
        }
        if (bien && cuantas > 0) {
            bien = fread(xs, sizeof(double), (size_t)cuantas * (size_t)e, f) ==
                   (size_t)cuantas * (size_t)e;
            int32_t* leidas = (int32_t*)malloc((size_t)cuantas * sizeof(int32_t));
            if (leidas == NULL) {
                bien = 0;
            } else {
                bien = bien && fread(leidas, sizeof(int32_t), (size_t)cuantas, f) ==
                                   (size_t)cuantas;
                for (int m = 0; bien && m < cuantas; ++m) {
                    if (leidas[m] < 0 || leidas[m] >= c) {
                        bien = 0;
                        break;
                    }
                    etiquetas[m] = (int)leidas[m];
                }
                free(leidas);
            }
        }
        if (bien) {
            resultado = nooki_profunda2_armar(e, h, c, w1, b1, w2, b2, w3, b3, xs, etiquetas,
                                              cuantas, capacidad);
        }
        free(w1);
        free(b1);
        free(w2);
        free(b2);
        free(w3);
        free(b3);
        if (resultado == 0) {
            free(xs);
            free(etiquetas);
        }
    }
    fclose(f);
    return resultado;
}

void nooki_ia_profunda2_liberar(long long manejador) {
    nooki_profunda2* r = nooki_profunda2_de(manejador);
    if (r == NULL) {
        return;
    }
    if (r->modelo != 0) {
        nooki_ia_cap_liberar(r->modelo);
    }
    for (int i = 0; i < 6; ++i) {
        nooki_red2_soltar_hoja(r->params[i]);
    }
    free(r->xs);
    free(r->etiquetas);
    free(r);
}

long long nooki_ia_profunda2_a_capas_profunda(long long manejador) {
    nooki_profunda2* r = nooki_profunda2_de(manejador);
    if (r == NULL) {
        return 0;
    }
    const long long totales[6] = {
        (long long)r->entradas * r->ocultas,
        r->ocultas,
        (long long)r->ocultas * r->ocultas,
        r->ocultas,
        (long long)r->ocultas * r->clases,
        r->clases,
    };
    double* valores[6];
    for (int i = 0; i < 6; ++i) {
        valores[i] = (double*)malloc((size_t)totales[i] * sizeof(double));
        if (valores[i] == NULL) {
            for (int j = 0; j < i; ++j) {
                free(valores[j]);
            }
            return 0;
        }
    }
    int bien = 1;
    for (int i = 0; i < 6; ++i) {
        bien = bien && nooki_red2_leer_hoja(r->params[i], valores[i], totales[i]);
    }
    long long modelo = 0;
    if (bien) {
        modelo = nooki_profunda2_modelo(r->entradas, r->ocultas, r->clases, valores[0],
                                        valores[1], valores[2], valores[3], valores[4],
                                        valores[5]);
    }
    for (int i = 0; i < 6; ++i) {
        free(valores[i]);
    }
    return modelo;
}
/* === ENTRENAMIENTO CONFIGURABLE SOBRE CAPAS (v1.60) === */

typedef struct {
    int n;
    nooki_gen_capa** capas;
    long long* pesos;
    long long* sesgos;
} nooki_gen_mapa_capas;

static void nooki_gen_mapa_capas_libre(nooki_gen_mapa_capas* m) {
    free(m->capas);
    free(m->pesos);
    free(m->sesgos);
    m->capas = NULL;
    m->pesos = NULL;
    m->sesgos = NULL;
    m->n = 0;
}

static int nooki_gen_mapa_capas_crear(nooki_gen_red* red, long long modelo,
                                      nooki_gen_mapa_capas* m) {
    memset(m, 0, sizeof(*m));
    m->n = red->n_ocultas + 1;
    m->capas = (nooki_gen_capa**)calloc((size_t)m->n, sizeof(nooki_gen_capa*));
    m->pesos = (long long*)calloc((size_t)m->n, sizeof(long long));
    m->sesgos = (long long*)calloc((size_t)m->n, sizeof(long long));
    if (m->capas == NULL || m->pesos == NULL || m->sesgos == NULL ||
        nooki_ia_cap_parametros_total(modelo) != (long long)(2 * m->n)) {
        nooki_gen_mapa_capas_libre(m);
        return 0;
    }
    for (int l = 0; l < m->n; ++l) {
        m->capas[l] = (l < red->n_ocultas) ? &red->ocultas[l] : &red->salida;
        m->pesos[l] = nooki_ia_cap_parametro(modelo, (long long)(2 * l));
        m->sesgos[l] = nooki_ia_cap_parametro(modelo, (long long)(2 * l + 1));
        if (m->pesos[l] == 0 || m->sesgos[l] == 0) {
            nooki_gen_mapa_capas_libre(m);
            return 0;
        }
    }
    return 1;
}

static long long nooki_gen_capas_perdida(nooki_gen_red* red, long long pred, long long target,
                                         double peso) {
    if (pred == 0 || target == 0) {
        return 0;
    }
    if (red->perdida == NOOKI_GEN_ENTROPIA) {
        const long long logp = nooki_ia_ag_log(pred);
        if (logp == 0) {
            return 0;
        }
        const long long ylogp = nooki_ia_ag_multiplicacion(target, logp);
        if (ylogp == 0) {
            return 0;
        }
        const long long total = nooki_ia_ag_suma_total(ylogp);
        return total == 0 ? 0 : nooki_ia_ag_escalar(total, -peso);
    }
    if (red->perdida == NOOKI_GEN_BINARIA) {
        const long long p1 = nooki_ia_ag_sumar_escalar(pred, 1e-15);
        const long long logp = p1 == 0 ? 0 : nooki_ia_ag_log(p1);
        const long long neg = nooki_ia_ag_escalar(pred, -1.0);
        const long long q1 =
            neg == 0 ? 0 : nooki_ia_ag_sumar_escalar(neg, 1.0 + 1e-15);
        const long long logq = q1 == 0 ? 0 : nooki_ia_ag_log(q1);
        const long long ylogp =
            logp == 0 ? 0 : nooki_ia_ag_multiplicacion(target, logp);
        const long long ny = nooki_ia_ag_escalar(target, -1.0);
        const long long nym1 = ny == 0 ? 0 : nooki_ia_ag_sumar_escalar(ny, 1.0);
        const long long qlog =
            (q1 == 0 || nym1 == 0) ? 0 : nooki_ia_ag_multiplicacion(nym1, logq);
        const long long suma =
            (ylogp == 0 || qlog == 0) ? 0 : nooki_ia_ag_suma(ylogp, qlog);
        const long long total = suma == 0 ? 0 : nooki_ia_ag_suma_total(suma);
        return total == 0 ? 0
                          : nooki_ia_ag_escalar(total, -1.0 / (double)red->salidas);
    }
    const long long diff = nooki_ia_ag_resta(pred, target);
    if (diff == 0) {
        return 0;
    }
    const long long cuadrado = nooki_ia_ag_multiplicacion(diff, diff);
    if (cuadrado == 0) {
        return 0;
    }
    const long long total = nooki_ia_ag_suma_total(cuadrado);
    return total == 0 ? 0 : nooki_ia_ag_escalar(total, 1.0 / (double)red->salidas);
}

static void nooki_gen_capas_actualizar(nooki_gen_red* red, nooki_gen_capa* capa, long long param,
                                       int es_peso, double inv, double b1t, double b2t) {
    const long long grad = nooki_ia_ag_gradiente(param);
    const long long valor = nooki_ia_ag_valor(param);
    nooki_tf* g = nooki_tf_de(grad);
    nooki_tf* v = nooki_tf_de(valor);
    const long long total = es_peso ? (long long)capa->entradas * capa->salidas : capa->salidas;
    if (g == NULL || v == NULL || g->total != total || v->total != total) {
        if (grad != 0) {
            nooki_ia_tf_liberar(grad);
        }
        if (valor != 0) {
            nooki_ia_tf_liberar(valor);
        }
        return;
    }
    if (es_peso) {
        for (long long i = 0; i < total; ++i) {
            const double gradiente = nooki_tf_leer(g, i) * inv + red->l2 * capa->pesos[i];
            nooki_gen_paso_optimizador(red, &capa->pesos[i], &capa->vel_w[i], &capa->m_w[i],
                                       &capa->v_w[i], gradiente, b1t, b2t);
            nooki_tf_escribir(v, i, capa->pesos[i]);
        }
    } else {
        for (long long i = 0; i < total; ++i) {
            const double gradiente = nooki_tf_leer(g, i) * inv;
            nooki_gen_paso_optimizador(red, &capa->sesgos[i], &capa->vel_b[i], &capa->m_b[i],
                                       &capa->v_b[i], gradiente, b1t, b2t);
            nooki_tf_escribir(v, i, capa->sesgos[i]);
        }
    }
    nooki_ia_ag_fijar(param, valor);
    nooki_ia_tf_liberar(grad);
    nooki_ia_tf_liberar(valor);
}

static int nooki_gen_capas_lote(nooki_gen_red* red, const nooki_gen_conjunto* c,
                                const int* indices, int inicio, int fin, long long modelo,
                                const nooki_gen_mapa_capas* mapa) {
    const long long forma_entrada[1] = {c->entradas};
    const long long forma_salida[1] = {c->salidas};
    const long long marca = nooki_ia_ag_marca();
    long long total = 0;
    for (int b = inicio; b < fin; ++b) {
        const int m = indices[b];
        const double* fila_x = c->xs + (size_t)m * (size_t)c->entradas;
        const double* fila_y = c->ys + (size_t)m * (size_t)c->salidas;
        const long long tx = nooki_tf_crear(forma_entrada, 1, 64, 0.0);
        nooki_tf* txv = nooki_tf_de(tx);
        for (int i = 0; i < c->entradas && txv != NULL; ++i) {
            nooki_tf_escribir(txv, i, fila_x[i]);
        }
)nooki"
           R"nooki(        const long long ty = nooki_tf_crear(forma_salida, 1, 64, 0.0);
        nooki_tf* tyv = nooki_tf_de(ty);
        for (int j = 0; j < c->salidas && tyv != NULL; ++j) {
            nooki_tf_escribir(tyv, j, fila_y[j]);
        }
        const long long x = tx != 0 ? nooki_ia_ag_hoja(tx) : 0;
        const long long y = ty != 0 ? nooki_ia_ag_hoja(ty) : 0;
        nooki_ia_tf_liberar(tx);
        nooki_ia_tf_liberar(ty);
        if (x == 0 || y == 0) {
            continue;
        }
        const long long pred = nooki_ia_cap_adelante(modelo, x);
        if (pred == 0) {
            continue;
        }
        double peso = 1.0;
        if (red->hay_pesos_clase && red->perdida == NOOKI_GEN_ENTROPIA) {
            int clase = 0;
            for (int j = 1; j < c->salidas; ++j) {
                if (fila_y[j] > fila_y[clase]) {
                    clase = j;
                }
            }
            peso = red->pesos_clase[clase];
        }
        const long long perdida = nooki_gen_capas_perdida(red, pred, y, peso);
        if (perdida == 0) {
            continue;
        }
        if (total == 0) {
            total = perdida;
        } else {
            total = nooki_ia_ag_suma(total, perdida);
        }
    }
    if (total != 0) {
        nooki_ia_ag_atras(total);
        const int en_lote = fin - inicio;
        const double inv = en_lote > 0 ? 1.0 / (double)en_lote : 1.0;
        const long long paso = red->paso + 1;
        const double b1t = red->optimizador == NOOKI_GEN_ADAM ? nooki_gen_potencia(0.9, paso) : 1.0;
        const double b2t =
            red->optimizador == NOOKI_GEN_ADAM ? nooki_gen_potencia(0.999, paso) : 1.0;
        for (int l = 0; l < mapa->n; ++l) {
            nooki_gen_capas_actualizar(red, mapa->capas[l], mapa->pesos[l], 1, inv, b1t, b2t);
            nooki_gen_capas_actualizar(red, mapa->capas[l], mapa->sesgos[l], 0, inv, b1t, b2t);
        }
        red->paso += 1;
    }
    nooki_ia_ag_soltar_hasta(marca);
    return 1;
}

long long nooki_ia_gen_entrenar_conjunto_capas(long long manejador, long long conjunto,
                                                      long long vueltas) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    nooki_gen_conjunto* c = nooki_gen_conj_de(conjunto);
    if (red == NULL || c == NULL || vueltas < 0) {
        return -1;
    }
    if (!nooki_gen_finalizar(red) || !nooki_gen_config_valida(red) ||
        !nooki_gen_conjunto_compatible(red, c)) {
        return -1;
    }
    if (vueltas == 0) {
        return 0;
    }
    nooki_gen_capas_cache_libre(red);
    const long long modelo = nooki_ia_red_a_capas(manejador);
    if (modelo == 0) {
        return -1;
    }
    nooki_ia_cap_modo(modelo, 1);
    nooki_gen_mapa_capas mapa;
    if (!nooki_gen_mapa_capas_crear(red, modelo, &mapa)) {
        nooki_ia_cap_liberar(modelo);
        return -1;
    }
    int* indices = (int*)malloc((size_t)c->cuantas * sizeof(int));
    if (indices == NULL) {
        nooki_gen_mapa_capas_libre(&mapa);
        nooki_ia_cap_liberar(modelo);
        return -1;
    }
    long long hechas = 0;
    for (long long v = 0; v < vueltas; ++v) {
        for (int i = 0; i < c->cuantas; ++i) {
            indices[i] = i;
        }
        for (int i = c->cuantas - 1; i > 0; --i) {
            const unsigned int r = nooki_gen_azar_entero(&red->rng_entrenamiento);
            const int j = (int)(r % (unsigned int)(i + 1));
            const int tmp = indices[i];
            indices[i] = indices[j];
            indices[j] = tmp;
        }
        int lote = red->lote;
        if (lote < 1) {
            lote = 1;
        }
        if (lote > c->cuantas) {
            lote = c->cuantas;
        }
        for (int inicio = 0; inicio < c->cuantas; inicio += lote) {
            const int fin = inicio + lote <= c->cuantas ? inicio + lote : c->cuantas;
            nooki_gen_capas_lote(red, c, indices, inicio, fin, modelo, &mapa);
        }
        hechas += 1;
    }
    free(indices);
    nooki_gen_mapa_capas_libre(&mapa);
    nooki_ia_cap_liberar(modelo);
    nooki_gen_capas_cache_libre(red);
    return hechas;
}

long long nooki_ia_gen_entrenar_validando_capas(long long manejador, long long conjunto,
                                                       long long validacion, long long vueltas) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    nooki_gen_conjunto* c = nooki_gen_conj_de(conjunto);
    nooki_gen_conjunto* val = nooki_gen_conj_de(validacion);
    if (red == NULL || c == NULL || vueltas < 0) {
        return -1;
    }
    if (!nooki_gen_finalizar(red) || !nooki_gen_config_valida(red) ||
        !nooki_gen_conjunto_compatible(red, c)) {
        return -1;
    }
    if (val != NULL && !nooki_gen_conjunto_compatible(red, val)) {
        return -1;
    }
    if (red->paciencia <= 0 || val == NULL) {
        return nooki_ia_gen_entrenar_conjunto_capas(manejador, conjunto, vueltas);
    }
    nooki_gen_capas_cache_libre(red);
    const long long modelo = nooki_ia_red_a_capas(manejador);
    if (modelo == 0) {
        return -1;
    }
    nooki_ia_cap_modo(modelo, 1);
    nooki_gen_mapa_capas mapa;
    if (!nooki_gen_mapa_capas_crear(red, modelo, &mapa)) {
        nooki_ia_cap_liberar(modelo);
        return -1;
    }
    nooki_gen_lienzo L;
    if (!nooki_gen_lienzo_crear(red, &L)) {
        nooki_gen_mapa_capas_libre(&mapa);
        nooki_ia_cap_liberar(modelo);
        return -1;
    }
    int* indices = (int*)malloc((size_t)c->cuantas * sizeof(int));
    const long long cuantos = nooki_gen_cuantos_pesos(red);
    double* mejor = (double*)malloc((size_t)cuantos * sizeof(double));
    if (indices == NULL || mejor == NULL) {
        free(indices);
        free(mejor);
        nooki_gen_lienzo_libre(&L);
        nooki_gen_mapa_capas_libre(&mapa);
        nooki_ia_cap_liberar(modelo);
        return -1;
    }
    long long hechas = 0;
    double mejor_perdida = 0.0;
    int sin_mejora = 0;
    int hay_mejor = 0;
    for (long long v = 0; v < vueltas; ++v) {
        for (int i = 0; i < c->cuantas; ++i) {
            indices[i] = i;
        }
        for (int i = c->cuantas - 1; i > 0; --i) {
            const unsigned int r = nooki_gen_azar_entero(&red->rng_entrenamiento);
            const int j = (int)(r % (unsigned int)(i + 1));
            const int tmp = indices[i];
            indices[i] = indices[j];
            indices[j] = tmp;
        }
        int lote = red->lote;
        if (lote < 1) {
            lote = 1;
        }
        if (lote > c->cuantas) {
            lote = c->cuantas;
        }
        for (int inicio = 0; inicio < c->cuantas; inicio += lote) {
            const int fin = inicio + lote <= c->cuantas ? inicio + lote : c->cuantas;
            nooki_gen_capas_lote(red, c, indices, inicio, fin, modelo, &mapa);
        }
        hechas += 1;
        nooki_ia_cap_modo(modelo, 0);
        const double perdida = nooki_gen_capas_perdida_val(red, val, modelo);
        nooki_ia_cap_modo(modelo, 1);
        if (!hay_mejor || perdida < mejor_perdida - red->mejora) {
            mejor_perdida = perdida;
            nooki_gen_copiar_pesos(red, mejor);
            hay_mejor = 1;
            sin_mejora = 0;
        } else {
            sin_mejora += 1;
            if (sin_mejora >= red->paciencia) {
                nooki_gen_restaurar_pesos(red, mejor);
                break;
            }
        }
    }
    if (hay_mejor) {
        nooki_gen_restaurar_pesos(red, mejor);
    }
    free(indices);
    free(mejor);
    nooki_gen_lienzo_libre(&L);
    nooki_gen_mapa_capas_libre(&mapa);
    nooki_ia_cap_liberar(modelo);
    nooki_gen_capas_cache_libre(red);
    return hechas;
}

/* === CACHE DE INFERENCIA CONFIGURABLE (v1.61) === */
void nooki_gen_capas_cache_libre(nooki_gen_red* red) {
    if (red != NULL && red->modelo_capas != 0) {
        nooki_ia_cap_liberar(red->modelo_capas);
        red->modelo_capas = 0;
    }
}

long long nooki_ia_gen_inferir_capas(long long manejador, const double* x, double* p) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL || x == NULL || p == NULL || !nooki_gen_finalizar(red) ||
        !nooki_gen_config_valida(red)) {
        return 0;
    }
    if (red->modelo_capas == 0) {
        red->modelo_capas = nooki_ia_red_a_capas(manejador);
        if (red->modelo_capas == 0) {
            return 0;
        }
        nooki_ia_cap_modo(red->modelo_capas, 0);
    }
    const long long forma[1] = {red->entradas};
    const long long marca = nooki_ia_ag_marca();
    const long long tx = nooki_tf_crear(forma, 1, 64, 0.0);
    nooki_tf* tv = nooki_tf_de(tx);
    int bien = 0;
    if (tv != NULL) {
        for (int i = 0; i < red->entradas; ++i) {
            nooki_tf_escribir(tv, i, x[i]);
        }
        const long long hoja = nooki_ia_ag_hoja(tx);
        if (hoja != 0) {
            const long long salida = nooki_ia_cap_adelante(red->modelo_capas, hoja);
            if (salida != 0) {
                const long long valor = nooki_ia_ag_valor(salida);
                nooki_tf* v = nooki_tf_de(valor);
                if (v != NULL && v->total == (long long)red->salidas) {
                    for (int j = 0; j < red->salidas; ++j) {
                        p[j] = nooki_tf_leer(v, j);
                    }
                    bien = 1;
                }
                if (valor != 0) {
                    nooki_ia_tf_liberar(valor);
                }
            }
        }
    }
    if (tx != 0) {
        nooki_ia_tf_liberar(tx);
    }
    nooki_ia_ag_soltar_hasta(marca);
    return bien;
}

static void nooki_gen_capas_sincronizar(nooki_gen_red* red, const nooki_gen_mapa_capas* mapa) {
    for (int l = 0; l < mapa->n; ++l) {
        nooki_gen_capa* c = mapa->capas[l];
        const long long totalw = (long long)c->entradas * c->salidas;
        long long valor = nooki_ia_ag_valor(mapa->pesos[l]);
        nooki_tf* v = nooki_tf_de(valor);
        if (v != NULL && v->total == totalw) {
)nooki"
           R"nooki(            for (long long i = 0; i < totalw; ++i) {
                nooki_tf_escribir(v, i, c->pesos[i]);
            }
            nooki_ia_ag_fijar(mapa->pesos[l], valor);
        }
        if (valor != 0) {
            nooki_ia_tf_liberar(valor);
        }
        valor = nooki_ia_ag_valor(mapa->sesgos[l]);
        v = nooki_tf_de(valor);
        if (v != NULL && v->total == c->salidas) {
            for (int j = 0; j < c->salidas; ++j) {
                nooki_tf_escribir(v, j, c->sesgos[j]);
            }
            nooki_ia_ag_fijar(mapa->sesgos[l], valor);
        }
        if (valor != 0) {
            nooki_ia_tf_liberar(valor);
        }
    }
}

long long nooki_ia_gen_entrenar_privado_capas(long long manejador, long long conjunto,
                                               long long vueltas, double recorte, double ruido) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    nooki_gen_conjunto* c = nooki_gen_conj_de(conjunto);
    if (red == NULL || c == NULL || vueltas < 0 || recorte <= 0.0 || ruido < 0.0) {
        return -1;
    }
    if (!nooki_gen_finalizar(red) || !nooki_gen_config_valida(red) ||
        !nooki_gen_conjunto_compatible(red, c)) {
        return -1;
    }
    if (vueltas == 0) {
        return 0;
    }
    nooki_gen_capas_cache_libre(red);
    const long long modelo = nooki_ia_red_a_capas(manejador);
    if (modelo == 0) {
        return -1;
    }
    nooki_ia_cap_modo(modelo, 1);
    nooki_gen_mapa_capas mapa;
    if (!nooki_gen_mapa_capas_crear(red, modelo, &mapa)) {
        nooki_ia_cap_liberar(modelo);
        return -1;
    }
    nooki_gen_lienzo L;
    nooki_gen_lienzo S;
    if (!nooki_gen_lienzo_crear(red, &L)) {
        nooki_gen_mapa_capas_libre(&mapa);
        nooki_ia_cap_liberar(modelo);
        return -1;
    }
    if (!nooki_gen_lienzo_crear(red, &S)) {
        nooki_gen_lienzo_libre(&L);
        nooki_gen_mapa_capas_libre(&mapa);
        nooki_ia_cap_liberar(modelo);
        return -1;
    }
    int* indices = (int*)malloc((size_t)c->cuantas * sizeof(int));
    if (indices == NULL) {
        nooki_gen_lienzo_libre(&S);
        nooki_gen_lienzo_libre(&L);
        nooki_gen_mapa_capas_libre(&mapa);
        nooki_ia_cap_liberar(modelo);
        return -1;
    }
    const long long forma_entrada[1] = {c->entradas};
    const long long forma_salida[1] = {c->salidas};
    long long hechas = 0;
    for (long long vuelta = 0; vuelta < vueltas; ++vuelta) {
        for (int i = 0; i < c->cuantas; ++i) {
            indices[i] = i;
        }
        for (int i = c->cuantas - 1; i > 0; --i) {
            const unsigned int r = nooki_gen_azar_entero(&red->rng_entrenamiento);
            const int j = (int)(r % (unsigned int)(i + 1));
            const int tmp = indices[i];
            indices[i] = indices[j];
            indices[j] = tmp;
        }
        int lote = red->lote;
        if (lote < 1) {
            lote = 1;
        }
        if (lote > c->cuantas) {
            lote = c->cuantas;
        }
        for (int inicio = 0; inicio < c->cuantas; inicio += lote) {
            const int fin = inicio + lote <= c->cuantas ? inicio + lote : c->cuantas;
            nooki_gen_lienzo_cero(&L);
            for (int b = inicio; b < fin; ++b) {
                const int m = indices[b];
                const double* fila_x = c->xs + (size_t)m * (size_t)c->entradas;
                const double* fila_y = c->ys + (size_t)m * (size_t)c->salidas;
                double peso = 1.0;
                if (red->hay_pesos_clase && red->perdida == NOOKI_GEN_ENTROPIA) {
                    int clase = 0;
                    for (int j = 1; j < c->salidas; ++j) {
                        if (fila_y[j] > fila_y[clase]) {
                            clase = j;
                        }
                    }
                    peso = red->pesos_clase[clase];
                }
                nooki_gen_lienzo_cero(&S);
                const long long marca = nooki_ia_ag_marca();
                const long long tx = nooki_tf_crear(forma_entrada, 1, 64, 0.0);
                nooki_tf* txv = nooki_tf_de(tx);
                for (int i = 0; i < c->entradas && txv != NULL; ++i) {
                    nooki_tf_escribir(txv, i, fila_x[i]);
                }
                const long long ty = nooki_tf_crear(forma_salida, 1, 64, 0.0);
                nooki_tf* tyv = nooki_tf_de(ty);
                for (int j = 0; j < c->salidas && tyv != NULL; ++j) {
                    nooki_tf_escribir(tyv, j, fila_y[j]);
                }
                const long long x = tx != 0 ? nooki_ia_ag_hoja(tx) : 0;
                const long long y = ty != 0 ? nooki_ia_ag_hoja(ty) : 0;
                nooki_ia_tf_liberar(tx);
                nooki_ia_tf_liberar(ty);
                if (x != 0 && y != 0) {
                    const long long pred = nooki_ia_cap_adelante(modelo, x);
                    const long long perdida =
                        pred != 0 ? nooki_gen_capas_perdida(red, pred, y, peso) : 0;
                    if (perdida != 0) {
                        nooki_ia_ag_atras(perdida);
                        for (int l = 0; l < mapa.n; ++l) {
                            nooki_gen_capa* c_old = mapa.capas[l];
                            const long long totalw =
                                (long long)c_old->entradas * c_old->salidas;
                            long long grad = nooki_ia_ag_gradiente(mapa.pesos[l]);
                            nooki_tf* g = nooki_tf_de(grad);
                            if (g != NULL && g->total == totalw) {
                                for (long long k = 0; k < totalw; ++k) {
                                    S.gw[l + 1][k] = nooki_tf_leer(g, k);
                                }
                            }
                            if (grad != 0) {
                                nooki_ia_tf_liberar(grad);
                            }
                            grad = nooki_ia_ag_gradiente(mapa.sesgos[l]);
                            g = nooki_tf_de(grad);
                            if (g != NULL && g->total == c_old->salidas) {
                                for (int j = 0; j < c_old->salidas; ++j) {
                                    S.gb[l + 1][j] = nooki_tf_leer(g, j);
                                }
                            }
                            if (grad != 0) {
                                nooki_ia_tf_liberar(grad);
                            }
                        }
                        nooki_gen_acumular_recortado(&L, &S, recorte);
                    }
                }
                nooki_ia_ag_soltar_hasta(marca);
            }
            nooki_gen_aplicar_ruido(red, &L, recorte * ruido);
            nooki_gen_aplicar(red, &L, fin - inicio);
            nooki_gen_capas_sincronizar(red, &mapa);
        }
        hechas += 1;
    }
    free(indices);
    nooki_gen_lienzo_libre(&S);
    nooki_gen_lienzo_libre(&L);
    nooki_gen_mapa_capas_libre(&mapa);
    nooki_ia_cap_liberar(modelo);
    nooki_gen_capas_cache_libre(red);
    return hechas;
}

long long nooki_ia_gen_entrenar_privado_muestreo(long long manejador,
                                               long long conjunto, long long pasos,
                                               long long lote, double recorte, double ruido) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    nooki_gen_conjunto* c = nooki_gen_conj_de(conjunto);
    if (red == NULL || c == NULL || pasos < 0 || lote < 1 || recorte <= 0.0 ||
        ruido < 0.0) {
        return -1;
    }
    if (!nooki_gen_finalizar(red) || !nooki_gen_config_valida(red) ||
        !nooki_gen_conjunto_compatible(red, c)) {
        return -1;
    }
    if (lote > c->cuantas) {
        return -1;
    }
    if (pasos == 0) {
        return 0;
    }
    nooki_gen_capas_cache_libre(red);
    const long long modelo = nooki_ia_red_a_capas(manejador);
    if (modelo == 0) {
        return -1;
    }
    nooki_ia_cap_modo(modelo, 1);
    nooki_gen_mapa_capas mapa;
    if (!nooki_gen_mapa_capas_crear(red, modelo, &mapa)) {
        nooki_ia_cap_liberar(modelo);
        return -1;
    }
    nooki_gen_lienzo L;
    nooki_gen_lienzo S;
    if (!nooki_gen_lienzo_crear(red, &L)) {
        nooki_gen_mapa_capas_libre(&mapa);
        nooki_ia_cap_liberar(modelo);
        return -1;
    }
    if (!nooki_gen_lienzo_crear(red, &S)) {
        nooki_gen_lienzo_libre(&L);
        nooki_gen_mapa_capas_libre(&mapa);
        nooki_ia_cap_liberar(modelo);
        return -1;
    }
    int* indices = (int*)malloc((size_t)c->cuantas * sizeof(int));
    if (indices == NULL) {
        nooki_gen_lienzo_libre(&S);
        nooki_gen_lienzo_libre(&L);
        nooki_gen_mapa_capas_libre(&mapa);
        nooki_ia_cap_liberar(modelo);
        return -1;
    }
    const long long forma_entrada[1] = {c->entradas};
    const long long forma_salida[1] = {c->salidas};
    long long hechas = 0;
    const int lot = (int)lote;
    for (long long paso = 0; paso < pasos; ++paso) {
        for (int i = 0; i < c->cuantas; ++i) {
            indices[i] = i;
        }
        for (int i = c->cuantas - 1; i > 0; --i) {
            const unsigned int r = nooki_gen_azar_entero(&red->rng_entrenamiento);
            const int j = (int)(r % (unsigned int)(i + 1));
            const int tmp = indices[i];
            indices[i] = indices[j];
            indices[j] = tmp;
        }
        nooki_gen_lienzo_cero(&L);
        for (int b = 0; b < lot; ++b) {
                const int m = indices[b];
                const double* fila_x = c->xs + (size_t)m * (size_t)c->entradas;
                const double* fila_y = c->ys + (size_t)m * (size_t)c->salidas;
                double peso = 1.0;
                if (red->hay_pesos_clase && red->perdida == NOOKI_GEN_ENTROPIA) {
                    int clase = 0;
                    for (int j = 1; j < c->salidas; ++j) {
                        if (fila_y[j] > fila_y[clase]) {
                            clase = j;
)nooki"
           R"nooki(                        }
                    }
                    peso = red->pesos_clase[clase];
                }
                nooki_gen_lienzo_cero(&S);
                const long long marca = nooki_ia_ag_marca();
                const long long tx = nooki_tf_crear(forma_entrada, 1, 64, 0.0);
                nooki_tf* txv = nooki_tf_de(tx);
                for (int i = 0; i < c->entradas && txv != NULL; ++i) {
                    nooki_tf_escribir(txv, i, fila_x[i]);
                }
                const long long ty = nooki_tf_crear(forma_salida, 1, 64, 0.0);
                nooki_tf* tyv = nooki_tf_de(ty);
                for (int j = 0; j < c->salidas && tyv != NULL; ++j) {
                    nooki_tf_escribir(tyv, j, fila_y[j]);
                }
                const long long x = tx != 0 ? nooki_ia_ag_hoja(tx) : 0;
                const long long y = ty != 0 ? nooki_ia_ag_hoja(ty) : 0;
                nooki_ia_tf_liberar(tx);
                nooki_ia_tf_liberar(ty);
                if (x != 0 && y != 0) {
                    const long long pred = nooki_ia_cap_adelante(modelo, x);
                    const long long perdida =
                        pred != 0 ? nooki_gen_capas_perdida(red, pred, y, peso) : 0;
                    if (perdida != 0) {
                        nooki_ia_ag_atras(perdida);
                        for (int l = 0; l < mapa.n; ++l) {
                            nooki_gen_capa* c_old = mapa.capas[l];
                            const long long totalw =
                                (long long)c_old->entradas * c_old->salidas;
                            long long grad = nooki_ia_ag_gradiente(mapa.pesos[l]);
                            nooki_tf* g = nooki_tf_de(grad);
                            if (g != NULL && g->total == totalw) {
                                for (long long k = 0; k < totalw; ++k) {
                                    S.gw[l + 1][k] = nooki_tf_leer(g, k);
                                }
                            }
                            if (grad != 0) {
                                nooki_ia_tf_liberar(grad);
                            }
                            grad = nooki_ia_ag_gradiente(mapa.sesgos[l]);
                            g = nooki_tf_de(grad);
                            if (g != NULL && g->total == c_old->salidas) {
                                for (int j = 0; j < c_old->salidas; ++j) {
                                    S.gb[l + 1][j] = nooki_tf_leer(g, j);
                                }
                            }
                            if (grad != 0) {
                                nooki_ia_tf_liberar(grad);
                            }
                        }
                        nooki_gen_acumular_recortado(&L, &S, recorte);
                    }
                }
                nooki_ia_ag_soltar_hasta(marca);
        }
        nooki_gen_aplicar_ruido(red, &L, recorte * ruido);
        nooki_gen_aplicar(red, &L, lot);
        nooki_gen_capas_sincronizar(red, &mapa);
        hechas += 1;
    }
    free(indices);
    nooki_gen_lienzo_libre(&S);
    nooki_gen_lienzo_libre(&L);
    nooki_gen_mapa_capas_libre(&mapa);
    nooki_ia_cap_liberar(modelo);
    nooki_gen_capas_cache_libre(red);
    return hechas;
}

double nooki_gen_capas_perdida_val(nooki_gen_red* red, const nooki_gen_conjunto* c,
                                   long long modelo) {
    if (red == NULL || c == NULL || modelo == 0) {
        return -1.0;
    }
    const long long forma[1] = {c->entradas};
    double total = 0.0;
    for (int m = 0; m < c->cuantas; ++m) {
        const double* x = c->xs + (size_t)m * (size_t)c->entradas;
        const double* y = c->ys + (size_t)m * (size_t)c->salidas;
        const long long marca = nooki_ia_ag_marca();
        const long long tx = nooki_tf_crear(forma, 1, 64, 0.0);
        nooki_tf* tv = nooki_tf_de(tx);
        for (int i = 0; i < c->entradas && tv != NULL; ++i) {
            nooki_tf_escribir(tv, i, x[i]);
        }
        const long long hoja = tx != 0 ? nooki_ia_ag_hoja(tx) : 0;
        if (tx != 0) {
            nooki_ia_tf_liberar(tx);
        }
        if (hoja != 0) {
            const long long salida = nooki_ia_cap_adelante(modelo, hoja);
            if (salida != 0) {
                const long long valor = nooki_ia_ag_valor(salida);
                nooki_tf* v = nooki_tf_de(valor);
                if (v != NULL && v->total == (long long)red->salidas) {
                    if (red->perdida == NOOKI_GEN_ENTROPIA) {
                        for (int j = 0; j < red->salidas; ++j) {
                            double p = nooki_tf_leer(v, j);
                            if (p < 1e-15) {
                                p = 1e-15;
                            }
                            if (y[j] > 0.0) {
                                total -= y[j] * nooki_gen_log(p);
                            }
                        }
                    } else if (red->perdida == NOOKI_GEN_BINARIA) {
                        double perdida = 0.0;
                        for (int j = 0; j < red->salidas; ++j) {
                            double p = nooki_tf_leer(v, j);
                            if (p < 1e-15) {
                                p = 1e-15;
                            }
                            if (p > 1.0 - 1e-15) {
                                p = 1.0 - 1e-15;
                            }
                            perdida -= y[j] * nooki_gen_log(p) +
                                       (1.0 - y[j]) * nooki_gen_log(1.0 - p);
                        }
                        total += perdida / (double)red->salidas;
                    } else {
                        double perdida = 0.0;
                        for (int j = 0; j < red->salidas; ++j) {
                            const double d = nooki_tf_leer(v, j) - y[j];
                            perdida += d * d;
                        }
                        total += perdida / (double)red->salidas;
                    }
                }
                if (valor != 0) {
                    nooki_ia_tf_liberar(valor);
                }
            }
        }
        nooki_ia_ag_soltar_hasta(marca);
    }
    return c->cuantas > 0 ? total / (double)c->cuantas : 0.0;
}

/* === UTILIDADES CONFIGURABLES SOBRE CAPAS (v1.63) === */
long long nooki_gen_capas_cache_build(nooki_gen_red* red) {
    if (red == NULL) {
        return 0;
    }
    if (red->modelo_capas == 0) {
        red->modelo_capas = nooki_ia_red_a_capas((long long)(intptr_t)red);
        if (red->modelo_capas != 0) {
            nooki_ia_cap_modo(red->modelo_capas, 0);
        }
    }
    return red->modelo_capas;
}

int nooki_gen_capas_sincronizar_red(nooki_gen_red* red) {
    const long long modelo = nooki_gen_capas_cache_build(red);
    if (modelo == 0) {
        return 0;
    }
    nooki_gen_mapa_capas mapa;
    if (!nooki_gen_mapa_capas_crear(red, modelo, &mapa)) {
        return 0;
    }
    nooki_gen_capas_sincronizar(red, &mapa);
    nooki_gen_mapa_capas_libre(&mapa);
    return 1;
}

long long nooki_ia_gen_int8_crear_capas(long long manejador) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    if (red == NULL || !nooki_gen_finalizar(red) || !nooki_gen_config_valida(red)) {
        return 0;
    }
    const long long modelo = nooki_gen_capas_cache_build(red);
    if (modelo == 0) {
        return 0;
    }
    nooki_gen_mapa_capas mapa;
    if (!nooki_gen_mapa_capas_crear(red, modelo, &mapa)) {
        return 0;
    }
    nooki_gen_int8* m = (nooki_gen_int8*)calloc(1, sizeof(nooki_gen_int8));
    if (m == NULL) {
        nooki_gen_mapa_capas_libre(&mapa);
        return 0;
    }
    m->entradas = red->entradas;
    m->salidas = red->salidas;
    m->n_capas = red->n_ocultas + 1;
    m->perdida = red->perdida;
    m->anchos = (int*)calloc((size_t)m->n_capas + 1, sizeof(int));
    m->activaciones = (int*)calloc((size_t)m->n_capas, sizeof(int));
    m->pesos = (signed char**)calloc((size_t)m->n_capas, sizeof(signed char*));
    m->escalas = (double*)calloc((size_t)m->n_capas, sizeof(double));
    m->sesgos = (float**)calloc((size_t)m->n_capas, sizeof(float*));
    if (m->anchos == NULL || m->activaciones == NULL || m->pesos == NULL ||
        m->escalas == NULL || m->sesgos == NULL) {
        nooki_gen_int8_libre_interna(m);
        nooki_gen_mapa_capas_libre(&mapa);
        return 0;
    }
    m->anchos[0] = red->entradas;
    int bien = 1;
    for (int l = 0; l < mapa.n && bien; ++l) {
        nooki_gen_capa* c = mapa.capas[l];
        const int entradas = c->entradas;
        const int salidas = c->salidas;
        const long long total = (long long)entradas * salidas;
        m->anchos[l + 1] = salidas;
        m->activaciones[l] = (l < red->n_ocultas) ? c->activacion : red->activacion_salida;
        const long long wv = nooki_ia_ag_valor(mapa.pesos[l]);
        const long long bv = nooki_ia_ag_valor(mapa.sesgos[l]);
        nooki_tf* wt = nooki_tf_de(wv);
        nooki_tf* bt = nooki_tf_de(bv);
        if (wt == NULL || bt == NULL || wt->total != total || bt->total != salidas) {
            bien = 0;
        }
        if (bien) {
            double maximo = 0.0;
            for (long long i = 0; i < total; ++i) {
                const double v = nooki_tf_leer(wt, i);
                const double a = v < 0.0 ? 0.0 - v : v;
                if (a > maximo) {
                    maximo = a;
                }
            }
            const double escala = maximo > 0.0 ? maximo / 127.0 : 1.0;
            signed char* q = (signed char*)malloc(total == 0 ? 1 : (size_t)total);
            float* b = (float*)malloc((size_t)salidas * sizeof(float));
            if (q == NULL || b == NULL) {
                free(q);
                free(b);
                bien = 0;
            } else {
                for (long long i = 0; i < total; ++i) {
                    const double v = nooki_tf_leer(wt, i) / escala;
)nooki"
           R"nooki(                    int r = (int)(v >= 0.0 ? v + 0.5 : v - 0.5);
                    if (r > 127) {
                        r = 127;
                    }
                    if (r < -127) {
                        r = -127;
                    }
                    q[i] = (signed char)r;
                }
                for (int j = 0; j < salidas; ++j) {
                    b[j] = (float)nooki_tf_leer(bt, j);
                }
                m->pesos[l] = q;
                m->escalas[l] = escala;
                m->sesgos[l] = b;
            }
        }
        if (wv != 0) {
            nooki_ia_tf_liberar(wv);
        }
        if (bv != 0) {
            nooki_ia_tf_liberar(bv);
        }
    }
    nooki_gen_mapa_capas_libre(&mapa);
    if (!bien) {
        nooki_gen_int8_libre_interna(m);
        return 0;
    }
    return (long long)(intptr_t)m;
}

static int nooki_gen_capas_fijar_valores(long long param, const double* datos, long long total) {
    const long long copia = nooki_ia_ag_valor(param);
    nooki_tf* v = nooki_tf_de(copia);
    if (v == NULL || v->total != total) {
        if (copia != 0) {
            nooki_ia_tf_liberar(copia);
        }
        return 0;
    }
    for (long long i = 0; i < total; ++i) {
        nooki_tf_escribir(v, i, datos[i]);
    }
    nooki_ia_ag_fijar(param, copia);
    nooki_ia_tf_liberar(copia);
    return 1;
}

double nooki_ia_gen_comprobar_gradiente_capas(long long manejador, long long conjunto) {
    nooki_gen_red* red = nooki_gen_de(manejador);
    nooki_gen_conjunto* c = nooki_gen_conj_de(conjunto);
    if (red == NULL || c == NULL || !nooki_gen_finalizar(red) ||
        !nooki_gen_config_valida(red) || !nooki_gen_conjunto_compatible(red, c) ||
        red->dropout > 0.0) {
        return -1.0;
    }
    const double* x = c->xs;
    const double* y = c->ys;
    double peso = 1.0;
    if (red->hay_pesos_clase && red->perdida == NOOKI_GEN_ENTROPIA) {
        int clase = 0;
        for (int j = 1; j < c->salidas; ++j) {
            if (y[j] > y[clase]) {
                clase = j;
            }
        }
        peso = red->pesos_clase[clase];
    }
    const long long modelo = nooki_gen_capas_cache_build(red);
    if (modelo == 0) {
        return -1.0;
    }
    nooki_ia_cap_modo(modelo, 0);
    nooki_gen_mapa_capas mapa;
    if (!nooki_gen_mapa_capas_crear(red, modelo, &mapa)) {
        return -1.0;
    }
    const long long forma_entrada[1] = {red->entradas};
    const long long forma_salida[1] = {red->salidas};
    const long long marca = nooki_ia_ag_marca();
    const long long tx = nooki_tf_crear(forma_entrada, 1, 64, 0.0);
    nooki_tf* txv = nooki_tf_de(tx);
    for (int i = 0; i < red->entradas && txv != NULL; ++i) {
        nooki_tf_escribir(txv, i, x[i]);
    }
    const long long ty = nooki_tf_crear(forma_salida, 1, 64, 0.0);
    nooki_tf* tyv = nooki_tf_de(ty);
    for (int j = 0; j < red->salidas && tyv != NULL; ++j) {
        nooki_tf_escribir(tyv, j, y[j]);
    }
    const long long xh = tx != 0 ? nooki_ia_ag_hoja(tx) : 0;
    const long long yh = ty != 0 ? nooki_ia_ag_hoja(ty) : 0;
    nooki_ia_tf_liberar(tx);
    nooki_ia_tf_liberar(ty);
    double maximo = 0.0;
    int bien = xh != 0 && yh != 0;
    if (bien) {
        const long long pred = nooki_ia_cap_adelante(modelo, xh);
        const long long perdida =
            pred != 0 ? nooki_gen_capas_perdida(red, pred, yh, peso) : 0;
        if (perdida == 0) {
            bien = 0;
        } else {
            nooki_ia_ag_atras(perdida);
        }
    }
    nooki_gen_conjunto tmp;
    memset(&tmp, 0, sizeof(tmp));
    tmp.entradas = red->entradas;
    tmp.salidas = red->salidas;
    tmp.cuantas = 1;
    tmp.capacidad = 1;
    tmp.xs = (double*)x;
    tmp.ys = (double*)y;
    long long revisados = 0;
    const long long tope = 5000;
    const double h = 1e-6;
    for (int l = 0; l < mapa.n && bien; ++l) {
        for (int es_peso = 1; es_peso >= 0 && bien; --es_peso) {
            nooki_gen_capa* capa = mapa.capas[l];
            const long long param = es_peso ? mapa.pesos[l] : mapa.sesgos[l];
            const long long total = es_peso ? (long long)capa->entradas * capa->salidas
                                            : capa->salidas;
            const long long g = nooki_ia_ag_gradiente(param);
            const long long v = nooki_ia_ag_valor(param);
            nooki_tf* gt = nooki_tf_de(g);
            nooki_tf* vt = nooki_tf_de(v);
            if (gt == NULL || vt == NULL || gt->total != total || vt->total != total) {
                bien = 0;
            }
            if (bien) {
                double* analitica = (double*)malloc((size_t)total * sizeof(double));
                double* original = (double*)malloc((size_t)total * sizeof(double));
                double* pert = (double*)malloc((size_t)total * sizeof(double));
                if (analitica == NULL || original == NULL || pert == NULL) {
                    free(analitica);
                    free(original);
                    free(pert);
                    bien = 0;
                } else {
                    for (long long k = 0; k < total; ++k) {
                        analitica[k] = nooki_tf_leer(gt, k);
                        original[k] = nooki_tf_leer(vt, k);
                        pert[k] = original[k];
                    }
                    for (long long k = 0; k < total && revisados < tope; ++k, ++revisados) {
                        pert[k] = original[k] + h;
                        nooki_gen_capas_fijar_valores(param, pert, total);
                        const double mas = nooki_gen_capas_perdida_val(red, &tmp, modelo) * peso;
                        pert[k] = original[k] - h;
                        nooki_gen_capas_fijar_valores(param, pert, total);
                        const double menos = nooki_gen_capas_perdida_val(red, &tmp, modelo) * peso;
                        pert[k] = original[k];
                        const double numerica = (mas - menos) / (2.0 * h);
                        double den = 1.0;
                        if (nooki_gen_absoluto(analitica[k]) > den) {
                            den = nooki_gen_absoluto(analitica[k]);
                        }
                        if (nooki_gen_absoluto(numerica) > den) {
                            den = nooki_gen_absoluto(numerica);
                        }
                        const double error = nooki_gen_absoluto(analitica[k] - numerica) / den;
                        if (error > maximo) {
                            maximo = error;
                        }
                    }
                    nooki_gen_capas_fijar_valores(param, original, total);
                    free(analitica);
                    free(original);
                    free(pert);
                }
            }
            if (g != 0) {
                nooki_ia_tf_liberar(g);
            }
            if (v != 0) {
                nooki_ia_tf_liberar(v);
            }
        }
    }
    nooki_ia_ag_soltar_hasta(marca);
    nooki_gen_mapa_capas_libre(&mapa);
    return bien ? maximo : -1.0;
}

/* === QAT DEL MODELO INT8 (v1.66) === */
long long nooki_ia_gen_int8_entrenar(long long manejador, long long grupo, long long vueltas,
                                     double tasa) {
    nooki_gen_int8* m = nooki_gen_int8_de(manejador);
    nooki_gen_conjunto* c = nooki_gen_conj_de(grupo);
    if (m == NULL || c == NULL || m->n_capas < 1 || c->cuantas <= 0 ||
        c->entradas != m->entradas || c->salidas != m->salidas || vueltas < 0 ||
        tasa <= 0.0 || m->perdida < NOOKI_GEN_ENTROPIA || m->perdida > NOOKI_GEN_MSE) {
        return -1;
    }
    if (vueltas == 0) {
        return 0;
    }
    const int n = m->n_capas;
    double** mw = (double**)calloc((size_t)n, sizeof(double*));
    double** mb = (double**)calloc((size_t)n, sizeof(double*));
    if (mw == NULL || mb == NULL) {
        free(mw);
        free(mb);
        return -1;
    }
    int bien = 1;
    long long max_total = 0;
    for (int l = 0; l < n && bien; ++l) {
        const long long total = (long long)m->anchos[l] * m->anchos[l + 1];
        if (total <= 0 || total > 200000000) {
            bien = 0;
            break;
        }
        if (total > max_total) {
            max_total = total;
        }
        mw[l] = (double*)malloc((size_t)total * sizeof(double));
        mb[l] = (double*)malloc((size_t)m->anchos[l + 1] * sizeof(double));
        if (mw[l] == NULL || mb[l] == NULL) {
            bien = 0;
            break;
        }
        for (long long k = 0; k < total; ++k) {
            mw[l][k] = (double)m->pesos[l][k] * m->escalas[l];
        }
        for (int j = 0; j < m->anchos[l + 1]; ++j) {
            mb[l][j] = (double)m->sesgos[l][j];
        }
    }
    double* fake = bien ? (double*)malloc((size_t)max_total * sizeof(double)) : NULL;
    if (bien && fake == NULL) {
        bien = 0;
    }
    long long modelo = 0;
    long long* params = NULL;
    long long nparams = 0;
    if (bien) {
        modelo = nooki_ia_cap_secuencial();
        if (modelo == 0) {
            bien = 0;
        }
    }
    for (int l = 0; l < n && bien; ++l) {
        bien = nooki_mig_agregar_densa(modelo, m->anchos[l], m->anchos[l + 1], mw[l],
                                        mb[l], (long long)l + 1) &&
               nooki_mig_agregar_activacion(modelo, m->activaciones[l]);
    }
    if (bien) {
        nparams = nooki_ia_cap_parametros_total(modelo);
        if (nparams != (long long)n * 2) {
            bien = 0;
        } else {
            params = (long long*)malloc((size_t)nparams * sizeof(long long));
            if (params == NULL) {
                bien = 0;
            } else {
                for (long long i = 0; i < nparams; ++i) {
                    params[i] = nooki_ia_cap_parametro(modelo, i);
                }
            }
        }
    }
    if (bien) {
        nooki_ia_cap_modo(modelo, 0);
    }
    nooki_gen_red cfg;
    memset(&cfg, 0, sizeof(cfg));
)nooki"
           R"nooki(    cfg.entradas = m->entradas;
    cfg.salidas = m->salidas;
    cfg.perdida = m->perdida;
    const long long forma_entrada[1] = {m->entradas};
    const long long forma_salida[1] = {m->salidas};
    long long hechas = 0;
    for (long long vuelta = 0; vuelta < vueltas && bien; ++vuelta) {
        for (int muestra = 0; muestra < c->cuantas && bien; ++muestra) {
            for (int l = 0; l < n && bien; ++l) {
                const long long total = (long long)m->anchos[l] * m->anchos[l + 1];
                double maximo = 0.0;
                for (long long k = 0; k < total; ++k) {
                    const double v = mw[l][k];
                    const double a = v < 0.0 ? 0.0 - v : v;
                    if (a > maximo) {
                        maximo = a;
                    }
                }
                const double escala = maximo > 0.0 ? maximo / 127.0 : 1.0;
                for (long long k = 0; k < total; ++k) {
                    const double v = mw[l][k] / escala;
                    int r = (int)(v >= 0.0 ? v + 0.5 : v - 0.5);
                    if (r > 127) {
                        r = 127;
                    }
                    if (r < -127) {
                        r = -127;
                    }
                    fake[k] = (double)r * escala;
                }
                bien = nooki_gen_capas_fijar_valores(params[2 * l], fake, total) &&
                       nooki_gen_capas_fijar_valores(params[2 * l + 1], mb[l],
                                                     m->anchos[l + 1]);
            }
            if (!bien) {
                break;
            }
            const double* x = c->xs + (size_t)muestra * (size_t)c->entradas;
            const double* y = c->ys + (size_t)muestra * (size_t)c->salidas;
            const long long marca = nooki_ia_ag_marca();
            const long long tx = nooki_tf_crear(forma_entrada, 1, 64, 0.0);
            nooki_tf* txv = nooki_tf_de(tx);
            for (int i = 0; i < m->entradas && txv != NULL; ++i) {
                nooki_tf_escribir(txv, i, x[i]);
            }
            const long long ty = nooki_tf_crear(forma_salida, 1, 64, 0.0);
            nooki_tf* tyv = nooki_tf_de(ty);
            for (int j = 0; j < m->salidas && tyv != NULL; ++j) {
                nooki_tf_escribir(tyv, j, y[j]);
            }
            const long long xh = tx != 0 ? nooki_ia_ag_hoja(tx) : 0;
            const long long yh = ty != 0 ? nooki_ia_ag_hoja(ty) : 0;
            nooki_ia_tf_liberar(tx);
            nooki_ia_tf_liberar(ty);
            const long long pred = xh != 0 ? nooki_ia_cap_adelante(modelo, xh) : 0;
            const long long perdida =
                pred != 0 && yh != 0 ? nooki_gen_capas_perdida(&cfg, pred, yh, 1.0) : 0;
            if (perdida == 0) {
                bien = 0;
            } else {
                nooki_ia_ag_atras(perdida);
                for (int l = 0; l < n && bien; ++l) {
                    const long long total = (long long)m->anchos[l] * m->anchos[l + 1];
                    long long g = nooki_ia_ag_gradiente(params[2 * l]);
                    nooki_tf* gt = nooki_tf_de(g);
                    if (gt == NULL || gt->total != total) {
                        bien = 0;
                    } else {
                        for (long long k = 0; k < total; ++k) {
                            mw[l][k] -= tasa * nooki_tf_leer(gt, k);
                        }
                    }
                    if (g != 0) {
                        nooki_ia_tf_liberar(g);
                    }
                    if (!bien) {
                        break;
                    }
                    g = nooki_ia_ag_gradiente(params[2 * l + 1]);
                    gt = nooki_tf_de(g);
                    if (gt == NULL || gt->total != m->anchos[l + 1]) {
                        bien = 0;
                    } else {
                        for (int j = 0; j < m->anchos[l + 1]; ++j) {
                            mb[l][j] -= tasa * nooki_tf_leer(gt, j);
                        }
                    }
                    if (g != 0) {
                        nooki_ia_tf_liberar(g);
                    }
                }
            }
            nooki_ia_ag_soltar_hasta(marca);
        }
        if (bien) {
            hechas += 1;
        }
    }
    if (bien) {
        for (int l = 0; l < n; ++l) {
            const long long total = (long long)m->anchos[l] * m->anchos[l + 1];
            double maximo = 0.0;
            for (long long k = 0; k < total; ++k) {
                const double v = mw[l][k];
                const double a = v < 0.0 ? 0.0 - v : v;
                if (a > maximo) {
                    maximo = a;
                }
            }
            const double escala = maximo > 0.0 ? maximo / 127.0 : 1.0;
            for (long long k = 0; k < total; ++k) {
                const double v = mw[l][k] / escala;
                int r = (int)(v >= 0.0 ? v + 0.5 : v - 0.5);
                if (r > 127) {
                    r = 127;
                }
                if (r < -127) {
                    r = -127;
                }
                m->pesos[l][k] = (signed char)r;
            }
            m->escalas[l] = escala;
            for (int j = 0; j < m->anchos[l + 1]; ++j) {
                m->sesgos[l][j] = (float)mb[l][j];
            }
        }
    }
    if (modelo != 0) {
        nooki_ia_cap_liberar(modelo);
    }
    if (params != NULL) {
        for (long long i = 0; i < nparams; ++i) {
            nooki_red2_soltar_hoja(params[i]);
        }
        free(params);
    }
    free(fake);
    for (int l = 0; l < n; ++l) {
        free(mw[l]);
        free(mb[l]);
    }
    free(mw);
    free(mb);
    return bien ? hechas : -1;
}

/* === CONTABILIDAD RDP CON MUESTREO SIN REEMPLAZO (v1.67) === */
static double nooki_priv_neg_inf(void) {
    return -745.0;
}

static double nooki_priv_log1p(double x) {
    if (x <= -1.0) {
        return nooki_priv_neg_inf();
    }
    if (x == 0.0) {
        return 0.0;
    }
    if (x > -1.0e-6 && x < 1.0e-6) {
        double termino = x;
        double suma = x;
        for (int i = 2; i <= 24; ++i) {
            termino *= 0.0 - x;
            suma += termino / (double)i;
        }
        return suma;
    }
    return nooki_gen_log(1.0 + x);
}

static double nooki_priv_expm1(double x) {
    if (x > -1.0e-6 && x < 1.0e-6) {
        double termino = x;
        double suma = x;
        for (int i = 2; i <= 24; ++i) {
            termino *= x / (double)i;
            suma += termino;
        }
        return suma;
    }
    return nooki_tensor_exp(x) - 1.0;
}

static double nooki_priv_log_add(double a, double b) {
    if (a <= nooki_priv_neg_inf()) {
        return b;
    }
    if (b <= nooki_priv_neg_inf()) {
        return a;
    }
    const double alto = a > b ? a : b;
    const double bajo = a > b ? b : a;
    return alto + nooki_priv_log1p(nooki_tensor_exp(bajo - alto));
}

static void nooki_priv_log_sub_sign(double x, double y, int* signo, double* magnitud) {
    if (x > y) {
        *signo = 1;
        *magnitud = x + nooki_priv_log1p(0.0 - nooki_tensor_exp(y - x));
    } else if (x < y) {
        *signo = 0;
        *magnitud = y + nooki_priv_log1p(0.0 - nooki_tensor_exp(x - y));
    } else {
        *signo = 1;
        *magnitud = nooki_priv_neg_inf();
    }
}

static double nooki_priv_log_fact(int n) {
    double suma = 0.0;
    for (int i = 2; i <= n; ++i) {
        suma += nooki_gen_log((double)i);
    }
    return suma;
}

static double nooki_priv_log_comb(int n, int k) {
    if (k < 0 || k > n) {
        return nooki_priv_neg_inf();
    }
    return nooki_priv_log_fact(n) - nooki_priv_log_fact(k) -
           nooki_priv_log_fact(n - k);
}

static double nooki_priv_func(double x, double sigma2) {
    return x / (2.0 * sigma2);
}

static double nooki_priv_cgf(double x, double sigma2) {
    return x * (x + 1.0) / (2.0 * sigma2);
}

static void nooki_priv_forward_diffs(int n, double sigma2, double* deltas) {
    const int largo = n + 3;
    double* vec = (double*)calloc((size_t)largo, sizeof(double));
    int* signos = (int*)malloc((size_t)largo * sizeof(int));
    if (vec == NULL || signos == NULL) {
        free(vec);
        free(signos);
        return;
    }
    for (int i = 0; i < largo; ++i) {
        signos[i] = 1;
    }
    for (int i = 1; i < largo; ++i) {
        vec[i] = nooki_priv_cgf((double)(i - 1), sigma2);
    }
    for (int i = 0; i <= n + 1; ++i) {
        const int ndiff = n + 2 - i;
        for (int j = 0; j < ndiff; ++j) {
            if (signos[j] == signos[j + 1]) {
                int signo = 1;
                double magnitud = nooki_priv_neg_inf();
                nooki_priv_log_sub_sign(vec[j + 1], vec[j], &signo, &magnitud);
                vec[j] = magnitud;
                signos[j] = signo;
                if (!signos[j + 1]) {
                    signos[j] = !signos[j];
                }
            } else {
                vec[j] = nooki_priv_log_add(vec[j], vec[j + 1]);
                signos[j] = signos[j + 1];
            }
        }
        deltas[i] = vec[0];
    }
    free(vec);
    free(signos);
}

static double nooki_priv_rdp_sin_reemplazo(int alpha, double q, double sigma) {
    if (alpha < 2 || q <= 0.0 || q > 1.0 || sigma <= 0.0) {
        return 0.0;
    }
    const double sigma2 = sigma * sigma;
    if (q == 1.0) {
        return (double)alpha / (2.0 * sigma2);
    }
    const double log2 = 0.69314718055994530942;
    const double log4 = 1.38629436111989061884;
    const double func2 = nooki_priv_func(2.0, sigma2);
    const double log_f2m1 = func2 + nooki_gen_log(0.0 - nooki_priv_expm1(0.0 - func2));
    double* deltas = NULL;
    if (alpha > 2) {
        deltas = (double*)malloc((size_t)(alpha + 2) * sizeof(double));
        if (deltas == NULL) {
            return 0.0;
        }
        nooki_priv_forward_diffs(alpha, sigma2, deltas);
    }
    double log_a = 0.0;
)nooki"
           R"nooki(    const double log_q = nooki_gen_log(q);
    for (int i = 2; i <= alpha; ++i) {
        double s = 0.0;
        if (i == 2) {
            const double a = log4 + log_f2m1;
            const double b = func2 + log2;
            s = 2.0 * log_q + nooki_priv_log_comb(alpha, 2) + (a < b ? a : b);
        } else {
            const int lo = 2 * (i / 2) - 1;
            const int hi = 2 * ((i + 1) / 2) - 1;
            s = log4 + 0.5 * (deltas[lo] + deltas[hi]);
            const double limite = log2 + nooki_priv_cgf((double)(i - 1), sigma2);
            if (limite < s) {
                s = limite;
            }
            s += (double)i * log_q + nooki_priv_log_comb(alpha, i);
        }
        log_a = nooki_priv_log_add(log_a, s);
    }
    free(deltas);
    return log_a / (double)(alpha - 1);
}

double nooki_priv_epsilon_dp_muestreo(double ruido, long long pasos, double delta,
                                      double muestra) {
    if (ruido <= 0.0 || pasos < 1 || delta <= 0.0 || delta >= 1.0 ||
        muestra <= 0.0 || muestra > 1.0) {
        return -1.0;
    }
    const double log_delta = nooki_gen_log(1.0 / delta);
    double mejor = 0.0;
    for (int alpha = 2; alpha <= 64; ++alpha) {
        /* Mismo factor conservador que epsilon_dp: 4 * RDP gaussiana estandar. */
        const double rdp = 4.0 * (double)pasos *
                           nooki_priv_rdp_sin_reemplazo(alpha, muestra, ruido);
        const double epsilon = rdp + log_delta / (double)(alpha - 1);
        if (alpha == 2 || epsilon < mejor) {
            mejor = epsilon;
        }
    }
    return mejor;
}

double nooki_priv_ruido_dp_muestreo(double epsilon, long long pasos, double delta,
                                    double muestra) {
    if (epsilon <= 0.0 || pasos < 1 || delta <= 0.0 || delta >= 1.0 ||
        muestra <= 0.0 || muestra > 1.0) {
        return -1.0;
    }
    double bajo = 0.0;
    double alto = 1.0;
    int intentos = 0;
    while (intentos < 80 &&
           nooki_priv_epsilon_dp_muestreo(alto, pasos, delta, muestra) > epsilon) {
        alto *= 2.0;
        ++intentos;
    }
    if (intentos >= 80) {
        return -1.0;
    }
    for (int i = 0; i < 80; ++i) {
        const double medio = 0.5 * (bajo + alto);
        const double valor = nooki_priv_epsilon_dp_muestreo(medio, pasos, delta, muestra);
        if (valor < 0.0 || valor > epsilon) {
            bajo = medio;
        } else {
            alto = medio;
        }
    }
    return alto;
}

/* === IMPORTADOR ONNX A GRAFO DE CAPAS (v1.68) === */
typedef struct {
    const char* nombre;
    int nodo;
} nooki_oni_mapa_nodo;

static int nooki_oni_mapa_indice(const nooki_oni_mapa_nodo* mapa, int n, const char* nombre) {
    if (mapa == NULL || nombre == NULL) {
        return -1;
    }
    for (int i = 0; i < n; ++i) {
        if (mapa[i].nombre != NULL && strcmp(mapa[i].nombre, nombre) == 0) {
            return mapa[i].nodo;
        }
    }
    return -1;
}

static int nooki_oni_mapa_agregar(nooki_oni_mapa_nodo** mapa, int* n, int* cap,
                                  const char* nombre, int nodo) {
    if (!nooki_oni_reservar((void**)mapa, cap, (size_t)*n + 1, sizeof(nooki_oni_mapa_nodo))) {
        return 0;
    }
    (*mapa)[*n].nombre = nombre;
    (*mapa)[*n].nodo = nodo;
    (*n) += 1;
    return 1;
}

static nooki_capa* nooki_oni_grafo_nuevo(int n_entradas, int n_salidas, int capacidad) {
    if (n_entradas < 1 || n_salidas < 1 || capacidad < n_entradas) {
        return NULL;
    }
    nooki_capa* grafo = nooki_cap_nueva(NOOKI_CAP_GRAFO);
    if (grafo == NULL) {
        return NULL;
    }
    grafo->grafo_nodos =
        (nooki_cap_grafo_nodo*)calloc((size_t)capacidad, sizeof(nooki_cap_grafo_nodo));
    grafo->grafo_salidas = (int*)calloc((size_t)n_salidas, sizeof(int));
    if (grafo->grafo_nodos == NULL || grafo->grafo_salidas == NULL) {
        free(grafo->grafo_nodos);
        free(grafo->grafo_salidas);
        free(grafo);
        return NULL;
    }
    grafo->grafo_entradas = n_entradas;
    grafo->grafo_n_salidas = n_salidas;
    grafo->grafo_n_nodos = n_entradas;
    for (int i = 0; i < n_entradas; ++i) {
        grafo->grafo_nodos[i].tipo = NOOKI_CAP_NODO_ENTRADA;
        grafo->grafo_nodos[i].capa = 0;
        grafo->grafo_nodos[i].entrada0 = -1;
        grafo->grafo_nodos[i].entrada1 = -1;
    }
    return grafo;
}

static long long nooki_oni_crear_densa(const double* pesos, const double* sesgos, int entradas,
                                       int salidas) {
    if (pesos == NULL || sesgos == NULL || entradas < 1 || salidas < 1) {
        return 0;
    }
    const long long densa = nooki_ia_cap_densa(entradas, salidas, 1);
    if (densa == 0) {
        return 0;
    }
    const long long forma_peso[2] = {entradas, salidas};
    const long long forma_sesgo[1] = {salidas};
    const int bien = nooki_oni_fijar_hoja(nooki_ia_cap_parametro(densa, 0), pesos, forma_peso,
                                          2) &&
                     nooki_oni_fijar_hoja(nooki_ia_cap_parametro(densa, 1), sesgos,
                                          forma_sesgo, 1);
    if (!bien) {
        nooki_ia_cap_liberar(densa);
        return 0;
    }
    return densa;
}

static long long nooki_oni_hoja_tensor(const nooki_oni_tensor* t) {
    if (t == NULL || t->valores == NULL || t->rango < 1) {
        return 0;
    }
    const long long h = nooki_tf_crear(t->dims, t->rango, 64, 0.0);
    nooki_tf* v = nooki_tf_de(h);
    if (v == NULL) {
        return 0;
    }
    for (long long i = 0; i < t->total; ++i) {
        nooki_tf_escribir(v, i, t->valores[i]);
    }
    const long long hoja = nooki_ia_ag_hoja(h);
    nooki_ia_tf_liberar(h);
    return hoja;
}

static long long nooki_oni_crear_conv(const double* pesos, const double* sesgos, int entradas,
                                      int salidas, int kh, int kw, int paso, int relleno) {
    const long long capa = nooki_ia_cap_convolucion2d(entradas, salidas, kh, kw, paso, relleno, 1);
    if (capa == 0) {
        return 0;
    }
    const long long forma_peso[4] = {kh, kw, entradas, salidas};
    const long long forma_sesgo[1] = {salidas};
    const int bien = nooki_oni_fijar_hoja(nooki_ia_cap_parametro(capa, 0), pesos, forma_peso,
                                          4) &&
                     nooki_oni_fijar_hoja(nooki_ia_cap_parametro(capa, 1), sesgos, forma_sesgo,
                                          1);
    if (!bien) {
        nooki_ia_cap_liberar(capa);
        return 0;
    }
    nooki_cap_de(capa)->nchw = 1;
    return capa;
}

static long long nooki_oni_crear_pool(int tipo, int kh, int kw, int paso, int relleno,
                                       int incluir_relleno) {
    nooki_capa* capa = nooki_cap_nueva(tipo);
    if (capa == NULL) {
        return 0;
    }
    capa->kh = kh;
    capa->kw = kw;
    capa->paso = paso;
    capa->relleno = relleno;
    capa->incluir_relleno = incluir_relleno;
    capa->precision = 64;
    return nooki_cap_manejador(capa);
}

static long long nooki_oni_hoja_valores(const long long* forma, int rango, const double* datos,
                                        long long total) {
    if (forma == NULL || datos == NULL || rango < 1 || total < 0) {
        return 0;
    }
    const long long h = nooki_tf_crear(forma, rango, 64, 0.0);
    nooki_tf* v = nooki_tf_de(h);
    if (v == NULL) {
        return 0;
    }
    for (long long i = 0; i < total; ++i) {
        nooki_tf_escribir(v, i, datos[i]);
    }
    const long long hoja = nooki_ia_ag_hoja(h);
    nooki_ia_tf_liberar(h);
    return hoja;
}

static long long nooki_oni_crear_batch_norm(const double* escala, const double* sesgo,
                                            const double* media, const double* varianza,
                                            int canales, double epsilon) {
    if (escala == NULL || sesgo == NULL || media == NULL || varianza == NULL || canales < 1) {
        return 0;
    }
    double* a = (double*)malloc((size_t)canales * sizeof(double));
    double* b = (double*)malloc((size_t)canales * sizeof(double));
    if (a == NULL || b == NULL) {
        free(a);
        free(b);
        return 0;
    }
    int bien = 1;
    for (int c = 0; c < canales; ++c) {
        const double den = varianza[c] + epsilon;
        if (den <= 0.0) {
            bien = 0;
            break;
        }
        const double inv = 1.0 / nooki_gen_raiz(den);
        a[c] = escala[c] * inv;
        b[c] = sesgo[c] - media[c] * a[c];
    }
    const long long forma[4] = {1, canales, 1, 1};
    const long long hoja_a = bien ? nooki_oni_hoja_valores(forma, 4, a, canales) : 0;
    const long long hoja_b = bien ? nooki_oni_hoja_valores(forma, 4, b, canales) : 0;
    free(a);
    free(b);
    if (hoja_a == 0 || hoja_b == 0) {
        return 0;
    }
    nooki_capa* capa = nooki_cap_nueva(NOOKI_CAP_BATCHNORM);
    if (capa == NULL) {
        return 0;
    }
    capa->constante = hoja_a;
    capa->constante2 = hoja_b;
    capa->precision = 64;
    return nooki_cap_manejador(capa);
}

static long long nooki_oni_crear_pad(int rango, const int* inicio, const int* fin,
                                      double valor) {
    if (rango < 1 || rango > 8 || inicio == NULL || fin == NULL) {
        return 0;
    }
    nooki_capa* capa = nooki_cap_nueva(NOOKI_CAP_PAD);
    if (capa == NULL) {
        return 0;
    }
    for (int i = 0; i < rango; ++i) {
        capa->pad_begin[i] = inicio[i];
        capa->pad_end[i] = fin[i];
    }
    capa->pad_rango = rango;
    capa->pad_valor = valor;
    capa->precision = 64;
    return nooki_cap_manejador(capa);
}

static long long nooki_oni_crear_reshape(int rango, const double* forma, int allowzero) {
    if (rango < 1 || rango > 8 || forma == NULL) {
        return 0;
    }
    nooki_capa* capa = nooki_cap_nueva(NOOKI_CAP_RESHAPE);
    if (capa == NULL) {
        return 0;
    }
    for (int i = 0; i < rango; ++i) {
        const double d = forma[i];
)nooki"
           R"nooki(        if ((double)(long long)d != d) {
            return 0;
        }
        capa->reshape_forma[i] = (int)(long long)d;
    }
    capa->reshape_rango = rango;
    capa->reshape_allowzero = allowzero;
    capa->precision = 64;
    return nooki_cap_manejador(capa);
}

static long long nooki_oni_crear_flatten(int eje) {
    nooki_capa* capa = nooki_cap_nueva(NOOKI_CAP_FLATTEN);
    if (capa == NULL) {
        return 0;
    }
    capa->eje = eje;
    capa->precision = 64;
    return nooki_cap_manejador(capa);
}

static long long nooki_oni_crear_suma_const(long long hoja) {
    if (hoja == 0) {
        return 0;
    }
    nooki_capa* capa = nooki_cap_nueva(NOOKI_CAP_SUMA_CONST);
    if (capa == NULL) {
        return 0;
    }
    capa->constante = hoja;
    capa->precision = 64;
    return nooki_cap_manejador(capa);
}

static int nooki_oni_paso(const nooki_oni_nodo* n, int* paso) {
    if (n == NULL || paso == NULL) {
        return 0;
    }
    if (n->n_strides == 0) {
        *paso = 1;
        return 1;
    }
    if (n->n_strides == 1) {
        *paso = n->strides[0];
        return *paso > 0;
    }
    if (n->n_strides != 2 || n->strides[0] != n->strides[1] || n->strides[0] <= 0) {
        return 0;
    }
    *paso = n->strides[0];
    return 1;
}

static int nooki_oni_relleno(const nooki_oni_nodo* n, int* relleno) {
    if (n == NULL || relleno == NULL) {
        return 0;
    }
    if (n->n_pads == 0) {
        *relleno = 0;
        return 1;
    }
    if (n->n_pads != 4) {
        return 0;
    }
    if (n->pads[0] != n->pads[1] || n->pads[0] != n->pads[2] ||
        n->pads[0] != n->pads[3] || n->pads[0] < 0) {
        return 0;
    }
    *relleno = n->pads[0];
    return 1;
}

static int nooki_oni_sin_dilatacion(const nooki_oni_nodo* n) {
    if (n == NULL) {
        return 0;
    }
    for (int i = 0; i < n->n_dilations; ++i) {
        if (n->dilations[i] != 1) {
            return 0;
        }
    }
    return 1;
}

static int nooki_oni_auto_pad_ok(const nooki_oni_nodo* n) {
    return n != NULL && (n->auto_pad == NULL || strcmp(n->auto_pad, "NOTSET") == 0);
}

static long long nooki_oni_grafo_a_capas(nooki_oni_grafo* g) {
    if (g == NULL || g->n_salidas < 1) {
        return 0;
    }
    int n_inputs = 0;
    for (int i = 0; i < g->n_entradas; ++i) {
        if (nooki_oni_buscar(g, g->entradas[i]) == NULL) {
            n_inputs += 1;
        }
    }
    if (n_inputs < 1) {
        return 0;
    }
    const int maximo = n_inputs + g->n_nodos;
    nooki_capa* grafo = nooki_oni_grafo_nuevo(n_inputs, g->n_salidas, maximo);
    if (grafo == NULL) {
        return 0;
    }
    nooki_oni_mapa_nodo* mapa = NULL;
    int nmapa = 0;
    int capmapa = 0;
    int entrada_actual = 0;
    int bien = 1;
    for (int i = 0; i < g->n_entradas && bien; ++i) {
        if (nooki_oni_buscar(g, g->entradas[i]) == NULL) {
            bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, g->entradas[i],
                                          entrada_actual);
            entrada_actual += 1;
        }
    }
    int siguiente = n_inputs;
    for (int i = 0; i < g->n_nodos && bien; ++i) {
        nooki_oni_nodo* nodo = &g->nodos[i];
        if (nodo->n_salidas != 1 || nodo->salida == NULL || nodo->n_entradas < 1) {
            bien = 0;
            break;
        }
        const int in0 = nooki_oni_mapa_indice(mapa, nmapa, nodo->entradas[0]);
        const int es_add = strcmp(nodo->op, "Add") == 0;
        if (in0 < 0 && !es_add) {
            bien = 0;
            break;
        }
        if (strcmp(nodo->op, "MatMul") == 0) {
            if (nodo->n_entradas < 2) {
                bien = 0;
                break;
            }
            nooki_oni_tensor* w = nooki_oni_buscar(g, nodo->entradas[1]);
            if (w == NULL || w->rango != 2 || w->valores == NULL) {
                bien = 0;
                break;
            }
            const int entradas = (int)w->dims[0];
            const int salidas = (int)w->dims[1];
            double* pesos = nooki_oni_copiar(w->valores, w->total);
            double* sesgos = (double*)calloc((size_t)salidas, sizeof(double));
            const long long densa =
                pesos == NULL || sesgos == NULL ? 0 : nooki_oni_crear_densa(pesos, sesgos,
                                                                           entradas, salidas);
            free(pesos);
            free(sesgos);
            if (densa == 0 || siguiente >= maximo) {
                if (densa != 0) {
                    nooki_ia_cap_liberar(densa);
                }
                bien = 0;
                break;
            }
            nooki_cap_grafo_nodo* nuevo = &grafo->grafo_nodos[siguiente];
            nuevo->tipo = NOOKI_CAP_NODO_CAPA;
            nuevo->capa = densa;
            nuevo->entrada0 = in0;
            nuevo->entrada1 = -1;
            bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, nodo->salida, siguiente);
            siguiente += 1;
        } else if (strcmp(nodo->op, "Gemm") == 0) {
            if (nodo->n_entradas < 2 || nodo->transA != 0) {
                bien = 0;
                break;
            }
            nooki_oni_tensor* w = nooki_oni_buscar(g, nodo->entradas[1]);
            if (w == NULL || w->rango != 2 || w->valores == NULL) {
                bien = 0;
                break;
            }
            const int entradas = nodo->transB == 0 ? (int)w->dims[0] : (int)w->dims[1];
            const int salidas = nodo->transB == 0 ? (int)w->dims[1] : (int)w->dims[0];
            double* pesos =
                (double*)malloc((size_t)entradas * (size_t)salidas * sizeof(double));
            double* sesgos = (double*)calloc((size_t)salidas, sizeof(double));
            if (pesos == NULL || sesgos == NULL) {
                free(pesos);
                free(sesgos);
                bien = 0;
                break;
            }
            if (nodo->transB == 0) {
                for (int k = 0; k < entradas * salidas; ++k) {
                    pesos[k] = nodo->alpha * w->valores[k];
                }
            } else {
                nooki_oni_transponer(w->valores, salidas, entradas, pesos, nodo->alpha);
            }
            if (nodo->n_entradas >= 3 && nodo->entradas[2] != NULL &&
                nodo->entradas[2][0] != '\0') {
                nooki_oni_tensor* b = nooki_oni_buscar(g, nodo->entradas[2]);
                if (b == NULL || b->total != salidas || b->valores == NULL) {
                    free(pesos);
                    free(sesgos);
                    bien = 0;
                    break;
                }
                for (int k = 0; k < salidas; ++k) {
                    sesgos[k] = nodo->beta * b->valores[k];
                }
            }
            const long long densa =
                nooki_oni_crear_densa(pesos, sesgos, entradas, salidas);
            free(pesos);
            free(sesgos);
            if (densa == 0 || siguiente >= maximo) {
                if (densa != 0) {
                    nooki_ia_cap_liberar(densa);
                }
                bien = 0;
                break;
            }
            nooki_cap_grafo_nodo* nuevo = &grafo->grafo_nodos[siguiente];
            nuevo->tipo = NOOKI_CAP_NODO_CAPA;
            nuevo->capa = densa;
            nuevo->entrada0 = in0;
            nuevo->entrada1 = -1;
            bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, nodo->salida, siguiente);
            siguiente += 1;
        } else if (strcmp(nodo->op, "Conv") == 0) {
            int paso = 1;
            int relleno = 0;
            if (nodo->n_entradas < 2 || nodo->group != 1 || !nooki_oni_sin_dilatacion(nodo) ||
                !nooki_oni_auto_pad_ok(nodo) || !nooki_oni_paso(nodo, &paso) ||
                !nooki_oni_relleno(nodo, &relleno)) {
                bien = 0;
                break;
            }
            nooki_oni_tensor* w = nooki_oni_buscar(g, nodo->entradas[1]);
            if (w == NULL || w->rango != 4 || w->valores == NULL) {
                bien = 0;
                break;
            }
            const int salidas = (int)w->dims[0];
            const int entradas = (int)w->dims[1];
            const int kh = (int)w->dims[2];
            const int kw = (int)w->dims[3];
            if (entradas < 1 || salidas < 1 || kh < 1 || kw < 1) {
                bien = 0;
                break;
            }
            const long long total = (long long)salidas * entradas * kh * kw;
            if (total != w->total) {
                bien = 0;
                break;
            }
            nooki_oni_tensor* b = NULL;
            if (nodo->n_entradas >= 3 && nodo->entradas[2] != NULL &&
                nodo->entradas[2][0] != '\0') {
                b = nooki_oni_buscar(g, nodo->entradas[2]);
                if (b == NULL || b->total != salidas || b->valores == NULL) {
                    bien = 0;
                    break;
                }
            }
            double* pesos = (double*)malloc((size_t)total * sizeof(double));
            double* sesgos = (double*)calloc((size_t)salidas, sizeof(double));
            if (pesos == NULL || sesgos == NULL) {
                free(pesos);
                free(sesgos);
                bien = 0;
                break;
            }
            for (long long o = 0; o < salidas; ++o) {
                for (long long ii = 0; ii < entradas; ++ii) {
                    for (long long ki = 0; ki < kh; ++ki) {
                        for (long long kj = 0; kj < kw; ++kj) {
                            const long long origen = (((o * entradas + ii) * kh + ki) * kw + kj);
                            const long long destino = (((ki * kw + kj) * entradas + ii) * salidas + o);
                            pesos[destino] = w->valores[origen];
                        }
                    }
                }
            }
            if (b != NULL) {
                for (int o = 0; o < salidas; ++o) {
)nooki"
           R"nooki(                    sesgos[o] = b->valores[o];
                }
            }
            const long long capa =
                nooki_oni_crear_conv(pesos, sesgos, entradas, salidas, kh, kw, paso, relleno);
            free(pesos);
            free(sesgos);
            if (capa == 0 || siguiente >= maximo) {
                if (capa != 0) {
                    nooki_ia_cap_liberar(capa);
                }
                bien = 0;
                break;
            }
            nooki_cap_grafo_nodo* nuevo = &grafo->grafo_nodos[siguiente];
            nuevo->tipo = NOOKI_CAP_NODO_CAPA;
            nuevo->capa = capa;
            nuevo->entrada0 = in0;
            nuevo->entrada1 = -1;
            bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, nodo->salida, siguiente);
            siguiente += 1;
        } else if (strcmp(nodo->op, "MaxPool") == 0 ||
                   strcmp(nodo->op, "AveragePool") == 0) {
            int paso = 1;
            int relleno = 0;
            if (nodo->n_kernel != 2 || nodo->kernel_shape[0] < 1 || nodo->kernel_shape[1] < 1 ||
                nodo->ceil_mode != 0 || !nooki_oni_auto_pad_ok(nodo) ||
                !nooki_oni_paso(nodo, &paso) || !nooki_oni_relleno(nodo, &relleno) ||
                relleno >= nodo->kernel_shape[0] || relleno >= nodo->kernel_shape[1]) {
                bien = 0;
                break;
            }
            const int tipo = strcmp(nodo->op, "MaxPool") == 0 ? NOOKI_CAP_MAXPOOL2D
                                                               : NOOKI_CAP_AVGPOOL2D;
            const long long capa = nooki_oni_crear_pool(
                tipo, nodo->kernel_shape[0], nodo->kernel_shape[1], paso, relleno,
                nodo->count_include_pad);
            if (capa == 0 || siguiente >= maximo) {
                if (capa != 0) {
                    nooki_ia_cap_liberar(capa);
                }
                bien = 0;
                break;
            }
            nooki_cap_grafo_nodo* nuevo = &grafo->grafo_nodos[siguiente];
            nuevo->tipo = NOOKI_CAP_NODO_CAPA;
            nuevo->capa = capa;
            nuevo->entrada0 = in0;
            nuevo->entrada1 = -1;
            bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, nodo->salida, siguiente);
            siguiente += 1;
        } else if (strcmp(nodo->op, "Flatten") == 0) {
            const long long capa = nooki_oni_crear_flatten(nodo->axis);
            if (capa == 0 || siguiente >= maximo) {
                if (capa != 0) {
                    nooki_ia_cap_liberar(capa);
                }
                bien = 0;
                break;
            }
            nooki_cap_grafo_nodo* nuevo = &grafo->grafo_nodos[siguiente];
            nuevo->tipo = NOOKI_CAP_NODO_CAPA;
            nuevo->capa = capa;
            nuevo->entrada0 = in0;
            nuevo->entrada1 = -1;
            bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, nodo->salida, siguiente);
            siguiente += 1;
        } else if (strcmp(nodo->op, "BatchNormalization") == 0) {
            if (nodo->n_entradas < 5 || nodo->training_mode != 0) {
                bien = 0;
                break;
            }
            nooki_oni_tensor* escala = nooki_oni_buscar(g, nodo->entradas[1]);
            nooki_oni_tensor* desvio = nooki_oni_buscar(g, nodo->entradas[2]);
            nooki_oni_tensor* media = nooki_oni_buscar(g, nodo->entradas[3]);
            nooki_oni_tensor* varianza = nooki_oni_buscar(g, nodo->entradas[4]);
            if (escala == NULL || desvio == NULL || media == NULL || varianza == NULL ||
                escala->valores == NULL || desvio->valores == NULL || media->valores == NULL ||
                varianza->valores == NULL || escala->total < 1 ||
                desvio->total != escala->total || media->total != escala->total ||
                varianza->total != escala->total) {
                bien = 0;
                break;
            }
            const long long capa =
                nooki_oni_crear_batch_norm(escala->valores, desvio->valores, media->valores,
                                           varianza->valores, (int)escala->total, nodo->epsilon);
            if (capa == 0 || siguiente >= maximo) {
                if (capa != 0) {
                    nooki_ia_cap_liberar(capa);
                }
                bien = 0;
                break;
            }
            nooki_cap_grafo_nodo* nuevo = &grafo->grafo_nodos[siguiente];
            nuevo->tipo = NOOKI_CAP_NODO_CAPA;
            nuevo->capa = capa;
            nuevo->entrada0 = in0;
            nuevo->entrada1 = -1;
            bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, nodo->salida, siguiente);
            siguiente += 1;
        } else if (strcmp(nodo->op, "Pad") == 0) {
            if (nodo->n_entradas < 2 ||
                (nodo->mode != NULL && strcmp(nodo->mode, "constant") != 0)) {
                bien = 0;
                break;
            }
            nooki_oni_tensor* pads = nooki_oni_buscar(g, nodo->entradas[1]);
            if (pads == NULL || pads->valores == NULL || pads->total < 2 ||
                pads->total % 2 != 0 || pads->total > 16) {
                bien = 0;
                break;
            }
            const int rango = (int)(pads->total / 2);
            int inicio[8];
            int fin[8];
            for (int i = 0; i < rango; ++i) {
                const double a = pads->valores[i];
                const double b = pads->valores[rango + i];
                if (a < 0.0 || b < 0.0 || (double)(long long)a != a ||
                    (double)(long long)b != b) {
                    bien = 0;
                    break;
                }
                inicio[i] = (int)(long long)a;
                fin[i] = (int)(long long)b;
            }
            if (!bien) {
                break;
            }
            if (nodo->n_entradas >= 4 && nodo->entradas[3] != NULL &&
                nodo->entradas[3][0] != '\0') {
                bien = 0;
                break;
            }
            double valor = 0.0;
            if (nodo->n_entradas >= 3 && nodo->entradas[2] != NULL &&
                nodo->entradas[2][0] != '\0') {
                nooki_oni_tensor* c = nooki_oni_buscar(g, nodo->entradas[2]);
                if (c == NULL || c->valores == NULL || c->total != 1) {
                    bien = 0;
                    break;
                }
                valor = c->valores[0];
            }
            const long long capa = nooki_oni_crear_pad(rango, inicio, fin, valor);
            if (capa == 0 || siguiente >= maximo) {
                if (capa != 0) {
                    nooki_ia_cap_liberar(capa);
                }
                bien = 0;
                break;
            }
            nooki_cap_grafo_nodo* nuevo = &grafo->grafo_nodos[siguiente];
            nuevo->tipo = NOOKI_CAP_NODO_CAPA;
            nuevo->capa = capa;
            nuevo->entrada0 = in0;
            nuevo->entrada1 = -1;
            bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, nodo->salida, siguiente);
            siguiente += 1;
        } else if (strcmp(nodo->op, "Reshape") == 0) {
            if (nodo->n_entradas < 2) {
                bien = 0;
                break;
            }
            const int in1 = nooki_oni_mapa_indice(mapa, nmapa, nodo->entradas[1]);
            if (in1 >= 0) {
                if (siguiente >= maximo) {
                    bien = 0;
                    break;
                }
                nooki_cap_grafo_nodo* nuevo = &grafo->grafo_nodos[siguiente];
                nuevo->tipo = NOOKI_CAP_NODO_RESHAPE;
                nuevo->capa = 0;
                nuevo->entrada0 = in0;
                nuevo->entrada1 = in1;
                nuevo->extra = nodo->allowzero;
                bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, nodo->salida,
                                              siguiente);
                siguiente += 1;
            } else {
                nooki_oni_tensor* forma = nooki_oni_buscar(g, nodo->entradas[1]);
                if (forma == NULL || forma->valores == NULL || forma->total < 1 ||
                    forma->total > 8) {
                    bien = 0;
                    break;
                }
                const long long capa =
                    nooki_oni_crear_reshape((int)forma->total, forma->valores,
                                            nodo->allowzero);
                if (capa == 0 || siguiente >= maximo) {
                    if (capa != 0) {
                        nooki_ia_cap_liberar(capa);
                    }
                    bien = 0;
                    break;
                }
                nooki_cap_grafo_nodo* nuevo = &grafo->grafo_nodos[siguiente];
                nuevo->tipo = NOOKI_CAP_NODO_CAPA;
                nuevo->capa = capa;
                nuevo->entrada0 = in0;
                nuevo->entrada1 = -1;
                bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, nodo->salida,
                                              siguiente);
                siguiente += 1;
            }
        } else if (strcmp(nodo->op, "Add") == 0) {
            if (nodo->n_entradas < 2) {
                bien = 0;
                break;
            }
            const int in1 = nooki_oni_mapa_indice(mapa, nmapa, nodo->entradas[1]);
            if (siguiente >= maximo) {
                bien = 0;
                break;
            }
            if (in0 >= 0 && in1 >= 0) {
                nooki_cap_grafo_nodo* nuevo = &grafo->grafo_nodos[siguiente];
                nuevo->tipo = NOOKI_CAP_NODO_SUMA;
                nuevo->capa = 0;
                nuevo->entrada0 = in0;
                nuevo->entrada1 = in1;
                bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, nodo->salida,
                                              siguiente);
                siguiente += 1;
            } else if (in0 >= 0 || in1 >= 0) {
)nooki"
           R"nooki(                const char* nombre_constante = in0 >= 0 ? nodo->entradas[1]
                                                        : nodo->entradas[0];
                nooki_oni_tensor* c = nooki_oni_buscar(g, nombre_constante);
                const long long hoja = nooki_oni_hoja_tensor(c);
                const long long capa = nooki_oni_crear_suma_const(hoja);
                if (capa == 0) {
                    bien = 0;
                    break;
                }
                nooki_cap_grafo_nodo* nuevo = &grafo->grafo_nodos[siguiente];
                nuevo->tipo = NOOKI_CAP_NODO_CAPA;
                nuevo->capa = capa;
                nuevo->entrada0 = in0 >= 0 ? in0 : in1;
                nuevo->entrada1 = -1;
                bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, nodo->salida,
                                              siguiente);
                siguiente += 1;
            } else {
                bien = 0;
                break;
            }
        } else if (strcmp(nodo->op, "Sub") == 0 || strcmp(nodo->op, "Mul") == 0) {
            if (nodo->n_entradas < 2) {
                bien = 0;
                break;
            }
            const int in1 = nooki_oni_mapa_indice(mapa, nmapa, nodo->entradas[1]);
            if (in1 < 0 || siguiente >= maximo) {
                bien = 0;
                break;
            }
            nooki_cap_grafo_nodo* nuevo = &grafo->grafo_nodos[siguiente];
            nuevo->tipo = strcmp(nodo->op, "Sub") == 0 ? NOOKI_CAP_NODO_RESTA
                                                       : NOOKI_CAP_NODO_MULTIPLICACION;
            nuevo->capa = 0;
            nuevo->entrada0 = in0;
            nuevo->entrada1 = in1;
            bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, nodo->salida, siguiente);
            siguiente += 1;
        } else if (strcmp(nodo->op, "Relu") == 0 || strcmp(nodo->op, "Sigmoid") == 0 ||
                   strcmp(nodo->op, "Tanh") == 0 || strcmp(nodo->op, "Softmax") == 0) {
            long long activacion = 0;
            if (strcmp(nodo->op, "Relu") == 0) {
                activacion = nooki_ia_cap_relu();
            } else if (strcmp(nodo->op, "Sigmoid") == 0) {
                activacion = nooki_ia_cap_sigmoide();
            } else if (strcmp(nodo->op, "Tanh") == 0) {
                activacion = nooki_ia_cap_tanh();
            } else {
                activacion = nooki_ia_cap_softmax();
            }
            if (activacion == 0 || siguiente >= maximo) {
                if (activacion != 0) {
                    nooki_ia_cap_liberar(activacion);
                }
                bien = 0;
                break;
            }
            nooki_cap_grafo_nodo* nuevo = &grafo->grafo_nodos[siguiente];
            nuevo->tipo = NOOKI_CAP_NODO_CAPA;
            nuevo->capa = activacion;
            nuevo->entrada0 = in0;
            nuevo->entrada1 = -1;
            bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, nodo->salida, siguiente);
            siguiente += 1;
        } else if (strcmp(nodo->op, "Identity") == 0 || strcmp(nodo->op, "Dropout") == 0) {
            bien = nooki_oni_mapa_agregar(&mapa, &nmapa, &capmapa, nodo->salida, in0);
        } else {
            bien = 0;
            break;
        }
    }
    if (bien) {
        for (int i = 0; i < g->n_salidas && bien; ++i) {
            const int indice = nooki_oni_mapa_indice(mapa, nmapa, g->salidas[i]);
            if (indice < 0) {
                bien = 0;
            } else {
                grafo->grafo_salidas[i] = indice;
            }
        }
    }
    if (bien) {
        grafo->grafo_n_nodos = siguiente;
    }
    free(mapa);
    if (!bien) {
        nooki_ia_cap_liberar((long long)(intptr_t)grafo);
        return 0;
    }
    return (long long)(intptr_t)grafo;
}
)nooki";
}

}  // namespace nooki::ia
