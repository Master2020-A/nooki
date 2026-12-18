#include "nooki/hilos/runtime.hpp"

namespace nooki::hilos {

std::string_view fuente_runtime_hilos() {
    return R"(/* Hilos y un canal de enteros.

   La función que ejecuta un hilo no captura nada: es un puntero a función sin
   entorno, así que no puede compartir un valor con dueño. Lo que haya que
   intercambiar viaja por un canal, que copia números y no guarda punteros.

   El identificador es la dirección del objeto del sistema, devuelta como entero
   para no inventar un tipo opaco en el lenguaje. */
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <pthread.h>
#include <unistd.h>
#endif

/* --- Crear y esperar hilos --- */

long long nooki_hilo_crear(void (*trabajo)(void)) {
#if defined(_WIN32)
    HANDLE hilo = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)trabajo, NULL, 0, NULL);
    return (long long)(size_t)hilo;
#else
    pthread_t* hilo = (pthread_t*)malloc(sizeof(pthread_t));
    if (hilo == NULL) {
        return 0;
    }
    if (pthread_create(hilo, NULL, (void* (*)(void*))trabajo, NULL) != 0) {
        free(hilo);
        return 0;
    }
    return (long long)(size_t)hilo;
#endif
}

void nooki_hilo_esperar(long long hilo) {
    if (hilo == 0) {
        return;
    }
#if defined(_WIN32)
    HANDLE manejador = (HANDLE)(size_t)hilo;
    WaitForSingleObject(manejador, INFINITE);
    CloseHandle(manejador);
#else
    pthread_t* suyo = (pthread_t*)(size_t)hilo;
    pthread_join(*suyo, NULL);
    free(suyo);
#endif
}

/* --- Hilo con un entero: lo que necesita un canal --- */

typedef struct nooki_hilo_trabajo {
    void (*fn)(long long);
    long long argumento;
} nooki_hilo_trabajo;

#if defined(_WIN32)
static DWORD WINAPI nooki_hilo_trampolin(LPVOID p) {
    nooki_hilo_trabajo* t = (nooki_hilo_trabajo*)p;
    t->fn(t->argumento);
    free(t);
    return 0;
}
#else
static void* nooki_hilo_trampolin(void* p) {
    nooki_hilo_trabajo* t = (nooki_hilo_trabajo*)p;
    t->fn(t->argumento);
    free(t);
    return NULL;
}
#endif

long long nooki_hilo_crear_con(void (*trabajo)(long long), long long argumento) {
    nooki_hilo_trabajo* t = (nooki_hilo_trabajo*)malloc(sizeof(nooki_hilo_trabajo));
    if (t == NULL) {
        return 0;
    }
    t->fn = trabajo;
    t->argumento = argumento;
#if defined(_WIN32)
    HANDLE hilo = CreateThread(NULL, 0, nooki_hilo_trampolin, t, 0, NULL);
    if (hilo == NULL) {
        free(t);
        return 0;
    }
    return (long long)(size_t)hilo;
#else
    pthread_t* hilo = (pthread_t*)malloc(sizeof(pthread_t));
    if (hilo == NULL || pthread_create(hilo, NULL, nooki_hilo_trampolin, t) != 0) {
        free(hilo);
        free(t);
        return 0;
    }
    return (long long)(size_t)hilo;
#endif
}

/* Cuántos procesadores hay: para dimensionar un paralelismo sin preguntar al
   sistema operativo desde el lenguaje. */
long long nooki_hilos_cuantos(void) {
#if defined(_WIN32)
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return (long long)info.dwNumberOfProcessors;
#else
    long cuantos = sysconf(_SC_NPROCESSORS_ONLN);
    return cuantos < 1 ? 1 : (long long)cuantos;
#endif
}

/* --- Canal de enteros ---
   Cola de anillo con un cerrojo y una condición. Quien envía copia el número,
   quien recibe lo saca: no hay memoria compartida que proteger. */

#define NOOKI_CANAL_CAPACIDAD 64

typedef struct nooki_hilo_canal {
    long long datos[NOOKI_CANAL_CAPACIDAD];
    int cabeza;
    int cola;
    int cuantos;
#if defined(_WIN32)
    CRITICAL_SECTION cerrojo;
    CONDITION_VARIABLE condicion;
#else
    pthread_mutex_t cerrojo;
    pthread_cond_t condicion;
#endif
} nooki_hilo_canal;

long long nooki_canal_nuevo(void) {
    nooki_hilo_canal* c = (nooki_hilo_canal*)calloc(1, sizeof(nooki_hilo_canal));
    if (c == NULL) {
        return 0;
    }
#if defined(_WIN32)
    InitializeCriticalSection(&c->cerrojo);
    InitializeConditionVariable(&c->condicion);
#else
    pthread_mutex_init(&c->cerrojo, NULL);
    pthread_cond_init(&c->condicion, NULL);
#endif
    return (long long)(size_t)c;
}

void nooki_canal_enviar(long long id, long long valor) {
    if (id == 0) {
        return;
    }
    nooki_hilo_canal* c = (nooki_hilo_canal*)(size_t)id;
#if defined(_WIN32)
    EnterCriticalSection(&c->cerrojo);
    while (c->cuantos == NOOKI_CANAL_CAPACIDAD) {
        SleepConditionVariableCS(&c->condicion, &c->cerrojo, INFINITE);
    }
#else
    pthread_mutex_lock(&c->cerrojo);
    while (c->cuantos == NOOKI_CANAL_CAPACIDAD) {
        pthread_cond_wait(&c->condicion, &c->cerrojo);
    }
#endif
    c->datos[c->cola] = valor;
    c->cola = (c->cola + 1) % NOOKI_CANAL_CAPACIDAD;
    c->cuantos = c->cuantos + 1;
#if defined(_WIN32)
    WakeConditionVariable(&c->condicion);
    LeaveCriticalSection(&c->cerrojo);
#else
    pthread_cond_signal(&c->condicion);
    pthread_mutex_unlock(&c->cerrojo);
#endif
}

/* Devuelve el siguiente valor. Si el canal está vacío, espera. */
long long nooki_canal_recibir(long long id) {
    if (id == 0) {
        return 0;
    }
    nooki_hilo_canal* c = (nooki_hilo_canal*)(size_t)id;
#if defined(_WIN32)
    EnterCriticalSection(&c->cerrojo);
    while (c->cuantos == 0) {
        SleepConditionVariableCS(&c->condicion, &c->cerrojo, INFINITE);
    }
#else
    pthread_mutex_lock(&c->cerrojo);
    while (c->cuantos == 0) {
        pthread_cond_wait(&c->condicion, &c->cerrojo);
    }
#endif
    const long long valor = c->datos[c->cabeza];
    c->cabeza = (c->cabeza + 1) % NOOKI_CANAL_CAPACIDAD;
    c->cuantos = c->cuantos - 1;
#if defined(_WIN32)
    WakeConditionVariable(&c->condicion);
    LeaveCriticalSection(&c->cerrojo);
#else
    pthread_cond_signal(&c->condicion);
    pthread_mutex_unlock(&c->cerrojo);
#endif
    return valor;
}

/* Cuántos valores hay ahora mismo, sin esperar. */
long long nooki_canal_cuantos(long long id) {
    if (id == 0) {
        return 0;
    }
    nooki_hilo_canal* c = (nooki_hilo_canal*)(size_t)id;
#if defined(_WIN32)
    EnterCriticalSection(&c->cerrojo);
#else
    pthread_mutex_lock(&c->cerrojo);
#endif
    const long long cuantos = c->cuantos;
#if defined(_WIN32)
    LeaveCriticalSection(&c->cerrojo);
#else
    pthread_mutex_unlock(&c->cerrojo);
#endif
    return cuantos;
}

void nooki_canal_cerrar(long long id) {
    if (id == 0) {
        return;
    }
    nooki_hilo_canal* c = (nooki_hilo_canal*)(size_t)id;
#if defined(_WIN32)
    DeleteCriticalSection(&c->cerrojo);
#else
    pthread_mutex_destroy(&c->cerrojo);
    pthread_cond_destroy(&c->condicion);
#endif
    free(c);
}
)";
}

}  // namespace nooki::hilos
