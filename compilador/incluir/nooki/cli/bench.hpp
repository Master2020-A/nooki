#pragma once

#include <ostream>
#include <span>
#include <string_view>

namespace nooki::cli {

/// `nooki bench [carpeta]`: mide el tiempo de compilación y el de ejecución de
/// los benchmarks frente a su equivalente en C.
///
/// Cada par es un `.oki` y un `.c` con el mismo nombre en la carpeta. El de C se
/// compila con el mismo compilador del sistema, para que la comparación sea de
/// **código generado**, no de compiladores.
///
/// Devuelve 0 si todos los pares dan la misma salida; 65 si alguno discrepa.
int comando_bench(std::span<const std::string_view> argumentos, std::ostream& salida,
                  std::ostream& error);

}  // namespace nooki::cli
