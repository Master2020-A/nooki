#pragma once

#include <string_view>

namespace nooki::http {

/// La capa C de HTTP sobre TCP, compilada aparte y solo cuando el programa usa
/// el módulo `http`.
///
/// Cliente: una petición y su respuesta. Servidor: escuchar, atender una
/// petición y responder. El identificador es la dirección del objeto, como en
/// hilos, red y json.
std::string_view fuente_runtime_http();

}  // namespace nooki::http
