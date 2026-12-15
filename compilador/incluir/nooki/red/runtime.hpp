#pragma once

#include <string_view>

namespace nooki::red {

/// La capa C de la red, copiada a un archivo aparte y compilada solo cuando el
/// programa usa el módulo `red`.
///
/// Sockets de TCP en Windows y POSIX. La API cruza la frontera solo con enteros:
/// un texto entra como `const char*` y una línea sale byte a byte, porque la
/// capa no comparte estructuras con el archivo principal.
std::string_view fuente_runtime_red();

}  // namespace nooki::red
