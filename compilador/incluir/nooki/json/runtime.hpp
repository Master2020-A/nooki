#pragma once

#include <string_view>

namespace nooki::json {

/// La capa C de JSON, compilada aparte y solo cuando el programa usa el módulo.
///
/// Un documento es un árbol de nodos. El identificador es la dirección del nodo
/// devuelta como entero, como en los hilos y la red. `analizar` devuelve 0 si el
/// texto no es JSON válido.
std::string_view fuente_runtime_json();

}  // namespace nooki::json
