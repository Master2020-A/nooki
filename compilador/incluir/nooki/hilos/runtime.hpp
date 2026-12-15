#pragma once

#include <string_view>

namespace nooki::hilos {

/// La capa C de los hilos, copiada a un archivo aparte y compilada solo cuando el
/// programa usa el módulo `hilos`.
///
/// El diseño es el mínimo que no puede corromper la memoria: un hilo ejecuta una
/// función **sin capturas**, así que por construcción no comparte nada con quien
/// la creó. Lo que haya que compartir se pasa por canal, y eso llega después.
///
/// El identificador del hilo es un `entero` con la dirección del objeto del
/// sistema, para no inventar un tipo opaco en el lenguaje.
std::string_view fuente_runtime_hilos();

}  // namespace nooki::hilos
