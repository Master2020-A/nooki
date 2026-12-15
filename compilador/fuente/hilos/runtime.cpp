#include "nooki/hilos/runtime.hpp"

namespace nooki::hilos {

std::string_view fuente_runtime_hilos() {
    return R"(/* Hilos. La función que ejecuta un hilo no captura nada: es un puntero a
   función sin entorno, así que no puede compartir un valor con dueño. Lo que
   haya que intercambiar se pasa por canal.

   El identificador es la dirección del objeto del sistema, devuelta como entero
   para no inventar un tipo opaco en el lenguaje. */
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

long long nooki_hilo_crear(void (*trabajo)(void)) {
    HANDLE hilo = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)trabajo, NULL, 0, NULL);
    return (long long)(size_t)hilo;
}

void nooki_hilo_esperar(long long hilo) {
    if (hilo == 0) {
        return;
    }
    HANDLE manejador = (HANDLE)(size_t)hilo;
    WaitForSingleObject(manejador, INFINITE);
    CloseHandle(manejador);
}

#else
#include <pthread.h>
#include <unistd.h>

long long nooki_hilo_crear(void (*trabajo)(void)) {
    pthread_t* hilo = (pthread_t*)malloc(sizeof(pthread_t));
    if (hilo == NULL) {
        return 0;
    }
    if (pthread_create(hilo, NULL, (void* (*)(void*))trabajo, NULL) != 0) {
        free(hilo);
        return 0;
    }
    return (long long)(size_t)hilo;
}

void nooki_hilo_esperar(long long hilo) {
    if (hilo == 0) {
        return;
    }
    pthread_t* suyo = (pthread_t*)(size_t)hilo;
    pthread_join(*suyo, NULL);
    free(suyo);
}

#endif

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
)";
}

}  // namespace nooki::hilos
