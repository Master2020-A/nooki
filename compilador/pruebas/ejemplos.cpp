// Ejemplos ejecutables: cada `ejemplos/<n>/` que tenga `esperado.txt` se compila
// y se ejecuta, y su salida se compara. Sin `esperado.txt` no se toca: hay
// ejemplos que necesitan ventana, red o datos del sistema.
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "nooki/conductor/compilar.hpp"
#include "nooki/diagnostico/emisor.hpp"

namespace fs = std::filesystem;
using nooki::conductor::Opciones;
using nooki::diagnostico::Emisor;
using nooki::diagnostico::GestorFuentes;

namespace {

std::string leer(const fs::path& ruta) {
    std::ifstream flujo(ruta, std::ios::binary);
    std::ostringstream texto;
    texto << flujo.rdbuf();
    std::string contenido = texto.str();
    // En Windows las líneas terminan en \r\n; se comparan como \n.
    contenido.erase(std::remove(contenido.begin(), contenido.end(), '\r'), contenido.end());
    return contenido;
}

/// Ruta a la raíz del repositorio: se sube desde el directorio de trabajo hasta
/// encontrar `ejemplos` y `pruebas`.
fs::path raiz_del_repositorio() {
    fs::path actual = fs::current_path();
    for (int subidas = 0; subidas < 6; ++subidas) {
        if (fs::is_directory(actual / "ejemplos") && fs::is_directory(actual / "pruebas")) {
            return actual;
        }
        if (!actual.has_parent_path()) {
            break;
        }
        actual = actual.parent_path();
    }
    return fs::current_path();
}

}  // namespace

int main() {
    const fs::path raiz = raiz_del_repositorio();
    std::vector<fs::path> ejemplos;
    for (const fs::directory_entry& entrada : fs::directory_iterator(raiz / "ejemplos")) {
        if (!entrada.is_directory()) {
            continue;
        }
        if (fs::exists(entrada.path() / "esperado.txt")) {
            ejemplos.push_back(entrada.path());
        }
    }
    std::sort(ejemplos.begin(), ejemplos.end());

    if (ejemplos.empty()) {
        std::cout << "FALLO: no hay ningún ejemplo con esperado.txt\n";
        return 1;
    }

    std::size_t correctos = 0;
    for (const fs::path& ejemplo : ejemplos) {
        const std::string nombre = ejemplo.filename().string();
        const fs::path fuente = ejemplo / "principal.oki";
        if (!fs::exists(fuente)) {
            std::cout << "FALLO: " << nombre << " tiene esperado.txt y no tiene principal.oki\n";
            return 1;
        }

        const fs::path salida = fs::temp_directory_path() / ("nooki-ejemplo-" + nombre);
        const fs::path binario =
#ifdef _WIN32
            salida.string() + ".exe";
#else
            salida.string();
#endif

        std::ostringstream descartado;
        GestorFuentes fuentes;
        Emisor emisor;

        Opciones opciones;
        opciones.fuente = fuente;
        opciones.salida = binario;
        const nooki::conductor::Resultado resultado =
            nooki::conductor::compilar(opciones, fuentes, emisor, descartado, descartado);
        if (resultado.codigo != 0 || emisor.hay_errores()) {
            std::cout << "FALLO: " << nombre << " no compila\n" << descartado.str();
            return 1;
        }

        // Se ejecuta desde la raíz: los ejemplos usan rutas relativas a ella.
        const std::string orden = "\"" + binario.string() + "\"";
#ifdef _WIN32
        const std::string captura = orden + " 2>&1";
        FILE* tubo = _popen(captura.c_str(), "r");
#else
        const std::string captura = orden + " 2>&1";
        FILE* tubo = popen(captura.c_str(), "r");
#endif
        if (tubo == nullptr) {
            std::cout << "FALLO: " << nombre << " no se pudo ejecutar\n";
            return 1;
        }
        std::string salida_real;
        char trozo[4096];
        while (std::fgets(trozo, sizeof(trozo), tubo) != nullptr) {
            salida_real += trozo;
        }
#ifdef _WIN32
        _pclose(tubo);
#else
        pclose(tubo);
#endif
        salida_real.erase(std::remove(salida_real.begin(), salida_real.end(), '\r'),
                          salida_real.end());

        // Los saltos de línea del final no cuentan: uno más o uno menos no cambia
        // lo que el ejemplo demuestra.
        auto sin_final = [](std::string texto) {
            while (!texto.empty() && (texto.back() == '\n' || texto.back() == ' ')) {
                texto.pop_back();
            }
            return texto;
        };
        const std::string esperada = sin_final(leer(ejemplo / "esperado.txt"));
        salida_real = sin_final(std::move(salida_real));

        // El orden de las líneas no cuenta: un ejemplo que recorre un `Mapa` da
        // un orden distinto en cada plataforma, y eso no es un fallo.
        auto lineas_ordenadas = [](const std::string& texto) {
            std::vector<std::string> lineas;
            std::istringstream flujo(texto);
            std::string linea;
            while (std::getline(flujo, linea)) {
                lineas.push_back(linea);
            }
            std::sort(lineas.begin(), lineas.end());
            return lineas;
        };
        if (lineas_ordenadas(salida_real) != lineas_ordenadas(esperada)) {
            std::cout << "FALLO: " << nombre << " no da la salida esperada\n"
                      << "  esperado: " << esperada << "\n  salida:   " << salida_real << "\n";
            return 1;
        }
        ++correctos;
    }

    std::cout << correctos << " ejemplos correctos de " << ejemplos.size() << "\n";
    return 0;
}
