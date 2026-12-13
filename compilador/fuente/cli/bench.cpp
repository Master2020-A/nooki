#include "nooki/cli/bench.hpp"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#include "nooki/cli/orden.hpp"
#include "nooki/conductor/compilar.hpp"
#include "nooki/diagnostico/emisor.hpp"

namespace nooki::cli {
namespace {

namespace fs = std::filesystem;

/// Instante actual, para medir intervalos.
using Reloj = std::chrono::steady_clock;

/// Ejecuta un binario y devuelve cuántos milisegundos tarda. El resultado se
/// descarta: lo que se mide es el trabajo, no la salida.
std::string ejecutar_y_capturar(const fs::path& binario) {
    const std::string orden = "\"" + binario.string() + "\" 2>&1";
#ifdef _WIN32
    FILE* tubo = _popen(orden.c_str(), "r");
#else
    FILE* tubo = popen(orden.c_str(), "r");
#endif
    if (tubo == nullptr) {
        return {};
    }
    std::string salida;
    char trozo[4096];
    while (std::fgets(trozo, sizeof(trozo), tubo) != nullptr) {
        salida += trozo;
    }
#ifdef _WIN32
    _pclose(tubo);
#else
    pclose(tubo);
#endif
    while (!salida.empty() && (salida.back() == '\n' || salida.back() == '\r')) {
        salida.pop_back();
    }
    return salida;
}

double milisegundos_de_ejecucion(const fs::path& binario) {
    const auto inicio = Reloj::now();
    const std::string salida = ejecutar_y_capturar(binario);
    const auto fin = Reloj::now();
    if (salida.empty()) {
        return -1.0;
    }
    return std::chrono::duration<double, std::milli>(fin - inicio).count();
}

/// El menor de varias medidas: el ruido del sistema solo puede añadir tiempo.
double mejor_de_tres(const fs::path& binario) {
    double mejor = -1.0;
    for (int intento = 0; intento < 3; ++intento) {
        const double medida = milisegundos_de_ejecucion(binario);
        if (medida < 0.0) {
            return -1.0;
        }
        if (mejor < 0.0 || medida < mejor) {
            mejor = medida;
        }
    }
    return mejor;
}

/// Sube desde el directorio actual hasta encontrar `pruebas/bench`.
fs::path carpeta_de_benchmarks() {
    fs::path actual = fs::current_path();
    for (int subidas = 0; subidas < 8; ++subidas) {
        const fs::path candidata = actual / "pruebas" / "bench";
        if (fs::is_directory(candidata)) {
            return candidata;
        }
        if (!actual.has_parent_path()) {
            break;
        }
        actual = actual.parent_path();
    }
    return {};
}

/// Un benchmark: su fuente en Nooki, su gemelo en C y los tiempos medidos.
struct Medida {
    std::string nombre;
    double compilacion_nooki = 0.0;
    double compilacion_c = 0.0;
    double ejecucion_nooki = 0.0;
    double ejecucion_c = 0.0;
    std::string salida_nooki;
    std::string salida_c;
    bool correcto = false;
};

}  // namespace

int comando_bench(std::span<const std::string_view> argumentos, std::ostream& salida,
                  std::ostream& error) {
    fs::path carpeta;
    if (!argumentos.empty()) {
        carpeta = fs::path(std::string(argumentos.front()));
    } else {
        carpeta = carpeta_de_benchmarks();
    }
    if (carpeta.empty() || !fs::is_directory(carpeta)) {
        error << "nooki: no encuentro la carpeta de benchmarks.\n";
        error << "Uso: nooki bench [carpeta]\n";
        return USO_INCORRECTO;
    }

    // Los pares: cada `.oki` y su `.c` con el mismo nombre.
    std::vector<fs::path> fuentes;
    for (const fs::directory_entry& entrada : fs::directory_iterator(carpeta)) {
        if (entrada.is_regular_file() && entrada.path().extension() == ".oki") {
            fuentes.push_back(entrada.path());
        }
    }
    std::sort(fuentes.begin(), fuentes.end());
    if (fuentes.empty()) {
        error << "nooki: no hay ningún `.oki` en " << carpeta.string() << "\n";
        return USO_INCORRECTO;
    }

    const fs::path temporal = fs::temp_directory_path() / "nooki-bench";
    std::error_code ignorado;
    fs::create_directories(temporal, ignorado);

    std::vector<Medida> medidas;
    for (const fs::path& fuente : fuentes) {
        Medida medida;
        medida.nombre = fuente.stem().string();

        const fs::path gemelo = fuente.parent_path() / (medida.nombre + ".c");
        if (!fs::exists(gemelo)) {
            error << "nooki: " << medida.nombre << ".oki no tiene su gemelo .c\n";
            return USO_INCORRECTO;
        }

// 1. Compilar con Nooki, midiendo el tiempo.
#ifdef _WIN32
        const fs::path binario_nooki = temporal / (medida.nombre + "-nooki.exe");
#else
        const fs::path binario_nooki = temporal / (medida.nombre + "-nooki");
#endif
        {
            conductor::Opciones opciones;
            opciones.fuente = fuente;
            opciones.salida = binario_nooki;
            diagnostico::GestorFuentes fuentes_texto;
            diagnostico::Emisor emisor;
            std::ostringstream descartado;
            const auto inicio = Reloj::now();
            const auto resultado =
                conductor::compilar(opciones, fuentes_texto, emisor, descartado, descartado);
            const auto fin = Reloj::now();
            if (resultado.codigo != 0 || emisor.hay_errores()) {
                error << "nooki: " << medida.nombre << ".oki no compila\n";
                return DATOS_INCORRECTOS;
            }
            medida.compilacion_nooki =
                std::chrono::duration<double, std::milli>(fin - inicio).count();
        }

// 2. Compilar el gemelo en C con el mismo compilador del sistema.
#ifdef _WIN32
        const fs::path binario_c = temporal / (medida.nombre + "-c.exe");
#else
        const fs::path binario_c = temporal / (medida.nombre + "-c");
#endif
        {
#ifdef _WIN32
            const std::string orden =
                "cc -O2 -o \"" + binario_c.string() + "\" \"" + gemelo.string() + "\" > NUL 2>&1";
#else
            const std::string orden = "cc -O2 -o \"" + binario_c.string() + "\" \"" +
                                      gemelo.string() + "\" > /dev/null 2>&1";
#endif
            const auto inicio = Reloj::now();
            const int codigo = std::system(orden.c_str());
            const auto fin = Reloj::now();
            if (codigo != 0) {
                error << "nooki: " << medida.nombre << ".c no compila con cc\n";
                return DATOS_INCORRECTOS;
            }
            medida.compilacion_c = std::chrono::duration<double, std::milli>(fin - inicio).count();
        }

        // 3. Ejecutar los dos, tres veces, y quedarse con la mejor.
        medida.ejecucion_nooki = mejor_de_tres(binario_nooki);
        medida.ejecucion_c = mejor_de_tres(binario_c);
        if (medida.ejecucion_nooki < 0.0 || medida.ejecucion_c < 0.0) {
            error << "nooki: " << medida.nombre << " no se pudo ejecutar\n";
            return DATOS_INCORRECTOS;
        }

        // 4. La salida tiene que coincidir: si no, la comparación no significa nada.
        auto capturar = [](const fs::path& binario) {
            const fs::path archivo = fs::temp_directory_path() / "nooki-bench-salida.txt";
            const std::string orden =
                "\"" + binario.string() + "\" > \"" + archivo.string() + "\" 2>&1";
            if (std::system(orden.c_str()) != 0) {
                return std::string{};
            }
            std::ifstream flujo(archivo, std::ios::binary);
            std::ostringstream texto;
            texto << flujo.rdbuf();
            std::string contenido = texto.str();
            while (!contenido.empty() && (contenido.back() == '\n' || contenido.back() == '\r')) {
                contenido.pop_back();
            }
            return contenido;
        };
        medida.salida_nooki = capturar(binario_nooki);
        medida.salida_c = capturar(binario_c);
        medida.correcto = medida.salida_nooki == medida.salida_c;

        medidas.push_back(medida);
    }

    fs::remove_all(temporal, ignorado);

    // El informe.
    salida << "\nRendimiento de Nooki frente a C equivalente\n";
    salida << "==========================================\n\n";
    salida << std::left << std::setw(12) << "prueba" << std::right << std::setw(14)
           << "compila .oki" << std::setw(13) << "compila .c" << std::setw(14) << "ejecuta .oki"
           << std::setw(13) << "ejecuta .c" << std::setw(12) << "frente a C" << "\n";
    salida << std::string(78, '-') << "\n";

    bool todas_correctas = true;
    double peor = 0.0;
    std::string nombre_peor;
    for (const Medida& medida : medidas) {
        const double ratio =
            medida.ejecucion_c > 0.0 ? medida.ejecucion_nooki / medida.ejecucion_c : 0.0;
        if (ratio > peor) {
            peor = ratio;
            nombre_peor = medida.nombre;
        }
        salida << std::left << std::setw(12) << medida.nombre << std::right << std::fixed
               << std::setprecision(1) << std::setw(11) << medida.compilacion_nooki << " ms"
               << std::setw(10) << medida.compilacion_c << " ms" << std::setw(11)
               << medida.ejecucion_nooki << " ms" << std::setw(10) << medida.ejecucion_c << " ms"
               << std::setw(10) << std::setprecision(2) << ratio << "x"
               << (medida.correcto ? "" : "  ¡SALIDA DISTINTA!") << "\n";
        if (!medida.correcto) {
            todas_correctas = false;
        }
    }

    salida << "\n";
    salida << "El objetivo del plan es no pasar del 1,10x del tiempo de C.\n";
    if (peor > 1.10) {
        salida << "El más lento es «" << nombre_peor << "» con " << std::fixed
               << std::setprecision(2) << peor << "x: está por encima del objetivo.\n";
    } else {
        salida << "Todos están dentro del objetivo; el más lento es «" << nombre_peor << "» con "
               << std::fixed << std::setprecision(2) << peor << "x.\n";
    }

    if (!todas_correctas) {
        error << "\nnooki: algún benchmark da una salida distinta a su equivalente en C.\n";
        return DATOS_INCORRECTOS;
    }
    return EXITO;
}

}  // namespace nooki::cli
