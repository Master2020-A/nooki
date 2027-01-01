#include "nooki/conductor/compilar.hpp"
#include "nooki/hilos/runtime.hpp"
#include "nooki/http/runtime.hpp"
#include "nooki/ia/runtime_ia.hpp"
#include "nooki/json/runtime.hpp"
#include "nooki/red/runtime.hpp"
#include "nooki/rutas.hpp"
#include "nooki/ui/runtime_ui.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

#include "nooki/diagnostico/codigos.hpp"
#include "nooki/entorno.hpp"
#include "nooki/generador/generador_c.hpp"
#include "nooki/lexico/lexer.hpp"
#include "nooki/proceso.hpp"
#include "nooki/semantico/verificaciones.hpp"
#include "nooki/sintactico/parser.hpp"

namespace nooki::conductor {
namespace {

#ifdef _WIN32
constexpr const char* NULO = "nul";
constexpr const char* EXTENSION_BINARIO = ".exe";
#else
constexpr const char* NULO = "/dev/null";
constexpr const char* EXTENSION_BINARIO = "";
#endif

std::string leer_archivo(const std::filesystem::path& ruta);

/// Biblioteca estándar mínima, escrita en Nooki y empaquetada con el compilador.
/// Archivo que se está compilando: un módulo no puede ser él mismo.
std::filesystem::path archivo_de_entrada;

/// Carpetas de dependencias donde buscar módulos, del manifiesto.
std::vector<std::filesystem::path> rutas_de_modulos;

/// ¿El programa usa el módulo de ventanas? Entonces hay que compilar su capa C.
bool hace_falta_ui = false;

/// ¿El programa usa tensores? Entonces hay que compilar su capa C.
bool hace_falta_ia = false;

/// ¿El programa usa hilos? Entonces hay que compilar su capa C.
bool hace_falta_hilos = false;

/// ¿El programa usa red? Entonces hay que compilar su capa C.
bool hace_falta_red = false;

/// ¿El programa usa JSON? Entonces hay que compilar su capa C.
bool hace_falta_json = false;

/// ¿El programa usa HTTP? Entonces hay que compilar su capa C.
bool hace_falta_http = false;

/// Cabeceras que se anteponen a todo archivo de runtime. Cada runtime se compila
/// como una unidad aparte, así que tiene que bastarse a sí mismo; anteponerlas
/// aquí evita el error de olvidar una (pasó tres veces).
constexpr std::string_view CABECERAS_RUNTIME =
    "#include <stddef.h>\n#include <stdint.h>\n#include <stdio.h>\n#include <stdlib.h>\n"
    "#include <string.h>\n";

std::string_view fuente_biblioteca(std::string_view modulo) {
    if (modulo == "aleatorio") {
        return R"nooki(// Biblioteca estándar: azar reproducible (xorshift de 64 bits).
externo funcion nooki_ia_aleatorio_semilla(semilla: entero) -> vacio
externo funcion nooki_ia_aleatorio_entero(desde: entero, hasta: entero) -> entero
externo funcion nooki_ia_aleatorio_flotante() -> flotante
externo funcion nooki_ia_aleatorio_normal(media: flotante, desviacion: flotante) -> flotante

// Fija la semilla. El mismo programa con la misma semilla da lo mismo.
publico funcion semilla(n: entero) -> vacio {
    nooki_ia_aleatorio_semilla(n)
}

// Entero uniforme entre los dos extremos, incluidos.
publico funcion numero(desde: entero, hasta: entero) -> entero {
    retornar nooki_ia_aleatorio_entero(desde, hasta)
}

// Flotante uniforme en [0, 1).
publico funcion decimal() -> flotante {
    retornar nooki_ia_aleatorio_flotante()
}

// Normal aproximada (suma de doce uniformes), con media y desviacion.
publico funcion normal(media: flotante, desviacion: flotante) -> flotante {
    retornar nooki_ia_aleatorio_normal(media, desviacion)
}

// Baraja en el sitio un vector de flotantes.
publico funcion barajar(v: &Vector<flotante>) -> vacio {
    variable i = v.largo() - 1
    mientras (i > 0) {
        variable j = numero(0, i)
        variable a = v.obtener(i)
        variable b = v.obtener(j)
        v.modificar(i, b)
        v.modificar(j, a)
        i = i - 1
    }
}

// Baraja en el sitio un vector de enteros.
publico funcion barajar_enteros(v: &Vector<entero>) -> vacio {
    variable i = v.largo() - 1
    mientras (i > 0) {
        variable j = numero(0, i)
        variable a = v.obtener(i)
        variable b = v.obtener(j)
        v.modificar(i, b)
        v.modificar(j, a)
        i = i - 1
    }
}

// Baraja en el sitio un vector de textos (copia para no perder los duenos).
publico funcion barajar_textos(v: &Vector<texto>) -> vacio {
    variable i = v.largo() - 1
    mientras (i > 0) {
        variable j = numero(0, i)
        variable a: texto = v.obtener(i) + ""
        variable b: texto = v.obtener(j) + ""
        v.modificar(i, b)
        variable otra: texto = a + ""
        v.modificar(j, otra)
        i = i - 1
    }
}
)nooki";
    }
    if (modulo == "ml") {
        return R"nooki(// Biblioteca estándar: preparacion de datos y metricas de aprendizaje.
// Los conjuntos son los de `redes`; las particiones usan un azar local para no
// tocar el generador global de `aleatorio`.
usar redes
usar datos

externo funcion nooki_ia_gen_faltante() -> flotante

publico estructura particion {
    publico entrenamiento: entero
    publico prueba: entero
}

// --- Azar local (Park-Miller), para que las particiones no dependan del generador global. ---

funcion mezclar(indices: &Vector<entero>, semilla: entero) -> vacio {
    variable estado = semilla % 2147483647
    si (estado < 0) {
        estado = 0 - estado
    }
    si (estado == 0) {
        estado = 1
    }
    variable i = indices.largo() - 1
    mientras (i > 0) {
        estado = (estado * 16807) % 2147483647
        variable j = estado % (i + 1)
        variable a = indices.obtener(i)
        variable b = indices.obtener(j)
        indices.modificar(i, b)
        indices.modificar(j, a)
        i = i - 1
    }
}

// Raiz cuadrada por Newton (sin depender de la biblioteca matematica).
funcion raiz(valor: flotante) -> flotante {
    si (valor <= 0.0) {
        retornar 0.0
    }
    variable y: flotante = valor
    si (y < 1.0) {
        y = 1.0
    }
    variable i = 0
    mientras (i < 60) {
        y = 0.5 * (y + valor / y)
        i = i + 1
    }
    retornar y
}

// Clases de una red de clasificacion (2 para la binaria de una salida); 0 si no es de clasificacion.
funcion numero_clases(red: entero) -> entero {
    variable perdida = redes.tipo_perdida(red)
    si (perdida == 0) {
        retornar redes.salidas(red)
    }
    si (perdida == 1 && redes.salidas(red) == 1) {
        retornar 2
    }
    retornar 0
}

// Probabilidad de la clase `cual` (para AUC).
funcion probabilidad_clase(red: entero, grupo: entero, fila: entero, cual: entero) -> flotante {
    variable perdida = redes.tipo_perdida(red)
    si (perdida == 0) {
        retornar redes.probabilidad_fila(red, grupo, fila, cual)
    }
    si (perdida == 1 && redes.salidas(red) == 1) {
        variable p: flotante = redes.probabilidad_fila(red, grupo, fila, 0)
        si (cual == 1) {
            retornar p
        }
        retornar 1.0 - p
    }
    retornar 0.0
}

// --- Valores faltantes y codificacion. ---

// Un flotante "no numero" para marcar un dato que falta.
publico funcion faltante() -> flotante {
    retornar nooki_ia_gen_faltante()
}

publico funcion es_faltante(v: flotante) -> booleano {
    retornar v != v
}

// Vector one-hot de `clases` posiciones con la clase `cual` a 1.
publico funcion uno_caliente(cual: entero, clases: entero) -> Vector<flotante> {
    variable r = Vector<flotante>.nuevo()
    variable i = 0
    mientras (i < clases) {
        si (i == cual) {
            r.agregar(1.0)
        } sino {
            r.agregar(0.0)
        }
        i = i + 1
    }
    retornar r
}

// Indice del valor mayor (la clase de una fila ya codificada).
publico funcion clase_de(x: &Vector<flotante>) -> entero {
    si (x.largo() == 0) {
        retornar -1
    }
    variable mejor = 0
    variable i = 1
    mientras (i < x.largo()) {
        si (x.obtener(i) > x.obtener(mejor)) {
            mejor = i
        }
        i = i + 1
    }
    retornar mejor
}

// --- Particiones. ---

// Parte el conjunto en entrenamiento y prueba (proporcion para entrenamiento).
publico funcion partir(grupo: entero, proporcion: flotante, semilla: entero) -> particion {
    variable n = redes.conjunto_filas(grupo)
    si (n < 2) {
        retornar particion { entrenamiento: 0, prueba: 0 }
    }
    variable corte = (n * proporcion) como entero
    si (corte < 1) {
        corte = 1
    }
    si (corte >= n) {
        corte = n - 1
    }
    variable indices = Vector<entero>.nuevo()
    variable i = 0
    mientras (i < n) {
        indices.agregar(i)
        i = i + 1
    }
    mezclar(&indices, semilla)
    variable entrena = Vector<entero>.nuevo()
    variable prueba = Vector<entero>.nuevo()
    i = 0
    mientras (i < n) {
        si (i < corte) {
            entrena.agregar(indices.obtener(i))
        } sino {
            prueba.agregar(indices.obtener(i))
        }
        i = i + 1
    }
    variable p = particion {
        entrenamiento: redes.subconjunto(grupo, &entrena),
        prueba: redes.subconjunto(grupo, &prueba)
    }
    retornar p
}

// Como `partir`, repartiendo cada clase por separado (conjuntos de clasificacion).
publico funcion estratificar(grupo: entero, proporcion: flotante, semilla: entero) -> particion {
    variable n = redes.conjunto_filas(grupo)
    variable clases = redes.conjunto_salidas(grupo)
    si (n < 2 || clases < 2) {
        retornar partir(grupo, proporcion, semilla)
    }
    variable entrena = Vector<entero>.nuevo()
    variable prueba = Vector<entero>.nuevo()
    variable c = 0
    mientras (c < clases) {
        variable de_clase = Vector<entero>.nuevo()
        variable fila = 0
        mientras (fila < n) {
            si (redes.conjunto_clase_de(grupo, fila) == c) {
                de_clase.agregar(fila)
            }
            fila = fila + 1
        }
        variable cuantos = de_clase.largo()
        si (cuantos > 0) {
            mezclar(&de_clase, semilla + c)
            variable toma = (cuantos * proporcion) como entero
            si (toma < 1) {
                toma = 1
            }
            si (toma > cuantos) {
                toma = cuantos
            }
            si (toma >= cuantos && cuantos > 1) {
                toma = cuantos - 1
            }
            variable i = 0
            mientras (i < cuantos) {
                si (i < toma) {
                    entrena.agregar(de_clase.obtener(i))
                } sino {
                    prueba.agregar(de_clase.obtener(i))
                }
                i = i + 1
            }
        }
        c = c + 1
    }
    si (entrena.largo() == 0 || prueba.largo() == 0) {
        retornar partir(grupo, proporcion, semilla)
    }
    variable p = particion {
        entrenamiento: redes.subconjunto(grupo, &entrena),
        prueba: redes.subconjunto(grupo, &prueba)
    }
    retornar p
}

// Una vuelta de validacion cruzada: clona la red y entrena en cada pliegue.
publico funcion validacion_cruzada(red: entero, grupo: entero, pliegues: entero,
                                   vueltas: entero, semilla: entero) -> Vector<flotante> {
    variable resultados = Vector<flotante>.nuevo()
    variable n = redes.conjunto_filas(grupo)
    si (pliegues < 2 || pliegues > n) {
        retornar resultados
    }
    variable indices = Vector<entero>.nuevo()
    variable i = 0
    mientras (i < n) {
        indices.agregar(i)
        i = i + 1
    }
    mezclar(&indices, semilla)
    variable f = 0
    mientras (f < pliegues) {
        variable entrena = Vector<entero>.nuevo()
        variable valida = Vector<entero>.nuevo()
        i = 0
        mientras (i < n) {
            si (i % pliegues == f) {
                valida.agregar(indices.obtener(i))
            } sino {
                entrena.agregar(indices.obtener(i))
            }
            i = i + 1
        }
        variable dt = redes.subconjunto(grupo, &entrena)
        variable dv = redes.subconjunto(grupo, &valida)
        variable copia = redes.clonar(red)
        variable valor: flotante = -1.0
        si (dt != 0 && dv != 0 && copia != 0) {
            redes.entrenar_conjunto(copia, dt, vueltas)
            valor = redes.exactitud(copia, dv)
        }
        resultados.agregar(valor)
        si (copia != 0) {
            redes.liberar_red(copia)
        }
        si (dt != 0) {
            redes.liberar_conjunto(dt)
        }
        si (dv != 0) {
            redes.liberar_conjunto(dv)
        }
        f = f + 1
    }
    retornar resultados
}

// --- Normalizacion con parametros aprendidos en el entrenamiento. ---

publico clase normalizador {
    publico minimos: Vector<flotante>
    publico maximos: Vector<flotante>
    publico medias: Vector<flotante>
    publico desviaciones: Vector<flotante>
    publico modo: entero
}

// Aplica los parametros. Un faltante se reemplaza por la media de su columna.
funcion aplicar_normalizador(norm: normalizador, x: &Vector<flotante>) -> Vector<flotante> {
    variable r = Vector<flotante>.nuevo()
    variable i = 0
    mientras (i < x.largo()) {
        variable v: flotante = x.obtener(i)
        si (v != v) {
            si (i < norm.medias.largo()) {
                variable m: flotante = norm.medias.obtener(i)
                v = m
            } sino {
                v = 0.0
            }
        }
        variable y: flotante = v
        si (norm.modo == 0) {
            variable mn: flotante = norm.minimos.obtener(i)
            variable mx: flotante = norm.maximos.obtener(i)
            variable rango: flotante = mx - mn
            si (rango > 0.0) {
                y = (v - mn) / rango
            } sino {
                y = 0.0
            }
        } sino {
            variable media: flotante = norm.medias.obtener(i)
            variable desviacion: flotante = norm.desviaciones.obtener(i)
            si (desviacion > 0.0) {
                y = (v - media) / desviacion
            } sino {
                y = 0.0
            }
        }
        r.agregar(y)
        i = i + 1
    }
    retornar r
}

publico funcion aplicar(norm: normalizador, x: &Vector<flotante>) -> Vector<flotante> {
    retornar aplicar_normalizador(norm, x)
}

// Aplica los parametros a todas las filas y devuelve un conjunto nuevo.
publico funcion aplicar_conjunto(norm: normalizador, grupo: entero) -> entero {
    variable entradas = redes.conjunto_entradas(grupo)
    variable salidas = redes.conjunto_salidas(grupo)
    variable d = redes.conjunto(entradas, salidas)
    variable n = redes.conjunto_filas(grupo)
    variable fila = 0
    mientras (fila < n) {
        variable x = Vector<flotante>.nuevo()
        variable j = 0
        mientras (j < entradas) {
            x.agregar(redes.conjunto_entrada(grupo, fila, j))
            j = j + 1
        }
        variable xn: Vector<flotante> = aplicar_normalizador(norm, &x)
        variable y = Vector<flotante>.nuevo()
        j = 0
        mientras (j < salidas) {
            y.agregar(redes.conjunto_salida(grupo, fila, j))
            j = j + 1
        }
        redes.conjunto_fila(d, &xn, &y)
        fila = fila + 1
    }
    retornar d
}

funcion crear_normalizador(cuantas: entero) -> normalizador {
    variable n = nuevo normalizador {
        minimos: Vector<flotante>.nuevo(),
        maximos: Vector<flotante>.nuevo(),
        medias: Vector<flotante>.nuevo(),
        desviaciones: Vector<flotante>.nuevo(),
        modo: 0
    }
    variable i = 0
    mientras (i < cuantas) {
        n.minimos.agregar(0.0)
        n.maximos.agregar(0.0)
        n.medias.agregar(0.0)
        n.desviaciones.agregar(0.0)
        i = i + 1
    }
    retornar n
}

// Minimos y maximos de cada columna (los faltantes se ignoran).
publico funcion ajustar_minmax(grupo: entero) -> normalizador {
    variable entradas = redes.conjunto_entradas(grupo)
    variable n = redes.conjunto_filas(grupo)
    variable norm = crear_normalizador(entradas)
    variable j = 0
    mientras (j < entradas) {
        variable hay = falso
        variable minimo: flotante = 0.0
        variable maximo: flotante = 0.0
        variable suma: flotante = 0.0
        variable cuenta = 0
        variable fila = 0
        mientras (fila < n) {
            variable valor: flotante = redes.conjunto_entrada(grupo, fila, j)
            si (valor == valor) {
                si (!hay) {
                    minimo = valor
                    maximo = valor
                    hay = verdadero
                } sino {
                    si (valor < minimo) {
                        minimo = valor
                    }
                    si (valor > maximo) {
                        maximo = valor
                    }
                }
)nooki"
               R"nooki(                suma = suma + valor
                cuenta = cuenta + 1
            }
            fila = fila + 1
        }
        si (hay) {
            norm.minimos.modificar(j, minimo)
            norm.maximos.modificar(j, maximo)
            norm.medias.modificar(j, suma / (cuenta como flotante))
        } sino {
            norm.minimos.modificar(j, 0.0)
            norm.maximos.modificar(j, 1.0)
            norm.medias.modificar(j, 0.0)
        }
        j = j + 1
    }
    norm.modo = 0
    retornar norm
}

// Media y desviacion tipica de cada columna (los faltantes se ignoran).
publico funcion ajustar_z(grupo: entero) -> normalizador {
    variable entradas = redes.conjunto_entradas(grupo)
    variable n = redes.conjunto_filas(grupo)
    variable norm = crear_normalizador(entradas)
    variable j = 0
    mientras (j < entradas) {
        variable suma: flotante = 0.0
        variable cuenta = 0
        variable fila = 0
        mientras (fila < n) {
            variable valor: flotante = redes.conjunto_entrada(grupo, fila, j)
            si (valor == valor) {
                suma = suma + valor
                cuenta = cuenta + 1
            }
            fila = fila + 1
        }
        variable media: flotante = 0.0
        si (cuenta > 0) {
            media = suma / (cuenta como flotante)
        }
        variable suma2: flotante = 0.0
        fila = 0
        mientras (fila < n) {
            variable valor: flotante = redes.conjunto_entrada(grupo, fila, j)
            si (valor == valor) {
                variable d: flotante = valor - media
                suma2 = suma2 + d * d
            }
            fila = fila + 1
        }
        variable desviacion: flotante = 0.0
        si (cuenta > 0) {
            desviacion = raiz(suma2 / (cuenta como flotante))
        }
        norm.medias.modificar(j, media)
        norm.desviaciones.modificar(j, desviacion)
        norm.minimos.modificar(j, 0.0)
        norm.maximos.modificar(j, 1.0)
        j = j + 1
    }
    norm.modo = 1
    retornar norm
}

// Reemplaza cada faltante por la media de su columna; devuelve un conjunto nuevo.
publico funcion imputar_medias(grupo: entero) -> entero {
    variable entradas = redes.conjunto_entradas(grupo)
    variable salidas = redes.conjunto_salidas(grupo)
    variable n = redes.conjunto_filas(grupo)
    variable medias = Vector<flotante>.nuevo()
    variable j = 0
    mientras (j < entradas) {
        variable suma: flotante = 0.0
        variable cuenta = 0
        variable fila = 0
        mientras (fila < n) {
            variable valor: flotante = redes.conjunto_entrada(grupo, fila, j)
            si (valor == valor) {
                suma = suma + valor
                cuenta = cuenta + 1
            }
            fila = fila + 1
        }
        si (cuenta > 0) {
            medias.agregar(suma / (cuenta como flotante))
        } sino {
            medias.agregar(0.0)
        }
        j = j + 1
    }
    variable d = redes.conjunto(entradas, salidas)
    variable fila2 = 0
    mientras (fila2 < n) {
        variable x = Vector<flotante>.nuevo()
        j = 0
        mientras (j < entradas) {
            variable v: flotante = redes.conjunto_entrada(grupo, fila2, j)
            si (v != v) {
                variable m: flotante = medias.obtener(j)
                v = m
            }
            x.agregar(v)
            j = j + 1
        }
        variable y = Vector<flotante>.nuevo()
        j = 0
        mientras (j < salidas) {
            y.agregar(redes.conjunto_salida(grupo, fila2, j))
            j = j + 1
        }
        redes.conjunto_fila(d, &x, &y)
        fila2 = fila2 + 1
    }
    retornar d
}

// Pesos balanceados por clase (n / (clases * frecuencia)); 0 en clases ausentes.
publico funcion pesos_balanceados(grupo: entero) -> Vector<flotante> {
    variable clases = redes.conjunto_salidas(grupo)
    variable n = redes.conjunto_filas(grupo)
    variable cuenta = Vector<entero>.nuevo()
    variable i = 0
    mientras (i < clases) {
        cuenta.agregar(0)
        i = i + 1
    }
    variable fila = 0
    mientras (fila < n) {
        variable c = redes.conjunto_clase_de(grupo, fila)
        si (c >= 0 && c < clases) {
            cuenta.modificar(c, cuenta.obtener(c) + 1)
        }
        fila = fila + 1
    }
    variable pesos = Vector<flotante>.nuevo()
    i = 0
    mientras (i < clases) {
        variable k = cuenta.obtener(i)
        si (k > 0) {
            variable w: flotante = (n como flotante) / ((clases como flotante) * (k como flotante))
            pesos.agregar(w)
        } sino {
            pesos.agregar(0.0)
        }
        i = i + 1
    }
    retornar pesos
}

// --- Metricas de clasificacion. ---

publico funcion exactitud(red: entero, grupo: entero) -> flotante {
    retornar redes.exactitud(red, grupo)
}

// Matriz fila=clase real, columna=clase predicha; vacia si no es clasificacion.
publico funcion matriz_confusion(red: entero, grupo: entero) -> Vector<entero> {
    variable m = Vector<entero>.nuevo()
    variable clases = numero_clases(red)
    variable i = 0
    mientras (i < clases * clases) {
        m.agregar(0)
        i = i + 1
    }
    si (clases == 0) {
        retornar m
    }
    variable n = redes.conjunto_filas(grupo)
    variable fila = 0
    mientras (fila < n) {
        variable real = redes.conjunto_clase_de(grupo, fila)
        variable dicha = redes.clasificar_fila(red, grupo, fila)
        si (real >= 0 && real < clases && dicha >= 0 && dicha < clases) {
            variable k = real * clases + dicha
            m.modificar(k, m.obtener(k) + 1)
        }
        fila = fila + 1
    }
    retornar m
}

publico funcion sensibilidad(red: entero, grupo: entero, cual: entero) -> flotante {
    variable clases = numero_clases(red)
    si (clases == 0 || cual < 0 || cual >= clases) {
        retornar 0.0
    }
    variable m = matriz_confusion(red, grupo)
    variable tp = m.obtener(cual * clases + cual)
    variable actuales = 0
    variable j = 0
    mientras (j < clases) {
        actuales = actuales + m.obtener(cual * clases + j)
        j = j + 1
    }
    si (actuales == 0) {
        retornar 0.0
    }
    retornar (tp como flotante) / (actuales como flotante)
}

publico funcion especificidad(red: entero, grupo: entero, cual: entero) -> flotante {
    variable clases = numero_clases(red)
    si (clases == 0 || cual < 0 || cual >= clases) {
        retornar 0.0
    }
    variable m = matriz_confusion(red, grupo)
    variable tn = 0
    variable fp = 0
    variable real = 0
    mientras (real < clases) {
        si (real != cual) {
            variable j = 0
            mientras (j < clases) {
                variable v = m.obtener(real * clases + j)
                si (j != cual) {
                    tn = tn + v
                } sino {
                    fp = fp + v
                }
                j = j + 1
            }
        }
        real = real + 1
    }
    variable total = tn + fp
    si (total == 0) {
        retornar 0.0
    }
    retornar (tn como flotante) / (total como flotante)
}

publico funcion precision(red: entero, grupo: entero, cual: entero) -> flotante {
    variable clases = numero_clases(red)
    si (clases == 0 || cual < 0 || cual >= clases) {
        retornar 0.0
    }
    variable m = matriz_confusion(red, grupo)
    variable tp = m.obtener(cual * clases + cual)
    variable predichos = 0
    variable real = 0
    mientras (real < clases) {
        predichos = predichos + m.obtener(real * clases + cual)
        real = real + 1
    }
    si (predichos == 0) {
        retornar 0.0
    }
    retornar (tp como flotante) / (predichos como flotante)
}

publico funcion f1(red: entero, grupo: entero, cual: entero) -> flotante {
    variable p: flotante = precision(red, grupo, cual)
    variable r: flotante = sensibilidad(red, grupo, cual)
    variable suma: flotante = p + r
    si (suma <= 0.0) {
        retornar 0.0
    }
    retornar 2.0 * p * r / suma
}

// Media de la sensibilidad de las clases que tienen ejemplos.
publico funcion exactitud_balanceada(red: entero, grupo: entero) -> flotante {
    variable clases = numero_clases(red)
    si (clases == 0) {
        retornar 0.0
    }
    variable m = matriz_confusion(red, grupo)
    variable suma: flotante = 0.0
    variable cuantas = 0
    variable c = 0
    mientras (c < clases) {
        variable actuales = 0
        variable j = 0
        mientras (j < clases) {
            actuales = actuales + m.obtener(c * clases + j)
            j = j + 1
        }
        si (actuales > 0) {
            suma = suma + sensibilidad(red, grupo, c)
            cuantas = cuantas + 1
        }
        c = c + 1
    }
    si (cuantas == 0) {
        retornar 0.0
    }
    retornar suma / (cuantas como flotante)
}

// Area bajo la curva ROC de una clase contra el resto; -1 si falta una de las partes.
publico funcion auc(red: entero, grupo: entero, cual: entero) -> flotante {
    variable clases = numero_clases(red)
    si (clases == 0 || cual < 0 || cual >= clases) {
        retornar -1.0
    }
    variable n = redes.conjunto_filas(grupo)
    variable positivos = Vector<flotante>.nuevo()
    variable negativos = Vector<flotante>.nuevo()
    variable fila = 0
    mientras (fila < n) {
        variable p: flotante = probabilidad_clase(red, grupo, fila, cual)
        si (redes.conjunto_clase_de(grupo, fila) == cual) {
            positivos.agregar(p)
        } sino {
            negativos.agregar(p)
        }
        fila = fila + 1
    }
    variable np = positivos.largo()
    variable nn = negativos.largo()
    si (np == 0 || nn == 0) {
        retornar -1.0
    }
    variable suma: flotante = 0.0
    variable i = 0
    mientras (i < np) {
        variable sp: flotante = positivos.obtener(i)
        variable j = 0
        mientras (j < nn) {
            variable sn: flotante = negativos.obtener(j)
            si (sp > sn) {
                suma = suma + 1.0
            } sino si (sp == sn) {
                suma = suma + 0.5
            }
            j = j + 1
        }
        i = i + 1
    }
    retornar suma / ((np como flotante) * (nn como flotante))
}

// Brier de una clase contra el resto (cuanto menor, mejor calibrada).
publico funcion brier(red: entero, grupo: entero, cual: entero) -> flotante {
    variable clases = numero_clases(red)
    si (clases == 0 || cual < 0 || cual >= clases) {
        retornar -1.0
    }
    variable n = redes.conjunto_filas(grupo)
    si (n == 0) {
        retornar 0.0
    }
    variable suma: flotante = 0.0
    variable fila = 0
    mientras (fila < n) {
        variable p: flotante = probabilidad_clase(red, grupo, fila, cual)
        variable y: flotante = 0.0
        si (redes.conjunto_clase_de(grupo, fila) == cual) {
            y = 1.0
        }
        variable d: flotante = p - y
        suma = suma + d * d
        fila = fila + 1
    }
    retornar suma / (n como flotante)
}

// --- Metricas de regresion (perdida MSE). ---

publico funcion mae(red: entero, grupo: entero) -> flotante {
    si (redes.tipo_perdida(red) != 2) {
        retornar -1.0
    }
    variable n = redes.conjunto_filas(grupo)
    variable salidas = redes.salidas(red)
    si (n == 0 || salidas == 0) {
        retornar 0.0
    }
    variable suma: flotante = 0.0
    variable fila = 0
    mientras (fila < n) {
        variable j = 0
        mientras (j < salidas) {
            variable d: flotante = redes.prediccion_fila(red, grupo, fila, j) - redes.conjunto_salida(grupo, fila, j)
            si (d < 0.0) {
                d = 0.0 - d
            }
            suma = suma + d
            j = j + 1
        }
        fila = fila + 1
    }
    retornar suma / ((n * salidas) como flotante)
}

publico funcion rmse(red: entero, grupo: entero) -> flotante {
    si (redes.tipo_perdida(red) != 2) {
        retornar -1.0
    }
    variable n = redes.conjunto_filas(grupo)
    variable salidas = redes.salidas(red)
)nooki"
               R"nooki(    si (n == 0 || salidas == 0) {
        retornar 0.0
    }
    variable suma: flotante = 0.0
    variable fila = 0
    mientras (fila < n) {
        variable j = 0
        mientras (j < salidas) {
            variable d: flotante = redes.prediccion_fila(red, grupo, fila, j) - redes.conjunto_salida(grupo, fila, j)
            suma = suma + d * d
            j = j + 1
        }
        fila = fila + 1
    }
    retornar raiz(suma / ((n * salidas) como flotante))
}

publico funcion r2(red: entero, grupo: entero) -> flotante {
    si (redes.tipo_perdida(red) != 2) {
        retornar -1.0
    }
    variable n = redes.conjunto_filas(grupo)
    variable salidas = redes.salidas(red)
    si (n == 0 || salidas == 0) {
        retornar 0.0
    }
    variable suma: flotante = 0.0
    variable fila = 0
    mientras (fila < n) {
        variable j = 0
        mientras (j < salidas) {
            suma = suma + redes.conjunto_salida(grupo, fila, j)
            j = j + 1
        }
        fila = fila + 1
    }
    variable total = (n * salidas) como flotante
    variable media: flotante = suma / total
    variable sst: flotante = 0.0
    variable sse: flotante = 0.0
    fila = 0
    mientras (fila < n) {
        variable j = 0
        mientras (j < salidas) {
            variable y: flotante = redes.conjunto_salida(grupo, fila, j)
            variable p: flotante = redes.prediccion_fila(red, grupo, fila, j)
            variable d: flotante = y - media
            sst = sst + d * d
            variable e: flotante = p - y
            sse = sse + e * e
            j = j + 1
        }
        fila = fila + 1
    }
    si (sst <= 0.0) {
        retornar 0.0
    }
    retornar 1.0 - sse / sst
}

// --- Puente con `datos` (DuckDB): de una consulta a un conjunto. ---

// Conjunto con las columnas de entrada y las de salida indicadas (0, 1, ...).
publico funcion conjunto_de_tabla(t: datos.Tabla, entradas: &Vector<entero>,
                                  salidas: &Vector<entero>) -> entero {
    variable filas = datos.filas(t)
    variable d = redes.conjunto(entradas.largo(), salidas.largo())
    variable fila = 0
    mientras (fila < filas) {
        variable x = Vector<flotante>.nuevo()
        variable j = 0
        mientras (j < entradas.largo()) {
            x.agregar(datos.numero(t, fila, entradas.obtener(j)))
            j = j + 1
        }
        variable y = Vector<flotante>.nuevo()
        j = 0
        mientras (j < salidas.largo()) {
            y.agregar(datos.numero(t, fila, salidas.obtener(j)))
            j = j + 1
        }
        redes.conjunto_fila(d, &x, &y)
        fila = fila + 1
    }
    retornar d
}

// Conjunto de clasificacion: la columna indicada trae la clase (0..clases-1).
publico funcion conjunto_clase_de_tabla(t: datos.Tabla, entradas: &Vector<entero>,
                                        columna: entero, clases: entero) -> entero {
    variable filas = datos.filas(t)
    variable d = redes.conjunto(entradas.largo(), clases)
    variable fila = 0
    mientras (fila < filas) {
        variable x = Vector<flotante>.nuevo()
        variable j = 0
        mientras (j < entradas.largo()) {
            x.agregar(datos.numero(t, fila, entradas.obtener(j)))
            j = j + 1
        }
        redes.conjunto_clase(d, &x, datos.entero_de(t, fila, columna))
        fila = fila + 1
    }
    retornar d
}
)nooki";
    }
    if (modulo == "tensorf") {
        return R"nooki(// Biblioteca estándar: tensor de coma flotante (float32 o float64) de
// cualquier rango, con formas, broadcasting, producto matricial, reducciones
// y activaciones estables. El módulo `tensor` de enteros en milésimas sigue
// igual, y el autograd escalar de `autograd` también.

externo funcion nooki_ia_tf_ceros(forma: &Vector<entero>, precision: entero) -> entero
externo funcion nooki_ia_tf_lleno(forma: &Vector<entero>, valor: flotante,
                                  precision: entero) -> entero
externo funcion nooki_ia_tf_identidad(lado: entero, precision: entero) -> entero
externo funcion nooki_ia_tf_desde(datos: &Vector<flotante>, forma: &Vector<entero>,
                                  precision: entero) -> entero
externo funcion nooki_ia_tf_liberar(t: entero) -> vacio
externo funcion nooki_ia_tf_rango(t: entero) -> entero
externo funcion nooki_ia_tf_total(t: entero) -> entero
externo funcion nooki_ia_tf_precision(t: entero) -> entero
externo funcion nooki_ia_tf_dim(t: entero, indice: entero) -> entero
externo funcion nooki_ia_tf_leer_plano(t: entero, indice: entero) -> flotante
externo funcion nooki_ia_tf_poner_plano(t: entero, indice: entero, valor: flotante) -> vacio
externo funcion nooki_ia_tf_leer(t: entero, indices: &Vector<entero>) -> flotante
externo funcion nooki_ia_tf_poner(t: entero, indices: &Vector<entero>, valor: flotante) -> vacio
externo funcion nooki_ia_tf_a_escalar(t: entero) -> flotante
externo funcion nooki_ia_tf_reformar(t: entero, forma: &Vector<entero>) -> entero
externo funcion nooki_ia_tf_transpuesta(t: entero) -> entero
externo funcion nooki_ia_tf_transpuesta_ultimos(t: entero) -> entero
externo funcion nooki_ia_tf_rebanar(t: entero, eje: entero, inicio: entero, fin: entero) -> entero
externo funcion nooki_ia_tf_tomar(t: entero, eje: entero, indice: entero) -> entero
externo funcion nooki_ia_tf_concatenar(a: entero, b: entero, eje: entero) -> entero
externo funcion nooki_ia_tf_reunir(tabla: entero, indices: entero) -> entero
externo funcion nooki_ia_tf_im2col(t: entero, kh: entero, kw: entero, paso_h: entero, paso_w: entero, relleno_h: entero, relleno_w: entero) -> entero
externo funcion nooki_ia_tf_producto(a: entero, b: entero) -> entero
externo funcion nooki_ia_tf_suma(a: entero, b: entero) -> entero
externo funcion nooki_ia_tf_resta(a: entero, b: entero) -> entero
externo funcion nooki_ia_tf_multiplicacion(a: entero, b: entero) -> entero
externo funcion nooki_ia_tf_division(a: entero, b: entero) -> entero
externo funcion nooki_ia_tf_escalar(a: entero, factor: flotante) -> entero
externo funcion nooki_ia_tf_sumar_escalar(a: entero, valor: flotante) -> entero
externo funcion nooki_ia_tf_relu(t: entero) -> entero
externo funcion nooki_ia_tf_sigmoide(t: entero) -> entero
externo funcion nooki_ia_tf_tanh(t: entero) -> entero
externo funcion nooki_ia_tf_softmax(t: entero) -> entero
externo funcion nooki_ia_tf_suma_total(t: entero) -> flotante
externo funcion nooki_ia_tf_media(t: entero) -> flotante
externo funcion nooki_ia_tf_minimo(t: entero) -> flotante
externo funcion nooki_ia_tf_maximo(t: entero) -> flotante
externo funcion nooki_ia_tf_varianza(t: entero) -> flotante
externo funcion nooki_ia_tf_desviacion(t: entero) -> flotante
externo funcion nooki_ia_tf_suma_eje(t: entero, eje: entero) -> entero
externo funcion nooki_ia_tf_media_eje(t: entero, eje: entero) -> entero
externo funcion nooki_ia_tf_maximo_eje(t: entero, eje: entero) -> entero
externo funcion nooki_ia_tf_minimo_eje(t: entero, eje: entero) -> entero
externo funcion nooki_ia_tf_a_precision(t: entero, precision: entero) -> entero

// Crea un tensor de ceros. `precision` es 32 o 64.
publico funcion ceros(forma: &Vector<entero>, precision: entero) -> entero {
    retornar nooki_ia_tf_ceros(forma, precision)
}

// Crea un tensor lleno con el mismo valor.
publico funcion lleno(forma: &Vector<entero>, valor: flotante, precision: entero) -> entero {
    retornar nooki_ia_tf_lleno(forma, valor, precision)
}

// Matriz identidad de lado `lado`.
publico funcion identidad(lado: entero, precision: entero) -> entero {
    retornar nooki_ia_tf_identidad(lado, precision)
}

// Crea un tensor con los datos en orden de fila mayor y la forma indicada.
publico funcion desde(datos: &Vector<flotante>, forma: &Vector<entero>,
                      precision: entero) -> entero {
    retornar nooki_ia_tf_desde(datos, forma, precision)
}

publico funcion liberar(t: entero) -> vacio {
    nooki_ia_tf_liberar(t)
}

publico funcion rango(t: entero) -> entero {
    retornar nooki_ia_tf_rango(t)
}

// Numero total de elementos.
publico funcion total(t: entero) -> entero {
    retornar nooki_ia_tf_total(t)
}

// 32 o 64; 0 si el manejador no vale.
publico funcion precision(t: entero) -> entero {
    retornar nooki_ia_tf_precision(t)
}

publico funcion dim(t: entero, indice: entero) -> entero {
    retornar nooki_ia_tf_dim(t, indice)
}

// La forma como vector. Un escalar tiene forma vacia (rango 0).
publico funcion forma(t: entero) -> Vector<entero> {
    variable r = Vector<entero>.nuevo()
    variable cuantas = nooki_ia_tf_rango(t)
    variable i = 0
    mientras (i < cuantas) {
        r.agregar(nooki_ia_tf_dim(t, i))
        i = i + 1
    }
    retornar r
}

// Lee o escribe un elemento por indice plano (orden de fila mayor).
publico funcion leer_plano(t: entero, indice: entero) -> flotante {
    retornar nooki_ia_tf_leer_plano(t, indice)
}

publico funcion poner_plano(t: entero, indice: entero, valor: flotante) -> vacio {
    nooki_ia_tf_poner_plano(t, indice, valor)
}

// Lee o escribe un elemento con un indice por dimension.
publico funcion leer(t: entero, indices: &Vector<entero>) -> flotante {
    retornar nooki_ia_tf_leer(t, indices)
}

publico funcion poner(t: entero, indices: &Vector<entero>, valor: flotante) -> vacio {
    nooki_ia_tf_poner(t, indices, valor)
}

// Valor de un tensor de un solo elemento; 0.0 si tiene mas.
publico funcion a_escalar(t: entero) -> flotante {
    retornar nooki_ia_tf_a_escalar(t)
}

// Los datos en orden de fila mayor.
publico funcion a_vector(t: entero) -> Vector<flotante> {
    variable r = Vector<flotante>.nuevo()
    variable cuantos = nooki_ia_tf_total(t)
    variable i = 0
    mientras (i < cuantos) {
        r.agregar(nooki_ia_tf_leer_plano(t, i))
        i = i + 1
    }
    retornar r
}

// Cambia la forma sin cambiar los datos ni el orden; devuelve un tensor nuevo.
publico funcion reformar(t: entero, forma: &Vector<entero>) -> entero {
    retornar nooki_ia_tf_reformar(t, forma)
}

// Invierte el orden de las dimensiones (en 2D, la transpuesta).
publico funcion transpuesta(t: entero) -> entero {
    retornar nooki_ia_tf_transpuesta(t)
}

// Intercambia los dos ultimos ejes (para atencion por lotes y cabezas).
publico funcion transpuesta_ultimos(t: entero) -> entero {
    retornar nooki_ia_tf_transpuesta_ultimos(t)
}

// Rebana el eje [inicio, fin) sin eliminar el eje; devuelve un tensor nuevo.
publico funcion rebanar(t: entero, eje: entero, inicio: entero, fin: entero) -> entero {
    retornar nooki_ia_tf_rebanar(t, eje, inicio, fin)
}

// Toma un indice del eje y elimina ese eje.
publico funcion tomar(t: entero, eje: entero, indice: entero) -> entero {
    retornar nooki_ia_tf_tomar(t, eje, indice)
}

// Concatena dos tensores del mismo rango por el eje indicado.
publico funcion concatenar(a: entero, b: entero, eje: entero) -> entero {
    retornar nooki_ia_tf_concatenar(a, b, eje)
}

// Reune filas de `tabla` segun `indices` (enteros, en un tensor flotante).
publico funcion reunir(tabla: entero, indices: entero) -> entero {
    retornar nooki_ia_tf_reunir(tabla, indices)
}

// im2col para NHWC: entrada (N, H, W, C), salida (N, out_h*out_w, kh*kw*C).
publico funcion im2col(t: entero, kh: entero, kw: entero, paso_h: entero, paso_w: entero,
                       relleno_h: entero, relleno_w: entero) -> entero {
    retornar nooki_ia_tf_im2col(t, kh, kw, paso_h, paso_w, relleno_h, relleno_w)
}

// Producto matricial con las convenciones de NumPy: vectores, lotes y
// broadcasting de las dimensiones de lote.
publico funcion producto(a: entero, b: entero) -> entero {
    retornar nooki_ia_tf_producto(a, b)
}

// Operaciones elemento a elemento con broadcasting.
publico funcion suma(a: entero, b: entero) -> entero {
    retornar nooki_ia_tf_suma(a, b)
}

publico funcion resta(a: entero, b: entero) -> entero {
    retornar nooki_ia_tf_resta(a, b)
}

publico funcion multiplicacion(a: entero, b: entero) -> entero {
    retornar nooki_ia_tf_multiplicacion(a, b)
}

publico funcion division(a: entero, b: entero) -> entero {
    retornar nooki_ia_tf_division(a, b)
}

// Multiplica o suma un escalar a todos los elementos.
publico funcion escalar(a: entero, factor: flotante) -> entero {
    retornar nooki_ia_tf_escalar(a, factor)
}

publico funcion sumar_escalar(a: entero, valor: flotante) -> entero {
    retornar nooki_ia_tf_sumar_escalar(a, valor)
}

// Activaciones elemento a elemento.
publico funcion relu(t: entero) -> entero {
    retornar nooki_ia_tf_relu(t)
}

publico funcion sigmoide(t: entero) -> entero {
    retornar nooki_ia_tf_sigmoide(t)
}

publico funcion tanh(t: entero) -> entero {
    retornar nooki_ia_tf_tanh(t)
}

// Softmax estable sobre la ultima dimension (resta el maximo antes de exp).
publico funcion softmax(t: entero) -> entero {
    retornar nooki_ia_tf_softmax(t)
}

// Reducciones de todos los elementos.
publico funcion suma_total(t: entero) -> flotante {
    retornar nooki_ia_tf_suma_total(t)
}

publico funcion media(t: entero) -> flotante {
    retornar nooki_ia_tf_media(t)
}

publico funcion minimo(t: entero) -> flotante {
    retornar nooki_ia_tf_minimo(t)
}

publico funcion maximo(t: entero) -> flotante {
    retornar nooki_ia_tf_maximo(t)
}

publico funcion varianza(t: entero) -> flotante {
    retornar nooki_ia_tf_varianza(t)
}

publico funcion desviacion(t: entero) -> flotante {
    retornar nooki_ia_tf_desviacion(t)
}

// Reducciones sobre un eje; el eje desaparece del resultado (puede ser negativo).
publico funcion suma_eje(t: entero, eje: entero) -> entero {
    retornar nooki_ia_tf_suma_eje(t, eje)
}

publico funcion media_eje(t: entero, eje: entero) -> entero {
    retornar nooki_ia_tf_media_eje(t, eje)
}

publico funcion maximo_eje(t: entero, eje: entero) -> entero {
    retornar nooki_ia_tf_maximo_eje(t, eje)
}

publico funcion minimo_eje(t: entero, eje: entero) -> entero {
    retornar nooki_ia_tf_minimo_eje(t, eje)
}

// Copia el tensor redondeando a la precision indicada (32 o 64).
publico funcion a_precision(t: entero, precision: entero) -> entero {
    retornar nooki_ia_tf_a_precision(t, precision)
}

externo funcion nooki_ia_tf_paralelo(activo: entero) -> entero

// Activa o desactiva el producto matricial con varios hilos; devuelve el
// estado anterior. Cada salida se calcula en un solo hilo, en el mismo orden,
// asi que los resultados no dependen del numero de procesadores.
publico funcion paralelo(activo: booleano) -> booleano {
    retornar nooki_ia_tf_paralelo(activo como entero) != 0
}

externo funcion nooki_ia_tf_simd(activo: entero) -> entero

// Activa o desactiva el camino SSE2 del producto 64 bits (si la plataforma lo
// soporta); devuelve el estado anterior. Los resultados no cambian.
publico funcion simd(activo: booleano) -> booleano {
    retornar nooki_ia_tf_simd(activo como entero) != 0
}

externo funcion nooki_ia_tf_blas(activo: entero) -> entero
externo funcion nooki_ia_tf_blas_disponible() -> entero

// Activa o desactiva BLAS CPU (CBLAS) para el producto 64 bits; devuelve el
// estado anterior. Por defecto esta desactivado y, si no hay biblioteca, se usa
// el camino SIMD/hilos. `blas_disponible` dice si se encontro una.
publico funcion blas(activo: booleano) -> booleano {
    retornar nooki_ia_tf_blas(activo como entero) != 0
}

publico funcion blas_disponible() -> booleano {
    retornar nooki_ia_tf_blas_disponible() != 0
}

externo funcion nooki_ia_tf_gpu(activo: entero) -> entero
externo funcion nooki_ia_tf_gpu_disponible() -> entero

// Activa o desactiva el producto 64 bits en GPU (cuBLAS) en Windows; devuelve
// el estado anterior. Por defecto esta desactivado y, si no hay CUDA o GPU, se
// sigue con BLAS/SIMD/hilos. `gpu_disponible` dice si se encontro una.
publico funcion gpu(activo: booleano) -> booleano {
    retornar nooki_ia_tf_gpu(activo como entero) != 0
}

publico funcion gpu_disponible() -> booleano {
    retornar nooki_ia_tf_gpu_disponible() != 0
}

externo funcion nooki_ia_tf_onednn(activo: entero) -> entero
externo funcion nooki_ia_tf_onednn_disponible() -> entero

// Activa o desactiva oneDNN (dnnl_sgemm) para el producto f32; devuelve el
// estado anterior. Por defecto esta desactivado y, si no hay biblioteca, se
// sigue con el camino generico.
publico funcion onednn(activo: booleano) -> booleano {
    retornar nooki_ia_tf_onednn(activo como entero) != 0
}

publico funcion onednn_disponible() -> booleano {
    retornar nooki_ia_tf_onednn_disponible() != 0
}
)nooki";
    }
    if (modulo == "autogradf") {
        return R"nooki(// Biblioteca estándar: autograd sobre tensores flotantes.
// Cada nodo guarda un tensor con dueño; `atras` recorre el grafo y acumula
// gradientes. `valor` y `gradiente` devuelven copias que hay que liberar con
// `tensorf.liberar`; los nodos y sus tensores se liberan con `liberar` (todo) o
// con `soltar_hasta` (lo creado despues de una marca).

externo funcion nooki_ia_ag_hoja(t: entero) -> entero
externo funcion nooki_ia_ag_fijar(nodo: entero, t: entero) -> entero
externo funcion nooki_ia_ag_valor(nodo: entero) -> entero
externo funcion nooki_ia_ag_gradiente(nodo: entero) -> entero
externo funcion nooki_ia_ag_valor_escalar(nodo: entero) -> flotante
externo funcion nooki_ia_ag_es_hoja(nodo: entero) -> entero
externo funcion nooki_ia_ag_marca() -> entero
externo funcion nooki_ia_ag_soltar_hasta(marca: entero) -> vacio
externo funcion nooki_ia_ag_liberar(nodo: entero) -> vacio
externo funcion nooki_ia_ag_suma(a: entero, b: entero) -> entero
externo funcion nooki_ia_ag_resta(a: entero, b: entero) -> entero
externo funcion nooki_ia_ag_multiplicacion(a: entero, b: entero) -> entero
externo funcion nooki_ia_ag_division(a: entero, b: entero) -> entero
externo funcion nooki_ia_ag_producto(a: entero, b: entero) -> entero
externo funcion nooki_ia_ag_relu(a: entero) -> entero
externo funcion nooki_ia_ag_sigmoide(a: entero) -> entero
externo funcion nooki_ia_ag_tanh(a: entero) -> entero
externo funcion nooki_ia_ag_softmax(a: entero) -> entero
externo funcion nooki_ia_ag_log(a: entero) -> entero
externo funcion nooki_ia_ag_transpuesta(a: entero) -> entero
externo funcion nooki_ia_ag_transpuesta_ultimos(a: entero) -> entero
externo funcion nooki_ia_ag_rebanar(a: entero, eje: entero, inicio: entero, fin: entero) -> entero
externo funcion nooki_ia_ag_tomar(a: entero, eje: entero, indice: entero) -> entero
externo funcion nooki_ia_ag_concatenar(a: entero, b: entero, eje: entero) -> entero
externo funcion nooki_ia_ag_reunir(tabla: entero, indices: entero) -> entero
externo funcion nooki_ia_ag_im2col(a: entero, kh: entero, kw: entero, paso_h: entero, paso_w: entero, relleno_h: entero, relleno_w: entero) -> entero
externo funcion nooki_ia_ag_escalar(a: entero, factor: flotante) -> entero
externo funcion nooki_ia_ag_sumar_escalar(a: entero, factor: flotante) -> entero
externo funcion nooki_ia_ag_suma_total(a: entero) -> entero
externo funcion nooki_ia_ag_media(a: entero) -> entero
externo funcion nooki_ia_ag_maximo(a: entero) -> entero
externo funcion nooki_ia_ag_minimo(a: entero) -> entero
externo funcion nooki_ia_ag_suma_eje(a: entero, eje: entero) -> entero
externo funcion nooki_ia_ag_media_eje(a: entero, eje: entero) -> entero
externo funcion nooki_ia_ag_maximo_eje(a: entero, eje: entero) -> entero
externo funcion nooki_ia_ag_minimo_eje(a: entero, eje: entero) -> entero
externo funcion nooki_ia_ag_reformar(a: entero, forma: &Vector<entero>) -> entero
externo funcion nooki_ia_ag_a_precision(a: entero, precision: entero) -> entero
externo funcion nooki_ia_ag_atras(nodo: entero) -> vacio

// Crea una hoja que copia el tensor `t` (el tensor original sigue siendo del
// llamante).
publico funcion hoja(t: entero) -> entero {
    retornar nooki_ia_ag_hoja(t)
}

// Cambia el tensor de una hoja por una copia de `t` y limpia su gradiente.
publico funcion fijar(nodo: entero, t: entero) -> booleano {
    retornar nooki_ia_ag_fijar(nodo, t) != 0
}

// Copia del tensor que vale este nodo; liberala con `tensorf.liberar`.
publico funcion valor(nodo: entero) -> entero {
    retornar nooki_ia_ag_valor(nodo)
}

// Copia del gradiente tras `atras`, o 0 si no se ha calculado.
publico funcion gradiente(nodo: entero) -> entero {
    retornar nooki_ia_ag_gradiente(nodo)
}

// El unico elemento del tensor si es de un elemento; 0.0 en otro caso.
publico funcion valor_escalar(nodo: entero) -> flotante {
    retornar nooki_ia_ag_valor_escalar(nodo)
}

publico funcion es_hoja(nodo: entero) -> booleano {
    retornar nooki_ia_ag_es_hoja(nodo) != 0
}

// Marca del grafo actual: `soltar_hasta(marca)` libera los nodos creados despues.
publico funcion marca() -> entero {
    retornar nooki_ia_ag_marca()
}

publico funcion soltar_hasta(marca: entero) -> vacio {
    nooki_ia_ag_soltar_hasta(marca)
}

// Libera todos los nodos y sus tensores; los manejadores dejan de valer.
publico funcion liberar(nodo: entero) -> vacio {
    nooki_ia_ag_liberar(nodo)
}

publico funcion suma(a: entero, b: entero) -> entero {
    retornar nooki_ia_ag_suma(a, b)
}

publico funcion resta(a: entero, b: entero) -> entero {
    retornar nooki_ia_ag_resta(a, b)
}

publico funcion multiplicacion(a: entero, b: entero) -> entero {
    retornar nooki_ia_ag_multiplicacion(a, b)
}

publico funcion division(a: entero, b: entero) -> entero {
    retornar nooki_ia_ag_division(a, b)
}

publico funcion producto(a: entero, b: entero) -> entero {
    retornar nooki_ia_ag_producto(a, b)
}

publico funcion relu(a: entero) -> entero {
    retornar nooki_ia_ag_relu(a)
}

publico funcion sigmoide(a: entero) -> entero {
    retornar nooki_ia_ag_sigmoide(a)
}

publico funcion tanh(a: entero) -> entero {
    retornar nooki_ia_ag_tanh(a)
}

publico funcion softmax(a: entero) -> entero {
    retornar nooki_ia_ag_softmax(a)
}

publico funcion log(a: entero) -> entero {
    retornar nooki_ia_ag_log(a)
}

publico funcion transpuesta(a: entero) -> entero {
    retornar nooki_ia_ag_transpuesta(a)
}

publico funcion transpuesta_ultimos(a: entero) -> entero {
    retornar nooki_ia_ag_transpuesta_ultimos(a)
}

publico funcion rebanar(a: entero, eje: entero, inicio: entero, fin: entero) -> entero {
    retornar nooki_ia_ag_rebanar(a, eje, inicio, fin)
}

publico funcion tomar(a: entero, eje: entero, indice: entero) -> entero {
    retornar nooki_ia_ag_tomar(a, eje, indice)
}

publico funcion concatenar(a: entero, b: entero, eje: entero) -> entero {
    retornar nooki_ia_ag_concatenar(a, b, eje)
}

publico funcion reunir(tabla: entero, indices: entero) -> entero {
    retornar nooki_ia_ag_reunir(tabla, indices)
}

publico funcion im2col(a: entero, kh: entero, kw: entero, paso_h: entero, paso_w: entero,
                       relleno_h: entero, relleno_w: entero) -> entero {
    retornar nooki_ia_ag_im2col(a, kh, kw, paso_h, paso_w, relleno_h, relleno_w)
}

publico funcion escalar(a: entero, factor: flotante) -> entero {
    retornar nooki_ia_ag_escalar(a, factor)
}

publico funcion sumar_escalar(a: entero, factor: flotante) -> entero {
    retornar nooki_ia_ag_sumar_escalar(a, factor)
}

publico funcion suma_total(a: entero) -> entero {
    retornar nooki_ia_ag_suma_total(a)
}

publico funcion media(a: entero) -> entero {
    retornar nooki_ia_ag_media(a)
}

publico funcion maximo(a: entero) -> entero {
    retornar nooki_ia_ag_maximo(a)
}

publico funcion minimo(a: entero) -> entero {
    retornar nooki_ia_ag_minimo(a)
}

publico funcion suma_eje(a: entero, eje: entero) -> entero {
    retornar nooki_ia_ag_suma_eje(a, eje)
}

publico funcion media_eje(a: entero, eje: entero) -> entero {
    retornar nooki_ia_ag_media_eje(a, eje)
}

publico funcion maximo_eje(a: entero, eje: entero) -> entero {
    retornar nooki_ia_ag_maximo_eje(a, eje)
}

publico funcion minimo_eje(a: entero, eje: entero) -> entero {
    retornar nooki_ia_ag_minimo_eje(a, eje)
}

publico funcion reformar(a: entero, forma: &Vector<entero>) -> entero {
    retornar nooki_ia_ag_reformar(a, forma)
}

publico funcion a_precision(a: entero, precision: entero) -> entero {
    retornar nooki_ia_ag_a_precision(a, precision)
}

// Propaga desde el nodo. La suma de todas las salidas se toma como objetivo:
// si el nodo vale un escalar, su gradiente inicial es 1.0; si vale un tensor,
// se siembra un 1.0 en cada elemento.
publico funcion atras(nodo: entero) -> vacio {
    nooki_ia_ag_atras(nodo)
}
)nooki";
    }
    if (modulo == "capas") {
        return R"nooki(// Biblioteca estándar: capas y modelos secuenciales sobre autogradf.
// Las capas densas guardan sus pesos y sesgos como hojas de autogradf. Crear
// capas y modelos antes de tomar marcas: una marca solo debe liberar el grafo
// de cada paso, no las hojas de los parámetros. `liberar` libera las
// estructuras de las capas, no los nodos de autogradf.

externo funcion nooki_ia_cap_densa(entradas: entero, salidas: entero, semilla: entero) -> entero
externo funcion nooki_ia_cap_densa_precision(entradas: entero, salidas: entero, semilla: entero, precision: entero) -> entero
externo funcion nooki_ia_cap_relu() -> entero
externo funcion nooki_ia_cap_sigmoide() -> entero
externo funcion nooki_ia_cap_tanh() -> entero
externo funcion nooki_ia_cap_softmax() -> entero
externo funcion nooki_ia_cap_dropout(tasa: flotante, semilla: entero) -> entero
externo funcion nooki_ia_cap_secuencial() -> entero
externo funcion nooki_ia_cap_embedding(vocabulario: entero, dimension: entero, semilla: entero) -> entero
externo funcion nooki_ia_cap_convolucion2d(entradas: entero, salidas: entero, kh: entero, kw: entero, salto: entero, relleno: entero, semilla: entero) -> entero
externo funcion nooki_ia_cap_rnn(entradas: entero, ocultas: entero, semilla: entero) -> entero
externo funcion nooki_ia_cap_lstm(entradas: entero, ocultas: entero, semilla: entero) -> entero
externo funcion nooki_ia_cap_gru(entradas: entero, ocultas: entero, semilla: entero) -> entero
externo funcion nooki_ia_cap_atencion(dimension: entero, cabezas: entero, semilla: entero) -> entero
externo funcion nooki_ia_cap_transformer(dimension: entero, cabezas: entero, ocultas: entero, semilla: entero) -> entero
externo funcion nooki_ia_cap_residual(objeto: entero, x: entero) -> entero
externo funcion nooki_ia_cap_agregar(modelo: entero, capa: entero) -> entero
externo funcion nooki_ia_cap_adelante(objeto: entero, x: entero) -> entero
externo funcion nooki_ia_cap_salidas_modelo(objeto: entero) -> entero
externo funcion nooki_ia_cap_adelante_varias_uno(objeto: entero,
                                                 entradas: &Vector<entero>, indice: entero) -> entero
externo funcion nooki_ia_cap_parametros_total(objeto: entero) -> entero
externo funcion nooki_ia_cap_parametro(objeto: entero, indice: entero) -> entero
externo funcion nooki_ia_cap_descenso(objeto: entero, tasa: flotante) -> entero
externo funcion nooki_ia_cap_modo(objeto: entero, entrenando: entero) -> vacio
externo funcion nooki_ia_cap_liberar(objeto: entero) -> vacio

// Capa densa: pesos (entradas x salidas) y sesgo (salidas), inicializados con
// Xavier uniforme a partir de la semilla, en precision 64.
publico funcion densa(entradas: entero, salidas: entero, semilla: entero) -> entero {
    retornar nooki_ia_cap_densa(entradas, salidas, semilla)
}

// Variante de densa que elige precision 32 o 64.
publico funcion densa_precision(entradas: entero, salidas: entero, semilla: entero, precision: entero) -> entero {
    retornar nooki_ia_cap_densa_precision(entradas, salidas, semilla, precision)
}

publico funcion relu() -> entero {
    retornar nooki_ia_cap_relu()
}

publico funcion sigmoide() -> entero {
    retornar nooki_ia_cap_sigmoide()
}

publico funcion tanh() -> entero {
    retornar nooki_ia_cap_tanh()
}

publico funcion softmax() -> entero {
    retornar nooki_ia_cap_softmax()
}

// Embedding: tabla (vocabulario x dimension) inicializada con Xavier uniforme.
// La entrada es un tensor de indices enteros; la salida añade la dimension.
publico funcion embedding(vocabulario: entero, dimension: entero, semilla: entero) -> entero {
    retornar nooki_ia_cap_embedding(vocabulario, dimension, semilla)
}

// Convolucion 2D sobre NHWC (N, H, W, C) con kernel cuadrado, paso y relleno
// iguales en ambos ejes. Pesos (kh, kw, entradas, salidas) y sesgo (salidas).
publico funcion convolucion2d(entradas: entero, salidas: entero, kh: entero, kw: entero, salto: entero, relleno: entero, semilla: entero) -> entero {
    retornar nooki_ia_cap_convolucion2d(entradas, salidas, kh, kw, salto, relleno, semilla)
}

// Recurrentes secuenciales: entrada (lote, tiempo, entradas) y salida
// (lote, tiempo, ocultas). La memoria inicial de h (y de c en LSTM) es cero.
publico funcion rnn(entradas: entero, ocultas: entero, semilla: entero) -> entero {
    retornar nooki_ia_cap_rnn(entradas, ocultas, semilla)
}

publico funcion lstm(entradas: entero, ocultas: entero, semilla: entero) -> entero {
    retornar nooki_ia_cap_lstm(entradas, ocultas, semilla)
}

publico funcion gru(entradas: entero, ocultas: entero, semilla: entero) -> entero {
    retornar nooki_ia_cap_gru(entradas, ocultas, semilla)
}

// Autoatencion multi-cabeza sin mascara ni normalizacion: entrada
// (lote, tiempo, dimension) y salida de la misma forma.
publico funcion atencion(dimension: entero, cabezas: entero, semilla: entero) -> entero {
    retornar nooki_ia_cap_atencion(dimension, cabezas, semilla)
}

// Bloque transformer basico: autoatencion + residual + feed-forward con relu
// + residual. No lleva normalizacion de capa.
publico funcion transformer(dimension: entero, cabezas: entero, ocultas: entero, semilla: entero) -> entero {
    retornar nooki_ia_cap_transformer(dimension, cabezas, ocultas, semilla)
}

// Suma la entrada a la salida de la capa o modelo: conexión residual.
publico funcion residual(objeto: entero, x: entero) -> entero {
    retornar nooki_ia_cap_residual(objeto, x)
}

// Dropout: apaga cada elemento con probabilidad `tasa` y escala el resto por
// 1/(1-tasa). Usa su propia semilla y se desactiva con `modo`.
publico funcion dropout(tasa: flotante, semilla: entero) -> entero {
    retornar nooki_ia_cap_dropout(tasa, semilla)
}

publico funcion secuencial() -> entero {
    retornar nooki_ia_cap_secuencial()
}

// Añade una capa al modelo. Si devuelve verdadero, el modelo pasa a ser dueño
// de la capa y no se debe liberar por separado.
publico funcion agregar(modelo: entero, capa: entero) -> booleano {
    retornar nooki_ia_cap_agregar(modelo, capa) != 0
}

// Aplica una capa o un modelo secuencial a un nodo de autogradf y devuelve el
// nodo de salida.
publico funcion adelante(objeto: entero, x: entero) -> entero {
    retornar nooki_ia_cap_adelante(objeto, x)
}

// Salidas de un modelo: 1 en secuenciales, N en grafos importados de ONNX.
publico funcion salidas_modelo(objeto: entero) -> entero {
    retornar nooki_ia_cap_salidas_modelo(objeto)
}

// Avance con varias entradas; devuelve una salida por nodo de salida.
publico funcion adelante_varias(objeto: entero, entradas: &Vector<entero>) -> Vector<entero> {
    variable resultado = Vector<entero>.nuevo()
    variable cuantas = nooki_ia_cap_salidas_modelo(objeto)
    variable i = 0
    mientras (i < cuantas) {
        resultado.agregar(nooki_ia_cap_adelante_varias_uno(objeto, entradas, i))
        i = i + 1
    }
    retornar resultado
}

// Nodos hoja de autogradf que son los parámetros de la capa o del modelo.
// No se liberan: pertenecen al grafo de autogradf.
publico funcion parametros(objeto: entero) -> Vector<entero> {
    variable resultado = Vector<entero>.nuevo()
    variable total = nooki_ia_cap_parametros_total(objeto)
    variable i = 0
    mientras (i < total) {
        resultado.agregar(nooki_ia_cap_parametro(objeto, i))
        i = i + 1
    }
    retornar resultado
}

// Un paso de descenso de gradiente (SGD) sobre los parámetros densos después
// de `autogradf.atras`. Devuelve cuantos tensores de parámetros actualizó.
publico funcion descenso(objeto: entero, tasa: flotante) -> entero {
    retornar nooki_ia_cap_descenso(objeto, tasa)
}

// Activa o desactiva el modo de entrenamiento del dropout, recursivamente.
publico funcion modo(objeto: entero, entrenar: booleano) -> vacio {
    nooki_ia_cap_modo(objeto, entrenar como entero)
}

// Libera una capa o un modelo y las capas que contiene. No libera los nodos de
// autogradf ni los tensores de sus parámetros.
publico funcion liberar(objeto: entero) -> vacio {
    nooki_ia_cap_liberar(objeto)
}

externo funcion nooki_ia_cap_exportar_onnx(objeto: entero, ruta: &texto) -> entero

// Exporta un modelo secuencial de capas densas y activaciones a ONNX. El
// dropout se ignora porque el archivo representa la inferencia.
publico funcion exportar_onnx(objeto: entero, ruta: &texto) -> booleano {
    retornar nooki_ia_cap_exportar_onnx(objeto, ruta) != 0
}

externo funcion nooki_ia_cap_cuantizar(objeto: entero, bits: entero) -> entero

// Cuantizacion post-entrenamiento simulada: redondea cada tensor de parametros
// a una rejilla simetrica de 2..16 bits. Los valores siguen en flotante.
publico funcion cuantizar(objeto: entero, bits: entero) -> booleano {
    retornar nooki_ia_cap_cuantizar(objeto, bits) != 0
}

externo funcion nooki_ia_cap_cargar_onnx(ruta: &texto) -> entero

// Importa cadenas de capas densas desde ONNX (MatMul/Add/Gemm y
// activaciones). Devuelve un modelo secuencial de capas, o 0 si no lo soporta.
publico funcion cargar_onnx(ruta: &texto) -> entero {
    retornar nooki_ia_cap_cargar_onnx(ruta)
}
)nooki";
    }
    if (modulo == "confianza") {
        return R"nooki(// Biblioteca estándar: calibracion, cobertura y explicabilidad de redes.
// Las metricas usan las probabilidades de la capa de salida y las etiquetas
// de los conjuntos de `redes`.
usar redes

// Clases de una red de clasificacion: las salidas con entropia, dos con la
// binaria de una salida, y 0 en cualquier otro caso.
funcion numero_clases(red: entero) -> entero {
    variable perdida = redes.tipo_perdida(red)
    si (perdida == 0) {
        retornar redes.salidas(red)
    }
    si (perdida == 1 && redes.salidas(red) == 1) {
        retornar 2
    }
    retornar 0
}

// Probabilidad de la clase `cual`; en la binaria de una salida, la clase 0 es
// 1-p y la clase 1 es p.
funcion probabilidad_clase(red: entero, grupo: entero, fila: entero, cual: entero) -> flotante {
    variable perdida = redes.tipo_perdida(red)
    si (perdida == 0) {
        retornar redes.probabilidad_fila(red, grupo, fila, cual)
    }
    si (perdida == 1 && redes.salidas(red) == 1) {
        variable p: flotante = redes.probabilidad_fila(red, grupo, fila, 0)
        si (cual == 1) {
            retornar p
        }
        retornar 1.0 - p
    }
    retornar 0.0
}

// Confianza de la prediccion: probabilidad de la clase elegida.

// Logaritmo natural por reduccion a [1,2) y serie de atanh.
funcion logaritmo_natural(x: flotante) -> flotante {
    si (x <= 0.0) {
        retornar -745.0
    }
    variable y = x
    variable k = 0
    mientras (y >= 2.0) {
        y = y * 0.5
        k = k + 1
    }
    mientras (y < 1.0) {
        y = y * 2.0
        k = k - 1
    }
    variable t = (y - 1.0) / (y + 1.0)
    variable t2 = t * t
    variable termino = t
    variable suma = 0.0
    variable n = 1
    mientras (n <= 41) {
        suma = suma + termino / (n como flotante)
        termino = termino * t2
        n = n + 2
    }
    retornar 2.0 * suma + (k como flotante) * 0.6931471805599453
}

// Exponencial natural con reduccion de rango y serie de Taylor.
funcion exponencial_natural(x: flotante) -> flotante {
    variable y = x / 0.6931471805599453
    si (y >= 0.0) {
        y = y + 0.5
    } sino {
        y = y - 0.5
    }
    variable k = y como entero
    variable r = x - (k como flotante) * 0.6931471805599453
    variable suma = 1.0
    variable termino = 1.0
    variable n = 1
    mientras (n <= 30) {
        termino = termino * r / (n como flotante)
        suma = suma + termino
        n = n + 1
    }
    variable i = 0
    si (k > 0) {
        mientras (i < k) {
            suma = suma * 2.0
            i = i + 1
        }
    } sino {
        mientras (i > k) {
            suma = suma * 0.5
            i = i - 1
        }
    }
    retornar suma
}

// Probabilidad de una clase a partir del vector de salidas de la red.
funcion probabilidad_entrada(red: entero, salidas: &Vector<flotante>, cual: entero) -> flotante {
    variable perdida = redes.tipo_perdida(red)
    si (perdida == 0) {
        si (cual < 0 || cual >= salidas.largo()) {
            retornar 0.0
        }
        retornar salidas.obtener(cual)
    }
    si (perdida == 1 && redes.salidas(red) == 1) {
        variable p = salidas.obtener(0)
        si (cual == 1) {
            retornar p
        }
        retornar 1.0 - p
    }
    retornar 0.0
}

funcion confianza_fila(red: entero, grupo: entero, fila: entero) -> flotante {
    variable cuantas = numero_clases(red)
    si (cuantas <= 0) {
        retornar 0.0
    }
    variable elegida = redes.clasificar_fila(red, grupo, fila)
    si (elegida < 0 || elegida >= cuantas) {
        retornar 0.0
    }
    retornar probabilidad_clase(red, grupo, fila, elegida)
}

// Media de la confianza de las predicciones del conjunto.
publico funcion confianza_media(red: entero, grupo: entero) -> flotante {
    variable cuantas = numero_clases(red)
    si (cuantas <= 0) {
        retornar -1.0
    }
    variable filas = redes.conjunto_filas(grupo)
    si (filas <= 0) {
        retornar -1.0
    }
    variable suma = 0.0
    variable i = 0
    mientras (i < filas) {
        suma = suma + confianza_fila(red, grupo, i)
        i = i + 1
    }
    retornar suma / (filas como flotante)
}


funcion nll_temperatura(red: entero, grupo: entero, temperatura: flotante) -> flotante {
    variable cuantas = numero_clases(red)
    variable filas = redes.conjunto_filas(grupo)
    si (cuantas <= 1 || filas <= 0 || temperatura <= 0.0) {
        retornar -1.0
    }
    variable total = 0.0
    variable i = 0
    mientras (i < filas) {
        variable etiqueta = redes.conjunto_clase_de(grupo, i)
        si (etiqueta < 0 || etiqueta >= cuantas) {
            retornar -1.0
        }
        variable suma = 0.0
        variable elegida = 0.0
        variable c = 0
        mientras (c < cuantas) {
            variable p = probabilidad_clase(red, grupo, i, c)
            si (p < 0.000000000001) {
                p = 0.000000000001
            }
            variable e = exponencial_natural(logaritmo_natural(p) / temperatura)
            suma = suma + e
            si (c == etiqueta) {
                elegida = e
            }
            c = c + 1
        }
        si (suma <= 0.0 || elegida <= 0.0) {
            retornar -1.0
        }
        total = total + (0.0 - logaritmo_natural(elegida / suma))
        i = i + 1
    }
    retornar total / (filas como flotante)
}

// Temperatura T que minimiza la perdida de entropia cruzada del conjunto.
publico funcion temperatura(red: entero, grupo: entero) -> flotante {
    si (numero_clases(red) <= 1) {
        retornar -1.0
    }
    variable filas = redes.conjunto_filas(grupo)
    si (filas <= 0) {
        retornar -1.0
    }
    variable mejor_t = 1.0
    variable mejor = nll_temperatura(red, grupo, mejor_t)
    si (mejor < 0.0) {
        retornar -1.0
    }
    variable t = 0.05
    mientras (t <= 20.0) {
        variable valor = nll_temperatura(red, grupo, t)
        si (valor >= 0.0 && valor < mejor) {
            mejor = valor
            mejor_t = t
        }
        t = t + 0.05
    }
    retornar mejor_t
}

// Probabilidad de una clase tras aplicar la temperatura a las salidas.
publico funcion probabilidad_calibrada(red: entero, x: &Vector<flotante>, temperatura: flotante,
                                       cual: entero) -> flotante {
    si (temperatura <= 0.0) {
        retornar 0.0
    }
    variable cuantas = numero_clases(red)
    si (cuantas <= 0 || cual < 0 || cual >= cuantas) {
        retornar 0.0
    }
    variable salidas = redes.probabilidades(red, x)
    variable suma = 0.0
    variable elegida = 0.0
    variable c = 0
    mientras (c < cuantas) {
        variable p = probabilidad_entrada(red, &salidas, c)
        si (p < 0.000000000001) {
            p = 0.000000000001
        }
        variable e = exponencial_natural(logaritmo_natural(p) / temperatura)
        suma = suma + e
        si (c == cual) {
            elegida = e
        }
        c = c + 1
    }
    si (suma <= 0.0) {
        retornar 0.0
    }
    retornar elegida / suma
}

// Error de calibracion esperado: agrupa por confianza y compara la confianza
// media con la exactitud de cada cubo.
publico funcion ece(red: entero, grupo: entero, cubos: entero) -> flotante {
    si (cubos < 1) {
        retornar -1.0
    }
    si (numero_clases(red) <= 0) {
        retornar -1.0
    }
    variable filas = redes.conjunto_filas(grupo)
    si (filas <= 0) {
        retornar -1.0
    }
    variable conteo = Vector<entero>.nuevo()
    variable suma_confianza = Vector<flotante>.nuevo()
    variable aciertos = Vector<entero>.nuevo()
    variable k = 0
    mientras (k < cubos) {
        conteo.agregar(0)
        suma_confianza.agregar(0.0)
        aciertos.agregar(0)
        k = k + 1
    }
    variable i = 0
    mientras (i < filas) {
        variable conf = confianza_fila(red, grupo, i)
        variable cubo = (conf * (cubos como flotante)) como entero
        si (cubo < 0) {
            cubo = 0
        }
        si (cubo >= cubos) {
            cubo = cubos - 1
        }
        variable n = conteo.obtener(cubo)
        conteo.modificar(cubo, n + 1)
        suma_confianza.modificar(cubo, suma_confianza.obtener(cubo) + conf)
        variable a = aciertos.obtener(cubo)
        si (redes.clasificar_fila(red, grupo, i) == redes.conjunto_clase_de(grupo, i)) {
            aciertos.modificar(cubo, a + 1)
        }
        i = i + 1
    }
    variable total = 0.0
    variable error = 0.0
    k = 0
    mientras (k < cubos) {
        variable n = conteo.obtener(k)
        si (n > 0) {
            variable conf_media = suma_confianza.obtener(k) / (n como flotante)
            variable exactitud = (aciertos.obtener(k) como flotante) / (n como flotante)
            variable diferencia = conf_media - exactitud
            si (diferencia < 0.0) {
                diferencia = 0.0 - diferencia
            }
            error = error + (n como flotante) * diferencia
            total = total + (n como flotante)
        }
        k = k + 1
    }
    si (total <= 0.0) {
        retornar -1.0
    }
    retornar error / total
}

// Fraccion de filas cuya confianza alcanza el umbral.
publico funcion cobertura(red: entero, grupo: entero, umbral: flotante) -> flotante {
    si (numero_clases(red) <= 0) {
        retornar -1.0
    }
    variable filas = redes.conjunto_filas(grupo)
    si (filas <= 0) {
        retornar -1.0
    }
    variable cubiertas = 0
    variable i = 0
    mientras (i < filas) {
        si (confianza_fila(red, grupo, i) >= umbral) {
            cubiertas = cubiertas + 1
        }
        i = i + 1
    }
    retornar (cubiertas como flotante) / (filas como flotante)
}

// Exactitud entre las filas que alcanzan el umbral de confianza.
publico funcion precision_cobertura(red: entero, grupo: entero, umbral: flotante) -> flotante {
    si (numero_clases(red) <= 0) {
        retornar -1.0
    }
    variable filas = redes.conjunto_filas(grupo)
    si (filas <= 0) {
        retornar -1.0
    }
    variable cubiertas = 0
    variable correctas = 0
    variable i = 0
    mientras (i < filas) {
        si (confianza_fila(red, grupo, i) >= umbral) {
            cubiertas = cubiertas + 1
            si (redes.clasificar_fila(red, grupo, i) == redes.conjunto_clase_de(grupo, i)) {
                correctas = correctas + 1
            }
        }
        i = i + 1
    }
    si (cubiertas == 0) {
        retornar 0.0
    }
    retornar (correctas como flotante) / (cubiertas como flotante)
}

// Mezcla local (Park-Miller) para no tocar el generador global.
funcion mezclar(indices: &Vector<entero>, semilla: entero) -> vacio {
    variable estado = semilla % 2147483647
    si (estado < 0) {
        estado = 0 - estado
    }
    si (estado == 0) {
        estado = 1
    }
    variable i = indices.largo() - 1
    mientras (i > 0) {
        estado = (estado * 16807) % 2147483647
        variable j = estado % (i + 1)
        variable a = indices.obtener(i)
        variable b = indices.obtener(j)
        indices.modificar(i, b)
)nooki"
               R"nooki(        indices.modificar(j, a)
        i = i - 1
    }
}


// Exactitud por grupo definido en un vector de etiquetas (una por fila).
// Devuelve -1 para los grupos sin filas; vacio si la red no es de clasificacion.
publico funcion exactitud_por_grupo(red: entero, grupo: entero, etiquetas: &Vector<entero>,
                                    grupos: entero) -> Vector<flotante> {
    variable resultado = Vector<flotante>.nuevo()
    si (grupos < 1 || numero_clases(red) <= 0) {
        retornar resultado
    }
    variable filas = redes.conjunto_filas(grupo)
    si (filas <= 0 || etiquetas.largo() < filas) {
        retornar resultado
    }
    variable conteo = Vector<entero>.nuevo()
    variable aciertos = Vector<entero>.nuevo()
    variable i = 0
    mientras (i < grupos) {
        resultado.agregar(-1.0)
        conteo.agregar(0)
        aciertos.agregar(0)
        i = i + 1
    }
    variable fila = 0
    mientras (fila < filas) {
        variable g = etiquetas.obtener(fila)
        si (g >= 0 && g < grupos) {
            variable n = conteo.obtener(g)
            conteo.modificar(g, n + 1)
            si (redes.clasificar_fila(red, grupo, fila) == redes.conjunto_clase_de(grupo, fila)) {
                variable a = aciertos.obtener(g)
                aciertos.modificar(g, a + 1)
            }
        }
        fila = fila + 1
    }
    i = 0
    mientras (i < grupos) {
        variable n = conteo.obtener(i)
        si (n > 0) {
            resultado.modificar(i, (aciertos.obtener(i) como flotante) / (n como flotante))
        }
        i = i + 1
    }
    retornar resultado
}

// Maxima diferencia de exactitud entre grupos con filas; -1 si no aplica.
publico funcion brecha_grupos(red: entero, grupo: entero, etiquetas: &Vector<entero>,
                              grupos: entero) -> flotante {
    variable valores = exactitud_por_grupo(red, grupo, etiquetas, grupos)
    si (valores.largo() <= 0) {
        retornar -1.0
    }
    variable minimo = 2.0
    variable maximo = -1.0
    variable i = 0
    mientras (i < valores.largo()) {
        variable v = valores.obtener(i)
        si (v >= 0.0) {
            si (v < minimo) {
                minimo = v
            }
            si (v > maximo) {
                maximo = v
            }
        }
        i = i + 1
    }
    si (maximo < 0.0) {
        retornar -1.0
    }
    retornar maximo - minimo
}

// Importancia por permutacion: caida de exactitud (clasificacion) o aumento
// del error (regresion) al barajar cada columna. Un valor mayor indica mas
// dependencia de esa entrada.
publico funcion importancias(red: entero, grupo: entero, repeticiones: entero,
                             semilla: entero) -> Vector<flotante> {
    variable resultado = Vector<flotante>.nuevo()
    variable perdida = redes.tipo_perdida(red)
    variable es_clasificacion = perdida == 0 || perdida == 1
    si (!es_clasificacion && perdida != 2) {
        retornar resultado
    }
    si (repeticiones < 1) {
        retornar resultado
    }
    variable filas = redes.conjunto_filas(grupo)
    variable columnas = redes.conjunto_entradas(grupo)
    variable cuantas_salidas = redes.conjunto_salidas(grupo)
    si (filas <= 0 || columnas <= 0 || cuantas_salidas <= 0) {
        retornar resultado
    }
    variable base = 0.0
    si (es_clasificacion) {
        base = redes.exactitud(red, grupo)
    } sino {
        base = redes.error_conjunto(red, grupo)
    }
    si (base < 0.0) {
        retornar resultado
    }
    variable columna = 0
    mientras (columna < columnas) {
        variable suma = 0.0
        variable repeticion = 0
        mientras (repeticion < repeticiones) {
            variable indices = Vector<entero>.nuevo()
            variable r = 0
            mientras (r < filas) {
                indices.agregar(r)
                r = r + 1
            }
            mezclar(&indices, semilla + columna * 7919 + repeticion * 104729)
            variable copia = redes.conjunto(columnas, cuantas_salidas)
            variable i = 0
            mientras (i < filas) {
                variable x = Vector<flotante>.nuevo()
                variable k = 0
                mientras (k < columnas) {
                    si (k == columna) {
                        x.agregar(redes.conjunto_entrada(grupo, indices.obtener(i), k))
                    } sino {
                        x.agregar(redes.conjunto_entrada(grupo, i, k))
                    }
                    k = k + 1
                }
                si (es_clasificacion) {
                    variable objetivo = redes.conjunto_clase_de(grupo, i)
                    redes.conjunto_clase(copia, &x, objetivo)
                } sino {
                    variable y = Vector<flotante>.nuevo()
                    variable k2 = 0
                    mientras (k2 < cuantas_salidas) {
                        y.agregar(redes.conjunto_salida(grupo, i, k2))
                        k2 = k2 + 1
                    }
                    redes.conjunto_fila(copia, &x, &y)
                }
                i = i + 1
            }
            variable medida = 0.0
            si (es_clasificacion) {
                medida = redes.exactitud(red, copia)
            } sino {
                medida = redes.error_conjunto(red, copia)
            }
            si (es_clasificacion) {
                suma = suma + (base - medida)
            } sino {
                suma = suma + (medida - base)
            }
            redes.liberar_conjunto(copia)
            repeticion = repeticion + 1
        }
        resultado.agregar(suma / (repeticiones como flotante))
        columna = columna + 1
    }
    retornar resultado
}
)nooki";
    }
    if (modulo == "privacidad") {
        return R"nooki(// Biblioteca estándar: mecanismos basicos de privacidad diferencial.
// Usa el generador global de `aleatorio`; fija la semilla con aleatorio.semilla
// antes de pedir ruido si se necesita reproducibilidad.
usar aleatorio

// Logaritmo natural por reduccion a [1,2) y serie de atanh.
funcion logaritmo_natural(x: flotante) -> flotante {
    si (x <= 0.0) {
        retornar -745.0
    }
    variable y = x
    variable k = 0
    mientras (y >= 2.0) {
        y = y * 0.5
        k = k + 1
    }
    mientras (y < 1.0) {
        y = y * 2.0
        k = k - 1
    }
    variable t = (y - 1.0) / (y + 1.0)
    variable t2 = t * t
    variable termino = t
    variable suma = 0.0
    variable n = 1
    mientras (n <= 41) {
        suma = suma + termino / (n como flotante)
        termino = termino * t2
        n = n + 2
    }
    retornar 2.0 * suma + (k como flotante) * 0.6931471805599453
}

funcion raiz_cuadrada(valor: flotante) -> flotante {
    si (valor <= 0.0) {
        retornar 0.0
    }
    variable y = valor
    si (y < 1.0) {
        y = 1.0
    }
    variable i = 0
    mientras (i < 60) {
        y = 0.5 * (y + valor / y)
        i = i + 1
    }
    retornar y
}

funcion ruido_laplace(escala: flotante) -> flotante {
    variable u = aleatorio.decimal()
    si (u < 0.000000000001) {
        u = 0.000000000001
    }
    si (u > 0.999999999999) {
        u = 0.999999999999
    }
    si (u < 0.5) {
        retornar escala * logaritmo_natural(2.0 * u)
    }
    retornar 0.0 - escala * logaritmo_natural(2.0 * (1.0 - u))
}

// Mecanismo de Laplace: sensibilidad L1 y presupuesto epsilon.
publico funcion laplace(valor: flotante, sensibilidad: flotante, epsilon: flotante) -> flotante {
    si (sensibilidad < 0.0) {
        sensibilidad = 0.0
    }
    si (epsilon <= 0.0) {
        retornar valor
    }
    retornar valor + ruido_laplace(sensibilidad / epsilon)
}

// Mecanismo gaussiano: sensibilidad L2, epsilon y delta.
publico funcion gaussiana(valor: flotante, sensibilidad: flotante, epsilon: flotante,
                          delta: flotante) -> flotante {
    si (sensibilidad < 0.0) {
        sensibilidad = 0.0
    }
    si (epsilon <= 0.0 || delta <= 0.0 || delta >= 1.0) {
        retornar valor
    }
    variable sigma = sensibilidad / epsilon
    sigma = sigma * raiz_cuadrada(2.0 * logaritmo_natural(1.25 / delta))
    variable u = 0.0
    variable v = 0.0
    variable s = 0.0
    variable intentos = 0
    mientras (intentos < 100) {
        u = 2.0 * aleatorio.decimal() - 1.0
        v = 2.0 * aleatorio.decimal() - 1.0
        s = u * u + v * v
        si (s > 0.0 && s < 1.0) {
            intentos = 100
        } sino {
            intentos = intentos + 1
        }
    }
    si (s <= 0.0 || s >= 1.0) {
        retornar valor
    }
    variable factor = raiz_cuadrada((0.0 - 2.0 * logaritmo_natural(s)) / s)
    retornar valor + sigma * u * factor
}

// Media privada: acota cada valor al intervalo [minimo, maximo] y suma ruido
// de Laplace con sensibilidad (maximo - minimo) / n.
publico funcion media_privada(valores: &Vector<flotante>, minimo: flotante, maximo: flotante,
                              epsilon: flotante) -> flotante {
    variable n = valores.largo()
    si (n <= 0 || epsilon <= 0.0 || maximo < minimo) {
        retornar 0.0
    }
    variable suma = 0.0
    variable i = 0
    mientras (i < n) {
        variable x = valores.obtener(i)
        si (x < minimo) {
            x = minimo
        }
        si (x > maximo) {
            x = maximo
        }
        suma = suma + x
        i = i + 1
    }
    variable media = suma / (n como flotante)
    variable sensibilidad = (maximo - minimo) / (n como flotante)
    retornar laplace(media, sensibilidad, epsilon)
}

// Cota superior de (epsilon, delta)-DP para DP-SGD con recorte C y ruido
// sigma = ruido * C. Usa la composicion de RDP del mecanismo gaussiano:
// por paso, RDP(alpha) = 2 * alpha / ruido^2; tras `pasos` pasos se convierte
// a epsilon = RDP + ln(1/delta)/(alpha-1), minimizando sobre alpha entero.
// No incluye amplificacion por muestreo; es una cota conservadora.
publico funcion epsilon_dp(ruido: flotante, pasos: entero, delta: flotante) -> flotante {
    si (ruido <= 0.0 || pasos < 1 || delta <= 0.0 || delta >= 1.0) {
        retornar -1.0
    }
    variable log_delta = logaritmo_natural(1.0 / delta)
    variable mejor = 0.0
    variable alpha = 2.0
    mientras (alpha <= 64.0) {
        variable rdp = 2.0 * alpha * (pasos como flotante) / (ruido * ruido)
        variable epsilon = rdp + log_delta / (alpha - 1.0)
        si (alpha == 2.0 || epsilon < mejor) {
            mejor = epsilon
        }
        alpha = alpha + 1.0
    }
    retornar mejor
}

// Ruido minimo (multiplicador sigma) para que epsilon_dp(ruido, pasos, delta)
// no supere `epsilon`, por busqueda binaria sobre la cota anterior.
publico funcion ruido_dp(epsilon: flotante, pasos: entero, delta: flotante) -> flotante {
    si (epsilon <= 0.0 || pasos < 1 || delta <= 0.0 || delta >= 1.0) {
        retornar -1.0
    }
    variable bajo = 0.0
    variable alto = 1.0
    variable intentos = 0
    mientras (intentos < 80 && epsilon_dp(alto, pasos, delta) > epsilon) {
        alto = alto * 2.0
        intentos = intentos + 1
    }
    si (intentos >= 80) {
        retornar -1.0
    }
    variable i = 0
    mientras (i < 80) {
        variable medio = (bajo + alto) * 0.5
        variable valor = epsilon_dp(medio, pasos, delta)
        si (valor < 0.0 || valor > epsilon) {
            bajo = medio
        } sino {
            alto = medio
        }
        i = i + 1
    }
    retornar alto
}

// Contabilidad RDP con muestreo sin reemplazo de fraccion `muestra` por paso.
externo funcion nooki_priv_epsilon_dp_muestreo(ruido: flotante, pasos: entero,
                                                delta: flotante, muestra: flotante) -> flotante
externo funcion nooki_priv_ruido_dp_muestreo(epsilon: flotante, pasos: entero,
                                             delta: flotante, muestra: flotante) -> flotante

publico funcion epsilon_dp_muestreo(ruido: flotante, pasos: entero, delta: flotante,
                                    muestra: flotante) -> flotante {
    retornar nooki_priv_epsilon_dp_muestreo(ruido, pasos, delta, muestra)
}

publico funcion ruido_dp_muestreo(epsilon: flotante, pasos: entero, delta: flotante,
                                  muestra: flotante) -> flotante {
    retornar nooki_priv_ruido_dp_muestreo(epsilon, pasos, delta, muestra)
}
)nooki";
    }
    if (modulo == "resultado") {
        return R"(// Biblioteca estándar: el resultado de una operación que puede fallar.
publico enumeracion resultado {
    Ok(valor: entero)
    Error(mensaje: texto)
}
)";
    }
    if (modulo == "textos") {
        return R"(// Biblioteca estándar: utilidades sobre listas de textos.
// Convierte un número en texto, para poder componer mensajes: 42 -> "42".
publico funcion de_entero(valor: entero) -> texto {
    si (valor == 0) {
        retornar "0" + ""
    }
    variable negativo = valor < 0
    variable resto = valor
    si (negativo) {
        resto = 0 - resto
    }

    // Los dígitos salen del revés; se guardan y luego se componen al derecho.
    variable digitos = Vector<entero>.nuevo()
    mientras (resto > 0) {
        digitos.agregar(resto % 10)
        resto = resto / 10
    }

    variable salida = "" + ""
    si (negativo) {
        salida = "-" + ""
    }
    variable i = digitos.largo() - 1
    mientras (i >= 0) {
        salida = salida.agregar_codigo(48 + digitos.obtener(i))
        i = i - 1
    }
    retornar salida
}

// Un flotante sale con coma decimal y sin ceros de más: 2,5 y 3.
publico funcion de_flotante(valor: flotante) -> texto {
    variable negativo = valor < 0.0
    variable magnitud = valor
    si (negativo) {
        magnitud = 0.0 - magnitud
    }

    variable entera = magnitud como entero
    variable fraccion = magnitud - (entera como flotante)

    variable salida = de_entero(entera)
    si (negativo) {
        salida = "-" + salida
    }

    // Seis decimales redondeados; si no queda fracción, no se pone coma.
    variable milesimas = (fraccion * 1000000.0 + 0.5) como entero
    si (milesimas >= 1000000) {
        milesimas = 999999
    }
    si (milesimas == 0) {
        retornar salida
    }

    variable cuantos = 6
    mientras (cuantos > 0 && milesimas % 10 == 0) {
        milesimas = milesimas / 10
        cuantos = cuantos - 1
    }

    // Los dígitos de la fracción, con ceros a la izquierda hasta `cuantos`.
    variable cifras = Vector<entero>.nuevo()
    variable resto = milesimas
    mientras (resto > 0) {
        cifras.agregar(resto % 10)
        resto = resto / 10
    }
    variable relleno = cuantos - cifras.largo()

    variable decimales = "" + ""
    variable rellenos = 0
    mientras (rellenos < relleno) {
        decimales = decimales.agregar_codigo(48)
        rellenos = rellenos + 1
    }
    variable i = cifras.largo() - 1
    mientras (i >= 0) {
        decimales = decimales.agregar_codigo(48 + cifras.obtener(i))
        i = i - 1
    }

    variable coma = "," + ""
    retornar salida + coma + decimales
}

publico funcion unir(partes: &Vector<texto>, separador: texto) -> texto {
    variable junto = ""
    variable i = 0
    mientras (i < partes.largo()) {
        si (i > 0) {
            junto = junto + separador
        }
        junto = junto + partes.obtener(i)
        i = i + 1
    }
    retornar junto
}

publico funcion repetir(pieza: &texto, veces: entero) -> texto {
    variable junto = ""
    variable i = 0
    mientras (i < veces) {
        junto = junto + *pieza
        i = i + 1
    }
    retornar junto
}

publico funcion contar(pieza: &texto, aguja: &texto) -> entero {
    variable total = 0
    variable resto = *pieza
    mientras (resto.largo() > 0) {
        variable posicion = resto.buscar(*aguja)
        si (posicion < 0) {
            romper
        }
        total = total + 1
        resto = resto.subtexto(posicion + 1, resto.largo())
    }
    retornar total
}

// ¿Aparece la aguja en algún sitio?
publico funcion contiene(cadena: &texto, aguja: &texto) -> booleano {
    retornar (*cadena).buscar(aguja) >= 0
}

// ¿Empieza por ese prefijo?
publico funcion empieza_con(cadena: &texto, prefijo: &texto) -> booleano {
    variable largo_prefijo: entero = (*prefijo).largo()
    si (largo_prefijo > (*cadena).largo()) {
        retornar falso
    }
    variable principio: texto = (*cadena).subtexto(0, largo_prefijo)
    retornar principio == *prefijo
}

// ¿Termina con ese sufijo?
publico funcion termina_con(cadena: &texto, sufijo: &texto) -> booleano {
    variable largo_cadena: entero = (*cadena).largo()
    variable largo_sufijo: entero = (*sufijo).largo()
    si (largo_sufijo > largo_cadena) {
        retornar falso
    }
    variable final: texto = (*cadena).subtexto(largo_cadena - largo_sufijo, largo_sufijo)
    retornar final == *sufijo
}

// El texto al revés, carácter a carácter.
publico funcion invertir(cadena: &texto) -> texto {
    variable salida: texto = "" + ""
    variable i: entero = (*cadena).largo() - 1
    mientras (i >= 0) {
        // El trozo, en un local: si va directo a la concatenación, el temporal
        // que devuelve `subtexto` se queda sin dueño (uno por carácter).
        variable letra: texto = (*cadena).subtexto(i, 1)
        salida = salida + letra
        i = i - 1
    }
    retornar salida
}

// El texto partido por un separador. Un separador vacío devuelve el texto entero.
publico funcion dividir(cadena: &texto, separador: &texto) -> Vector<texto> {
    variable partes: Vector<texto> = Vector<texto>.nuevo()
    variable largo_separador: entero = (*separador).largo()
    si (largo_separador == 0) {
        // `*cadena` es una vista: hay que copiarla antes de guardarla, o el
        // vector se quedaría con el búfer del llamante.
        variable copia: texto = *cadena + ""
        partes.agregar(copia)
        retornar partes
    }

    variable resto: texto = *cadena + ""
    mientras (resto.largo() > 0) {
        variable posicion: entero = resto.buscar(separador)
        si (posicion < 0) {
            romper
        }
        variable trozo: texto = resto.subtexto(0, posicion)
        partes.agregar(trozo)
        resto = resto.subtexto(posicion + largo_separador,
                               resto.largo() - posicion - largo_separador)
    }
    partes.agregar(resto)
    retornar partes
}

// Cambia todas las apariciones de un trozo por otro.
publico funcion reemplazar(cadena: &texto, viejo: &texto, sustituto: &texto) -> texto {
    variable largo_viejo: entero = (*viejo).largo()
    si (largo_viejo == 0) {
        // Devolver la vista dejaría al llamante con el búfer del que prestó.
        retornar *cadena + ""
    }

    variable salida: texto = "" + ""
    variable resto: texto = *cadena + ""
    mientras (resto.largo() > 0) {
        variable posicion: entero = resto.buscar(viejo)
        si (posicion < 0) {
            romper
        }
        variable antes: texto = resto.subtexto(0, posicion)
        salida = salida + antes
        salida = salida + *sustituto
        resto = resto.subtexto(posicion + largo_viejo, resto.largo() - posicion - largo_viejo)
    }
    salida = salida + resto
    retornar salida
}

// Ordena el vector en su sitio, de menor a mayor. Burbuja: con los tamaños que
// maneja un programa de este lenguaje, la claridad vale más que la constante.
publico funcion ordenar(partes: &Vector<texto>) -> vacio {
    variable cuantas: entero = partes.largo()
    variable i: entero = 0
    mientras (i < cuantas) {
        variable j: entero = 0
        mientras (j + 1 < cuantas - i) {
            si (partes.obtener(j) > partes.obtener(j + 1)) {
                variable a: texto = partes.obtener(j) + ""
                variable b: texto = partes.obtener(j + 1) + ""
                partes.modificar(j, b)
                variable otra: texto = a + ""
                partes.modificar(j + 1, otra)
            }
            j = j + 1
        }
        i = i + 1
    }
}


// La cifra hexadecimal de un caracter ('0'..'9', 'a'..'f'), o -1.
funcion cifra_hexa(letra: entero) -> entero {
    si (letra >= 48 && letra <= 57) {
        retornar letra - 48
    } sino si (letra >= 65 && letra <= 70) {
        retornar letra - 55
    } sino si (letra >= 97 && letra <= 102) {
        retornar letra - 87
    }
    retornar -1
}

// El valor de un campo de formulario o de una URL: "+" es un espacio y "%XX"
// un byte (si es UTF-8, se juntan los bytes que siguen al primero).
publico funcion de_url(entrada: &texto) -> texto {
    variable copia = *entrada
    variable salida = "" + ""
    variable i = 0
    mientras (i < copia.largo()) {
        variable letra = copia.caracter(i)
        si (letra == 43) {
            salida = salida.agregar_codigo(32)
            i = i + 1
            continuar
        }
        variable primero = -1
        si (letra == 37 && i + 2 < copia.largo()) {
            variable alta = cifra_hexa(copia.caracter(i + 1))
            variable baja = cifra_hexa(copia.caracter(i + 2))
            si (alta >= 0 && baja >= 0) {
                primero = alta * 16 + baja
            }
        }
        si (primero < 0) {
            salida = salida.agregar_codigo(letra)
            i = i + 1
            continuar
        }
        variable cuantos = 0
        si (primero >= 240) {
            cuantos = 3
        } sino si (primero >= 224) {
            cuantos = 2
        } sino si (primero >= 192) {
            cuantos = 1
        }
        variable codigo = primero
        si (primero >= 192) {
            si (primero < 224) {
                codigo = primero - 192
            } sino si (primero < 240) {
                codigo = primero - 224
            } sino {
                codigo = primero - 240
            }
        }
        variable j = 1
        variable vale = verdadero
        mientras (j <= cuantos) {
            variable otro = -1
            si (i + j * 3 + 2 < copia.largo() && copia.caracter(i + j * 3) == 37) {
                variable h1 = cifra_hexa(copia.caracter(i + j * 3 + 1))
                variable h2 = cifra_hexa(copia.caracter(i + j * 3 + 2))
                si (h1 >= 0 && h2 >= 0) {
                    otro = h1 * 16 + h2
                }
            }
            si (otro < 0) {
                vale = falso
                romper
            }
            codigo = codigo * 64 + (otro - 128)
            j = j + 1
        }
        si (!vale) {
            salida = salida.agregar_codigo(primero)
            i = i + 3
            continuar
        }
        salida = salida.agregar_codigo(codigo)
        i = i + (cuantos + 1) * 3
    }
    retornar salida
}
)";
    }
    if (modulo == "redes") {
        return R"(// Biblioteca estándar: redes neuronales de una capa oculta.
// Se entrenan con descenso de gradiente sobre el grafo de autograd.
externo funcion nooki_ia_red_nueva(entradas: entero, ocultas: entero) -> entero
externo funcion nooki_ia_red_ejemplo(red: entero, x1: flotante, x2: flotante,
                                     x3: flotante, x4: flotante,
                                     esperado: flotante) -> vacio
externo funcion nooki_ia_red_ejemplos(red: entero) -> entero
externo funcion nooki_ia_red_entrenar(red: entero, vueltas: entero, tasa: flotante) -> vacio
externo funcion nooki_ia_red_predecir(red: entero, x1: flotante, x2: flotante,
                                      x3: flotante, x4: flotante) -> flotante
externo funcion nooki_ia_red_error(red: entero) -> flotante
externo funcion nooki_ia_red_liberar(red: entero) -> vacio
externo funcion nooki_ia_red_guardar(red: entero, ruta: &texto) -> entero
externo funcion nooki_ia_red_cargar(ruta: &texto) -> entero
externo funcion nooki_ia_red2_nueva(entradas: entero, ocultas: entero) -> entero
externo funcion nooki_ia_red2_ejemplo(red: entero, x1: flotante, x2: flotante,
                                      x3: flotante, x4: flotante,
                                      esperado: flotante) -> vacio
externo funcion nooki_ia_red2_ejemplos(red: entero) -> entero
externo funcion nooki_ia_red2_entrenar(red: entero, vueltas: entero, tasa: flotante) -> vacio
externo funcion nooki_ia_red2_predecir(red: entero, x1: flotante, x2: flotante,
                                       x3: flotante, x4: flotante) -> flotante
externo funcion nooki_ia_red2_error(red: entero) -> flotante
externo funcion nooki_ia_red2_liberar(red: entero) -> vacio
externo funcion nooki_ia_red2_guardar(red: entero, ruta: &texto) -> entero
externo funcion nooki_ia_red2_cargar(ruta: &texto) -> entero
externo funcion nooki_ia_red2_a_capas_simple(red: entero) -> entero

externo funcion nooki_ia_clases_nueva(entradas: entero, ocultas: entero, clases: entero) -> entero
externo funcion nooki_ia_clases_ejemplo(red: entero, x1: flotante, x2: flotante,
                                         x3: flotante, x4: flotante, cual: entero) -> vacio
externo funcion nooki_ia_clases_entrenar(red: entero, vueltas: entero, tasa: flotante) -> vacio
externo funcion nooki_ia_clases_predecir(red: entero, x1: flotante, x2: flotante,
                                         x3: flotante, x4: flotante) -> entero
externo funcion nooki_ia_clases_probabilidad(red: entero, x1: flotante, x2: flotante,
                                             x3: flotante, x4: flotante, cual: entero) -> flotante
externo funcion nooki_ia_clases_aciertos(red: entero) -> entero
externo funcion nooki_ia_clases_total(red: entero) -> entero
externo funcion nooki_ia_clases_liberar(red: entero) -> vacio
externo funcion nooki_ia_clases_guardar(red: entero, ruta: &texto) -> entero
externo funcion nooki_ia_clases_cargar(ruta: &texto) -> entero
externo funcion nooki_ia_clases_ejemplo_datos(red: entero, x: &Vector<flotante>,
                                               cual: entero) -> entero
externo funcion nooki_ia_clases_predecir_datos(red: entero, x: &Vector<flotante>) -> entero
externo funcion nooki_ia_clases_probabilidad_datos(red: entero, x: &Vector<flotante>,
                                                    cual: entero) -> flotante
externo funcion nooki_ia_clases2_nueva(entradas: entero, ocultas: entero, clases: entero) -> entero
externo funcion nooki_ia_clases2_ejemplo(red: entero, x1: flotante, x2: flotante,
                                         x3: flotante, x4: flotante, cual: entero) -> vacio
externo funcion nooki_ia_clases2_entrenar(red: entero, vueltas: entero, tasa: flotante) -> vacio
externo funcion nooki_ia_clases2_predecir(red: entero, x1: flotante, x2: flotante,
                                          x3: flotante, x4: flotante) -> entero
externo funcion nooki_ia_clases2_probabilidad(red: entero, x1: flotante, x2: flotante,
                                              x3: flotante, x4: flotante, cual: entero) -> flotante
externo funcion nooki_ia_clases2_aciertos(red: entero) -> entero
externo funcion nooki_ia_clases2_total(red: entero) -> entero
externo funcion nooki_ia_clases2_liberar(red: entero) -> vacio
externo funcion nooki_ia_clases2_guardar(red: entero, ruta: &texto) -> entero
externo funcion nooki_ia_clases2_cargar(ruta: &texto) -> entero
externo funcion nooki_ia_clases2_ejemplo_datos(red: entero, x: &Vector<flotante>,
                                               cual: entero) -> entero
externo funcion nooki_ia_clases2_predecir_datos(red: entero, x: &Vector<flotante>) -> entero
externo funcion nooki_ia_clases2_probabilidad_datos(red: entero, x: &Vector<flotante>,
                                                    cual: entero) -> flotante
externo funcion nooki_ia_clases2_a_capas_clase(red: entero) -> entero

externo funcion nooki_ia_profunda_nueva(entradas: entero, ocultas: entero,
                                        clases: entero) -> entero
externo funcion nooki_ia_profunda_ejemplo(red: entero, x: &Vector<flotante>,
                                          cual: entero) -> entero
externo funcion nooki_ia_profunda_entrenar(red: entero, vueltas: entero, tasa: flotante) -> vacio
externo funcion nooki_ia_profunda_predecir(red: entero, x: &Vector<flotante>) -> entero
externo funcion nooki_ia_profunda_confianza(red: entero, x: &Vector<flotante>) -> flotante
externo funcion nooki_ia_profunda_aciertos(red: entero) -> entero
externo funcion nooki_ia_profunda_total(red: entero) -> entero
externo funcion nooki_ia_profunda_liberar(red: entero) -> vacio
externo funcion nooki_ia_profunda_evaluar(red: entero, x: &Vector<flotante>,
                                          cual: entero) -> entero
externo funcion nooki_ia_profunda_guardar(red: entero, ruta: &texto) -> entero
externo funcion nooki_ia_profunda_cargar(ruta: &texto) -> entero
externo funcion nooki_ia_profunda_entrenar_lote(red: entero, vueltas: entero, tasa: flotante,
                                                 lote: entero, momento: flotante) -> vacio
externo funcion nooki_ia_profunda2_nueva(entradas: entero, ocultas: entero,
                                         clases: entero) -> entero
externo funcion nooki_ia_profunda2_ejemplo(red: entero, x: &Vector<flotante>,
                                           cual: entero) -> entero
externo funcion nooki_ia_profunda2_entrenar(red: entero, vueltas: entero, tasa: flotante) -> vacio
externo funcion nooki_ia_profunda2_predecir(red: entero, x: &Vector<flotante>) -> entero
externo funcion nooki_ia_profunda2_confianza(red: entero, x: &Vector<flotante>) -> flotante
externo funcion nooki_ia_profunda2_aciertos(red: entero) -> entero
externo funcion nooki_ia_profunda2_total(red: entero) -> entero
externo funcion nooki_ia_profunda2_liberar(red: entero) -> vacio
externo funcion nooki_ia_profunda2_evaluar(red: entero, x: &Vector<flotante>,
                                           cual: entero) -> entero
externo funcion nooki_ia_profunda2_guardar(red: entero, ruta: &texto) -> entero
externo funcion nooki_ia_profunda2_cargar(ruta: &texto) -> entero
externo funcion nooki_ia_profunda2_entrenar_lote(red: entero, vueltas: entero, tasa: flotante,
                                                 lote: entero, momento: flotante) -> vacio
externo funcion nooki_ia_profunda2_a_capas_profunda(red: entero) -> entero


/* --- Redes configurables (v1.35) --- */
externo funcion nooki_ia_gen_clasificador(entradas: entero, clases: entero, semilla: entero) -> entero
externo funcion nooki_ia_gen_regresor(entradas: entero, salidas: entero, semilla: entero) -> entero
externo funcion nooki_ia_gen_agregar_capa(red: entero, neuronas: entero, activacion: &texto) -> entero
externo funcion nooki_ia_gen_salida(red: entero, activacion: &texto) -> entero
externo funcion nooki_ia_gen_perdida(red: entero, nombre: &texto) -> entero
externo funcion nooki_ia_gen_optimizador(red: entero, nombre: &texto, tasa: flotante) -> entero
externo funcion nooki_ia_gen_lotes(red: entero, lote: entero) -> entero
externo funcion nooki_ia_gen_regularizacion(red: entero, l2: flotante, dropout: flotante) -> entero
externo funcion nooki_ia_gen_parada(red: entero, paciencia: entero, mejora: flotante) -> entero
externo funcion nooki_ia_gen_pesos_clase(red: entero, pesos: &Vector<flotante>) -> entero
externo funcion nooki_ia_gen_capas(red: entero) -> entero
externo funcion nooki_ia_gen_parametros(red: entero) -> entero
externo funcion nooki_ia_gen_salidas(red: entero) -> entero
externo funcion nooki_ia_gen_conjunto(entradas: entero, salidas: entero) -> entero
externo funcion nooki_ia_gen_conjunto_clase(grupo: entero, x: &Vector<flotante>, cual: entero) -> entero
externo funcion nooki_ia_gen_conjunto_fila(grupo: entero, x: &Vector<flotante>, y: &Vector<flotante>) -> entero
externo funcion nooki_ia_gen_conjunto_filas(grupo: entero) -> entero
externo funcion nooki_ia_gen_conjunto_liberar(grupo: entero) -> vacio
externo funcion nooki_ia_gen_entrenar_conjunto(red: entero, grupo: entero, vueltas: entero) -> entero
externo funcion nooki_ia_gen_entrenar_validando(red: entero, grupo: entero, validacion: entero, vueltas: entero) -> entero
externo funcion nooki_ia_gen_error_conjunto(red: entero, grupo: entero) -> flotante
externo funcion nooki_ia_gen_exactitud(red: entero, grupo: entero) -> flotante
externo funcion nooki_ia_gen_comprobar_gradiente(red: entero, grupo: entero) -> flotante
externo funcion nooki_ia_gen_clasificar(red: entero, x: &Vector<flotante>) -> entero
externo funcion nooki_ia_gen_salida_indice(red: entero, x: &Vector<flotante>, indice: entero) -> flotante
externo funcion nooki_ia_gen_guardar(red: entero, ruta: &texto) -> entero
externo funcion nooki_ia_gen_guardar_con_datos(red: entero, grupo: entero, ruta: &texto) -> entero
externo funcion nooki_ia_gen_cargar(ruta: &texto) -> entero
externo funcion nooki_ia_gen_datos_de_modelo(red: entero) -> entero
externo funcion nooki_ia_gen_liberar(red: entero) -> vacio


/* --- Accesos por fila, subconjuntos y clonado (para ml) --- */
externo funcion nooki_ia_gen_conjunto_entradas(grupo: entero) -> entero
externo funcion nooki_ia_gen_conjunto_salidas(grupo: entero) -> entero
externo funcion nooki_ia_gen_conjunto_entrada(grupo: entero, fila: entero, indice: entero) -> flotante
externo funcion nooki_ia_gen_conjunto_salida(grupo: entero, fila: entero, indice: entero) -> flotante
externo funcion nooki_ia_gen_conjunto_clase_de(grupo: entero, fila: entero) -> entero
externo funcion nooki_ia_gen_conjunto_subconjunto(grupo: entero, indices: &Vector<entero>) -> entero
externo funcion nooki_ia_gen_clasificar_fila(red: entero, grupo: entero, fila: entero) -> entero
externo funcion nooki_ia_gen_salida_fila(red: entero, grupo: entero, fila: entero, cual: entero) -> flotante
externo funcion nooki_ia_gen_clonar(red: entero) -> entero
externo funcion nooki_ia_gen_tipo_perdida(red: entero) -> entero

// Crea una red con esas entradas (1 a 4) y neuronas ocultas.
publico funcion nueva(entradas: entero, ocultas: entero) -> entero {
    retornar nooki_ia_red2_nueva(entradas, ocultas)
}

// Añade un ejemplo. Las entradas que no se usen se pasan a 0.0.
publico funcion ejemplo(red: entero, x1: flotante, x2: flotante, x3: flotante, x4: flotante,
                        esperado: flotante) -> vacio {
    nooki_ia_red2_ejemplo(red, x1, x2, x3, x4, esperado)
}

publico funcion ejemplos(red: entero) -> entero {
    retornar nooki_ia_red2_ejemplos(red)
}

// Guarda la red, con sus pesos y sus ejemplos, en un archivo.
publico funcion guardar(red: entero, ruta: &texto) -> booleano {
    retornar nooki_ia_red2_guardar(red, ruta) != 0
}

// Carga una red guardada. Devuelve 0 si el archivo no sirve.
publico funcion cargar(ruta: &texto) -> entero {
    retornar nooki_ia_red2_cargar(ruta)
}

/* --- Red de varias clases ---
 * Igual que la anterior, pero la salida es una probabilidad por clase y se
 * predice la más probable. Sirve para clasificar en 2 a 16 clases. */

// Crea una red de esas clases. Devuelve 0 si los tamaños no valen.
publico funcion nueva_clases(entradas: entero, ocultas: entero, clases: entero) -> entero {
    retornar nooki_ia_clases2_nueva(entradas, ocultas, clases)
}

// Añade una muestra; la clase empieza en 0.
publico funcion ejemplo_clase(red: entero, x1: flotante, x2: flotante, x3: flotante,
                              x4: flotante, cual: entero) -> vacio {
    nooki_ia_clases2_ejemplo(red, x1, x2, x3, x4, cual)
}

publico funcion entrenar_clases(red: entero, vueltas: entero, tasa: flotante) -> vacio {
    nooki_ia_clases2_entrenar(red, vueltas, tasa)
}

// La clase más probable para esa entrada.
publico funcion predecir_clase(red: entero, x1: flotante, x2: flotante, x3: flotante,
                               x4: flotante) -> entero {
    retornar nooki_ia_clases2_predecir(red, x1, x2, x3, x4)
}

// La probabilidad de una clase concreta, entre 0 y 1.
publico funcion probabilidad(red: entero, x1: flotante, x2: flotante, x3: flotante,
                             x4: flotante, cual: entero) -> flotante {
    retornar nooki_ia_clases2_probabilidad(red, x1, x2, x3, x4, cual)
}

publico funcion aciertos_clase(red: entero) -> entero {
    retornar nooki_ia_clases2_aciertos(red)
}

publico funcion total_clase(red: entero) -> entero {
    retornar nooki_ia_clases2_total(red)
}

publico funcion liberar_clase(red: entero) -> vacio {
    nooki_ia_clases2_liberar(red)
}

// Guarda la red de clases, con sus pesos y sus muestras, en un archivo.
publico funcion guardar_clase(red: entero, ruta: &texto) -> booleano {
    retornar nooki_ia_clases2_guardar(red, ruta) != 0
}

// Carga una red de clases guardada. Devuelve 0 si el archivo no sirve.
publico funcion cargar_clase(ruta: &texto) -> entero {
    retornar nooki_ia_clases2_cargar(ruta)
}

/* Entradas de cualquier tamaño: en vez de x1..x4 se pasa un `Vector<flotante>`
 * con tantos valores como entradas tenga la red. */

// Añade una muestra con su clase. El vector tiene que tener `entradas` valores.
publico funcion ejemplo_datos(red: entero, x: &Vector<flotante>, cual: entero) -> booleano {
    retornar nooki_ia_clases2_ejemplo_datos(red, x, cual) != 0
}

// La clase más probable para esos valores.
publico funcion predecir_datos(red: entero, x: &Vector<flotante>) -> entero {
    retornar nooki_ia_clases2_predecir_datos(red, x)
}

publico funcion probabilidad_datos(red: entero, x: &Vector<flotante>, cual: entero) -> flotante {
    retornar nooki_ia_clases2_probabilidad_datos(red, x, cual)
}

/* --- Red de dos capas ocultas ---
 * Para problemas que no se resuelven con una sola: la primera capa combina las
 * entradas y la segunda combina lo que sacó la primera. */

publico funcion nueva_profunda(entradas: entero, ocultas: entero, clases: entero) -> entero {
    retornar nooki_ia_profunda2_nueva(entradas, ocultas, clases)
}

publico funcion ejemplo_profunda(red: entero, x: &Vector<flotante>, cual: entero) -> booleano {
    retornar nooki_ia_profunda2_ejemplo(red, x, cual) != 0
}

publico funcion entrenar_profunda(red: entero, vueltas: entero, tasa: flotante) -> vacio {
    nooki_ia_profunda2_entrenar(red, vueltas, tasa)
}

publico funcion predecir_profunda(red: entero, x: &Vector<flotante>) -> entero {
    retornar nooki_ia_profunda2_predecir(red, x)
}

publico funcion confianza_profunda(red: entero, x: &Vector<flotante>) -> flotante {
    retornar nooki_ia_profunda2_confianza(red, x)
}

publico funcion aciertos_profunda(red: entero) -> entero {
    retornar nooki_ia_profunda2_aciertos(red)
}

publico funcion total_profunda(red: entero) -> entero {
    retornar nooki_ia_profunda2_total(red)
}

publico funcion liberar_profunda(red: entero) -> vacio {
    nooki_ia_profunda2_liberar(red)
}
)"
               R"(
// Entrena por lotes y con momento. `lote` muestras por paso; `momento` entre 0
// y 1 (0,9 va bien). Aprende más rápido y aguanta tasas más altas.
publico funcion entrenar_profunda_lote(red: entero, vueltas: entero, tasa: flotante,
                                       lote: entero, momento: flotante) -> vacio {
    nooki_ia_profunda2_entrenar_lote(red, vueltas, tasa, lote, momento)
}

// ¿Acierta esta muestra? Para medir con datos que no se usaron al entrenar.
publico funcion evaluar_profunda(red: entero, x: &Vector<flotante>, cual: entero) -> booleano {
    retornar nooki_ia_profunda2_evaluar(red, x, cual) != 0
}

// Guarda la red profunda, con sus pesos y sus muestras.
publico funcion guardar_profunda(red: entero, ruta: &texto) -> booleano {
    retornar nooki_ia_profunda2_guardar(red, ruta) != 0
}

// Carga una red profunda guardada. Devuelve 0 si el archivo no sirve.
publico funcion cargar_profunda(ruta: &texto) -> entero {
    retornar nooki_ia_profunda2_cargar(ruta)
}

// Entrena: vueltas sobre los ejemplos con esa tasa de aprendizaje.
publico funcion entrenar(red: entero, vueltas: entero, tasa: flotante) -> vacio {
    nooki_ia_red2_entrenar(red, vueltas, tasa)
}

publico funcion predecir(red: entero, x1: flotante, x2: flotante, x3: flotante,
                         x4: flotante) -> flotante {
    retornar nooki_ia_red2_predecir(red, x1, x2, x3, x4)
}

publico funcion error(red: entero) -> flotante {
    retornar nooki_ia_red2_error(red)
}

publico funcion liberar(red: entero) -> vacio {
    nooki_ia_red2_liberar(red)
}

/* --- Accesos por fila y subconjuntos (para ml) --- */

publico funcion conjunto_entradas(grupo: entero) -> entero {
    retornar nooki_ia_gen_conjunto_entradas(grupo)
}

publico funcion conjunto_salidas(grupo: entero) -> entero {
    retornar nooki_ia_gen_conjunto_salidas(grupo)
}

publico funcion conjunto_entrada(grupo: entero, fila: entero, indice: entero) -> flotante {
    retornar nooki_ia_gen_conjunto_entrada(grupo, fila, indice)
}

publico funcion conjunto_salida(grupo: entero, fila: entero, indice: entero) -> flotante {
    retornar nooki_ia_gen_conjunto_salida(grupo, fila, indice)
}

// Clase de la fila: el indice con la salida mayor (0/1 si hay una sola salida).
publico funcion conjunto_clase_de(grupo: entero, fila: entero) -> entero {
    retornar nooki_ia_gen_conjunto_clase_de(grupo, fila)
}

// Nuevo conjunto con las filas indicadas.
publico funcion subconjunto(grupo: entero, indices: &Vector<entero>) -> entero {
    retornar nooki_ia_gen_conjunto_subconjunto(grupo, indices)
}

publico funcion clasificar_fila(red: entero, grupo: entero, fila: entero) -> entero {
    retornar nooki_ia_gen_clasificar_fila(red, grupo, fila)
}

publico funcion probabilidad_fila(red: entero, grupo: entero, fila: entero, cual: entero) -> flotante {
    retornar nooki_ia_gen_salida_fila(red, grupo, fila, cual)
}

publico funcion prediccion_fila(red: entero, grupo: entero, fila: entero, cual: entero) -> flotante {
    retornar nooki_ia_gen_salida_fila(red, grupo, fila, cual)
}

// Copia profunda de la red (pesos, configuracion y estado del optimizador).
publico funcion clonar(red: entero) -> entero {
    retornar nooki_ia_gen_clonar(red)
}

// Perdida: 0 entropia, 1 binaria, 2 mse; -1 si el manejador no vale.
publico funcion tipo_perdida(red: entero) -> entero {
    retornar nooki_ia_gen_tipo_perdida(red)
}

/* --- Redes configurables (v1.35) ---
 * Capas ocultas dinamicas, activaciones, perdidas y optimizadores elegibles.
 * Los datos van en un conjunto aparte: la red no guarda las muestras. */

// Red de clasificacion: salida softmax y entropia cruzada. Anade capas ocultas
// con `agregar_capa`; la clasica `nueva_clases` sigue existiendo.
publico funcion clasificador(entradas: entero, clases: entero, semilla: entero) -> entero {
    retornar nooki_ia_gen_clasificador(entradas, clases, semilla)
}

// Red de regresion: salida lineal y error cuadratico medio.
publico funcion regresor(entradas: entero, salidas: entero, semilla: entero) -> entero {
    retornar nooki_ia_gen_regresor(entradas, salidas, semilla)
}

// Anade una capa oculta (lineal, sigmoide, tanh o relu) antes de la salida.
publico funcion agregar_capa(red: entero, neuronas: entero, activacion: &texto) -> booleano {
    retornar nooki_ia_gen_agregar_capa(red, neuronas, activacion) != 0
}

// Cambia la activacion de la capa de salida.
publico funcion salida(red: entero, activacion: &texto) -> booleano {
    retornar nooki_ia_gen_salida(red, activacion) != 0
}

// Perdida: "entropia" (con softmax), "binaria" (con sigmoide) o "mse".
publico funcion perdida(red: entero, nombre: &texto) -> booleano {
    retornar nooki_ia_gen_perdida(red, nombre) != 0
}

// Optimizador: "sgd", "momento", "rmsprop" o "adam".
publico funcion optimizador(red: entero, nombre: &texto, tasa: flotante) -> booleano {
    retornar nooki_ia_gen_optimizador(red, nombre, tasa) != 0
}

// Muestras por paso de optimizacion.
publico funcion lotes(red: entero, lote: entero) -> booleano {
    retornar nooki_ia_gen_lotes(red, lote) != 0
}

// L2 sobre los pesos y dropout (0..1) en las capas ocultas.
publico funcion regularizacion(red: entero, l2: flotante, dropout: flotante) -> booleano {
    retornar nooki_ia_gen_regularizacion(red, l2, dropout) != 0
}

// Parada temprana: paciencia (epocas sin mejorar) y mejora minima de la perdida.
publico funcion parada(red: entero, paciencia: entero, mejora: flotante) -> booleano {
    retornar nooki_ia_gen_parada(red, paciencia, mejora) != 0
}

// Peso de cada clase (solo para clasificacion con entropia).
publico funcion pesos_clase(red: entero, pesos: &Vector<flotante>) -> booleano {
    retornar nooki_ia_gen_pesos_clase(red, pesos) != 0
}

publico funcion capas(red: entero) -> entero {
    retornar nooki_ia_gen_capas(red)
}

publico funcion parametros(red: entero) -> entero {
    retornar nooki_ia_gen_parametros(red)
}

publico funcion salidas(red: entero) -> entero {
    retornar nooki_ia_gen_salidas(red)
}

// --- Conjuntos de datos ---

// Crea un conjunto de filas con `salidas` valores de salida por fila.
publico funcion conjunto(entradas: entero, salidas: entero) -> entero {
    retornar nooki_ia_gen_conjunto(entradas, salidas)
}

// Anade una fila de clasificacion: `clase` se guarda como one-hot.
publico funcion conjunto_clase(grupo: entero, x: &Vector<flotante>, cual: entero) -> booleano {
    retornar nooki_ia_gen_conjunto_clase(grupo, x, cual) != 0
}

// Anade una fila con su vector de salida (regresion o varias etiquetas).
publico funcion conjunto_fila(grupo: entero, x: &Vector<flotante>, y: &Vector<flotante>) -> booleano {
    retornar nooki_ia_gen_conjunto_fila(grupo, x, y) != 0
}

publico funcion conjunto_filas(grupo: entero) -> entero {
    retornar nooki_ia_gen_conjunto_filas(grupo)
}

publico funcion liberar_conjunto(grupo: entero) -> vacio {
    nooki_ia_gen_conjunto_liberar(grupo)
}

// --- Entrenamiento y evaluacion ---

// Entrena `vueltas` epocas; devuelve las hechas, o -1 si algo no cuadra.
publico funcion entrenar_conjunto(red: entero, grupo: entero, vueltas: entero) -> entero {
    retornar nooki_ia_gen_entrenar_conjunto(red, grupo, vueltas)
}

// Como `entrenar_conjunto`, con parada temprana mirando el conjunto de validacion.
publico funcion entrenar_validando(red: entero, grupo: entero, validacion: entero,
                                   vueltas: entero) -> entero {
    retornar nooki_ia_gen_entrenar_validando(red, grupo, validacion, vueltas)
}

// Perdida media del conjunto; -1 si no cuadra.
publico funcion error_conjunto(red: entero, grupo: entero) -> flotante {
    retornar nooki_ia_gen_error_conjunto(red, grupo)
}

// Fraccion de aciertos del conjunto; -1 si la perdida no es de clasificacion.
publico funcion exactitud(red: entero, grupo: entero) -> flotante {
    retornar nooki_ia_gen_exactitud(red, grupo)
}

// Error relativo maximo de los gradientes frente a diferencias finitas; -1 si no aplica.
publico funcion comprobar_gradiente(red: entero, grupo: entero) -> flotante {
    retornar nooki_ia_gen_comprobar_gradiente(red, grupo)
}

// Clase predicha (o 0/1 con binaria de una salida); -1 si no es clasificacion.
publico funcion clasificar(red: entero, x: &Vector<flotante>) -> entero {
    retornar nooki_ia_gen_clasificar(red, x)
}

// Salidas de la capa final, tal cual (para regresion).
publico funcion valores(red: entero, x: &Vector<flotante>) -> Vector<flotante> {
    variable resultado = Vector<flotante>.nuevo()
    variable cuantas = nooki_ia_gen_salidas(red)
    variable i = 0
    mientras (i < cuantas) {
        resultado.agregar(nooki_ia_gen_salida_indice(red, x, i))
        i = i + 1
    }
    retornar resultado
}

// Salidas de la capa final (probabilidades si la salida es softmax o sigmoide).
publico funcion probabilidades(red: entero, x: &Vector<flotante>) -> Vector<flotante> {
    variable resultado = Vector<flotante>.nuevo()
    variable cuantas = nooki_ia_gen_salidas(red)
    variable i = 0
    mientras (i < cuantas) {
        resultado.agregar(nooki_ia_gen_salida_indice(red, x, i))
        i = i + 1
    }
    retornar resultado
}

// --- Guardar y liberar ---

// Guarda pesos y configuracion; no guarda las muestras.
publico funcion guardar_modelo(red: entero, ruta: &texto) -> booleano {
    retornar nooki_ia_gen_guardar(red, ruta) != 0
}

// Guarda ademas el conjunto de datos.
publico funcion guardar_modelo_con_datos(red: entero, grupo: entero, ruta: &texto) -> booleano {
    retornar nooki_ia_gen_guardar_con_datos(red, grupo, ruta) != 0
}

publico funcion cargar_modelo(ruta: &texto) -> entero {
    retornar nooki_ia_gen_cargar(ruta)
}

// El conjunto que venia en el archivo, o 0. Es de la red: no se libera aparte.
publico funcion conjunto_de_modelo(red: entero) -> entero {
    retornar nooki_ia_gen_datos_de_modelo(red)
}

publico funcion liberar_red(red: entero) -> vacio {
    nooki_ia_gen_liberar(red)
}

/* --- Migracion a la base nueva ---
 * Exporta la red a un modelo secuencial de `capas` con los mismos pesos y
 * activaciones. La red antigua no cambia y se libera por separado. El modelo
 * devuelto se libera con `capas.liberar`; sus nodos, con `autogradf`.
 * El dropout del modelo configurable queda desactivado por defecto. */

externo funcion nooki_ia_red_a_capas(red: entero) -> entero
externo funcion nooki_ia_red_a_capas_simple(red: entero) -> entero
externo funcion nooki_ia_red_a_capas_clase(red: entero) -> entero
externo funcion nooki_ia_red_a_capas_profunda(red: entero) -> entero

publico funcion a_capas(red: entero) -> entero {
    retornar nooki_ia_red_a_capas(red)
}

publico funcion a_capas_simple(red: entero) -> entero {
    retornar nooki_ia_red2_a_capas_simple(red)
}

publico funcion a_capas_clase(red: entero) -> entero {
    retornar nooki_ia_clases2_a_capas_clase(red)
}

publico funcion a_capas_profunda(red: entero) -> entero {
    retornar nooki_ia_profunda2_a_capas_profunda(red)
}

externo funcion nooki_ia_gen_exportar_onnx(red: entero, ruta: &texto) -> entero

// Exporta una red configurable (clasificador o regresor) a ONNX en modo de
// inferencia. Las activaciones y los pesos actuales se conservan.
publico funcion exportar_onnx(red: entero, ruta: &texto) -> booleano {
    retornar nooki_ia_gen_exportar_onnx(red, ruta) != 0
}

externo funcion nooki_ia_gen_cuantizar(red: entero, bits: entero) -> entero

// Cuantizacion post-entrenamiento simulada de una red configurable.
publico funcion cuantizar(red: entero, bits: entero) -> booleano {
    retornar nooki_ia_gen_cuantizar(red, bits) != 0
}

externo funcion nooki_ia_gen_entrenar_privado(red: entero, grupo: entero, vueltas: entero,
                                              recorte: flotante, ruido: flotante) -> entero

// DP-SGD: recorta el gradiente de cada ejemplo y anade ruido gaussiano al lote.
// `ruido` es el multiplicador sigma; la contabilidad del presupuesto es externa.
publico funcion entrenar_privado(red: entero, grupo: entero, vueltas: entero,
                                 recorte: flotante, ruido: flotante) -> entero {
    retornar nooki_ia_gen_entrenar_privado(red, grupo, vueltas, recorte, ruido)
}

externo funcion nooki_ia_gen_entrenar_privado_muestreo(red: entero, grupo: entero,
                                                       pasos: entero, lote: entero,
                                                       recorte: flotante,
                                                       ruido: flotante) -> entero

// DP-SGD con muestreo independiente sin reemplazo en cada paso. `lote` debe estar
// entre 1 y el numero de ejemplos; para la contabilidad, usa `muestra = lote / cuantas`.
publico funcion entrenar_privado_muestreo(red: entero, grupo: entero, pasos: entero,
                                          lote: entero, recorte: flotante,
                                          ruido: flotante) -> entero {
    retornar nooki_ia_gen_entrenar_privado_muestreo(red, grupo, pasos, lote, recorte, ruido)
}

/* --- Modelo int8 real (solo inferencia) --- */

externo funcion nooki_ia_gen_int8_crear(red: entero) -> entero
externo funcion nooki_ia_gen_int8_salidas(modelo: entero) -> entero
externo funcion nooki_ia_gen_int8_salida(modelo: entero, x: &Vector<flotante>, indice: entero) -> flotante
externo funcion nooki_ia_gen_int8_clasificar(modelo: entero, x: &Vector<flotante>) -> entero
externo funcion nooki_ia_gen_int8_liberar(modelo: entero) -> vacio
externo funcion nooki_ia_gen_int8_guardar(modelo: entero, ruta: &texto) -> entero
externo funcion nooki_ia_gen_int8_cargar(ruta: &texto) -> entero
externo funcion nooki_ia_gen_int8_entrenar(modelo: entero, grupo: entero,
                                                vueltas: entero, tasa: flotante) -> entero

// Crea una copia de inferencia con pesos int8 reales (signed char) y una escala
// simetrica por capa. La red original no cambia; todavia no entrena, pero puede
// guardarse y cargarse con `guardar_cuantizada`/`cargar_cuantizada`.
publico funcion cuantizar_int8(red: entero) -> entero {
    retornar nooki_ia_gen_int8_crear(red)
}

publico funcion salidas_cuantizada(modelo: entero) -> entero {
    retornar nooki_ia_gen_int8_salidas(modelo)
}

publico funcion probabilidades_cuantizada(modelo: entero, x: &Vector<flotante>) -> Vector<flotante> {
    variable resultado = Vector<flotante>.nuevo()
    variable cuantas = nooki_ia_gen_int8_salidas(modelo)
    variable i = 0
    mientras (i < cuantas) {
        resultado.agregar(nooki_ia_gen_int8_salida(modelo, x, i))
        i = i + 1
    }
    retornar resultado
}

publico funcion clasificar_cuantizada(modelo: entero, x: &Vector<flotante>) -> entero {
    retornar nooki_ia_gen_int8_clasificar(modelo, x)
}

publico funcion liberar_cuantizada(modelo: entero) -> vacio {
    nooki_ia_gen_int8_liberar(modelo)
}

publico funcion guardar_cuantizada(modelo: entero, ruta: &texto) -> booleano {
    retornar nooki_ia_gen_int8_guardar(modelo, ruta) != 0
}

publico funcion cargar_cuantizada(ruta: &texto) -> entero {
    retornar nooki_ia_gen_int8_cargar(ruta)
}

// Ajusta el modelo int8 con cuantizacion simulada y SGD por ejemplo.
publico funcion entrenar_cuantizada(modelo: entero, grupo: entero, vueltas: entero,
                                    tasa: flotante) -> entero {
    retornar nooki_ia_gen_int8_entrenar(modelo, grupo, vueltas, tasa)
}
)";
    }
    if (modulo == "autograd") {
        return R"(// Biblioteca estándar: derivadas automáticas sobre un grafo de operaciones.
// Se construye la expresión, se llama a `atras` y cada nodo tiene su gradiente.
externo funcion nooki_ia_auto_dato(valor: flotante) -> entero
externo funcion nooki_ia_auto_valor(nodo: entero) -> flotante
externo funcion nooki_ia_auto_gradiente(nodo: entero) -> flotante
externo funcion nooki_ia_auto_suma(a: entero, b: entero) -> entero
externo funcion nooki_ia_auto_resta(a: entero, b: entero) -> entero
externo funcion nooki_ia_auto_producto(a: entero, b: entero) -> entero
externo funcion nooki_ia_auto_division(a: entero, b: entero) -> entero
externo funcion nooki_ia_auto_relu(a: entero) -> entero
externo funcion nooki_ia_auto_sigmoides(a: entero) -> entero
externo funcion nooki_ia_auto_atras(nodo: entero) -> vacio
externo funcion nooki_ia_auto_liberar(nodo: entero) -> vacio

// Un número del que se puede derivar.
publico funcion dato(valor: flotante) -> entero {
    retornar nooki_ia_auto_dato(valor)
}

publico funcion valor(nodo: entero) -> flotante {
    retornar nooki_ia_auto_valor(nodo)
}

publico funcion gradiente(nodo: entero) -> flotante {
    retornar nooki_ia_auto_gradiente(nodo)
}

publico funcion suma(a: entero, b: entero) -> entero {
    retornar nooki_ia_auto_suma(a, b)
}

publico funcion resta(a: entero, b: entero) -> entero {
    retornar nooki_ia_auto_resta(a, b)
}

publico funcion producto(a: entero, b: entero) -> entero {
    retornar nooki_ia_auto_producto(a, b)
}

publico funcion division(a: entero, b: entero) -> entero {
    retornar nooki_ia_auto_division(a, b)
}

publico funcion relu(a: entero) -> entero {
    retornar nooki_ia_auto_relu(a)
}

publico funcion sigmoides(a: entero) -> entero {
    retornar nooki_ia_auto_sigmoides(a)
}

// Calcula los gradientes de todo el grafo desde este nodo.
publico funcion atras(nodo: entero) -> vacio {
    nooki_ia_auto_atras(nodo)
}

publico funcion liberar(nodo: entero) -> vacio {
    nooki_ia_auto_liberar(nodo)
}
)";
    }
    if (modulo == "tabla") {
        return R"(// Biblioteca estándar: tablas con columnas con nombre, como un DataFrame.
// Las columnas son numéricas o de texto. Los números con decimales van por mil.
externo funcion nooki_ia_tabla_crear(filas: entero) -> entero
externo funcion nooki_ia_tabla_columna_entero(t: entero, nombre: &texto) -> entero
externo funcion nooki_ia_tabla_columna_texto(t: entero, nombre: &texto) -> entero
externo funcion nooki_ia_tabla_filas(t: entero) -> entero
externo funcion nooki_ia_tabla_columnas(t: entero) -> entero
externo funcion nooki_ia_tabla_nombre(t: entero, columna: entero) -> texto
externo funcion nooki_ia_tabla_poner_entero(t: entero, fila: entero, columna: entero,
                                            valor: entero) -> vacio
externo funcion nooki_ia_tabla_poner_texto(t: entero, fila: entero, columna: entero,
                                           valor: &texto) -> vacio
externo funcion nooki_ia_tabla_valor_entero(t: entero, fila: entero, columna: entero) -> entero
externo funcion nooki_ia_tabla_valor_texto(t: entero, fila: entero, columna: entero) -> texto
externo funcion nooki_ia_tabla_suma(t: entero, columna: entero) -> entero
externo funcion nooki_ia_tabla_media(t: entero, columna: entero) -> entero
externo funcion nooki_ia_tabla_minimo(t: entero, columna: entero) -> entero
externo funcion nooki_ia_tabla_maximo(t: entero, columna: entero) -> entero
externo funcion nooki_ia_tabla_filtrar_texto(t: entero, columna: entero, valor: &texto) -> entero
externo funcion nooki_ia_tabla_ordenar(t: entero, columna: entero) -> entero
externo funcion nooki_ia_tabla_contar_por(t: entero, columna: entero) -> entero
externo funcion nooki_ia_tabla_liberar(t: entero) -> vacio

publico funcion crear(filas: entero) -> entero {
    retornar nooki_ia_tabla_crear(filas)
}

publico funcion columna_entero(t: entero, nombre: &texto) -> entero {
    retornar nooki_ia_tabla_columna_entero(t, nombre)
}

publico funcion columna_texto(t: entero, nombre: &texto) -> entero {
    retornar nooki_ia_tabla_columna_texto(t, nombre)
}

publico funcion filas(t: entero) -> entero {
    retornar nooki_ia_tabla_filas(t)
}

publico funcion columnas(t: entero) -> entero {
    retornar nooki_ia_tabla_columnas(t)
}

publico funcion nombre_columna(t: entero, columna: entero) -> texto {
    retornar nooki_ia_tabla_nombre(t, columna)
}

publico funcion poner_entero(t: entero, fila: entero, columna: entero, valor: entero) -> vacio {
    nooki_ia_tabla_poner_entero(t, fila, columna, valor)
}

publico funcion poner_texto(t: entero, fila: entero, columna: entero, valor: &texto) -> vacio {
    nooki_ia_tabla_poner_texto(t, fila, columna, valor)
}

publico funcion valor_entero(t: entero, fila: entero, columna: entero) -> entero {
    retornar nooki_ia_tabla_valor_entero(t, fila, columna)
}

publico funcion valor_texto(t: entero, fila: entero, columna: entero) -> texto {
    retornar nooki_ia_tabla_valor_texto(t, fila, columna)
}

publico funcion suma(t: entero, columna: entero) -> entero {
    retornar nooki_ia_tabla_suma(t, columna)
}

publico funcion media(t: entero, columna: entero) -> entero {
    retornar nooki_ia_tabla_media(t, columna)
}

publico funcion minimo(t: entero, columna: entero) -> entero {
    retornar nooki_ia_tabla_minimo(t, columna)
}

publico funcion maximo(t: entero, columna: entero) -> entero {
    retornar nooki_ia_tabla_maximo(t, columna)
}

// Filas cuyo valor de la columna de texto coincide.
publico funcion filtrar(t: entero, columna: entero, valor: &texto) -> entero {
    retornar nooki_ia_tabla_filtrar_texto(t, columna, valor)
}

// Filas ordenadas de menor a mayor por una columna numérica.
publico funcion ordenar(t: entero, columna: entero) -> entero {
    retornar nooki_ia_tabla_ordenar(t, columna)
}

// Cuántas filas hay de cada valor. Devuelve una tabla con «valor» y «cuenta».
publico funcion contar_por(t: entero, columna: entero) -> entero {
    retornar nooki_ia_tabla_contar_por(t, columna)
}

publico funcion liberar(t: entero) -> vacio {
    nooki_ia_tabla_liberar(t)
}
)";
    }
    if (modulo == "pln") {
        return R"(// Biblioteca estándar: procesamiento de lenguaje natural.
// Todo con textos, vectores de textos y mapas: nada de C.

// Pasa a minúsculas y deja un solo espacio entre palabras.
publico funcion normalizar(frase: &texto) -> texto {
    // En dos pasos: encadenar dos llamadas deja el texto intermedio sin dueño.
    variable en_minusculas: texto = (*frase).minusculas()
    variable resto: texto = en_minusculas.recortar()
    variable resultado: texto = "" + ""
    variable separador: texto = " " + ""

    mientras (resto.largo() > 0) {
        variable espacio: entero = resto.buscar(&separador)
        si (espacio < 0) {
            // La última palabra: también lleva separador delante.
            si (resultado.largo() > 0) {
                resultado = resultado + " " + ""
            }
            resultado = resultado + resto
            romper
        }
        variable trozo: texto = resto.subtexto(0, espacio)
        si (trozo.largo() > 0) {
            si (resultado.largo() > 0) {
                resultado = resultado + " " + ""
            }
            resultado = resultado + trozo
        }
        resto = resto.subtexto(espacio + 1, resto.largo() - espacio - 1)
    }
    retornar resultado
}

// Separa por palabras. No devuelve piezas vacías.
publico funcion tokenizar(frase: &texto) -> Vector<texto> {
    variable limpio: texto = normalizar(frase)
    variable palabras: Vector<texto> = Vector<texto>.nuevo()
    variable resto: texto = limpio
    variable separador: texto = " " + ""

    mientras (resto.largo() > 0) {
        variable espacio: entero = resto.buscar(&separador)
        si (espacio < 0) {
            palabras.agregar(resto)
            romper
        }
        variable trozo: texto = resto.subtexto(0, espacio)
        si (trozo.largo() > 0) {
            palabras.agregar(trozo)
        }
        resto = resto.subtexto(espacio + 1, resto.largo() - espacio - 1)
    }
    retornar palabras
}

// Cuenta cuántas veces aparece cada palabra.
publico funcion contar(palabras: &Vector<texto>) -> Mapa<texto, entero> {
    variable cuentas: Mapa<texto, entero> = Mapa<texto, entero>.nuevo()
    variable i: entero = 0
    mientras (i < (*palabras).largo()) {
        variable palabra: texto = (*palabras).obtener(i)
        variable veces: entero = 0
        si (cuentas.contiene(&palabra)) {
            veces = cuentas.obtener(&palabra)
        }
        cuentas.insertar(&palabra, veces + 1)
        i = i + 1
    }
    retornar cuentas
}

// Palabras distintas, en el orden en que aparecen.
publico funcion unicas(palabras: &Vector<texto>) -> Vector<texto> {
    variable vistas: Mapa<texto, entero> = Mapa<texto, entero>.nuevo()
    variable salida: Vector<texto> = Vector<texto>.nuevo()
    variable i: entero = 0
    mientras (i < (*palabras).largo()) {
        variable palabra: texto = (*palabras).obtener(i)
        si (!vistas.contiene(&palabra)) {
            vistas.insertar(&palabra, 1)
            salida.agregar(palabra)
        }
        i = i + 1
    }
    retornar salida
}

// Distancia de edición: cuántos cambios hacen falta para pasar de una a otra.
publico funcion distancia(a: &texto, b: &texto) -> entero {
    variable n: entero = (*a).largo()
    variable m: entero = (*b).largo()
    si (n == 0) {
        retornar m
    }
    si (m == 0) {
        retornar n
    }

    variable previa: Vector<entero> = Vector<entero>.nuevo()
    variable j: entero = 0
    mientras (j <= m) {
        previa.agregar(j)
        j = j + 1
    }

    variable i: entero = 1
    mientras (i <= n) {
        variable actual: Vector<entero> = Vector<entero>.nuevo()
        actual.agregar(i)

        variable jota: entero = 1
        mientras (jota <= m) {
            variable costo: entero = 1
            si ((*a).caracter(i - 1) == (*b).caracter(jota - 1)) {
                costo = 0
            }
            variable borrar: entero = previa.obtener(jota) + 1
            variable insertar: entero = actual.obtener(jota - 1) + 1
            variable cambiar: entero = previa.obtener(jota - 1) + costo
            variable menor: entero = borrar
            si (insertar < menor) {
                menor = insertar
            }
            si (cambiar < menor) {
                menor = cambiar
            }
            actual.agregar(menor)
            jota = jota + 1
        }
        previa = actual
        i = i + 1
    }
    retornar previa.obtener(m)
}
// ¿Está esta palabra en la lista?
publico funcion contiene_texto(palabras: &Vector<texto>, buscada: &texto) -> booleano {
    variable i: entero = 0
    mientras (i < (*palabras).largo()) {
        variable palabra: texto = (*palabras).obtener(i)
        si (palabra == *buscada) {
            retornar verdadero
        }
        i = i + 1
    }
    retornar falso
}
// ¿Esta palabra ya había salido antes de esa posición?
funcion repetida(palabras: &Vector<texto>, posicion: entero) -> booleano {
    variable i: entero = 0
    mientras (i < posicion) {
        variable anterior: texto = (*palabras).obtener(i)
        variable actual: texto = (*palabras).obtener(posicion)
        si (anterior == actual) {
            retornar verdadero
        }
        i = i + 1
    }
    retornar falso
}

// Cuántas palabras distintas hay.
publico funcion distintas(palabras: &Vector<texto>) -> entero {
    variable total: entero = 0
    variable i: entero = 0
    mientras (i < (*palabras).largo()) {
        si (!repetida(palabras, i)) {
            total = total + 1
        }
        i = i + 1
    }
    retornar total
}

// Palabras distintas de la primera lista que también están en la segunda.
funcion comunes(a: &Vector<texto>, b: &Vector<texto>) -> entero {
    variable total: entero = 0
    variable i: entero = 0
    mientras (i < (*a).largo()) {
        variable palabra: texto = (*a).obtener(i)
        si (!repetida(a, i)) {
            variable j: entero = 0
            variable encontrada: booleano = falso
            mientras (j < (*b).largo()) {
                variable otra: texto = (*b).obtener(j)
                si (otra == palabra) {
                    encontrada = verdadero
                }
                j = j + 1
            }
            si (encontrada) {
                total = total + 1
            }
        }
        i = i + 1
    }
    retornar total
}

// Parecido entre dos frases, por mil: intersección sobre unión de palabras.
publico funcion jaccard(a: &texto, b: &texto) -> entero {
    variable trozos_a: Vector<texto> = tokenizar(a)
    variable trozos_b: Vector<texto> = tokenizar(b)

    variable distintas_a: entero = distintas(&trozos_a)
    variable distintas_b: entero = distintas(&trozos_b)
    variable en_comun: entero = comunes(&trozos_a, &trozos_b)

    variable union_total: entero = distintas_a + distintas_b - en_comun
    si (union_total == 0) {
        retornar 1000
    }
    retornar en_comun * 1000 / union_total
}

// Cuántas palabras hay.
publico funcion cuantas(palabras: &Vector<texto>) -> entero {
    retornar (*palabras).largo()
}
)";
    }
    if (modulo == "tensor") {
        return R"(// Biblioteca estándar: tensores (matrices de enteros de 64 bits).
externo funcion nooki_ia_tensor_ceros(filas: entero, columnas: entero) -> entero
externo funcion nooki_ia_tensor_lleno(filas: entero, columnas: entero, valor: entero) -> entero
externo funcion nooki_ia_tensor_identidad(lado: entero) -> entero
externo funcion nooki_ia_tensor_filas(t: entero) -> entero
externo funcion nooki_ia_tensor_columnas(t: entero) -> entero
externo funcion nooki_ia_tensor_leer(t: entero, fila: entero, columna: entero) -> entero
externo funcion nooki_ia_tensor_poner(t: entero, fila: entero, columna: entero,
                                      valor: entero) -> entero
externo funcion nooki_ia_tensor_suma(a: entero, b: entero) -> entero
externo funcion nooki_ia_tensor_resta(a: entero, b: entero) -> entero
externo funcion nooki_ia_tensor_escalar(a: entero, factor: entero) -> entero
externo funcion nooki_ia_tensor_producto(a: entero, b: entero) -> entero
externo funcion nooki_ia_tensor_transpuesta(a: entero) -> entero
externo funcion nooki_ia_tensor_determinante(a: entero) -> entero
externo funcion nooki_ia_tensor_suma_total(a: entero) -> entero
externo funcion nooki_ia_tensor_iguales(a: entero, b: entero) -> entero
externo funcion nooki_ia_tensor_liberar(a: entero) -> vacio
externo funcion nooki_ia_tensor_minimo(t: entero) -> entero
externo funcion nooki_ia_tensor_maximo(t: entero) -> entero
externo funcion nooki_ia_tensor_media(t: entero) -> entero
externo funcion nooki_ia_tensor_varianza(t: entero) -> entero
externo funcion nooki_ia_tensor_desviacion(t: entero) -> entero
externo funcion nooki_ia_tensor_normalizar(t: entero) -> entero
externo funcion nooki_ia_tensor_relu(t: entero) -> entero
externo funcion nooki_ia_tensor_sigmoides(t: entero) -> entero
externo funcion nooki_ia_tensor_softmax(t: entero) -> entero

publico funcion ceros(filas: entero, columnas: entero) -> entero {
    retornar nooki_ia_tensor_ceros(filas, columnas)
}

publico funcion lleno(filas: entero, columnas: entero, valor: entero) -> entero {
    retornar nooki_ia_tensor_lleno(filas, columnas, valor)
}

publico funcion identidad(lado: entero) -> entero {
    retornar nooki_ia_tensor_identidad(lado)
}

publico funcion filas(t: entero) -> entero {
    retornar nooki_ia_tensor_filas(t)
}

publico funcion columnas(t: entero) -> entero {
    retornar nooki_ia_tensor_columnas(t)
}

publico funcion leer(t: entero, fila: entero, columna: entero) -> entero {
    retornar nooki_ia_tensor_leer(t, fila, columna)
}

publico funcion poner(t: entero, fila: entero, columna: entero, valor: entero) -> vacio {
    nooki_ia_tensor_poner(t, fila, columna, valor)
}

publico funcion suma(a: entero, b: entero) -> entero {
    retornar nooki_ia_tensor_suma(a, b)
}

publico funcion resta(a: entero, b: entero) -> entero {
    retornar nooki_ia_tensor_resta(a, b)
}

publico funcion escalar(a: entero, factor: entero) -> entero {
    retornar nooki_ia_tensor_escalar(a, factor)
}

publico funcion producto(a: entero, b: entero) -> entero {
    retornar nooki_ia_tensor_producto(a, b)
}

publico funcion transpuesta(a: entero) -> entero {
    retornar nooki_ia_tensor_transpuesta(a)
}

publico funcion determinante(a: entero) -> entero {
    retornar nooki_ia_tensor_determinante(a)
}

publico funcion suma_total(a: entero) -> entero {
    retornar nooki_ia_tensor_suma_total(a)
}

publico funcion iguales(a: entero, b: entero) -> booleano {
    retornar nooki_ia_tensor_iguales(a, b) != 0
}

publico funcion liberar(a: entero) -> vacio {
    nooki_ia_tensor_liberar(a)
}

// --- Estadística. Lo que tiene decimales se da por mil: 2500 es 2.5. ---

publico funcion minimo(t: entero) -> entero {
    retornar nooki_ia_tensor_minimo(t)
}

publico funcion maximo(t: entero) -> entero {
    retornar nooki_ia_tensor_maximo(t)
}

publico funcion media(t: entero) -> entero {
    retornar nooki_ia_tensor_media(t)
}

publico funcion varianza(t: entero) -> entero {
    retornar nooki_ia_tensor_varianza(t)
}

publico funcion desviacion(t: entero) -> entero {
    retornar nooki_ia_tensor_desviacion(t)
}

publico funcion normalizar(t: entero) -> entero {
    retornar nooki_ia_tensor_normalizar(t)
}

// --- Activaciones ---

publico funcion relu(t: entero) -> entero {
    retornar nooki_ia_tensor_relu(t)
}

publico funcion sigmoides(t: entero) -> entero {
    retornar nooki_ia_tensor_sigmoides(t)
}

publico funcion softmax(t: entero) -> entero {
    retornar nooki_ia_tensor_softmax(t)
}
)";
    }
    if (modulo == "imagenes") {
        return R"(// Biblioteca estándar: imágenes BMP (24 o 32 bits) y PNG (sin entrelazar).
externo funcion nooki_ui_imagen_cargar(ruta: &texto) -> entero
externo funcion nooki_ui_imagen_ancho(imagen: entero) -> entero
externo funcion nooki_ui_imagen_alto(imagen: entero) -> entero
externo funcion nooki_ui_imagen_color_en(imagen: entero, x: entero, y: entero) -> entero
externo funcion nooki_ui_imagen_soltar(imagen: entero) -> vacio
externo funcion nooki_ui_dibujo_imagen(pantalla: entero, imagen: entero, x: entero,
                                       y: entero) -> vacio

// Carga una imagen (BMP o PNG). Devuelve 0 si no existe o no se entiende.
publico funcion cargar(ruta: &texto) -> entero {
    retornar nooki_ui_imagen_cargar(*ruta)
}

publico funcion cargada(imagen: entero) -> booleano {
    retornar imagen != 0
}

publico funcion ancho(imagen: entero) -> entero {
    retornar nooki_ui_imagen_ancho(imagen)
}

publico funcion alto(imagen: entero) -> entero {
    retornar nooki_ui_imagen_alto(imagen)
}

publico funcion color_en(imagen: entero, x: entero, y: entero) -> entero {
    retornar nooki_ui_imagen_color_en(imagen, x, y)
}

publico funcion soltar(imagen: entero) -> vacio {
    nooki_ui_imagen_soltar(imagen)
}

publico funcion dibujar(pantalla: entero, imagen: entero, x: entero, y: entero) -> vacio {
    nooki_ui_dibujo_imagen(pantalla, imagen, x, y)
}
)";
    }
    if (modulo == "accesibilidad") {
        return R"(// Biblioteca estándar: legibilidad y navegación por teclado.
// Los colores son enteros 0xRRGGBB.

// Luminancia percibida (YIQ): 0 negro, 255 blanco.
publico funcion luminancia(color: entero) -> entero {
    variable rojo = (color / 65536) % 256
    variable verde = (color / 256) % 256
    variable azul = color % 256
    retornar (299 * rojo + 587 * verde + 114 * azul) / 1000
}

// Diferencia de luminancia entre dos colores, en la misma escala.
publico funcion diferencia(a: entero, b: entero) -> entero {
    variable la = luminancia(a)
    variable lb = luminancia(b)
    si (la > lb) {
        retornar la - lb
    }
    retornar lb - la
}

// Criterio práctico: una diferencia de 128 sobre 255 es legible.
// No es el contraste WCAG exacto (que exige corrección gamma), pero es una
// heurística que se calcula con enteros y acierta en los casos normales.
publico funcion legible(texto_color: entero, fondo: entero) -> booleano {
    retornar diferencia(texto_color, fondo) >= 128
}

// Texto negro o blanco, el que más contraste dé sobre ese fondo.
publico funcion texto_sobre(fondo: entero) -> entero {
    si (luminancia(fondo) > 127) {
        retornar 0x000000
    }
    retornar 0xFFFFFF
}

// --- Navegación por teclado ---

// Lleva el control que tiene el foco entre `total` controles, con Tab y
// Mayús+Tab. El índice siempre está en rango.
publico clase foco {
    publico indice: entero
    publico total: entero

    publico funcion siguiente() -> vacio {
        si (este.total <= 0) {
            este.indice = 0
            retornar
        }
        este.indice = (este.indice + 1) % este.total
    }

    publico funcion anterior() -> vacio {
        si (este.total <= 0) {
            este.indice = 0
            retornar
        }
        este.indice = (este.indice + este.total - 1) % este.total
    }

    publico funcion es_actual(cual: entero) -> booleano {
        retornar cual == este.indice
    }

    publico funcion primera() -> vacio {
        este.indice = 0
    }
}
)";
    }
    if (modulo == "controles") {
        return R"(// Biblioteca estándar: controles de interfaz (widgets).
// La geometría se puede probar sin ventana; el dibujo necesita una.
usar ventana

publico clase control {
    publico x: entero
    publico y: entero
    publico ancho: entero
    publico alto: entero

    publico funcion contiene(px: entero, py: entero) -> booleano {
        si (px < este.x) {
            retornar falso
        }
        si (py < este.y) {
            retornar falso
        }
        si (px >= este.x + este.ancho) {
            retornar falso
        }
        si (py >= este.y + este.alto) {
            retornar falso
        }
        retornar verdadero
    }

    publico funcion dibujar(pantalla: entero) -> vacio {
    }
}

publico clase etiqueta hereda control {
    publico contenido: texto
    publico color: entero

    publico funcion dibujar(pantalla: entero) -> vacio {
        ventana.escribir_texto(pantalla, este.x, este.y + este.alto - 6, &este.contenido,
                               este.color)
    }
}

publico clase boton hereda control {
    publico contenido: texto
    publico fondo: entero
    publico color: entero

    publico funcion dibujar(pantalla: entero) -> vacio {
        ventana.rectangulo(pantalla, este.x, este.y, este.ancho, este.alto, este.fondo)
        ventana.escribir_texto(pantalla, este.x + 12, este.y + este.alto / 2 + 5,
                               &este.contenido, este.color)
    }

    publico funcion pulsado(px: entero, py: entero) -> booleano {
        retornar este.contiene(px, py)
    }
}

// Campo de texto: guarda lo que se escribe y responde al teclado.
publico clase campo hereda control {
    publico contenido: texto
    publico fondo: entero
    publico color: entero
    publico marcador: texto

    publico funcion dibujar(pantalla: entero) -> vacio {
        ventana.rectangulo(pantalla, este.x, este.y, este.ancho, este.alto, este.fondo)
        variable escrito = este.contenido
        si (escrito.largo() == 0) {
            escrito = este.marcador
        }
        ventana.escribir_texto(pantalla, este.x + 8, este.y + este.alto / 2 + 5, &escrito,
                               este.color)
    }

    // Añade el carácter tecleado (código de punto).
    publico funcion escribir(codigo: entero) -> vacio {
        este.contenido = este.contenido.agregar_codigo(codigo)
    }

    // Borra el último carácter.
    publico funcion borrar() -> vacio {
        este.contenido = este.contenido.sin_ultimo()
    }

    publico funcion limpiar_campo() -> vacio {
        este.contenido = "" + ""
    }
}

publico clase barra hereda control {
    publico fondo: entero
    publico relleno: entero
    // Parte llena, de 0 a 100.
    publico tanto: entero

    publico funcion dibujar(pantalla: entero) -> vacio {
        ventana.rectangulo(pantalla, este.x, este.y, este.ancho, este.alto, este.fondo)
        variable lleno = este.ancho * este.tanto / 100
        ventana.rectangulo(pantalla, este.x, este.y, lleno, este.alto, este.relleno)
    }
}
)";
    }
    if (modulo == "diseno") {
        return R"(// Biblioteca estándar: colocación de cajas (layout) sin dibujar nada.
// Es computación pura: se puede probar sin abrir una ventana.

publico funcion centrar(disponible: entero, medida: entero) -> entero {
    si (medida >= disponible) {
        retornar 0
    }
    retornar (disponible - medida) / 2
}

publico funcion repartir(disponible: entero, partes: entero) -> entero {
    si (partes <= 0) {
        retornar 0
    }
    retornar disponible / partes
}

// Reparte hijos en vertical dentro de un marco.
publico clase columna {
    publico x: entero
    publico y: entero
    publico ancho: entero
    publico alto: entero
    publico usado: entero
    publico separacion: entero

    // Devuelve el desplazamiento vertical del siguiente hijo y avanza el cursor.
    publico funcion hueco(alto_hijo: entero) -> entero {
        variable posicion = este.usado
        este.usado = este.usado + alto_hijo + este.separacion
        retornar posicion
    }

    publico funcion cabe(alto_hijo: entero) -> booleano {
        retornar este.usado + alto_hijo <= este.alto
    }

    publico funcion reiniciar() -> vacio {
        este.usado = 0
    }
}

// Reparte hijos en horizontal dentro de un marco.
publico clase fila {
    publico x: entero
    publico y: entero
    publico ancho: entero
    publico alto: entero
    publico usado: entero
    publico separacion: entero

    publico funcion hueco(ancho_hijo: entero) -> entero {
        variable posicion = este.usado
        este.usado = este.usado + ancho_hijo + este.separacion
        retornar posicion
    }

    publico funcion cabe(ancho_hijo: entero) -> booleano {
        retornar este.usado + ancho_hijo <= este.ancho
    }

    publico funcion reiniciar() -> vacio {
        este.usado = 0
    }
}
)";
    }
    if (modulo == "ventana") {
        return R"(// Biblioteca estándar: ventanas y bucle de eventos.
// Un manejador es un entero; 0 significa que no hay entorno gráfico.
externo funcion nooki_ui_ventana_crear(titulo: &texto, ancho: entero, alto: entero) -> entero
externo funcion nooki_ui_ventana_viva(manejador: entero) -> booleano
externo funcion nooki_ui_ventana_evento(manejador: entero) -> entero
externo funcion nooki_ui_ventana_cerrar(manejador: entero) -> vacio
externo funcion nooki_ui_ventana_esperar(milisegundos: entero) -> vacio
externo funcion nooki_ui_ventana_repintar(manejador: entero) -> entero

publico funcion abrir(titulo: &texto, ancho: entero, alto: entero) -> entero {
    retornar nooki_ui_ventana_crear(*titulo, ancho, alto)
}

publico funcion viva(manejador: entero) -> booleano {
    retornar nooki_ui_ventana_viva(manejador)
}

publico funcion siguiente_evento(manejador: entero) -> entero {
    retornar nooki_ui_ventana_evento(manejador)
}

publico funcion cerrar(manejador: entero) -> vacio {
    nooki_ui_ventana_cerrar(manejador)
}

publico funcion pausa(milisegundos: entero) -> vacio {
    nooki_ui_ventana_esperar(milisegundos)
}

// Verdadero cuando el sistema pide repintar (la ventana quedó al descubierto,
// se redimensionó o se restauró). Un programa con bucle debe volver a dibujar.
publico funcion repintar(manejador: entero) -> booleano {
    retornar nooki_ui_ventana_repintar(manejador) != 0
}

// --- Eventos. Las clases son: 0 nada, 1 cerrar, 2 movimiento, 3 pulsacion,
// 4 liberacion, 5 tecla. ---
externo funcion nooki_ui_evento_siguiente(manejador: entero) -> entero
externo funcion nooki_ui_evento_x(manejador: entero) -> entero
externo funcion nooki_ui_evento_y(manejador: entero) -> entero
externo funcion nooki_ui_evento_tecla(manejador: entero) -> entero

publico funcion evento(manejador: entero) -> entero {
    retornar nooki_ui_evento_siguiente(manejador)
}

publico funcion evento_x(manejador: entero) -> entero {
    retornar nooki_ui_evento_x(manejador)
}

publico funcion evento_y(manejador: entero) -> entero {
    retornar nooki_ui_evento_y(manejador)
}

publico funcion evento_tecla(manejador: entero) -> entero {
    retornar nooki_ui_evento_tecla(manejador)
}

publico funcion es_cerrar(cual: entero) -> booleano { retornar cual == 1 }
publico funcion es_movimiento(cual: entero) -> booleano { retornar cual == 2 }
publico funcion es_pulsacion(cual: entero) -> booleano { retornar cual == 3 }
publico funcion es_liberacion(cual: entero) -> booleano { retornar cual == 4 }
publico funcion es_tecla(cual: entero) -> booleano { retornar cual == 5 }
publico funcion es_letra(cual: entero) -> booleano { retornar cual == 6 }

// Código del carácter tecleado (UTF-8, ya traducido por el sistema).
publico funcion evento_letra(manejador: entero) -> entero {
    retornar nooki_ui_evento_tecla(manejador)
}

// --- Dibujo. Los colores son 0xRRGGBB. ---
externo funcion nooki_ui_dibujo_limpiar(manejador: entero, color: entero) -> vacio
externo funcion nooki_ui_dibujo_rectangulo(manejador: entero, x: entero, y: entero,
                                           ancho: entero, alto: entero, color: entero) -> vacio
externo funcion nooki_ui_dibujo_linea(manejador: entero, x1: entero, y1: entero,
                                      x2: entero, y2: entero, color: entero) -> vacio
externo funcion nooki_ui_dibujo_texto(manejador: entero, x: entero, y: entero,
                                      contenido: &texto, color: entero) -> vacio
externo funcion nooki_ui_dibujo_presentar(manejador: entero) -> vacio
externo funcion nooki_ui_dibujo_color_en(manejador: entero, x: entero, y: entero) -> entero

publico funcion limpiar(manejador: entero, color: entero) -> vacio {
    nooki_ui_dibujo_limpiar(manejador, color)
}

publico funcion rectangulo(manejador: entero, x: entero, y: entero, ancho: entero,
                           alto: entero, color: entero) -> vacio {
    nooki_ui_dibujo_rectangulo(manejador, x, y, ancho, alto, color)
}

publico funcion linea(manejador: entero, x1: entero, y1: entero, x2: entero, y2: entero,
                      color: entero) -> vacio {
    nooki_ui_dibujo_linea(manejador, x1, y1, x2, y2, color)
}

publico funcion escribir_texto(manejador: entero, x: entero, y: entero, contenido: &texto,
                      color: entero) -> vacio {
    nooki_ui_dibujo_texto(manejador, x, y, *contenido, color)
}

publico funcion presentar(manejador: entero) -> vacio {
    nooki_ui_dibujo_presentar(manejador)
}

publico funcion color_en(manejador: entero, x: entero, y: entero) -> entero {
    retornar nooki_ui_dibujo_color_en(manejador, x, y)
}
)";
    }
    if (modulo == "csv") {
        return R"(// Biblioteca estándar: leer archivos CSV, una fila por línea.
usar archivo
usar textos

// Las filas del archivo, sin las líneas vacías. Si no se puede leer, ninguna.
publico funcion filas(ruta: &texto) -> Vector<texto> {
    variable salida = Vector<texto>.nuevo()

    variable leido = archivo.leer(ruta)
    coincide (leido) {
        caso Mal(motivo) => {
            retornar salida
        }
        caso Bien(contenido) => {
            variable salto = "\n" + ""
            variable lineas = contenido.dividir(&salto)
            variable i = 0
            mientras (i < lineas.largo()) {
                variable linea = lineas.obtener(i)
                variable limpia = linea.recortar()
                si (limpia.largo() > 0) {
                    salida.agregar(limpia)
                }
                i = i + 1
            }
            retornar salida
        }
    }
}

// Los campos de una fila, separados por comas.
publico funcion campos(linea: &texto) -> Vector<texto> {
    variable coma = "," + ""
    retornar campos_con(linea, &coma)
}

// Los campos de una fila, con el separador que se quiera. Con punto y coma
// caben números con coma decimal: `7,5`.
publico funcion campos_con(linea: &texto, separador: &texto) -> Vector<texto> {
    variable partes = (*linea).dividir(separador)
    variable salida = Vector<texto>.nuevo()
    variable i = 0
    mientras (i < partes.largo()) {
        salida.agregar(partes.obtener(i).recortar())
        i = i + 1
    }
    retornar salida
}

// El campo como número. Un campo que no es número vale 0.
publico funcion a_numero(campo: &texto) -> flotante {
    retornar (*campo).a_flotante()
}

// El campo como entero.
publico funcion a_entero(campo: &texto) -> entero {
    retornar (*campo).a_entero()
}

// Cuántas columnas tiene la primera fila.
publico funcion columnas(ruta: &texto) -> entero {
    variable todas = filas(ruta)
    si (todas.largo() == 0) {
        retornar 0
    }
    variable primera = todas.obtener(0)
    variable partes = campos(&primera)
    retornar partes.largo()
}

// Una linea CSV a partir de los campos. Entrecomilla los que contienen el
// separador, comillas o saltos de linea, doblando las comillas internas.
publico funcion a_linea(campos: &Vector<texto>, separador: &texto) -> texto {
    variable salto = "\n" + ""
    variable comilla = "\"" + ""
    variable doble = "\"\"" + ""
    variable partes = Vector<texto>.nuevo()
    variable i = 0
    mientras (i < campos.largo()) {
        variable campo = campos.obtener(i) + ""
        variable citar = falso
        si (textos.contiene(&campo, separador)) {
            citar = verdadero
        }
        si (textos.contiene(&campo, &salto)) {
            citar = verdadero
        }
        si (textos.contiene(&campo, &comilla)) {
            citar = verdadero
        }
        si (citar) {
            variable limpio = textos.reemplazar(&campo, &comilla, &doble)
            partes.agregar(comilla + limpio + comilla)
        } sino {
            partes.agregar(campo)
        }
        i = i + 1
    }
    retornar textos.unir(&partes, *separador)
}

// Escribe las lineas dadas (normalmente de `a_linea`), una por linea.
publico funcion escribir(ruta: &texto, filas: &Vector<texto>) -> booleano {
    variable salto = "\n" + ""
    variable contenido = textos.unir(filas, salto + "") + salto
    variable r = archivo.escribir(ruta, &contenido)
    coincide (r) {
        caso Bien(texto_escrito) => {
            retornar verdadero
        }
        caso Mal(motivo) => {
            retornar falso
        }
    }
}
)";
    }
    if (modulo == "datos") {
        return R"nooki(usar archivo

// Biblioteca estándar: análisis de datos con SQL.
//
// Detrás está DuckDB, que se carga cuando el programa lo usa: lee CSV y Parquet,
// agrupa, une, pivota y calcula ventanas, que es lo que se hace con pandas.
// La consulta se escribe en SQL y el resultado vuelve como CSV, con cabecera.
//
// Una tabla: el resultado de una consulta, ya en memoria. Se lee por fila y
// columna y se libera con `liberar`.
publico estructura Tabla {
    publico manejador: entero
}

// La biblioteca se busca en NOOKI_DUCKDB, junto al programa o en el PATH.


// ¿Está la biblioteca? Útil para avisar en vez de fallar.
publico funcion disponible() -> booleano {
    retornar disponible_datos() != 0
}

// El motivo del último fallo (vacío si no hubo).
publico funcion error() -> texto {
    retornar error_datos()
}

// Ejecuta la consulta y devuelve la tabla. Con manejador 0, no se pudo.
publico funcion tabla(consulta: &texto) -> Tabla {
    variable h = tabla_de_consulta(*consulta)
    retornar Tabla { manejador: h }
}

// ¿Se pudo construir? Con un manejador a cero, no.
publico funcion hay(t: Tabla) -> booleano {
    retornar t.manejador != 0
}

// Cuántas filas tiene.
publico funcion filas(t: Tabla) -> entero {
    retornar filas_de_tabla(t.manejador)
}

// Cuántas columnas tiene.
publico funcion columnas(t: Tabla) -> entero {
    retornar columnas_de_tabla(t.manejador)
}

// El nombre de una columna.
publico funcion nombre_columna(t: Tabla, columna: entero) -> texto {
    retornar nombre_de_columna(t.manejador, columna)
}

// Un valor, como texto. Vacío si la posición no existe.
publico funcion valor(t: Tabla, fila: entero, columna: entero) -> texto {
    retornar valor_de_tabla(t.manejador, fila, columna)
}

// Un valor como número, para sumar o comparar.
publico funcion numero(t: Tabla, fila: entero, columna: entero) -> flotante {
    retornar numero_de_tabla(t.manejador, fila, columna)
}

// Un valor como entero.
publico funcion entero_de(t: Tabla, fila: entero, columna: entero) -> entero {
    retornar entero_de_tabla(t.manejador, fila, columna)
}

// Todos los valores de una columna, como texto.
publico funcion columna(t: Tabla, indice: entero) -> Vector<texto> {
    variable valores = Vector<texto>.nuevo()
    variable f = 0
    mientras (f < filas_de_tabla(t.manejador)) {
        variable v = valor_de_tabla(t.manejador, f, indice)
        valores.agregar(v + "")
        f = f + 1
    }
    retornar valores
}

// La tabla como CSV, para imprimir o guardar.
publico funcion a_texto(t: Tabla) -> texto {
    variable salida = "" + ""
    variable c = 0
    mientras (c < columnas_de_tabla(t.manejador)) {
        si (c > 0) {
            salida = salida + ","
        }
        salida = salida + nombre_de_columna(t.manejador, c)
        c = c + 1
    }
    salida = salida + "\n"

    variable f = 0
    mientras (f < filas_de_tabla(t.manejador)) {
        variable k = 0
        mientras (k < columnas_de_tabla(t.manejador)) {
            si (k > 0) {
                salida = salida + ","
            }
            salida = salida + valor_de_tabla(t.manejador, f, k)
            k = k + 1
        }
        salida = salida + "\n"
        f = f + 1
    }
    retornar salida
}

// Añade una columna con los valores dados, que tienen que ser tantos como
// filas. Es la forma de calcular una columna a medida: se construye el vector
// con un bucle y se añade.
publico funcion agregar_columna(t: Tabla, nombre: &texto, valores: Vector<texto>) -> booleano {
    retornar agregar_columna_a_tabla(t.manejador, nombre, valores) != 0
}

// El índice de una columna por su nombre, o -1 si no está.
publico funcion indice_columna(t: Tabla, nombre: &texto) -> entero {
    retornar indice_de_columna_en_tabla(t.manejador, nombre)
}

// ¿Tiene esa columna?
publico funcion hay_columna(t: Tabla, nombre: &texto) -> booleano {
    retornar indice_de_columna_en_tabla(t.manejador, nombre) >= 0
}

// Los valores de una columna, por su nombre.
publico funcion columna_por_nombre(t: Tabla, nombre: &texto) -> Vector<texto> {
    variable indice = indice_de_columna_en_tabla(t.manejador, nombre)
    retornar columna(t, indice)
}

// Un valor por el nombre de su columna. Vacío si la columna no está.
publico funcion valor_por_nombre(t: Tabla, fila: entero, nombre: &texto) -> texto {
    variable indice = indice_de_columna_en_tabla(t.manejador, nombre)
    si (indice < 0) {
        retornar "" + ""
    }
    retornar valor_de_tabla(t.manejador, fila, indice)
}

// Un número por el nombre de su columna.
publico funcion numero_por_nombre(t: Tabla, fila: entero, nombre: &texto) -> flotante {
    variable indice = indice_de_columna_en_tabla(t.manejador, nombre)
    si (indice < 0) {
        retornar 0.0
    }
    retornar numero_de_tabla(t.manejador, fila, indice)
}

// Un entero por el nombre de su columna.
publico funcion entero_por_nombre(t: Tabla, fila: entero, nombre: &texto) -> entero {
    variable indice = indice_de_columna_en_tabla(t.manejador, nombre)
    si (indice < 0) {
        retornar 0
    }
    retornar entero_de_tabla(t.manejador, fila, indice)
}

// Guarda la tabla en un archivo CSV.
publico funcion guardar(t: Tabla, ruta: &texto) -> booleano {
    variable contenido = a_texto(t)
    variable escrito = archivo.escribir(ruta, &contenido)
    coincide (escrito) {
        caso Mal(m) => {
            retornar falso
        }
        caso Bien(contenido) => {
            retornar verdadero
        }
    }
}

// Libera la memoria de la tabla.
publico funcion liberar(t: Tabla) -> vacio {
    liberar_tabla(t.manejador)
}

// La versión del motor, o vacío si no está.
publico funcion version() -> texto {
    retornar version_datos()
}

// Ejecuta la consulta y devuelve las filas en CSV, con cabecera.
publico funcion consultar(consulta: &texto) -> texto {
    retornar consultar_datos(*consulta)
}

// Ejecuta una orden que no devuelve filas (crear, copiar, borrar).
publico funcion ejecutar(consulta: &texto) -> booleano {
    retornar ejecutar_datos(*consulta) == 0
}

// Guarda el resultado de la consulta en un CSV.
publico funcion a_csv(consulta: &texto, destino: &texto) -> booleano {
    variable orden = "COPY (" + *consulta + ") TO '" + *destino + "' (HEADER)" + ""
    retornar ejecutar_datos(orden) == 0
}

// Guarda el resultado en Parquet, que es más rápido y pesa menos.
publico funcion a_parquet(consulta: &texto, destino: &texto) -> booleano {
    variable orden = "COPY (" + *consulta + ") TO '" + *destino + "' (FORMAT PARQUET)" + ""
    retornar ejecutar_datos(orden) == 0
}
)nooki";
    }
    if (modulo == "sistema") {
        return R"(// Biblioteca estándar: hablar con otros programas.
//
// Sirve para usar una herramienta que ya existe —un guion de Python, un
// programa del sistema— sin reescribirla. La orden es una línea de comandos, y
// las comillas de las rutas con espacios son responsabilidad de quien la escribe.
// Lanza la orden y devuelve su código de salida (0 si fue bien).
publico funcion ejecutar(comando: &texto) -> entero {
    retornar ejecutar_orden(*comando)
}

// Lanza la orden y devuelve lo que escribió por la salida estándar.
publico funcion capturar(comando: &texto) -> texto {
    retornar capturar_orden(*comando)
}

// Los argumentos con los que se lanzó el programa, sin su nombre.
publico funcion argumentos() -> Vector<texto> {
    retornar argumentos_programa()
}

// Cuántos argumentos hay.
publico funcion cuantos_argumentos() -> entero {
    retornar cuantos_argumentos_programa()
}

// Un argumento por su posición, empezando en 0. Vacío si no existe.
publico funcion argumento(indice: entero) -> texto {
    retornar argumento_de(indice)
}
)";
    }
    if (modulo == "archivo") {
        return R"(// Biblioteca estándar: leer y escribir archivos.
publico enumeracion lectura {
    Bien(contenido: texto)
    Mal(motivo: texto)
}

publico funcion existe(ruta: &texto) -> booleano {
    retornar existe_archivo(*ruta)
}

publico funcion leer(ruta: &texto) -> lectura {
    si (!existe_archivo(*ruta)) {
        retornar Mal("no existe el archivo")
    }
    variable contenido = leer_archivo(*ruta)
    retornar Bien(contenido)
}

publico funcion escribir(ruta: &texto, contenido: &texto) -> lectura {
    si (!escribir_archivo(*ruta, *contenido)) {
        retornar Mal("no se pudo escribir")
    }
    retornar Bien("")
}

// Añade al final, sin borrar lo que hubiera. Útil para registros.
publico funcion agregar(ruta: &texto, contenido: &texto) -> lectura {
    si (!agregar_archivo(*ruta, *contenido)) {
        retornar Mal("no se pudo añadir")
    }
    retornar Bien("")
}
)";
    }
    if (modulo == "red") {
        return R"(// Biblioteca estándar: red. Sockets TCP.
//
// `escuchar(0)` pide al sistema un puerto libre y `puerto` lo dice: así una
// prueba no choca con nada. Las conexiones son enteros.
externo funcion nooki_socket_escuchar(puerto: entero) -> entero
externo funcion nooki_socket_puerto(servidor: entero) -> entero
externo funcion nooki_socket_aceptar(servidor: entero) -> entero
externo funcion nooki_socket_conectar(host: texto, puerto: entero) -> entero
externo funcion nooki_socket_enviar(conexion: entero, datos: texto) -> entero
externo funcion nooki_socket_recibir(conexion: entero) -> entero
externo funcion nooki_socket_letra(indice: entero) -> entero
externo funcion nooki_socket_cerrar(conexion: entero) -> vacio

publico funcion escuchar(puerto: entero) -> entero {
    retornar nooki_socket_escuchar(puerto)
}

publico funcion puerto(servidor: entero) -> entero {
    retornar nooki_socket_puerto(servidor)
}

publico funcion aceptar(servidor: entero) -> entero {
    retornar nooki_socket_aceptar(servidor)
}

publico funcion conectar(host: texto, puerto: entero) -> entero {
    retornar nooki_socket_conectar(host, puerto)
}

publico funcion cerrar(conexion: entero) -> vacio {
    nooki_socket_cerrar(conexion)
}

publico funcion enviar(conexion: entero, mensaje: texto) -> entero {
    retornar nooki_socket_enviar(conexion, mensaje)
}

// Lee una línea (hasta el salto). Si el otro extremo cerró, devuelve vacío.
publico funcion recibir(conexion: entero) -> texto {
    variable cuantos = nooki_socket_recibir(conexion)
    si (cuantos <= 0) {
        retornar "" + ""
    }
    variable salida = "" + ""
    variable i = 0
    mientras (i < cuantos) {
        salida = salida.agregar_codigo(nooki_socket_letra(i))
        i = i + 1
    }
    retornar salida
}
)";
    }
    if (modulo == "http") {
        return R"(// Biblioteca estándar: HTTP sobre TCP.
//
// Cliente: `traer` (GET) y `pedir` devuelven una `respuesta_http`. Servidor:
// `escuchar`, `atender` una petición, `responder` (o `responder_con` para dar
// cabeceras) y `cerrar`. Las cabeceras se leen con `cabecera`.
// Una conexión puede traer varias peticiones: si el cliente pide `keep-alive`
// (o es HTTP/1.1 sin `Connection: close`), la conexión sigue abierta.
publico enumeracion respuesta_http {
    Respuesta(estado: entero, cuerpo: texto, cabeceras: texto)
    Fallo(motivo: texto)
}

externo funcion nooki_ht_pedir(metodo: texto, url: texto, cuerpo: texto, cabeceras: texto) -> entero
externo funcion nooki_ht_estado(id: entero) -> entero
externo funcion nooki_ht_metodo(id: entero) -> texto
externo funcion nooki_ht_ruta(id: entero) -> texto
externo funcion nooki_ht_cuerpo(id: entero) -> texto
externo funcion nooki_ht_cabeceras(id: entero) -> texto
externo funcion nooki_ht_liberar(id: entero) -> vacio
externo funcion nooki_ht_servidor(puerto: entero) -> entero
externo funcion nooki_ht_servidor_seguro(puerto: entero, certificado: texto, clave: texto) -> entero
externo funcion nooki_ht_puerto(servidor: entero) -> entero
externo funcion nooki_ht_atender(servidor: entero) -> entero
externo funcion nooki_ht_responder(peticion: entero, estado: entero, cuerpo: texto) -> vacio
externo funcion nooki_ht_responder_con(peticion: entero, estado: entero, cuerpo: texto, cabeceras: texto) -> vacio
externo funcion nooki_ht_cabecera(cabeceras: texto, nombre: texto) -> texto
externo funcion nooki_ht_conectar(host: texto, puerto: entero) -> entero
externo funcion nooki_ht_conectar_seguro(host: texto, puerto: entero) -> entero
externo funcion nooki_ht_pedir_en(sesion: entero, metodo: texto, ruta: texto, cuerpo: texto, cabeceras: texto) -> entero
externo funcion nooki_ht_cerrar_sesion(sesion: entero) -> vacio
externo funcion nooki_ht_cerrar(servidor: entero) -> vacio

publico funcion pedir(metodo: &texto, url: &texto, cuerpo: &texto, cabeceras: &texto) -> respuesta_http {
    variable id = nooki_ht_pedir(*metodo, *url, *cuerpo, *cabeceras)
    si (id == 0) {
        retornar Fallo("no se pudo conectar" + "")
    }
    variable estado = nooki_ht_estado(id)
    variable contenido = nooki_ht_cuerpo(id)
    variable encabezados = nooki_ht_cabeceras(id)
    nooki_ht_liberar(id)
    retornar Respuesta(estado, contenido, encabezados)
}

// Una petición GET.
publico funcion traer(url: &texto) -> respuesta_http {
    variable metodo = "GET" + ""
    variable nada = "" + ""
    retornar pedir(&metodo, url, &nada, &nada)
}

publico funcion escuchar(puerto: entero) -> entero {
    retornar nooki_ht_servidor(puerto)
}

// Como `escuchar`, pero cada conexion habla TLS: el certificado y la clave son
// rutas de archivo (PEM en Unix; un PFX y su contrasena en Windows).
publico funcion escuchar_seguro(puerto: entero, certificado: &texto, clave: &texto) -> entero {
    retornar nooki_ht_servidor_seguro(puerto, *certificado, *clave)
}

publico funcion puerto(servidor: entero) -> entero {
    retornar nooki_ht_puerto(servidor)
}

publico funcion atender(servidor: entero) -> entero {
    retornar nooki_ht_atender(servidor)
}

publico funcion metodo(peticion: entero) -> texto {
    retornar nooki_ht_metodo(peticion)
}

publico funcion ruta(peticion: entero) -> texto {
    retornar nooki_ht_ruta(peticion)
}

publico funcion cuerpo(peticion: entero) -> texto {
    retornar nooki_ht_cuerpo(peticion)
}

publico funcion cabeceras(peticion: entero) -> texto {
    retornar nooki_ht_cabeceras(peticion)
}

publico funcion responder(peticion: entero, estado: entero, contenido: &texto) -> vacio {
    nooki_ht_responder(peticion, estado, *contenido)
}

publico funcion liberar(peticion: entero) -> vacio {
    nooki_ht_liberar(peticion)
}

publico funcion cerrar(servidor: entero) -> vacio {
    nooki_ht_cerrar(servidor)
}

// El valor de una cabecera, sin distinguir mayusculas; "" si no esta.
publico funcion cabecera(cabeceras: &texto, nombre: &texto) -> texto {
    retornar nooki_ht_cabecera(*cabeceras, *nombre)
}

// Responde con cabeceras propias, como "Content-Type: text/html; charset=utf-8".
publico funcion responder_con(peticion: entero, estado: entero, contenido: &texto, cabeceras: &texto) -> vacio {
    nooki_ht_responder_con(peticion, estado, *contenido, *cabeceras)
}

// Una conexion para varias peticiones: `conectar` la abre (0 si no puede) y
// `cerrar_sesion` la suelta. La conexion se reutiliza si el servidor la deja abierta.
publico funcion conectar(host: &texto, puerto: entero) -> entero {
    retornar nooki_ht_conectar(*host, puerto)
}

// Como `conectar`, pero con TLS: el servidor debe presentar un certificado
// valido para `host`.
publico funcion conectar_seguro(host: &texto, puerto: entero) -> entero {
    retornar nooki_ht_conectar_seguro(*host, puerto)
}

publico funcion pedir_en(sesion: entero, metodo: &texto, ruta: &texto, cuerpo: &texto, cabeceras: &texto) -> respuesta_http {
    variable id = nooki_ht_pedir_en(sesion, *metodo, *ruta, *cuerpo, *cabeceras)
    si (id == 0) {
        retornar Fallo("no se pudo pedir" + "")
    }
    variable estado = nooki_ht_estado(id)
    variable contenido = nooki_ht_cuerpo(id)
    variable encabezados = nooki_ht_cabeceras(id)
    nooki_ht_liberar(id)
    retornar Respuesta(estado, contenido, encabezados)
}

publico funcion cerrar_sesion(sesion: entero) -> vacio {
    nooki_ht_cerrar_sesion(sesion)
}
)";
    }
    if (modulo == "json") {
        return R"(// Biblioteca estándar: JSON.
//
// `analizar` devuelve un documento (0 si el texto no es JSON válido). Las
// consultas toman una ruta con puntos e índices: "usuario.nombre", "items[2].id".
externo funcion nooki_js_analizar(datos: texto) -> entero
externo funcion nooki_js_liberar(id: entero) -> vacio
externo funcion nooki_js_resolver(id: entero, ruta: texto) -> entero
externo funcion nooki_js_tipo(id: entero) -> entero
externo funcion nooki_js_texto(id: entero) -> texto
externo funcion nooki_js_entero(id: entero) -> entero
externo funcion nooki_js_numero(id: entero) -> flotante
externo funcion nooki_js_booleano(id: entero) -> booleano
externo funcion nooki_js_cuantos(id: entero) -> entero
externo funcion nooki_js_hijo(id: entero, indice: entero) -> entero
externo funcion nooki_js_clave(id: entero, indice: entero) -> texto
externo funcion nooki_js_buscar(id: entero, clave: texto) -> entero
externo funcion nooki_js_escribir(id: entero, bonito: entero) -> texto
externo funcion nooki_js_objeto() -> entero
externo funcion nooki_js_lista() -> entero
externo funcion nooki_js_de_texto(valor: texto) -> entero
externo funcion nooki_js_de_numero(valor: flotante) -> entero
externo funcion nooki_js_de_entero(valor: entero) -> entero
externo funcion nooki_js_de_booleano(valor: booleano) -> entero
externo funcion nooki_js_de_nulo() -> entero
externo funcion nooki_js_poner(id: entero, clave: texto, hijo: entero) -> vacio
externo funcion nooki_js_anadir(id: entero, hijo: entero) -> vacio
externo funcion nooki_js_quitar(id: entero, indice: entero) -> booleano

publico funcion analizar(datos: &texto) -> entero {
    retornar nooki_js_analizar(*datos)
}

publico funcion liberar(doc: entero) -> vacio {
    nooki_js_liberar(doc)
}

// -1 si no existe la ruta. 0 nulo, 1 booleano, 2 número, 3 texto, 4 lista, 5 objeto.
publico funcion categoria(doc: entero, ruta: &texto) -> entero {
    variable nodo = nooki_js_resolver(doc, *ruta)
    si (nodo == 0) {
        retornar -1
    }
    retornar nooki_js_tipo(nodo)
}

publico funcion hay(doc: entero, ruta: &texto) -> booleano {
    variable nodo = nooki_js_resolver(doc, *ruta)
    retornar nodo != 0
}

publico funcion como_texto(doc: entero, ruta: &texto) -> texto {
    variable nodo = nooki_js_resolver(doc, *ruta)
    si (nodo == 0) {
        retornar "" + ""
    }
    retornar nooki_js_texto(nodo)
}

publico funcion como_entero(doc: entero, ruta: &texto) -> entero {
    variable nodo = nooki_js_resolver(doc, *ruta)
    si (nodo == 0) {
        retornar 0
    }
    retornar nooki_js_entero(nodo)
}

publico funcion como_flotante(doc: entero, ruta: &texto) -> flotante {
    variable nodo = nooki_js_resolver(doc, *ruta)
    si (nodo == 0) {
        retornar 0.0
    }
    retornar nooki_js_numero(nodo)
}

publico funcion como_booleano(doc: entero, ruta: &texto) -> booleano {
    variable nodo = nooki_js_resolver(doc, *ruta)
    si (nodo == 0) {
        retornar falso
    }
    retornar nooki_js_booleano(nodo)
}

publico funcion largo(doc: entero, ruta: &texto) -> entero {
    variable nodo = nooki_js_resolver(doc, *ruta)
    si (nodo == 0) {
        retornar 0
    }
    retornar nooki_js_cuantos(nodo)
}

// El nodo de un elemento de una lista o de un objeto.
publico funcion elemento(doc: entero, ruta: &texto, indice: entero) -> entero {
    variable nodo = nooki_js_resolver(doc, *ruta)
    si (nodo == 0) {
        retornar 0
    }
    retornar nooki_js_hijo(nodo, indice)
}

publico funcion clave_de(doc: entero, ruta: &texto, indice: entero) -> texto {
    variable nodo = nooki_js_resolver(doc, *ruta)
    si (nodo == 0) {
        retornar "" + ""
    }
    retornar nooki_js_clave(nodo, indice)
}

publico funcion campo(doc: entero, ruta: &texto, clave: &texto) -> entero {
    variable nodo = nooki_js_resolver(doc, *ruta)
    si (nodo == 0) {
        retornar 0
    }
    retornar nooki_js_buscar(nodo, *clave)
}

publico funcion escribir(doc: entero) -> texto {
    retornar nooki_js_escribir(doc, 0)
}

publico funcion bonito(doc: entero) -> texto {
    retornar nooki_js_escribir(doc, 1)
}

publico funcion objeto() -> entero {
    retornar nooki_js_objeto()
}

publico funcion lista() -> entero {
    retornar nooki_js_lista()
}

publico funcion de_texto(valor: &texto) -> entero {
    retornar nooki_js_de_texto(*valor)
}

publico funcion de_entero(valor: entero) -> entero {
    retornar nooki_js_de_entero(valor)
}

publico funcion de_flotante(valor: flotante) -> entero {
    retornar nooki_js_de_numero(valor)
}

publico funcion de_booleano(valor: booleano) -> entero {
    retornar nooki_js_de_booleano(valor)
}

publico funcion de_nulo() -> entero {
    retornar nooki_js_de_nulo()
}

publico funcion poner(destino: entero, clave: &texto, hijo: entero) -> vacio {
    nooki_js_poner(destino, *clave, hijo)
}

publico funcion anadir(destino: entero, hijo: entero) -> vacio {
    nooki_js_anadir(destino, hijo)
}

// Quita el elemento (o el miembro) en esa posición. Verdadero si lo quitó.
publico funcion quitar(doc: entero, ruta: &texto, indice: entero) -> booleano {
    variable nodo = nooki_js_resolver(doc, *ruta)
    si (nodo == 0) {
        retornar falso
    }
    retornar nooki_js_quitar(nodo, indice)
}
)";
    }
    if (modulo == "hilos") {
        return R"(// Biblioteca estándar: hilos.
//
// Lo que ejecuta un hilo no captura nada: es una función sin entorno, así que
// por construcción no comparte ningún valor con dueño.
externo funcion nooki_hilo_crear(trabajo: funcion() -> vacio) -> entero
externo funcion nooki_hilo_crear_con(trabajo: funcion(entero) -> vacio, argumento: entero) -> entero
externo funcion nooki_hilo_esperar(hilo: entero) -> vacio
externo funcion nooki_hilos_cuantos() -> entero
externo funcion nooki_canal_nuevo() -> entero
externo funcion nooki_canal_enviar(id: entero, valor: entero) -> vacio
externo funcion nooki_canal_recibir(id: entero) -> entero
externo funcion nooki_canal_cuantos(id: entero) -> entero
externo funcion nooki_canal_cerrar(id: entero) -> vacio

publico funcion crear(trabajo: funcion() -> vacio) -> entero {
    retornar nooki_hilo_crear(trabajo)
}

// Como `crear`, pero le pasa un entero. Es lo que necesita un canal: dos hilos
// se encuentran por el identificador, que viaja por valor.
publico funcion crear_con(trabajo: funcion(entero) -> vacio, argumento: entero) -> entero {
    retornar nooki_hilo_crear_con(trabajo, argumento)
}

publico funcion canal_nuevo() -> entero {
    retornar nooki_canal_nuevo()
}

publico funcion enviar(canal: entero, valor: entero) -> vacio {
    nooki_canal_enviar(canal, valor)
}

publico funcion recibir(canal: entero) -> entero {
    retornar nooki_canal_recibir(canal)
}

publico funcion pendientes(canal: entero) -> entero {
    retornar nooki_canal_cuantos(canal)
}

publico funcion cerrar_canal(canal: entero) -> vacio {
    nooki_canal_cerrar(canal)
}

publico funcion unir(hilo: entero) -> vacio {
    nooki_hilo_esperar(hilo)
}

// Cuántos procesadores hay, para dimensionar el paralelismo.
publico funcion procesadores() -> entero {
    retornar nooki_hilos_cuantos()
}
)";
    }
    if (modulo == "argumentos") {
        return R"(// Biblioteca estándar: los argumentos de la línea de órdenes.
// El primero es el del programa; lo que pasa el usuario empieza en 1.
publico funcion cantidad() -> entero {
    retornar argumentos_cantidad()
}

// Fuera de rango devuelve vacío, no un error: un programa se defiende con
// `cantidad` si necesita saberlo.
publico funcion de(indice: entero) -> texto {
    retornar argumentos_obtener(indice)
}
)";
    }
    if (modulo == "listas") {
        return R"(// Biblioteca estándar: operaciones sobre listas de enteros.
publico funcion suma(numeros: &Vector<entero>) -> entero {
    variable total = 0
    variable i = 0
    mientras (i < numeros.largo()) {
        total = total + numeros.obtener(i)
        i = i + 1
    }
    retornar total
}

publico funcion mayor(numeros: &Vector<entero>) -> entero {
    variable mejor = numeros.obtener(0)
    variable i = 1
    mientras (i < numeros.largo()) {
        si (numeros.obtener(i) > mejor) {
            mejor = numeros.obtener(i)
        }
        i = i + 1
    }
    retornar mejor
}

publico funcion menor(numeros: &Vector<entero>) -> entero {
    variable peor = numeros.obtener(0)
    variable i = 1
    mientras (i < numeros.largo()) {
        si (numeros.obtener(i) < peor) {
            peor = numeros.obtener(i)
        }
        i = i + 1
    }
    retornar peor
}

publico funcion contiene(numeros: &Vector<entero>, buscado: entero) -> booleano {
    variable i = 0
    mientras (i < numeros.largo()) {
        si (numeros.obtener(i) == buscado) {
            retornar verdadero
        }
        i = i + 1
    }
    retornar falso
}

publico funcion promedio(numeros: &Vector<entero>) -> entero {
    si (numeros.largo() == 0) {
        retornar 0
    }
    variable total = 0
    variable i = 0
    mientras (i < numeros.largo()) {
        total = total + numeros.obtener(i)
        i = i + 1
    }
    retornar total / numeros.largo()
}

)";
    }
    if (modulo == "fechas") {
        return R"(usar textos

// Biblioteca estándar: aritmética de calendario.
publico funcion bisiesto(anio: entero) -> booleano {
    si (anio % 400 == 0) {
        retornar verdadero
    }
    si (anio % 100 == 0) {
        retornar falso
    }
    retornar anio % 4 == 0
}

publico funcion dias_del_mes(mes: entero, anio: entero) -> entero {
    si (mes == 2) {
        si (bisiesto(anio)) {
            retornar 29
        }
        retornar 28
    }
    si (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
        retornar 30
    }
    retornar 31
}

publico funcion dias_del_anio(anio: entero) -> entero {
    si (bisiesto(anio)) {
        retornar 366
    }
    retornar 365
}

// Una fecha se representa como días desde el 1 de enero de 1970.
publico funcion a_dias(anio: entero, mes: entero, dia: entero) -> entero {
    variable total = 0
    variable a = 1970
    mientras (a < anio) {
        total = total + dias_del_anio(a)
        a = a + 1
    }
    variable m = 1
    mientras (m < mes) {
        total = total + dias_del_mes(m, anio)
        m = m + 1
    }
    retornar total + dia - 1
}

publico funcion a_anio(dias: entero) -> entero {
    variable anio = 1970
    variable resto = dias
    mientras (resto >= dias_del_anio(anio)) {
        resto = resto - dias_del_anio(anio)
        anio = anio + 1
    }
    retornar anio
}

publico funcion a_mes(dias: entero) -> entero {
    variable anio = a_anio(dias)
    variable resto = dias - a_dias(anio, 1, 1)
    variable mes = 1
    mientras (resto >= dias_del_mes(mes, anio)) {
        resto = resto - dias_del_mes(mes, anio)
        mes = mes + 1
    }
    retornar mes
}

publico funcion a_dia(dias: entero) -> entero {
    retornar dias - a_dias(a_anio(dias), a_mes(dias), 1) + 1
}

publico funcion sumar_dias(dias: entero, cantidad: entero) -> entero {
    retornar dias + cantidad
}

// 0 = lunes … 6 = domingo. El 1 de enero de 1970 fue jueves.
publico funcion dia_de_la_semana(dias: entero) -> entero {
    retornar (dias + 3) % 7
}

// El nombre del día, en español. 0 = lunes.
publico funcion nombre_del_dia(dias: entero) -> texto {
    variable cual: entero = dia_de_la_semana(dias)
    si (cual == 0) {
        retornar "lunes"
    }
    si (cual == 1) {
        retornar "martes"
    }
    si (cual == 2) {
        retornar "miercoles"
    }
    si (cual == 3) {
        retornar "jueves"
    }
    si (cual == 4) {
        retornar "viernes"
    }
    si (cual == 5) {
        retornar "sabado"
    }
    retornar "domingo"
}

// Días entre dos fechas: positivo si «despues» es posterior.
publico funcion diferencia(despues: entero, antes: entero) -> entero {
    retornar despues - antes
}

// La fecha como «2026-11-28», con dos dígitos para el mes y el día.
publico funcion a_texto(dias: entero) -> texto {
    variable mes: entero = a_mes(dias)
    variable dia: entero = a_dia(dias)
    variable texto_mes: texto = textos.de_entero(mes)
    variable texto_dia: texto = textos.de_entero(dia)
    si (mes < 10) {
        texto_mes = "0" + texto_mes
    }
    si (dia < 10) {
        texto_dia = "0" + texto_dia
    }
    variable texto_anio: texto = textos.de_entero(a_anio(dias))
    retornar texto_anio + "-" + texto_mes + "-" + texto_dia
}

// «2026-11-28» a días desde el 1 de enero de 1970.
publico funcion de_texto(fecha: &texto) -> entero {
    // Un local por trozo: encadenar `subtexto(...).a_entero()` deja el texto
    // intermedio sin dueño.
    variable trozo_anio: texto = (*fecha).subtexto(0, 4)
    variable trozo_mes: texto = (*fecha).subtexto(5, 2)
    variable trozo_dia: texto = (*fecha).subtexto(8, 2)
    retornar a_dias(trozo_anio.a_entero(), trozo_mes.a_entero(), trozo_dia.a_entero())
}
)";
    }
    if (modulo == "matematicas") {
        return R"(// Biblioteca estándar: operaciones matemáticas básicas.
publico funcion maximo(a: entero, b: entero) -> entero {
    si (a > b) {
        retornar a
    }
    retornar b
}

publico funcion minimo(a: entero, b: entero) -> entero {
    si (a < b) {
        retornar a
    }
    retornar b
}

publico funcion absoluto(n: entero) -> entero {
    si (n < 0) {
        retornar 0 - n
    }
    retornar n
}

publico funcion cuadrado(n: entero) -> entero {
    retornar n * n
}
)";
    }
    return {};
}

/// Carga un módulo, marca sus funciones con su nombre y añade también los suyos.
bool cargar_modulo(const std::filesystem::path& directorio, std::string_view nombre,
                   diagnostico::GestorFuentes& fuentes, diagnostico::Emisor& emisor,
                   std::vector<std::string>& cargados, sintactico::Programa& destino) {
    const std::string clave(nombre);
    if (std::find(cargados.begin(), cargados.end(), clave) != cargados.end()) {
        return true;  // ya cargado: un ciclo no duplica el módulo
    }
    cargados.push_back(clave);
    // Los módulos que hablan con el sistema necesitan la capa C de UI.
    if (clave == "ventana" || clave == "imagenes") {
        hace_falta_ui = true;
    }
    if (clave == "tensor" || clave == "tabla" || clave == "autograd" || clave == "redes" ||
        clave == "aleatorio" || clave == "tensorf" || clave == "autogradf" || clave == "capas" ||
        clave == "confianza" || clave == "privacidad") {
        hace_falta_ia = true;
    }
    // Los hilos necesitan su capa C, que no viaja en el preludio.
    if (clave == "hilos") {
        hace_falta_hilos = true;
    }
    // Y la red, otra.
    if (clave == "red") {
        hace_falta_red = true;
    }
    // Y JSON, otra.
    if (clave == "json") {
        hace_falta_json = true;
    }
    // Y HTTP, otra.
    if (clave == "http") {
        hace_falta_http = true;
    }

    // Se busca junto al archivo que importa, en su carpeta «biblioteca» y
    // subiendo por los directorios padre hasta encontrar una.
    // Se parte de una ruta absoluta para poder subir por los directorios padre.
    std::error_code error_ruta;
    const std::filesystem::path base = directorio.empty()
                                           ? std::filesystem::current_path(error_ruta)
                                           : std::filesystem::absolute(directorio, error_ruta);
    std::filesystem::path ruta = base / (clave + ".oki");

    // Las dependencias del manifiesto se miran antes de subir por los padres.
    for (const std::filesystem::path& extra : rutas_de_modulos) {
        const std::filesystem::path candidato = extra / (clave + ".oki");
        if (std::filesystem::exists(candidato)) {
            ruta = candidato;
            break;
        }
    }
    for (std::filesystem::path actual = base; !std::filesystem::exists(ruta);) {
        const std::filesystem::path candidato = actual / "biblioteca" / (clave + ".oki");
        if (std::filesystem::exists(candidato)) {
            ruta = candidato;
            break;
        }
        if (!actual.has_parent_path() || actual.parent_path() == actual) {
            break;
        }
        actual = actual.parent_path();
    }

    // Un archivo no puede importarse a sí mismo: ese candidato se ignora y se
    // sigue buscando (puede haber un módulo de la biblioteca con ese nombre).
    if (!archivo_de_entrada.empty() && std::filesystem::exists(ruta)) {
        std::error_code error_canonico;
        const std::filesystem::path modulo_real =
            std::filesystem::weakly_canonical(ruta, error_canonico);
        if (!error_canonico && modulo_real == archivo_de_entrada) {
            for (const std::filesystem::path& extra : rutas_de_modulos) {
                const std::filesystem::path candidato = extra / (clave + ".oki");
                if (std::filesystem::exists(candidato)) {
                    ruta = candidato;
                    break;
                }
            }
            if (std::filesystem::weakly_canonical(ruta, error_canonico) == archivo_de_entrada) {
                // Se deja sin resolver para que se use el módulo embebido.
                ruta = std::filesystem::temp_directory_path() /
                       ("nooki_inexistente_" + clave + ".oki");
            }
        }
    }

    std::string contenido = leer_archivo(ruta);
    if (contenido.empty() && !std::filesystem::exists(ruta)) {
        // Los módulos de la biblioteca viajan dentro del compilador.
        const std::string_view integrado = fuente_biblioteca(clave);
        if (integrado.empty()) {
            emisor.error(diagnostico::codigos::MODULO_NO_ENCONTRADO, diagnostico::Span{})
                .parametro("modulo", clave)
                .ayuda("se buscó «" + ruta_a_utf8(ruta) + "»");
            return false;
        }
        contenido = std::string(integrado);
    }

    const auto archivo = fuentes.anadir(ruta_a_utf8(ruta), contenido);
    lexico::Lexer lexer(fuentes, archivo, emisor);
    const auto tokens = lexer.todos();
    sintactico::Parser parser(fuentes, archivo, emisor, tokens);
    sintactico::Programa sub = parser.analizar();
    if (emisor.hay_errores()) {
        return false;
    }

    // Un módulo es una biblioteca: no tiene punto de entrada.
    for (const sintactico::Funcion& funcion : sub.funciones) {
        if (funcion.nombre == "principal") {
            emisor.error(diagnostico::codigos::TOKEN_INESPERADO, funcion.span)
                .parametro("esperado", "un módulo sin «principal»")
                .parametro("encontrado", std::string(clave) + ".principal")
                .ayuda("un módulo es una biblioteca: quite «principal» de «" + std::string(clave) +
                       ".oki»");
            return false;
        }
    }

    for (const std::string_view uso : sub.usos) {
        if (!cargar_modulo(directorio, uso, fuentes, emisor, cargados, destino)) {
            return false;
        }
    }

    for (sintactico::Funcion& funcion : sub.funciones) {
        funcion.modulo = nombre;
        destino.funciones.push_back(std::move(funcion));
    }
    for (sintactico::DefinicionTipo& tipo : sub.tipos) {
        tipo.modulo = nombre;
        destino.tipos.push_back(std::move(tipo));
    }
    for (sintactico::Enumeracion& enumeracion : sub.enumeraciones) {
        enumeracion.modulo = nombre;
        destino.enumeraciones.push_back(std::move(enumeracion));
    }
    // Las constantes del módulo viajan al programa: una constante `publico` se ve
    // sin calificar (como los tipos de un módulo).
    for (sintactico::Constante& constante : sub.constantes) {
        if (constante.publico) {
            destino.constantes.push_back(std::move(constante));
        }
    }
    return true;
}

bool existe_compilador(const std::string& candidato) {
    const std::string comando =
        entrecomillar_si_hace_falta(candidato) + " --version > " + NULO + " 2>&1";
    return ejecutar_comando(comando) == 0;
}

std::string leer_archivo(const std::filesystem::path& ruta) {
    std::ifstream entrada(ruta, std::ios::binary);
    if (!entrada) {
        return {};
    }
    std::ostringstream contenido;
    contenido << entrada.rdbuf();
    return contenido.str();
}

/// Sustituye por «_» todo byte que no sea ASCII imprimible.
std::string nombre_ascii(const std::string& nombre) {
    std::string salida;
    salida.reserve(nombre.size());
    for (const unsigned char caracter : nombre) {
        salida += (caracter >= 0x20 && caracter < 0x7F) ? static_cast<char>(caracter) : '_';
    }
    if (salida.empty()) {
        salida = "programa";
    }
    return salida;
}

/// ¿Todos los bytes de la ruta son ASCII imprimible?
bool ruta_es_ascii(const std::filesystem::path& ruta) {
    for (const unsigned char caracter : ruta_a_utf8(ruta)) {
        if (caracter >= 0x80) {
            return false;
        }
    }
    return true;
}

std::filesystem::path ruta_de_salida(const Opciones& opciones) {
    if (!opciones.salida.empty()) {
        return opciones.salida;
    }
    std::filesystem::path salida = opciones.fuente;
    salida.replace_extension(EXTENSION_BINARIO);
    return salida;
}

}  // namespace

std::string compilador_c() {
    const std::string preferido = leer_entorno("NOOKI_CC");
    if (!preferido.empty() && existe_compilador(preferido)) {
        return preferido;
    }
    for (const char* candidato : {"cc", "gcc", "clang"}) {
        if (existe_compilador(candidato)) {
            return candidato;
        }
    }
    return {};
}

Resultado compilar(const Opciones& opciones, diagnostico::GestorFuentes& fuentes,
                   diagnostico::Emisor& emisor, std::ostream& salida, std::ostream& error) {
    Resultado resultado;

    const std::string contenido = leer_archivo(opciones.fuente);
    if (contenido.empty() && !std::filesystem::exists(opciones.fuente)) {
        emisor.error(diagnostico::codigos::ARCHIVO_NO_ENCONTRADO, diagnostico::Span{})
            .parametro("archivo", ruta_a_utf8(opciones.fuente));
        return Resultado{1, {}, {}};
    }

    rutas_de_modulos = opciones.rutas_de_modulos;
    std::error_code error_entrada;
    archivo_de_entrada = std::filesystem::weakly_canonical(opciones.fuente, error_entrada);
    if (error_entrada) {
        archivo_de_entrada = opciones.fuente;
    }

    const auto archivo = fuentes.anadir(ruta_a_utf8(opciones.fuente), contenido);

    lexico::Lexer lexer(fuentes, archivo, emisor);
    const auto tokens = lexer.todos();

    sintactico::Parser parser(fuentes, archivo, emisor, tokens);
    sintactico::Programa programa = parser.analizar();

    if (emisor.hay_errores()) {
        return Resultado{1, {}, {}};
    }

    // Módulos: se cargan los que el archivo principal importa, y los suyos.
    std::vector<std::string> cargados;
    const std::filesystem::path directorio = opciones.fuente.parent_path();
    for (const std::string_view uso : programa.usos) {
        if (!cargar_modulo(directorio, uso, fuentes, emisor, cargados, programa)) {
            return Resultado{1, {}, {}};
        }
    }

    // Verificación semántica: nombres, aridad, tipos, condiciones y retornos.
    if (semantico::verificar(programa, emisor) > 0) {
        return Resultado{1, {}, {}};
    }

    // Bibliotecas de C que piden las declaraciones `externo "lib" funcion`.
    std::vector<std::string> bibliotecas_externas;
    for (const sintactico::Funcion& funcion : programa.funciones) {
        if (funcion.es_externa && !funcion.biblioteca.empty() && funcion.biblioteca != "C") {
            bibliotecas_externas.emplace_back(funcion.biblioteca);
        }
    }
    std::sort(bibliotecas_externas.begin(), bibliotecas_externas.end());
    bibliotecas_externas.erase(
        std::unique(bibliotecas_externas.begin(), bibliotecas_externas.end()),
        bibliotecas_externas.end());

    // `verificar` se detiene aquí: ya se cargaron los módulos y se comprobó todo,
    // pero no hace falta generar C ni llamar al compilador.
    if (opciones.solo_verificar) {
        return resultado;
    }

    // Un ejecutable necesita punto de entrada. Sin esto, el error salía del
    // enlazador de C («undefined reference to main»), que no dice nada útil.
    bool hay_principal = false;
    for (const sintactico::Funcion& funcion : programa.funciones) {
        if (funcion.nombre == "principal" && funcion.modulo.empty()) {
            hay_principal = true;
            break;
        }
    }
    if (!hay_principal) {
        emisor.error(diagnostico::codigos::SIN_PRINCIPAL, diagnostico::Span{})
            .ayuda("un programa necesita «funcion principal() -> entero» para poder ejecutarse");
        return Resultado{1, {}, {}};
    }

    const generador::ResultadoGeneracion generado = generador::generar_c(programa);
    if (!generado.soportado) {
        emisor.error(diagnostico::codigos::BACKEND_NO_SOPORTA, diagnostico::Span{})
            .parametro("construccion", generado.motivo)
            .ayuda("el backend C solo traduce llamadas, textos, enteros e identificadores");
        return Resultado{1, generado.codigo, {}};
    }
    resultado.c_generado = generado.codigo;

    if (opciones.solo_c) {
        // Quien pide solo el C lo compila por su cuenta, así que la capa de hilos
        // tiene que ir dentro: si no, no enlaza. En el camino normal se compila
        // aparte y aquí no se duplica.
        // El archivo se basta solo: el cuerpo de la biblioteca (que ya trae los
        // tipos) y detrás solo el programa, sin su cabecera de prototipos.
        const std::string cabecera = generador::cabecera_runtime();
        std::string solo_programa = resultado.c_generado;
        if (solo_programa.compare(0, cabecera.size(), cabecera) == 0) {
            solo_programa = solo_programa.substr(cabecera.size());
        }
        salida << generador::cuerpo_runtime() << "\n" << solo_programa;
        if (hace_falta_hilos) {
            salida << "\n/* Capa C de hilos. */\n" << hilos::fuente_runtime_hilos();
        }
        if (hace_falta_red) {
            salida << "\n/* Capa C de red. */\n" << red::fuente_runtime_red();
        }
        if (hace_falta_json) {
            salida << "\n/* Capa C de JSON. */\n" << json::fuente_runtime_json();
        }
        if (hace_falta_http) {
            salida << "\n/* Capa C de HTTP. */\n" << http::fuente_runtime_http();
        }
        if (hace_falta_ia) {
            salida << "\n/* Capa C de IA. */\n" << ia::fuente_runtime_ia();
        }
        if (hace_falta_ui) {
            salida << "\n/* Capa C de la interfaz. */\n" << ui::fuente_runtime_ui();
        }
        return resultado;
    }

    const std::string compilador = compilador_c();
    if (compilador.empty()) {
        emisor.error(diagnostico::codigos::SIN_COMPILADOR_C, diagnostico::Span{});
        return Resultado{1, resultado.c_generado, {}};
    }

    // El archivo intermedio lleva un nombre ASCII: la consola y el compilador de C
    // no tratan igual los nombres con tildes en todas las plataformas, y el
    // contenido ya identifica el programa por su ruta en los diagnósticos.
    const std::filesystem::path intermedio =
        std::filesystem::temp_directory_path() /
        ("nooki_" + nombre_ascii(ruta_a_utf8(opciones.fuente.stem())) + ".c");

    {
        std::ofstream archivo_c(intermedio, std::ios::binary | std::ios::trunc);
        archivo_c << resultado.c_generado;
    }

    // Las definiciones de la biblioteca se compilan una vez y se cachean por el
    // hash de su texto: el C del programa solo lleva la cabecera. La primera vez
    // cuesta igual que antes; las siguientes, solo compilar el programa.
    std::filesystem::path objeto_runtime;
    {
        const std::string cuerpo = generador::cuerpo_runtime();
        unsigned long long hash = 1469598103934665603ULL;
        for (const unsigned char letra : cuerpo) {
            hash ^= letra;
            hash *= 1099511628211ULL;
        }
        std::ostringstream nombre;
        nombre << std::hex << hash;
        const std::filesystem::path cache = std::filesystem::temp_directory_path() / "nooki_cache";
        std::error_code error_cache;
        std::filesystem::create_directories(cache, error_cache);
        const std::filesystem::path fuente_runtime = cache / ("runtime_" + nombre.str() + ".c");
        objeto_runtime = cache / ("runtime_" + nombre.str() + ".o");
        if (!std::filesystem::exists(objeto_runtime)) {
            std::filesystem::path fuente_temporal = cache / ("runtime_" + nombre.str() + ".tmp.c");
            std::filesystem::path objeto_temporal = cache / ("runtime_" + nombre.str() + ".tmp.o");
            {
                std::ofstream archivo_runtime(fuente_temporal, std::ios::binary | std::ios::trunc);
                archivo_runtime << cuerpo;
            }
            // `-flto` para que el compilador pueda inlinear entre el programa y
            // la biblioteca: sin eso, el preludio aparte cuesta un 50 % de ejecución.
            const std::string compilar_runtime =
                entrecomillar_si_hace_falta(compilador) + " -O2 -flto -c -o " +
                entrecomillar_si_hace_falta(ruta_a_utf8(objeto_temporal.make_preferred())) + " " +
                entrecomillar_si_hace_falta(ruta_a_utf8(fuente_temporal.make_preferred()));
            if (ejecutar_comando(compilar_runtime) != 0) {
                emisor.error(diagnostico::codigos::FALLO_COMPILADOR_C, diagnostico::Span{})
                    .parametro("compilador", compilador)
                    .parametro("codigo", "1")
                    .nota("no se pudo compilar la biblioteca en " + ruta_a_utf8(fuente_temporal));
                return Resultado{1, resultado.c_generado, {}};
            }
            std::error_code error_renombrar;
            std::filesystem::rename(fuente_temporal, fuente_runtime, error_renombrar);
            std::filesystem::rename(objeto_temporal, objeto_runtime, error_renombrar);
        }
    }

    const std::filesystem::path salida_binario = ruta_de_salida(opciones);
    // El enlazador de MinGW no abre rutas con tildes: se enlaza en una ruta ASCII
    // y el binario se mueve después, que sí entiende Unicode.
    std::error_code error_mover;
    const bool necesita_mover =
        !ruta_es_ascii(salida_binario) && std::filesystem::path(salida_binario).has_parent_path();
    std::filesystem::path destino_enlace = salida_binario;
    if (necesita_mover) {
        destino_enlace = std::filesystem::temp_directory_path() /
                         ("nooki_salida_" + nombre_ascii(ruta_a_utf8(opciones.fuente.stem())) +
                          EXTENSION_BINARIO);
    }

    // La capa de tensores, igual: aparte y solo si se usa.
    std::filesystem::path ia_nativo;
    if (hace_falta_ia) {
        const std::string fuente_ia = std::string(CABECERAS_RUNTIME) +
                                      generador::cabecera_runtime() +
                                      std::string(ia::fuente_runtime_ia());
        ia_nativo = std::filesystem::temp_directory_path() /
                    ("nooki_ia_" + nombre_ascii(ruta_a_utf8(opciones.fuente.stem())) + ".c");
        std::ofstream archivo_ia(ia_nativo, std::ios::binary | std::ios::trunc);
        archivo_ia << fuente_ia;
    }

    // La capa de hilos, aparte y solo si se usa.
    std::filesystem::path hilos_nativo;
    if (hace_falta_hilos) {
        const std::string fuente_hilos =
            std::string(CABECERAS_RUNTIME) + std::string(hilos::fuente_runtime_hilos());
        hilos_nativo = std::filesystem::temp_directory_path() /
                       ("nooki_hilos_" + nombre_ascii(ruta_a_utf8(opciones.fuente.stem())) + ".c");
        std::ofstream archivo_hilos(hilos_nativo, std::ios::binary | std::ios::trunc);
        archivo_hilos << fuente_hilos;
    }

    // La capa de red, aparte y solo si se usa.
    std::filesystem::path red_nativo;
    if (hace_falta_red) {
        const std::string fuente_red =
            std::string(CABECERAS_RUNTIME) + std::string(red::fuente_runtime_red());
        red_nativo = std::filesystem::temp_directory_path() /
                     ("nooki_red_" + nombre_ascii(ruta_a_utf8(opciones.fuente.stem())) + ".c");
        std::ofstream archivo_red(red_nativo, std::ios::binary | std::ios::trunc);
        archivo_red << fuente_red;
    }

    // La capa de JSON, aparte y solo si se usa.
    std::filesystem::path json_nativo;
    if (hace_falta_json) {
        const std::string fuente_json =
            std::string(CABECERAS_RUNTIME) + std::string(json::fuente_runtime_json());
        json_nativo = std::filesystem::temp_directory_path() /
                      ("nooki_json_" + nombre_ascii(ruta_a_utf8(opciones.fuente.stem())) + ".c");
        std::ofstream archivo_json(json_nativo, std::ios::binary | std::ios::trunc);
        archivo_json << fuente_json;
    }

    // La capa de HTTP, aparte y solo si se usa.
    std::filesystem::path http_nativo;
    if (hace_falta_http) {
        const std::string fuente_http =
            std::string(CABECERAS_RUNTIME) + std::string(http::fuente_runtime_http());
        http_nativo = std::filesystem::temp_directory_path() /
                      ("nooki_http_" + nombre_ascii(ruta_a_utf8(opciones.fuente.stem())) + ".c");
        std::ofstream archivo_http(http_nativo, std::ios::binary | std::ios::trunc);
        archivo_http << fuente_http;
    }

    // La capa de ventanas se compila aparte, solo si el programa usa el módulo.
    std::filesystem::path ui_nativo;
    std::string fuente_ui;
    if (hace_falta_ui) {
        fuente_ui = std::string(CABECERAS_RUNTIME) + std::string(ui::fuente_runtime_ui());
        ui_nativo = std::filesystem::temp_directory_path() /
                    ("nooki_ui_" + nombre_ascii(ruta_a_utf8(opciones.fuente.stem())) + ".c");
        std::ofstream archivo_ui(ui_nativo, std::ios::binary | std::ios::trunc);
        archivo_ui << fuente_ui;
    }

    // La consola del sistema no entiende «/» como separador: se usa el nativo.
    std::filesystem::path binario_nativo = destino_enlace;
    std::filesystem::path intermedio_nativo = intermedio;
    std::string comando =
        entrecomillar_si_hace_falta(compilador) + " -O2 -flto -o " +
        entrecomillar_si_hace_falta(ruta_a_utf8(binario_nativo.make_preferred())) + " " +
        entrecomillar_si_hace_falta(ruta_a_utf8(intermedio_nativo.make_preferred()));
    if (!objeto_runtime.empty()) {
        comando += " " + entrecomillar_si_hace_falta(ruta_a_utf8(objeto_runtime.make_preferred()));
    }
    if (hace_falta_ia) {
        comando += " " + entrecomillar_si_hace_falta(ruta_a_utf8(ia_nativo.make_preferred()));
    }
    if (hace_falta_hilos) {
        comando += " " + entrecomillar_si_hace_falta(ruta_a_utf8(hilos_nativo.make_preferred()));
#ifndef _WIN32
        comando += " -lpthread";
#endif
    }
#ifdef _WIN32
    if (hace_falta_ia) {
        comando += " -lpthread";
    }
#else
    if (hace_falta_ia && !hace_falta_hilos) {
        comando += " -lpthread";
    }
#endif
    if (hace_falta_red) {
        comando += " " + entrecomillar_si_hace_falta(ruta_a_utf8(red_nativo.make_preferred()));
#if defined(_WIN32)
        comando += " -lws2_32";
#endif
    }
    if (hace_falta_json) {
        comando += " " + entrecomillar_si_hace_falta(ruta_a_utf8(json_nativo.make_preferred()));
    }
    if (hace_falta_http) {
        comando += " " + entrecomillar_si_hace_falta(ruta_a_utf8(http_nativo.make_preferred()));
#if defined(_WIN32)
        comando += " -lws2_32 -lsecur32 -lcrypt32";
#else
        // TLS de cliente: OpenSSL del sistema.
        comando += " -lssl -lcrypto";
#endif
    }
    for (const std::string& biblioteca : bibliotecas_externas) {
        comando += " -l" + biblioteca;
    }
    if (hace_falta_ui) {
        comando += " " + entrecomillar_si_hace_falta(ruta_a_utf8(ui_nativo.make_preferred()));
        // Las bibliotecas del sistema que necesita la capa de ventanas.
#if defined(_WIN32)
        comando += " -luser32 -lgdi32";
#else
        comando += " -lX11";
#endif
    }

    const int codigo = ejecutar_comando(comando);
    if (codigo != 0) {
        emisor.error(diagnostico::codigos::FALLO_COMPILADOR_C, diagnostico::Span{})
            .parametro("compilador", compilador)
            .parametro("codigo", std::to_string(codigo))
            .nota("C generado en " + ruta_a_utf8(intermedio));
        return Resultado{1, resultado.c_generado, {}};
    }

    // El binario se enlazó en una ruta ASCII si el destino tenía tildes: se mueve.
    if (necesita_mover) {
        std::filesystem::copy_file(destino_enlace, salida_binario,
                                   std::filesystem::copy_options::overwrite_existing, error_mover);
        if (error_mover) {
            emisor.error(diagnostico::codigos::FALLO_COMPILADOR_C, diagnostico::Span{})
                .parametro("compilador", compilador)
                .parametro("codigo", std::to_string(error_mover.value()))
                .nota("no se pudo mover el binario a «" + ruta_a_utf8(salida_binario) + "»");
            return Resultado{1, resultado.c_generado, {}};
        }
        std::error_code ignorado;
        std::filesystem::remove(destino_enlace, ignorado);
    }

    if (opciones.conservar_intermedios) {
        error << "nooki: C intermedio conservado en " << ruta_a_utf8(intermedio) << '\n';
    } else {
        std::error_code ignorado;
        std::filesystem::remove(intermedio, ignorado);
    }

    resultado.binario = salida_binario;
    return resultado;
}

}  // namespace nooki::conductor
