// Pruebas de la interfaz de línea de comandos.
//
// No se usa ningún marco externo: la v0.1 se compila sin dependencias de terceros.
// Cuando el proyecto crezca (S05) se añadirá el marco de conformidad y, si hace falta,
// Google Test mediante vcpkg.

#include "nooki/cli/comandos.hpp"
#include "nooki/cli/orden.hpp"
#include "nooki/rutas.hpp"
#include "nooki/version.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace {

int comprobaciones = 0;
int fallos = 0;

void comprobar(bool condicion, std::string_view descripcion) {
    ++comprobaciones;
    if (!condicion) {
        ++fallos;
        std::cerr << "    FALLO: " << descripcion << '\n';
    }
}

struct Resultado {
    int codigo = 0;
    std::string salida;
    std::string error;
};

Resultado invocar(std::vector<std::string_view> argumentos) {
    std::ostringstream salida;
    std::ostringstream error;
    const int codigo = nooki::cli::ejecutar(argumentos, salida, error);
    return Resultado{codigo, salida.str(), error.str()};
}

bool contiene(const std::string& texto, std::string_view buscado) {
    return texto.find(buscado) != std::string::npos;
}

void caso(std::string_view titulo) {
    std::cout << "  · " << titulo << '\n';
}

}  // namespace

int main() {
    caso("documentar");
    {
        const std::filesystem::path directorio =
            std::filesystem::temp_directory_path() / "nooki-documentar";
        std::error_code ignorado;
        std::filesystem::create_directories(directorio, ignorado);
        const std::filesystem::path fuente = directorio / "api.oki";
        {
            std::ofstream flujo(fuente, std::ios::binary);
            flujo << "publico funcion sumar(a: entero, b: entero) -> entero {\n"
                     "    retornar a + b\n"
                     "}\n\n"
                     "funcion privada() -> entero {\n"
                     "    retornar 0\n"
                     "}\n\n"
                     "publico clase contador {\n"
                     "    publico valor: entero\n\n"
                     "    publico funcion incrementar() -> entero {\n"
                     "        retornar este.valor + 1\n"
                     "    }\n\n"
                     "    funcion oculto() -> entero {\n"
                     "        retornar 0\n"
                     "    }\n"
                     "}\n";
        }

        const std::string antes = std::filesystem::current_path().string();
        std::filesystem::current_path(directorio, ignorado);
        const Resultado resultado = invocar({"documentar", ".", "--salida"});
        std::filesystem::current_path(antes, ignorado);

        comprobar(resultado.codigo == nooki::cli::EXITO, "documenta sin error");
        comprobar(contiene(resultado.salida, "publico funcion sumar") ||
                      contiene(resultado.salida, "sumar(a: entero, b: entero) -> entero"),
                  "incluye la función pública");
        comprobar(!contiene(resultado.salida, "privada"), "deja fuera lo que no es público");
        // Los métodos de una clase también se documentan (y solo los públicos).
        comprobar(contiene(resultado.salida, "incrementar"), "incluye los métodos públicos");
        comprobar(!contiene(resultado.salida, "oculto"), "deja fuera los métodos privados");
        comprobar(contiene(resultado.salida, "contador"), "incluye la clase");

        std::filesystem::remove_all(directorio, ignorado);
    }

    caso("verificar con manifiesto");
    {
        // El módulo vive en otro proyecto, declarado en `nooki.toml`: sin el
        // manifiesto, `verificar` daría «no existe el módulo».
        const std::filesystem::path raiz =
            std::filesystem::temp_directory_path() / "nooki-verificar-manifiesto";
        std::error_code ignorado;
        std::filesystem::remove_all(raiz, ignorado);
        std::filesystem::create_directories(raiz / "app", ignorado);
        std::filesystem::create_directories(raiz / "util", ignorado);

        {
            std::ofstream flujo(raiz / "nooki.toml", std::ios::binary);
            flujo << "[proyecto]\n"
                     "nombre = \"app\"\n"
                     "version = \"0.1.0\"\n\n"
                     "[dependencias]\n"
                     "util = { ruta = \"util\" }\n";
        }
        {
            std::ofstream flujo(raiz / "util" / "saludos.oki", std::ios::binary);
            flujo << "publico funcion hola() -> texto {\n"
                     "    retornar \"hola\" + \"\"\n"
                     "}\n";
        }
        {
            std::ofstream flujo(raiz / "app" / "principal.oki", std::ios::binary);
            flujo << "usar saludos\n\n"
                     "funcion principal() -> entero {\n"
                     "    imprimir(saludos.hola())\n"
                     "    retornar 0\n"
                     "}\n";
        }

        const Resultado resultado =
            invocar({"verificar", (raiz / "app" / "principal.oki").string()});
        comprobar(resultado.codigo == nooki::cli::EXITO,
                  "verificar encuentra el módulo de la dependencia");
        comprobar(!contiene(resultado.salida + resultado.error, "NOK3002"),
                  "no se queja de que falte el módulo");

        std::filesystem::remove_all(raiz, ignorado);
    }

    caso("verificar");
    {
        const std::filesystem::path directorio =
            std::filesystem::temp_directory_path() / "nooki-verificar";
        std::error_code ignorado;
        std::filesystem::create_directories(directorio, ignorado);
        const std::filesystem::path bueno = directorio / "bueno.oki";
        const std::filesystem::path malo = directorio / "malo.oki";
        {
            std::ofstream flujo(bueno, std::ios::binary);
            flujo << "funcion principal() -> entero {\n    retornar 0\n}\n";
        }
        {
            std::ofstream flujo(malo, std::ios::binary);
            flujo << "funcion principal() -> entero {\n    variable x = y + 1\n"
                     "    retornar 0\n}\n";
        }

        const Resultado correcto = invocar({"verificar", nooki::ruta_a_utf8(bueno)});
        comprobar(correcto.codigo == nooki::cli::EXITO, "un archivo correcto pasa");
        comprobar(contiene(correcto.salida, "correcto"), "lo dice en la salida");

        const Resultado con_error = invocar({"verificar", nooki::ruta_a_utf8(malo)});
        comprobar(con_error.codigo == nooki::cli::DATOS_INCORRECTOS,
                  "un archivo con error devuelve datos incorrectos");
        comprobar(contiene(con_error.error, "NOK3001"), "señala el código del error");

        // Un programa que usa la biblioteca: si `verificar` no cargara los
        // módulos, daría un falso error por «ventana» no declarado.
        const std::filesystem::path con_modulo = directorio / "modulo.oki";
        {
            std::ofstream flujo(con_modulo, std::ios::binary);
            flujo << "usar matematicas\n\n"
                     "funcion principal() -> entero {\n"
                     "    imprimir(matematicas.maximo(1, 2))\n"
                     "    retornar 0\n"
                     "}\n";
        }
        const Resultado con_biblioteca = invocar({"verificar", nooki::ruta_a_utf8(con_modulo)});
        comprobar(con_biblioteca.codigo == nooki::cli::EXITO,
                  "un programa con biblioteca pasa la verificación");

        const Resultado sin_archivo = invocar({"verificar"});
        comprobar(sin_archivo.codigo == nooki::cli::USO_INCORRECTO,
                  "sin archivo es uso incorrecto");

        // Un `usar` con una errata tiene que avisar: si no, el programa se queda
        // sin el módulo y el error aparece más tarde y en otro sitio.
        const std::filesystem::path modulo_malo = directorio / "modulo_malo.oki";
        {
            std::ofstream flujo(modulo_malo, std::ios::binary);
            flujo << "usar modulo_que_no_existe\n\n"
                     "funcion principal() -> entero {\n"
                     "    retornar 0\n"
                     "}\n";
        }
        const Resultado modulo_desconocido =
            invocar({"verificar", nooki::ruta_a_utf8(modulo_malo)});
        comprobar(modulo_desconocido.codigo == nooki::cli::DATOS_INCORRECTOS,
                  "un módulo que no existe es un error");
        comprobar(contiene(modulo_desconocido.error, "NOK3008"), "y lo dice con su código");

        std::filesystem::remove_all(directorio, ignorado);
    }

    caso("modulo con símbolo privado");
    {
        const std::filesystem::path directorio =
            std::filesystem::temp_directory_path() / "nooki-privado";
        std::error_code ignorado;
        std::filesystem::create_directories(directorio, ignorado);
        {
            std::ofstream flujo(directorio / "ayudante.oki", std::ios::binary);
            flujo << "privado funcion oculta() -> entero {\n    retornar 1\n}\n";
        }
        {
            std::ofstream flujo(directorio / "usa_privado.oki", std::ios::binary);
            flujo << "usar ayudante\n\n"
                     "funcion principal() -> entero {\n"
                     "    retornar ayudante.oculta()\n"
                     "}\n";
        }

        const Resultado privado =
            invocar({"verificar", nooki::ruta_a_utf8(directorio / "usa_privado.oki")});
        comprobar(privado.codigo == nooki::cli::DATOS_INCORRECTOS,
                  "usar un símbolo privado de un módulo es un error");
        comprobar(contiene(privado.error, "NOK3009"), "y lo dice con su código");
        comprobar(contiene(privado.error, "oculta"), "nombra el símbolo");

        std::filesystem::remove_all(directorio, ignorado);
    }

    caso("utf8 no válido");
    {
        const std::filesystem::path directorio =
            std::filesystem::temp_directory_path() / "nooki-utf8";
        std::error_code ignorado;
        std::filesystem::create_directories(directorio, ignorado);
        const std::filesystem::path roto = directorio / "roto.oki";
        {
            // `funcion ` y un byte que no empieza ninguna secuencia válida.
            std::ofstream flujo(roto, std::ios::binary);
            flujo << "funcion ";
            flujo.put(static_cast<char>(0xFF));
            flujo << "\n";
        }

        const Resultado utf8 = invocar({"verificar", nooki::ruta_a_utf8(roto)});
        comprobar(utf8.codigo == nooki::cli::DATOS_INCORRECTOS,
                  "un archivo que no es UTF-8 es un error");
        comprobar(contiene(utf8.error, "NOK1006"), "y lo dice con su código");

        std::filesystem::remove_all(directorio, ignorado);
    }

    caso("sin principal");
    {
        const std::filesystem::path directorio =
            std::filesystem::temp_directory_path() / "nooki-sin-principal";
        std::error_code ignorado;
        std::filesystem::create_directories(directorio, ignorado);
        const std::filesystem::path biblioteca = directorio / "solo_modulo.oki";
        {
            std::ofstream flujo(biblioteca, std::ios::binary);
            flujo << "funcion otra() -> vacio {\n}\n";
        }

        // Un ejecutable necesita punto de entrada: se avisa con su código, no se
        // deja que falle el enlazador de C.
        const Resultado sin_entrada = invocar({"compilar", nooki::ruta_a_utf8(biblioteca)});
        comprobar(sin_entrada.codigo == nooki::cli::DATOS_INCORRECTOS,
                  "un programa sin principal es un error");
        comprobar(contiene(sin_entrada.error, "NOK2003"), "y lo dice con su código");
        comprobar(contiene(sin_entrada.error, "principal"), "nombra lo que falta");

        // Pero verificar no lo exige: una biblioteca no tiene por qué tenerlo.
        const Resultado verificado = invocar({"verificar", nooki::ruta_a_utf8(biblioteca)});
        comprobar(verificado.codigo == nooki::cli::EXITO, "verificar no exige «principal»");

        std::filesystem::remove_all(directorio, ignorado);
    }

    caso("formatear");
    {
        const std::filesystem::path directorio =
            std::filesystem::temp_directory_path() / "nooki-formatear";
        std::error_code ignorado;
        std::filesystem::create_directories(directorio, ignorado);
        const std::filesystem::path archivo = directorio / "desordenado.oki";
        {
            std::ofstream flujo(archivo, std::ios::binary);
            flujo << "funcion principal() -> entero {\n"
                     "        variable x = 1\n"
                     "   retornar x\n"
                     "}\n";
        }

        const std::string ruta = nooki::ruta_a_utf8(archivo);
        const Resultado resultado = invocar({"formatear", ruta});
        comprobar(resultado.codigo == nooki::cli::EXITO, "formatea sin error");
        comprobar(contiene(resultado.salida, "formateado"), "avisa de lo que ha hecho");

        std::ifstream lectura(archivo, std::ios::binary);
        std::ostringstream contenido;
        contenido << lectura.rdbuf();
        const std::string texto = contenido.str();
        comprobar(texto.find("    variable x = 1") != std::string::npos,
                  "deja la variable con cuatro espacios");
        comprobar(texto.find("    retornar x") != std::string::npos,
                  "deja el retorno al mismo nivel");

        // Un texto multilínea no se toca: su sangría es contenido.
        {
            std::ofstream flujo(archivo, std::ios::binary | std::ios::trunc);
            flujo << "funcion principal() -> entero {\n"
                     "    variable t = \"\"\"linea uno\n"
                     "  linea dos\"\"\"\n"
                     "    retornar 0\n"
                     "}\n";
        }
        (void)invocar({"formatear", ruta});
        std::ifstream lectura_texto(archivo, std::ios::binary);
        std::ostringstream con_texto;
        con_texto << lectura_texto.rdbuf();
        comprobar(con_texto.str().find("  linea dos") != std::string::npos,
                  "el texto multilínea conserva su sangría");
        {
            std::ofstream flujo(archivo, std::ios::binary | std::ios::trunc);
            flujo << "funcion principal() -> entero {\n"
                     "        variable x = 1\n"
                     "   retornar x\n"
                     "}\n";
        }
        (void)invocar({"formatear", ruta});

        // Formatear dos veces no cambia nada, y `--comprobar` lo detecta.
        const Resultado segunda = invocar({"formatear", ruta, "--comprobar"});
        comprobar(segunda.codigo == nooki::cli::EXITO, "ya estaba formateado");

        std::filesystem::remove_all(directorio, ignorado);
    }

    const std::string version_esperada = std::string("nooki ") + nooki::version::TEXTO;

    caso("compilar sin archivo");
    {
        const Resultado resultado = invocar({"compilar"});
        comprobar(resultado.codigo == nooki::cli::USO_INCORRECTO, "devuelve uso incorrecto");
        comprobar(contiene(resultado.error, "uso: nooki compilar"), "explica cómo se usa");
    }

    caso("compilar con -o sin ruta");
    {
        const Resultado resultado = invocar({"compilar", "x.oki", "-o"});
        comprobar(resultado.codigo == nooki::cli::USO_INCORRECTO, "devuelve uso incorrecto");
        comprobar(contiene(resultado.error, "falta la ruta"), "dice qué falta");
    }

    caso("compilar un archivo que no existe");
    {
        const Resultado resultado = invocar({"compilar", "no-existe-jamas.oki"});
        comprobar(resultado.codigo == nooki::cli::DATOS_INCORRECTOS, "devuelve datos incorrectos");
        comprobar(contiene(resultado.error, "NOK0001"), "lo marca con NOK0001");
    }

    caso("version");
    {
        const Resultado resultado = invocar({"version"});
        comprobar(resultado.codigo == nooki::cli::EXITO, "devuelve éxito");
        comprobar(contiene(resultado.salida, version_esperada), "imprime la versión");
        comprobar(resultado.error.empty(), "no escribe en la salida de error");
    }

    caso("--version y -v");
    comprobar(invocar({"--version"}).codigo == nooki::cli::EXITO, "--version devuelve éxito");
    comprobar(invocar({"-v"}).codigo == nooki::cli::EXITO, "-v devuelve éxito");

    caso("ayuda");
    {
        const Resultado resultado = invocar({"ayuda"});
        comprobar(resultado.codigo == nooki::cli::EXITO, "devuelve éxito");
        comprobar(contiene(resultado.salida, "Uso:"), "explica el uso");
        comprobar(contiene(resultado.salida, "Códigos de salida"),
                  "documenta los códigos de salida");
    }

    caso("sin argumentos");
    {
        const Resultado resultado = invocar({});
        comprobar(resultado.codigo == nooki::cli::EXITO, "devuelve éxito");
        comprobar(contiene(resultado.salida, "Comandos:"), "muestra la ayuda");
        comprobar(resultado.error.empty(), "no escribe en la salida de error");
    }

    caso("la ayuda incluye la tabla de comandos");
    {
        const std::string ayuda = invocar({"ayuda"}).salida;
        bool todos_presentes = true;
        for (const nooki::cli::Comando& comando : nooki::cli::COMANDOS) {
            if (!contiene(ayuda, comando.nombre)) {
                todos_presentes = false;
                std::cerr << "    falta en la ayuda: " << comando.nombre << '\n';
            }
        }
        comprobar(todos_presentes, "aparecen todos los comandos");
    }

    caso("comando inexistente");
    {
        const Resultado resultado = invocar({"compilra"});
        comprobar(resultado.codigo == nooki::cli::USO_INCORRECTO, "devuelve 64");
        comprobar(contiene(resultado.error, "no existe"), "explica el error");
        comprobar(contiene(resultado.error, "compilar"), "sugiere el comando correcto");
    }

    caso("opción inexistente");
    {
        const Resultado resultado = invocar({"--turbio"});
        comprobar(resultado.codigo == nooki::cli::USO_INCORRECTO, "devuelve 64");
        comprobar(contiene(resultado.error, "--turbio"), "menciona la opción");
    }

    // `ejecutar` compila y lanza el binario. En Unix la consola no busca en el
    // directorio actual, así que un binario llamado como el fuente necesita
    // «./»; esta prueba lo cubre en las dos plataformas.
    caso("ejecutar compila y lanza");
    {
        const std::filesystem::path carpeta =
            std::filesystem::temp_directory_path() / "nooki-cli-ejecutar";
        std::filesystem::remove_all(carpeta);
        std::filesystem::create_directories(carpeta);
        const std::filesystem::path fuente = carpeta / "saluda.oki";
        {
            std::ofstream archivo(fuente);
            archivo << "funcion principal() -> entero {\n"
                       "    imprimir(\"saludo desde el binario\")\n"
                       "    retornar 0\n"
                       "}\n";
        }

        // Se ejecuta desde la carpeta, con el nombre a secas: así el binario se
        // llama «saluda» y sin el «./» el intérprete no lo encuentra en Unix.
        const std::filesystem::path antes = std::filesystem::current_path();
        std::filesystem::current_path(carpeta);
        const Resultado resultado = invocar({"ejecutar", "saluda.oki"});
        // La salida del programa va a la consola, no al flujo capturado; lo que
        // distingue el fallo es el código: sin el «./», el intérprete no
        // encuentra el binario y devuelve 127.
        comprobar(resultado.codigo == nooki::cli::EXITO, "compila y ejecuta sin error");
        comprobar(resultado.error.empty(), "no hay mensaje de error");

        // Los argumentos que van detrás del fuente llegan al programa: este
        // devuelve cuántos recibió, así que el código de salida lo dice.
        {
            std::ofstream archivo(fuente);
            archivo << "usar sistema\n"
                       "\n"
                       "funcion principal() -> entero {\n"
                       "    retornar sistema.cuantos_argumentos()\n"
                       "}\n";
        }
        const Resultado con_argumentos = invocar({"ejecutar", "saluda.oki", "uno", "dos"});
        comprobar(con_argumentos.codigo == 2, "el programa recibe los dos argumentos");
        std::filesystem::current_path(antes);
        std::filesystem::remove_all(carpeta);
    }

    std::cout << "\n  " << (comprobaciones - fallos) << "/" << comprobaciones
              << " comprobaciones correctas\n";
    return fallos == 0 ? 0 : 1;
}
