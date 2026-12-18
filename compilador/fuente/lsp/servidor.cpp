#include "nooki/lsp/servidor.hpp"

#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>

#include "nooki/diagnostico/catalogo.hpp"
#include "nooki/diagnostico/emisor.hpp"
#include "nooki/diagnostico/gestor_fuentes.hpp"
#include "nooki/formato/formateador.hpp"
#include "nooki/lexico/lexer.hpp"
#include "nooki/lsp/json.hpp"
#include "nooki/semantico/verificaciones.hpp"
#include "nooki/sintactico/parser.hpp"

namespace nooki::lsp {
namespace {

/// Lee un mensaje del protocolo: cabeceras, línea en blanco y cuerpo.
bool leer_mensaje(std::istream& entrada, std::string& cuerpo) {
    std::size_t longitud = 0;
    bool hay_longitud = false;

    std::string linea;
    while (std::getline(entrada, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (linea.empty()) {
            break;
        }
        const std::string_view vista(linea);
        if (vista.rfind("Content-Length:", 0) == 0) {
            longitud = static_cast<std::size_t>(
                std::strtoul(std::string(vista.substr(15)).c_str(), nullptr, 10));
            hay_longitud = true;
        }
    }

    if (!hay_longitud || longitud == 0) {
        return false;
    }

    cuerpo.resize(longitud);
    entrada.read(cuerpo.data(), static_cast<std::streamsize>(longitud));
    return entrada.gcount() == static_cast<std::streamsize>(longitud);
}

void escribir_mensaje(std::ostream& salida, const Json& mensaje) {
    const std::string cuerpo = mensaje.escribir();
    salida << "Content-Length: " << cuerpo.size() << "\r\n\r\n" << cuerpo;
    salida.flush();
}

/// Diagnósticos de un documento, ya en el formato que espera el editor.
Json diagnosticos_de(std::string_view texto) {
    diagnostico::GestorFuentes fuentes;
    diagnostico::Emisor emisor;
    const auto archivo = fuentes.anadir("documento.oki", std::string(texto));

    lexico::Lexer lexer(fuentes, archivo, emisor);
    const auto tokens = lexer.todos();
    if (!emisor.hay_errores()) {
        sintactico::Parser parser(fuentes, archivo, emisor, tokens);
        const sintactico::Programa programa = parser.analizar();
        if (!emisor.hay_errores()) {
            semantico::verificar(programa, emisor);
        }
    }

    Json lista = Json::arreglo();
    for (const diagnostico::Diagnostico& dato : emisor.diagnosticos()) {
        const auto ubicacion_inicio = fuentes.ubicar(archivo, dato.span().inicio);
        const auto ubicacion_fin = fuentes.ubicar(archivo, dato.span().fin);

        Json rango = Json::objeto();
        Json desde = Json::objeto();
        desde.poner("line", static_cast<int>(ubicacion_inicio.linea) - 1);
        desde.poner("character", static_cast<int>(ubicacion_inicio.columna) - 1);
        Json hasta = Json::objeto();
        hasta.poner("line", static_cast<int>(ubicacion_fin.linea) - 1);
        hasta.poner("character", static_cast<int>(ubicacion_fin.columna) -
                                     (ubicacion_fin.linea == ubicacion_inicio.linea ? 1 : 0));
        rango.poner("start", std::move(desde));
        rango.poner("end", std::move(hasta));

        Json diagnostico_json = Json::objeto();
        diagnostico_json.poner("range", std::move(rango));
        diagnostico_json.poner("severity",
                               dato.gravedad() == diagnostico::Gravedad::Error ? Json(1) : Json(2));
        diagnostico_json.poner("code", Json(std::string(dato.codigo())));
        diagnostico_json.poner("source", Json("nooki"));

        std::string mensaje =
            diagnostico::componer(dato.codigo(), dato.parametros(), diagnostico::Idioma::Espanol);
        for (const std::string& nota : dato.notas()) {
            mensaje += "\n= nota: " + nota;
        }
        for (const std::string& ayuda : dato.ayudas()) {
            mensaje += "\n= ayuda: " + ayuda;
        }
        diagnostico_json.poner("message", Json(std::move(mensaje)));

        lista.poner({}, std::move(diagnostico_json));
    }
    return lista;
}

/// Palabras del lenguaje, para ofrecerlas al escribir.
const char* const PALABRAS[] = {
    "funcion",    "variable", "constante",  "retornar",  "si",       "sino",     "mientras",
    "para",       "en",       "romper",     "continuar", "coincide", "caso",     "clase",
    "estructura", "rasgo",    "implementa", "hereda",    "publico",  "privado",  "nuevo",
    "este",       "usar",     "como",       "externo",   "inseguro", "asm",      "verdadero",
    "falso",      "nulo",     "entero",     "texto",     "flotante", "booleano", "caracter",
    "vacio",      "Vector",   "Mapa",       "Caja",      "resultado"};

/// Nombres declarados en el documento: tipos, funciones y variables conocidas.
void recoger_nombres(const sintactico::Programa& programa, std::vector<std::string>& salida) {
    for (const sintactico::DefinicionTipo& tipo : programa.tipos) {
        salida.emplace_back(tipo.nombre);
    }
    for (const sintactico::Funcion& funcion : programa.funciones) {
        if (funcion.modulo.empty()) {
            salida.emplace_back(funcion.nombre);
        }
    }
    for (const sintactico::Enumeracion& enumeracion : programa.enumeraciones) {
        salida.emplace_back(enumeracion.nombre);
    }
}

/// Palabra completa que hay en esa posición del documento.
std::string palabra_en(const std::string& texto, int linea, int columna) {
    std::size_t inicio_linea = 0;
    int linea_actual = 0;
    for (std::size_t i = 0; i < texto.size(); ++i) {
        if (texto[i] == '\n') {
            if (linea_actual == linea) {
                break;
            }
            ++linea_actual;
            inicio_linea = i + 1;
        }
    }
    if (linea_actual != linea) {
        return {};
    }
    std::size_t fin_linea = texto.find('\n', inicio_linea);
    if (fin_linea == std::string::npos) {
        fin_linea = texto.size();
    }
    const auto vale = [](unsigned char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
               c == '_' || c >= 0x80;
    };
    std::size_t centro = inicio_linea + static_cast<std::size_t>(columna);
    if (centro > fin_linea) {
        return {};
    }
    std::size_t desde = centro;
    while (desde > inicio_linea && vale(static_cast<unsigned char>(texto[desde - 1]))) {
        --desde;
    }
    std::size_t hasta = centro;
    while (hasta < fin_linea && vale(static_cast<unsigned char>(texto[hasta]))) {
        ++hasta;
    }
    if (desde == hasta) {
        return {};
    }
    return texto.substr(desde, hasta - desde);
}

/// Declaraciones de variables y parámetros del documento, con su nombre.
struct Declaracion {
    std::string nombre;
    diagnostico::Span span;
};

void recoger_declaraciones_de(const std::vector<sintactico::Sentencia>& cuerpo,
                              std::vector<Declaracion>& salida) {
    for (const sintactico::Sentencia& sentencia : cuerpo) {
        if ((sentencia.tipo == sintactico::TipoSentencia::Variable ||
             sentencia.tipo == sintactico::TipoSentencia::Constante) &&
            !sentencia.nombre.empty()) {
            salida.push_back({std::string(sentencia.nombre), sentencia.span});
        }
        if (sentencia.tipo == sintactico::TipoSentencia::Para && !sentencia.nombre.empty()) {
            salida.push_back({std::string(sentencia.nombre), sentencia.span});
        }
        recoger_declaraciones_de(sentencia.cuerpo, salida);
        recoger_declaraciones_de(sentencia.sino, salida);
        for (const sintactico::Rama& rama : sentencia.ramas) {
            recoger_declaraciones_de(rama.cuerpo, salida);
        }
    }
}

/// Prefijo que se está escribiendo antes del cursor.
std::string prefijo_en(const std::string& texto, int linea, int columna) {
    int linea_actual = 0;
    std::size_t inicio = 0;
    for (std::size_t i = 0; i < texto.size(); ++i) {
        if (texto[i] == '\n') {
            if (linea_actual == linea) {
                break;
            }
            ++linea_actual;
            inicio = i + 1;
        }
    }
    if (linea_actual != linea) {
        return {};
    }
    const std::size_t hasta = inicio + static_cast<std::size_t>(columna);
    if (hasta > texto.size()) {
        return {};
    }
    std::size_t desde = hasta;
    while (desde > inicio) {
        const unsigned char c = static_cast<unsigned char>(texto[desde - 1]);
        const bool vale = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                          (c >= '0' && c <= '9') || c == '_' || c >= 0x80;
        if (!vale) {
            break;
        }
        --desde;
    }
    return texto.substr(desde, hasta - desde);
}

// --- Resaltado semántico -------------------------------------------------

/// Índices de la leyenda de tipos de token del protocolo.
constexpr int TS_ESPACIO = 0;
constexpr int TS_TIPO = 1;
constexpr int TS_CLASE = 2;
constexpr int TS_ENUMERACION = 3;
constexpr int TS_INTERFAZ = 4;
constexpr int TS_ESTRUCTURA = 5;
constexpr int TS_PARAMETRO_TIPO = 6;
constexpr int TS_PARAMETRO = 7;
constexpr int TS_VARIABLE = 8;
constexpr int TS_PROPIEDAD = 9;
constexpr int TS_MIEMBRO_ENUM = 10;
constexpr int TS_FUNCION = 11;
constexpr int TS_METODO = 12;
constexpr int TS_MACRO = 13;

const char* const TIPOS_SEMANTICOS[] = {
    "namespace", "type",     "class",    "enum",       "interface", "struct", "typeParameter",
    "parameter", "variable", "property", "enumMember", "function",  "method", "macro"};
const char* const MODIFICADORES_SEMANTICOS[] = {"declaration", "definition", "readonly",
                                                "static",      "deprecated", "defaultLibrary"};
constexpr int MOD_DECLARACION = 1 << 0;
constexpr int MOD_DEFINICION = 1 << 1;
constexpr int MOD_SOLO_LECTURA = 1 << 2;
constexpr int MOD_ESTATICO = 1 << 3;

struct ClaseToken {
    int tipo = -1;
    int modificadores = 0;
};

/// Nombres conocidos del documento por clase, para clasificar los usos.
struct TablaSemantica {
    std::map<std::string, ClaseToken> locales;
    std::map<std::string, ClaseToken> funciones;
    std::map<std::string, ClaseToken> tipos;
    std::map<std::string, ClaseToken> miembros;
    std::map<std::string, ClaseToken> variantes;
    std::map<std::string, ClaseToken> globales;
    std::set<std::string> espacios;
    std::set<std::string> parametros_tipo;
};

/// Recorre el AST y marca el token del nombre de cada declaración; de paso
/// apunta los nombres para clasificar los usos.
struct RecolectorSemantico {
    const std::vector<lexico::Token>& tokens;
    std::vector<int>& tipos;
    std::vector<int>& mods;
    TablaSemantica& tabla;

    RecolectorSemantico(const std::vector<lexico::Token>& t, std::vector<int>& ti,
                        std::vector<int>& m, TablaSemantica& ta)
        : tokens(t), tipos(ti), mods(m), tabla(ta) {}

    /// El nombre de la declaración es el primer identificador con ese nombre que
    /// empieza dentro del span de la declaración.
    void declarar(diagnostico::Span span, std::string_view nombre, ClaseToken clase) {
        if (nombre.empty()) {
            return;
        }
        for (std::size_t i = 0; i < tokens.size(); ++i) {
            const lexico::Token& token = tokens[i];
            if (token.span.inicio < span.inicio) {
                continue;
            }
            if (token.tipo == lexico::TipoToken::Identificador && token.lexema == nombre) {
                if (tipos[i] < 0) {
                    tipos[i] = clase.tipo;
                    mods[i] = clase.modificadores;
                }
                return;
            }
        }
    }

    void parametros(const std::vector<sintactico::Parametro>& lista) {
        for (const sintactico::Parametro& parametro : lista) {
            if (parametro.nombre.empty()) {
                continue;
            }
            declarar(parametro.span, parametro.nombre, {TS_PARAMETRO, MOD_DECLARACION});
            tabla.locales[std::string(parametro.nombre)] = {TS_PARAMETRO, 0};
        }
    }

    void sentencias(const std::vector<sintactico::Sentencia>& cuerpo) {
        for (const sintactico::Sentencia& sentencia : cuerpo) {
            if (sentencia.tipo == sintactico::TipoSentencia::Variable &&
                !sentencia.nombre.empty()) {
                declarar(sentencia.span, sentencia.nombre, {TS_VARIABLE, MOD_DECLARACION});
                tabla.locales[std::string(sentencia.nombre)] = {TS_VARIABLE, 0};
            } else if (sentencia.tipo == sintactico::TipoSentencia::Constante &&
                       !sentencia.nombre.empty()) {
                declarar(sentencia.span, sentencia.nombre,
                         {TS_VARIABLE, MOD_DECLARACION | MOD_SOLO_LECTURA});
                tabla.locales[std::string(sentencia.nombre)] = {TS_VARIABLE, MOD_SOLO_LECTURA};
            } else if (sentencia.tipo == sintactico::TipoSentencia::Para) {
                if (!sentencia.indice.empty()) {
                    declarar(sentencia.span, sentencia.indice, {TS_VARIABLE, MOD_DECLARACION});
                    tabla.locales[std::string(sentencia.indice)] = {TS_VARIABLE, 0};
                }
                if (!sentencia.nombre.empty()) {
                    declarar(sentencia.span, sentencia.nombre, {TS_VARIABLE, MOD_DECLARACION});
                    tabla.locales[std::string(sentencia.nombre)] = {TS_VARIABLE, 0};
                }
            } else if (sentencia.tipo == sintactico::TipoSentencia::Coincide) {
                for (const sintactico::Rama& rama : sentencia.ramas) {
                    for (const std::string_view ligadura : rama.patron.ligaduras) {
                        tabla.locales[std::string(ligadura)] = {TS_VARIABLE, 0};
                    }
                    sentencias(rama.cuerpo);
                }
            }
            sentencias(sentencia.cuerpo);
            sentencias(sentencia.sino);
        }
    }
};

void recoger_programa(const sintactico::Programa& programa, RecolectorSemantico& r,
                      TablaSemantica& tabla) {
    for (const sintactico::AliasTipo& alias : programa.alias_tipos) {
        r.declarar(alias.span, alias.nombre, {TS_TIPO, MOD_DECLARACION | MOD_DEFINICION});
        tabla.tipos[std::string(alias.nombre)] = {TS_TIPO, 0};
    }
    for (const sintactico::Constante& constante : programa.constantes) {
        r.declarar(constante.span, constante.nombre,
                   {TS_VARIABLE, MOD_DECLARACION | MOD_SOLO_LECTURA});
        tabla.globales[std::string(constante.nombre)] = {TS_VARIABLE, MOD_SOLO_LECTURA};
    }
    for (const std::string_view uso : programa.usos) {
        tabla.espacios.insert(std::string(uso));
    }
    for (const sintactico::AliasModulo& alias : programa.alias_modulos) {
        tabla.espacios.insert(std::string(alias.alias));
    }
    for (const sintactico::Funcion& funcion : programa.funciones) {
        if (!funcion.es_propiedad) {
            r.declarar(funcion.span, funcion.nombre,
                       {TS_FUNCION, MOD_DECLARACION | MOD_DEFINICION});
            tabla.funciones[std::string(funcion.nombre)] = {TS_FUNCION, 0};
        } else {
            r.declarar(funcion.span, funcion.nombre, {TS_PROPIEDAD, MOD_DECLARACION});
            tabla.miembros[std::string(funcion.nombre)] = {TS_PROPIEDAD, 0};
        }
        for (const std::string_view parametro_tipo : funcion.tipo_parametros) {
            tabla.parametros_tipo.insert(std::string(parametro_tipo));
        }
        r.parametros(funcion.parametros);
        r.sentencias(funcion.cuerpo);
    }
    for (const sintactico::DefinicionTipo& definicion : programa.tipos) {
        const int tipo = definicion.es_clase ? TS_CLASE : TS_ESTRUCTURA;
        r.declarar(definicion.span, definicion.nombre, {tipo, MOD_DECLARACION | MOD_DEFINICION});
        tabla.tipos[std::string(definicion.nombre)] = {tipo, 0};
        for (const std::string_view parametro_tipo : definicion.tipo_parametros) {
            tabla.parametros_tipo.insert(std::string(parametro_tipo));
        }
        for (const sintactico::Campo& campo : definicion.campos) {
            r.declarar(campo.span, campo.nombre, {TS_PROPIEDAD, MOD_DECLARACION});
            tabla.miembros[std::string(campo.nombre)] = {TS_PROPIEDAD, 0};
        }
        for (const sintactico::Funcion& metodo : definicion.metodos) {
            if (!metodo.es_establecer) {
                const ClaseToken clase =
                    metodo.es_propiedad
                        ? ClaseToken{TS_PROPIEDAD, MOD_DECLARACION | MOD_DEFINICION}
                        : ClaseToken{TS_METODO, MOD_DECLARACION | MOD_DEFINICION |
                                                    (metodo.es_estatica ? MOD_ESTATICO : 0)};
                r.declarar(metodo.span, metodo.nombre, clase);
                tabla.miembros[std::string(metodo.nombre)] = {
                    metodo.es_propiedad ? TS_PROPIEDAD : TS_METODO, 0};
            }
            for (const std::string_view parametro_tipo : metodo.tipo_parametros) {
                tabla.parametros_tipo.insert(std::string(parametro_tipo));
            }
            r.parametros(metodo.parametros);
            r.sentencias(metodo.cuerpo);
        }
    }
    for (const sintactico::Enumeracion& enumeracion : programa.enumeraciones) {
        r.declarar(enumeracion.span, enumeracion.nombre,
                   {TS_ENUMERACION, MOD_DECLARACION | MOD_DEFINICION});
        tabla.tipos[std::string(enumeracion.nombre)] = {TS_ENUMERACION, 0};
        for (const sintactico::Variante& variante : enumeracion.variantes) {
            r.declarar(variante.span, variante.nombre, {TS_MIEMBRO_ENUM, MOD_DECLARACION});
            tabla.variantes[std::string(variante.nombre)] = {TS_MIEMBRO_ENUM, 0};
            for (const sintactico::Campo& campo : variante.campos) {
                r.declarar(campo.span, campo.nombre, {TS_PROPIEDAD, MOD_DECLARACION});
                tabla.miembros[std::string(campo.nombre)] = {TS_PROPIEDAD, 0};
            }
        }
    }
    for (const sintactico::Rasgo& rasgo : programa.rasgos) {
        r.declarar(rasgo.span, rasgo.nombre, {TS_INTERFAZ, MOD_DECLARACION | MOD_DEFINICION});
        tabla.tipos[std::string(rasgo.nombre)] = {TS_INTERFAZ, 0};
        for (const sintactico::Funcion& metodo : rasgo.metodos) {
            if (!metodo.es_propiedad) {
                r.declarar(metodo.span, metodo.nombre, {TS_METODO, MOD_DECLARACION});
                tabla.miembros[std::string(metodo.nombre)] = {TS_METODO, 0};
            }
            r.parametros(metodo.parametros);
            r.sentencias(metodo.cuerpo);
        }
    }
}

/// Clasifica los identificadores que no son la declaración de nada.
void clasificar_usos(const std::vector<lexico::Token>& tokens, const TablaSemantica& tabla,
                     std::vector<int>& tipos, std::vector<int>& mods) {
    const auto vecino = [&](long long desde, int paso) -> long long {
        long long j = desde;
        while (j >= 0 && j < static_cast<long long>(tokens.size())) {
            const lexico::TipoToken tipo = tokens[static_cast<std::size_t>(j)].tipo;
            if (tipo != lexico::TipoToken::NuevaLinea && tipo != lexico::TipoToken::Documentacion) {
                return j;
            }
            j += paso;
        }
        return -1;
    };
    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const lexico::Token& token = tokens[i];
        if (token.tipo != lexico::TipoToken::Identificador || tipos[i] >= 0) {
            continue;
        }
        const std::string nombre(token.lexema);
        const long long antes = vecino(static_cast<long long>(i) - 1, -1);
        const long long despues = vecino(static_cast<long long>(i) + 1, 1);
        const bool tras_punto =
            antes >= 0 &&
            tokens[static_cast<std::size_t>(antes)].tipo == lexico::TipoToken::Operador &&
            (tokens[static_cast<std::size_t>(antes)].lexema == "." ||
             tokens[static_cast<std::size_t>(antes)].lexema == "?.");
        if (tras_punto) {
            if (const auto variante = tabla.variantes.find(nombre);
                variante != tabla.variantes.end()) {
                tipos[i] = variante->second.tipo;
                mods[i] = variante->second.modificadores;
                continue;
            }
            if (const auto miembro = tabla.miembros.find(nombre); miembro != tabla.miembros.end()) {
                tipos[i] = miembro->second.tipo;
                mods[i] = miembro->second.modificadores;
                continue;
            }
            const bool llamada =
                despues >= 0 && tokens[static_cast<std::size_t>(despues)].lexema == "(";
            // `modulo.funcion(...)`: el objeto es un módulo.
            bool tras_modulo = false;
            if (antes >= 0) {
                const long long objeto = vecino(antes - 1, -1);
                if (objeto >= 0) {
                    tras_modulo = tabla.espacios.count(std::string(
                                      tokens[static_cast<std::size_t>(objeto)].lexema)) != 0;
                }
            }
            tipos[i] = llamada ? (tras_modulo ? TS_FUNCION : TS_METODO) : TS_PROPIEDAD;
            continue;
        }
        if (const auto local = tabla.locales.find(nombre); local != tabla.locales.end()) {
            tipos[i] = local->second.tipo;
            mods[i] = local->second.modificadores;
        } else if (const auto funcion = tabla.funciones.find(nombre);
                   funcion != tabla.funciones.end()) {
            tipos[i] = funcion->second.tipo;
            mods[i] = funcion->second.modificadores;
        } else if (tabla.parametros_tipo.count(nombre) != 0) {
            tipos[i] = TS_PARAMETRO_TIPO;
        } else if (const auto tipo = tabla.tipos.find(nombre); tipo != tabla.tipos.end()) {
            tipos[i] = tipo->second.tipo;
            mods[i] = tipo->second.modificadores;
        } else if (const auto variante = tabla.variantes.find(nombre);
                   variante != tabla.variantes.end()) {
            tipos[i] = variante->second.tipo;
            mods[i] = variante->second.modificadores;
        } else if (const auto global = tabla.globales.find(nombre);
                   global != tabla.globales.end()) {
            tipos[i] = global->second.tipo;
            mods[i] = global->second.modificadores;
        } else if (const auto miembro = tabla.miembros.find(nombre);
                   miembro != tabla.miembros.end()) {
            // Nombre de campo en una construcción: `punto { x: 1, y: 2 }`.
            tipos[i] = miembro->second.tipo;
        } else if (tabla.espacios.count(nombre) != 0) {
            tipos[i] = TS_ESPACIO;
        }
    }
}

/// Respuesta de `textDocument/semanticTokens/full`: `{ "data": [...] }`.
Json tokens_semanticos_de(std::string_view texto) {
    Json resultado = Json::objeto();
    Json datos = Json::arreglo();

    diagnostico::GestorFuentes fuentes;
    diagnostico::Emisor emisor;
    const auto archivo = fuentes.anadir("documento.oki", std::string(texto));
    lexico::Lexer lexer(fuentes, archivo, emisor);
    const auto tokens = lexer.todos();
    if (!tokens.empty()) {
        sintactico::Parser parser(fuentes, archivo, emisor, tokens);
        const sintactico::Programa programa = parser.analizar();

        std::vector<int> tipos(tokens.size(), -1);
        std::vector<int> mods(tokens.size(), 0);
        TablaSemantica tabla;
        RecolectorSemantico recolector(tokens, tipos, mods, tabla);
        recoger_programa(programa, recolector, tabla);
        clasificar_usos(tokens, tabla, tipos, mods);

        int linea_previa = 0;
        int caracter_previo = 0;
        for (std::size_t i = 0; i < tokens.size(); ++i) {
            if (tipos[i] < 0) {
                continue;
            }
            const auto inicio = fuentes.ubicar(archivo, tokens[i].span.inicio);
            const auto fin = fuentes.ubicar(archivo, tokens[i].span.fin);
            if (inicio.linea != fin.linea) {
                continue;
            }
            const int linea = static_cast<int>(inicio.linea) - 1;
            const int caracter = static_cast<int>(inicio.columna) - 1;
            const int largo = static_cast<int>(fin.columna - inicio.columna);
            if (largo <= 0) {
                continue;
            }
            const int delta_linea = linea - linea_previa;
            const int delta_caracter = delta_linea == 0 ? caracter - caracter_previo : caracter;
            datos.poner({}, Json(delta_linea));
            datos.poner({}, Json(delta_caracter));
            datos.poner({}, Json(largo));
            datos.poner({}, Json(tipos[i]));
            datos.poner({}, Json(mods[i]));
            linea_previa = linea;
            caracter_previo = caracter;
        }
    }
    resultado.poner("data", std::move(datos));
    return resultado;
}

}  // namespace

int servir(std::istream& entrada, std::ostream& salida) {
    bool terminado = false;
    std::map<std::string, std::string> documentos;
    while (!terminado) {
        std::string cuerpo;
        if (!leer_mensaje(entrada, cuerpo)) {
            break;
        }

        Json mensaje;
        if (!Json::leer(cuerpo, mensaje) || !mensaje.es_objeto()) {
            continue;
        }

        const std::string metodo = mensaje.campo("method").cadena();
        const Json& identificador = mensaje.campo("id");
        const Json& parametros = mensaje.campo("params");

        auto responder = [&](Json resultado) {
            Json respuesta = Json::objeto();
            respuesta.poner("jsonrpc", Json("2.0"));
            respuesta.poner("id", identificador);
            respuesta.poner("result", std::move(resultado));
            escribir_mensaje(salida, respuesta);
        };

        if (metodo == "initialize") {
            Json capacidades = Json::objeto();
            Json sincronizacion = Json::objeto();
            sincronizacion.poner("openClose", Json(true));
            sincronizacion.poner("change", Json(1));  // 1 = completo
            capacidades.poner("textDocumentSync", std::move(sincronizacion));
            // El carácter que dispara el autocompletado no hace falta: el editor
            // pide la lista y aquí se filtra por el prefijo.
            Json completado = Json::objeto();
            completado.poner("triggerCharacters", Json::arreglo());
            capacidades.poner("completionProvider", std::move(completado));
            capacidades.poner("definitionProvider", Json(true));
            capacidades.poner("documentFormattingProvider", Json(true));
            Json resaltado = Json::objeto();
            Json leyenda = Json::objeto();
            Json lista_tipos = Json::arreglo();
            for (const char* tipo : TIPOS_SEMANTICOS) {
                lista_tipos.poner({}, Json(tipo));
            }
            Json lista_modificadores = Json::arreglo();
            for (const char* modificador : MODIFICADORES_SEMANTICOS) {
                lista_modificadores.poner({}, Json(modificador));
            }
            leyenda.poner("tokenTypes", std::move(lista_tipos));
            leyenda.poner("tokenModifiers", std::move(lista_modificadores));
            resaltado.poner("legend", std::move(leyenda));
            resaltado.poner("full", Json(true));
            capacidades.poner("semanticTokensProvider", std::move(resaltado));

            Json servidor = Json::objeto();
            servidor.poner("name", Json("nooki-lsp"));
            servidor.poner("version", Json("1.0.0"));

            Json resultado = Json::objeto();
            resultado.poner("capabilities", std::move(capacidades));
            resultado.poner("serverInfo", std::move(servidor));
            responder(std::move(resultado));
            continue;
        }

        if (metodo == "textDocument/didOpen" || metodo == "textDocument/didChange") {
            const Json& documento = parametros.campo("textDocument");
            std::string texto;
            if (metodo == "textDocument/didOpen") {
                texto = documento.campo("text").cadena();
            } else {
                const Json& cambios = parametros.campo("contentChanges");
                if (!cambios.elementos().empty()) {
                    texto = cambios.elementos().back().campo("text").cadena();
                }
            }

            documentos[documento.campo("uri").cadena()] = texto;

            Json aviso = Json::objeto();
            aviso.poner("jsonrpc", Json("2.0"));
            aviso.poner("method", Json("textDocument/publishDiagnostics"));
            Json contenido = Json::objeto();
            contenido.poner("uri", documento.campo("uri"));
            contenido.poner("diagnostics", diagnosticos_de(texto));
            aviso.poner("params", std::move(contenido));
            escribir_mensaje(salida, aviso);
            continue;
        }

        if (metodo == "textDocument/completion") {
            const Json& documento = parametros.campo("textDocument");
            const Json& posicion = parametros.campo("position");
            const int linea = posicion.campo("line").entero();
            const int columna = posicion.campo("character").entero();

            const std::string& uri = documento.campo("uri").cadena();
            const auto guardado = documentos.find(uri);
            if (guardado == documentos.end()) {
                responder(Json::arreglo());
                continue;
            }
            const std::string& texto = guardado->second;

            // Nombres del documento, si se puede analizar.
            std::vector<std::string> nombres;
            {
                diagnostico::GestorFuentes fuentes;
                diagnostico::Emisor emisor;
                const auto archivo = fuentes.anadir("documento.oki", texto);
                lexico::Lexer lexer(fuentes, archivo, emisor);
                const auto tokens = lexer.todos();
                if (!emisor.hay_errores()) {
                    sintactico::Parser parser(fuentes, archivo, emisor, tokens);
                    const sintactico::Programa programa = parser.analizar();
                    recoger_nombres(programa, nombres);
                }
            }

            const std::string prefijo = prefijo_en(texto, linea, columna);
            Json lista = Json::arreglo();
            auto anadir = [&](const std::string& texto_opcion, int clase) {
                if (!prefijo.empty() && texto_opcion.rfind(prefijo, 0) != 0) {
                    return;
                }
                if (prefijo.empty() && clase != 3 && clase != 14) {
                    return;  // sin prefijo solo se ofrecen palabras y funciones
                }
                Json opcion = Json::objeto();
                opcion.poner("label", Json(texto_opcion));
                opcion.poner("kind", Json(clase));
                lista.poner({}, std::move(opcion));
            };

            for (const char* palabra : PALABRAS) {
                anadir(palabra, 14);  // 14 = palabra clave
            }
            for (const std::string& nombre : nombres) {
                anadir(nombre, 3);  // 3 = función
            }

            responder(std::move(lista));
            continue;
        }

        if (metodo == "textDocument/definition") {
            const Json& documento = parametros.campo("textDocument");
            const Json& posicion = parametros.campo("position");
            const std::string& uri = documento.campo("uri").cadena();
            const auto guardado = documentos.find(uri);
            if (guardado == documentos.end()) {
                responder(Json());
                continue;
            }
            const std::string& texto = guardado->second;
            const std::string palabra = palabra_en(texto, posicion.campo("line").entero(),
                                                   posicion.campo("character").entero());
            if (palabra.empty()) {
                responder(Json());
                continue;
            }

            diagnostico::GestorFuentes fuentes;
            diagnostico::Emisor emisor;
            const auto archivo = fuentes.anadir("documento.oki", texto);
            lexico::Lexer lexer(fuentes, archivo, emisor);
            const auto tokens = lexer.todos();
            diagnostico::Span encontrado{};
            bool hay = false;
            if (!emisor.hay_errores()) {
                sintactico::Parser parser(fuentes, archivo, emisor, tokens);
                const sintactico::Programa programa = parser.analizar();
                for (const sintactico::Funcion& funcion : programa.funciones) {
                    if (funcion.nombre == palabra) {
                        encontrado = funcion.span;
                        hay = true;
                        break;
                    }
                }
                if (!hay) {
                    for (const sintactico::DefinicionTipo& tipo : programa.tipos) {
                        if (tipo.nombre == palabra) {
                            encontrado = tipo.span;
                            hay = true;
                            break;
                        }
                    }
                }
                if (!hay) {
                    for (const sintactico::Enumeracion& enumeracion : programa.enumeraciones) {
                        if (enumeracion.nombre == palabra) {
                            encontrado = enumeracion.span;
                            hay = true;
                            break;
                        }
                    }
                }
                if (!hay) {
                    // Variables y parámetros: se queda con la declaración más
                    // cercana por encima del cursor, que es la que está en juego.
                    std::vector<Declaracion> declaraciones;
                    for (const sintactico::Funcion& funcion : programa.funciones) {
                        for (const sintactico::Parametro& parametro : funcion.parametros) {
                            declaraciones.push_back(
                                {std::string(parametro.nombre), parametro.span});
                        }
                        recoger_declaraciones_de(funcion.cuerpo, declaraciones);
                    }
                    const int linea_cursor = posicion.campo("line").entero();
                    for (const Declaracion& declaracion : declaraciones) {
                        if (declaracion.nombre != palabra) {
                            continue;
                        }
                        const auto donde = fuentes.ubicar(archivo, declaracion.span.inicio);
                        if (static_cast<int>(donde.linea) - 1 > linea_cursor) {
                            continue;
                        }
                        if (!hay || declaracion.span.inicio > encontrado.inicio) {
                            encontrado = declaracion.span;
                            hay = true;
                        }
                    }
                }
            }
            if (!hay) {
                responder(Json());
                continue;
            }

            const auto inicio = fuentes.ubicar(archivo, encontrado.inicio);
            const auto fin = fuentes.ubicar(archivo, encontrado.fin);
            Json rango = Json::objeto();
            Json desde = Json::objeto();
            desde.poner("line", static_cast<int>(inicio.linea) - 1);
            desde.poner("character", static_cast<int>(inicio.columna) - 1);
            Json hasta = Json::objeto();
            hasta.poner("line", static_cast<int>(fin.linea) - 1);
            hasta.poner("character", static_cast<int>(fin.columna) - 1);
            rango.poner("start", std::move(desde));
            rango.poner("end", std::move(hasta));

            Json ubicacion = Json::objeto();
            ubicacion.poner("uri", documento.campo("uri"));
            ubicacion.poner("range", std::move(rango));
            responder(std::move(ubicacion));
            continue;
        }

        if (metodo == "textDocument/formatting") {
            const Json& documento = parametros.campo("textDocument");
            const std::string& uri = documento.campo("uri").cadena();
            const auto guardado = documentos.find(uri);
            if (guardado == documentos.end()) {
                responder(Json());
                continue;
            }
            const std::string formateado = formato::formatear(guardado->second);
            if (formateado == guardado->second) {
                responder(Json::arreglo());
                continue;
            }

            // Una sola edición: reemplaza el documento entero.
            const int lineas = static_cast<int>(
                std::count(guardado->second.begin(), guardado->second.end(), '\n'));
            Json rango = Json::objeto();
            Json desde = Json::objeto();
            desde.poner("line", Json(0));
            desde.poner("character", Json(0));
            Json hasta = Json::objeto();
            hasta.poner("line", Json(lineas + 1));
            hasta.poner("character", Json(0));
            rango.poner("start", std::move(desde));
            rango.poner("end", std::move(hasta));

            Json edicion = Json::objeto();
            edicion.poner("range", std::move(rango));
            edicion.poner("newText", Json(formateado));

            Json lista = Json::arreglo();
            lista.poner({}, std::move(edicion));
            responder(std::move(lista));
            continue;
        }

        if (metodo == "textDocument/semanticTokens/full") {
            const Json& documento = parametros.campo("textDocument");
            const std::string& uri = documento.campo("uri").cadena();
            const auto guardado = documentos.find(uri);
            if (guardado == documentos.end()) {
                Json vacio = Json::objeto();
                vacio.poner("data", Json::arreglo());
                responder(std::move(vacio));
                continue;
            }
            responder(tokens_semanticos_de(guardado->second));
            continue;
        }

        if (metodo == "shutdown") {
            responder(Json());
            continue;
        }

        if (metodo == "exit") {
            terminado = true;
            continue;
        }

        // Cualquier otro método con identificador recibe una respuesta nula.
        if (!identificador.es_objeto() && !identificador.cadena().empty()) {
            responder(Json());
        }
    }
    return 0;
}

}  // namespace nooki::lsp
