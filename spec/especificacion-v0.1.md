# Especificación del lenguaje NOOKI v1.74

| Campo | Valor |
|---|---|
| **Estado** | Borrador normativo — v0.1, ampliada en la v0.7 (§18), la v1.1 (§19), la v1.2 (§20) la v1.3 (§21) la v1.4 (§22), la v1.5 (§23), la v1.7 (§24), la v1.8 (§25), la v1.9 (§26), la v1.10 (§27), la v1.11 (§28), la v1.12 (§29), la v1.13 (§30), la v1.14 (§31), la v1.15 (§32), la v1.16 (§33), la v1.17 (§34), la v1.18 (§35), la v1.19 (§36), la v1.20 (§37), la v1.21 (§38), la v1.22 (§39), la v1.23 (§40), la v1.24 (§41), la v1.25 (§42), la v1.26 (§43), la v1.27 (§44), la v1.28 (§45), la v1.29 (§46), la v1.30 (§47), la v1.31 (§48), la v1.32 (§49), la v1.33 (§50), la v1.34 (§51), la v1.35 (§52), la v1.36 (§53), la v1.37 (§54), la v1.38 (§55), la v1.39 (§56), la v1.40 (§57), la v1.41 (§58), la v1.42 (§59), la v1.43 (§60), la v1.44 (§61), la v1.45 (§62), la v1.46 (§63), la v1.48 (§64, §65 y §66), la v1.49 (§67), la v1.50 (§68), la v1.51 (§69), la v1.52 (§70), la v1.53 (§71), la v1.54 (§72), la v1.55 (§73), la v1.56 (§74), la v1.57 (§75), la v1.58 (§76), la v1.59 (§77), la v1.60 (§78), la v1.61 (§79), la v1.62 (§80), la v1.63 (§81), la v1.64 (§82), la v1.65 (§83), la v1.66 (§84), la v1.67 (§85), la v1.68 (§86), la v1.69 (§87), la v1.70 (§88), la v1.71 (§89), la v1.72 (§90), la v1.73 (§91) y la v1.74 (§92) |
| **Fecha** | 2026-11-09 |
| **Extensión de archivo** | `.oki` |
| **Gramática** | [`gramatica.ebnf`](gramatica.ebnf) (normativa) |
| **Decisiones** | [`DECISIONES.md`](../DECISIONES.md) · [`docs/adr/`](../docs/adr/) |
| **Alcance** | Define el lenguaje que debe implementar un compilador que se declare "Nooki 0.1" |

> **Cómo leer este documento.** Las secciones marcadas **NORMATIVO** son obligatorias para cualquier implementación. Las marcadas **INFORMATIVO** explican el porqué y pueden omitirse sin afectar la conformidad.

---

## 1. Alcance y no-objetivos

**NORMATIVO.** La v0.1 define: léxico, sintaxis, sistema de tipos, semántica de propiedad y préstamos, OOP, modelo de errores, módulos, atributos y FFI con C.

**No forman parte de la v0.1:** `async`/`await`, macros procedurales, clases de C++ en FFI, herencia múltiple, `no_std` completo (llega en v0.5), GPU y UI (son paquetes).

---

## 2. Modelo léxico

### 2.1 Codificación — NORMATIVO

- El fuente es **UTF-8**. Un BOM al inicio se ignora.
- Saltos de línea aceptados: `\n`, `\r\n`, `\r`. El compilador los normaliza a `\n`.
- Líneas y columnas se cuentan en **puntos de código**, no en bytes.

### 2.2 Identificadores — NORMATIVO

```
identificador = letra , { letra | digito | "_" }
letra         = a..z | A..Z | á é í ó ú ü ñ | Á É Í Ó Ú Ü Ñ
```

- Se **normalizan a NFC** antes de compararse (ADR-008).
- Distinguen mayúsculas: `valor` ≠ `Valor`.
- No pueden comenzar con dígito ni `_` solo.
- `_` aislado es el patrón comodín, no un identificador.

### 2.3 Palabras reservadas — NORMATIVO

**Tipos (21):** `entero` `entero8` `entero16` `entero32` `entero64` `entero128` `natural` `natural8` `natural16` `natural32` `natural64` `natural128` `flotante` `flotante32` `booleano` `caracter` `texto` `vacio` `byte` `tamano` `tamano_signado`

**Literales (3):** `verdadero` `falso` `nulo`

**Visibilidad y modificadores (6):** `publico` `privado` `protegido` `interna` `estatico` `abstracta`

**Declaraciones (14):** `variable` `constante` `funcion` `clase` `estructura` `rasgo` `interfaz` `enumeracion` `tipo` `importar` `exportar` `implementar` `externo` `usar`

**OOP (11):** `hereda` `implementa` `nuevo` `este` `Este` `super` `constructor` `destructor` `propiedad` `obtener` `establecer`

**Control de flujo (15):** `si` `sinosi` `sino` `mientras` `para` `en` `paso` `hacer` `bucle` `romper` `continuar` `retornar` `coincide` `caso` `como`

**Memoria y enlace (3):** `inseguro` `mutable` `asm`

> **Total: 52 palabras clave + 21 tipos (73).** Ninguna lleva tilde. `función`, `tamaño` o `sí` producen error con sugerencia de la forma correcta (ADR-008).
>
> Ya no se reservan `modulo`, `donde`, `es`, `intentar`, `atrapar`, `finalmente`, `lanzar`, `asincrono`, `esperar`, `macro` ni `mixin` (§45) ni `union` (§46): son identificadores normales. Siguen reservadas, sin sintaxis en la implementación, `abstracta` (clases abstractas), `Este` (tipo propio) y `flotante32` (flotante de 32 bits), de la especificación.

### 2.4 Literales — NORMATIVO

| Tipo | Forma | Notas |
|---|---|---|
| Entero | `42`, `1_000_000`, `0xFF`, `0o755`, `0b1010` | Sin sufijos de tipo; el literal es polimórfico |
| Flotante | `3.14`, `1e-9`, `2.5e10` | Siempre `flotante64` si no hay contexto |
| Texto | `"hola"`, `"año"`, `"línea\n"` | UTF-8; tipo `&texto` |
| Texto multilínea | `"""..."""` | Conserva saltos de línea |
| Carácter | `'a'`, `'ñ'`, `'\n'`, `'\u{1F600}'` | Un escalar Unicode |
| Booleano | `verdadero`, `falso` | |
| Nulo | `nulo` | Solo válido como variante de `opcional<T>` |

**Interpolación de texto — NORMATIVO.** Dentro de un literal de texto, `{expresión}` se sustituye por su representación textual. `{{` y `}}` producen llaves literales.

```nooki
variable nombre = "Ana"
imprimir("Hola, {nombre}. Tienes {2 + 2} mensajes.")
```

**Desambiguación `caracter` / *lifetime*** (ADR-013): tras `'`, si el siguiente carácter es `\` o el escalar va seguido de `'`, es un carácter; si es un identificador, es un *lifetime*.

**Desambiguación de enteros:** si empieza por `0x`, `0o` o `0b`, se interpreta en esa base aunque el primer dígito sea `0`.

### 2.5 Terminación de sentencias — NORMATIVO

El **salto de línea termina la sentencia**. Además se acepta `;` como separador explícito (el formateador los elimina).

El salto de línea **no** la termina cuando:

1. la línea termina en un operador binario (`+ - * / && || = => ..`), en `,` o en `->`;
2. hay un delimitador `(` o `[` sin cerrar;
3. la línea termina dentro de un comentario de bloque abierto.

Dentro de `(` y `[` los saltos de línea se ignoran. Dentro de `{` de un bloque, separan sentencias. En literales de estructura, `coincide` y atributos, el separador es la coma.

### 2.6 Comentarios — NORMATIVO

```nooki
// línea
/* bloque, anidable /* anidado */ */
/// documentación del elemento siguiente
//! documentación del módulo
```

---

## 3. Estructura del programa y módulos — NORMATIVO

- Un archivo `.oki` es un módulo. Su ruta define su nombre: `red/tcp.oki` → `red.tcp`.
- No hay declaración `modulo`: el nombre del módulo lo da su ruta. La palabra `modulo` no se reserva (§45).
- Todo programa necesita **un** módulo con una función `principal`.
- Importación con rutas separadas por punto; llaves para varios símbolos:

```nooki
importar sistema.texto
importar matematicas.{seno, coseno, PI}
importar red.tcp como transporte
exportar funcion calcular() -> entero { retornar 42 }
```

- La visibilidad por defecto es `privado`. `interna` = visible en el módulo y sus hijos. `publico` = visible desde fuera.
- Un `importar` que no se usa es **advertencia**, no error.

---

## 4. Sistema de tipos — NORMATIVO

### 4.1 Primitivos

| Tipo | Ancho | Rango / valor |
|---|---|---|
| `entero` | 64 bits | −2⁶³ … 2⁶³−1 |
| `entero8/16/32/64/128` | 8…128 | con signo, complemento a dos |
| `natural` | 64 bits | 0 … 2⁶⁴−1 |
| `natural8/16/32/64/128` | 8…128 | sin signo |
| `byte` | 8 | alias de `natural8` |
| `flotante` | 64 | IEEE-754 binario64 |
| `flotante32` | 32 | IEEE-754 binario32 |
| `booleano` | 1 byte lógico | `verdadero` / `falso` |
| `caracter` | 32 | escalar Unicode válido (excluye subrogados) |
| `texto` | — | secuencia UTF-8 con propiedad, en montículo |
| `vacio` | 0 | ausencia de valor |
| `tamano` | puntero | entero sin signo del tamaño de un puntero |
| `tamano_signado` | puntero | entero con signo del tamaño de un puntero |

`texto` y `vector<T>` viven en el montículo. Una **referencia a texto** es `&texto`; el literal `"hola"` es un `&texto` estático.

### 4.2 Tipos compuestos

| Forma | Ejemplo |
|---|---|
| Tupla | `(entero, texto, booleano)` |
| Arreglo de tamaño fijo | `arreglo<entero, 10>` |
| Vector dinámico | `vector<texto>` |
| Mapa | `mapa<texto, entero>` |
| Conjunto | `conjunto<texto>` |
| Opcional | `opcional<entero>` o `entero?` |
| Resultado | `resultado<texto, error_io>` |
| Referencia | `&texto`, `&mutable texto` |
| Puntero crudo | `*texto`, `*mutable texto` (solo en `inseguro`) |
| Función | `funcion(entero, entero) -> entero` |
| Cierre | `funcion(entero) -> entero` (mismo tipo) |

### 4.3 Opcional y Resultado

```nooki
variable a: opcional<entero> = algo(5)
variable b: entero? = nulo
variable c: resultado<texto, error_io> = ok("datos")
variable d = error(error_io.crear("no existe"))
```

- `opcional<T>` tiene las variantes `algo(T)` y `nulo`.
- `resultado<T, E>` tiene las variantes `ok(T)` y `error(E)`.
- El operador `?` **solo** se aplica a `resultado`.
- `nulo` no es un tipo: es una variante y un patrón.

### 4.4 Genéricos — NORMATIVO

```nooki
funcion maximo<T: comparable>(a: T, b: T) -> T
clase Caja<T> { privado valor: T }
funcion procesar<T, U>(x: T) -> U
```

- Los argumentos de tipo se **infieren siempre** en expresiones (sin *turbofish*, ADR-013).
- La monomorfización es la estrategia de la v0.1: cada instanciación genera código.
- Las restricciones con `donde` no forman parte de la v0.1: `donde` no se reserva (§45).

### 4.5 Inferencia y conversiones

- Se infiere el tipo de variables locales, retornos y cierres.
- `expr como tipo` es una conversión **explícita y truncante** (puede perder información; el compilador lo advierte si es evidente).
- `convertir<entero>(x)` devuelve `resultado<entero, error_conversion>` y es la forma segura.
- **No hay conversiones implícitas** entre tipos numéricos, ni de `texto` a número. Nunca.

### 4.6 Restricción de la v0.1

No se permite **doble referencia** (`&&T`, `&mutable &mutable T`): el lexer produce `&&` como operador lógico. Se resuelve con un alias de tipo.

---

## 5. Declaraciones — NORMATIVO

```nooki
variable contador = 0
variable edades: vector<entero> = []
constante MAXIMO: entero = 1000
variable (x, y) = obtener_coordenadas()      // desestructuración

tipo identificador = natural64
tipo par<T> = (T, T)
```

- `variable` es mutable; `constante` es inmutable y se verifica en compilación.
- Sin tipo explícito se infiere; si no se puede, es error.
- Las constantes de módulo deben ser **evaluables en compilación**.

---

## 6. Sentencias — NORMATIVO

```nooki
si (edad >= 18) { imprimir("mayor") }
sinosi (edad >= 13) { imprimir("adolescente") }
sino { imprimir("menor") }

mientras (activo) { actualizar() }

para (i en 0..10) { imprimir(i) }            // 0..9
para (i en 0..=10) { imprimir(i) }           // 0..10
para (i en 0..100 paso 5) { imprimir(i) }
para (elemento en coleccion) { imprimir(elemento) }

hacer { intentar_una_vez() } mientras (quedan)

bucle { si (listo) { romper } }

coincide (valor) {
    caso 1 => imprimir("uno")
    caso 2 | 3 => imprimir("dos o tres")
    caso n si n > 10 => imprimir("grande: {n}")
    caso _ => imprimir("otro")
}
```

- `si` es también **expresión**, siempre con bloques: el valor de la rama es el valor de su bloque.
  `variable estado = si (activo) { "activo" } sino { "inactivo" }`
- **La condición de `si`, `mientras` y `hacer` debe ser de tipo `booleano`.** Un entero no vale como condición: `si (1)` es error `NOK4005`. Es la diferencia entre un lenguaje en el que `si (x = 1)` compila y uno en el que no.
- `romper` y `continuar` afectan al bucle más interno.
- Un bloque `{ ... }` como última expresión de una función produce su valor de retorno.

---

## 7. Expresiones — NORMATIVO

### 7.1 Precedencia (de mayor a menor)

| Nivel | Operadores | Asociatividad |
|---|---|---|
| 0 | `()` `.` `?.` `[]` `?` (postfijos) | izquierda |
| 1 | `!` `-` `+` `*` `&` `&mutable` `nuevo` `\|…\|` (prefijos) | derecha |
| 1.5 | `como` | izquierda |
| 2 | `**` | **derecha** |
| 3 | `*` `/` `%` | izquierda |
| 4 | `+` `-` | izquierda |
| 5 | `..` `..=` | no asociativo |
| 6 | `<<` `>>` | izquierda |
| 7 | `&` (bit a bit) | izquierda |
| 8 | `^` | izquierda |
| 9 | `\|` (bit a bit) | izquierda |
| 10 | `==` `!=` `<` `>` `<=` `>=` | no asociativo |
| 11 | `&&` | izquierda, cortocircuito |
| 12 | `\|\|` | izquierda, cortocircuito |
| 13 | `??` | derecha |
| 14 | `=` `+=` `-=` `*=` `/=` `%=` `&=` `\|=` `^=` `<<=` `>>=` | derecha |

> `&&` y `||` tienen **cortocircuito obligatorio**: el operando derecho solo se evalúa si hace falta (ADR-013). `??` evalúa el derecho solo si el izquierdo es `nulo` o `error`.

**Dos decisiones de esta tabla que conviene tener presentes:**

1. **Los operadores de bits se unen más fuerte que las comparaciones.** `a & b == c` significa `(a & b) == c`, al contrario que en C (donde significa `a & (b == c)`). Es la misma elección que hace Python: el orden de C es una fuente clásica de errores y casi nadie escribe `a & (b == c)` queriendo.
2. **Los prefijos se unen más fuerte que `**`.** `-2 ** 2` significa `(-2) ** 2`, no `-(2 ** 2)` como en Python o Ruby. Está registrado como asunto **A-08** para revisar antes de la v1.0: es la clase de detalle que conviene decidir con usuarios reales delante.
3. **Los rangos no son asociativos:** `a..b..c` es un **error** (NOK2005), no una cadena implícita.

### 7.2 Operadores especiales

| Operador | Semántica |
|---|---|
| `?` (postfijo) | Propaga el error de un `resultado` (ADR-004) |
| `?.` | Si el izquierdo es `nulo`, el resultado es `nulo`; si no, accede al miembro |
| `??` | Valor por defecto si el izquierdo es `nulo` |
| `como` | Conversión explícita truncante |

> La comprobación de tipo en tiempo de ejecución no forma parte de la v0.1: el despacho se hace con `coincide` sobre variantes y con `@virtual`. La palabra `es` no está reservada (§45).

> **v0.1:** las comparaciones (`==`, `!=`, `<`, `>`, `<=`, `>=`) solo se admiten entre valores de tipo `entero`. Comparar textos exige el tipo `texto` completo (longitud y contenido), que llega con la librería estándar.

### 7.3 Cierres

```nooki
variable doble = |x| x * 2
variable sumar = |a: entero, b: entero| -> entero { a + b }
```

Un cierre captura por referencia cuando es posible y por movimiento cuando el valor se usa después de la vida del cierre. `|` y `||` se distinguen del operador lógico por la posición (prefijo vs infijo).

### 7.4 Construcción de valores

```nooki
variable p = punto { x: 1.0, y: 2.0 }        // estructura por valor
variable c = nuevo circulo(5.0, "rojo")      // clase por referencia
variable f = figura.circulo { radio: 5.0 }   // variante de enumeración
variable q = punto { x: 3.0, ..p }           // actualización funcional
```

**Restricción:** un literal de estructura o variante no puede aparecer directamente en la condición de `si`, `mientras` o `para` sin paréntesis (la `{` se confundiría con el bloque).

---

## 8. Patrones — NORMATIVO

Admitidos: `_`, literales, `nulo`, enlaces, tuplas, `ruta { campo }`, `ruta(variante)`, alternancia `|`, guardas `si`, y referencias `&patrón`.

`coincide` debe ser **exhaustivo**: el compilador exige cubrir todos los casos o un `_`. Un `coincide` sin `_` que no sea exhaustivo es **error de compilación**, no advertencia.

---

## 9. Programación orientada a objetos — NORMATIVO

### 9.1 Clases

```nooki
clase animal {
    protegido nombre: texto
    privado edad: entero

    constructor(nombre: texto, edad: entero) {
        este.nombre = nombre
        este.edad = edad
    }

    constructor.desde_texto(linea: texto) { /* constructor alternativo */ }

    @virtual
    publico funcion hablar() -> texto { retornar "..." }

    publico estatico funcion crear_anonimo() -> animal { retornar nuevo animal("anónimo", 0) }

    destructor() { imprimir("adiós {este.nombre}") }
}
```

### 9.2 Herencia y virtualidad (ADR-009)

```nooki
clase perro hereda animal implementa comparable<perro> {
    privado raza: texto

    constructor(nombre: texto, edad: entero, raza: texto) {
        super(nombre, edad)
        este.raza = raza
    }

    @sobrescribir
    publico funcion hablar() -> texto { retornar "¡Guau!" }
}
```

- Un método solo se sobrescribe si el padre lo declara `@virtual`.
- `@sobrescribir` es **obligatorio**; si falta o sobra, es error.
- `@final` impide sobrescribir; `@sellada` impide heredar.
- Una clase con métodos `abstracta` debe declararse `abstracta` y no se puede instanciar.
- Solo hay **herencia simple**.

### 9.3 Propiedades

```nooki
publico propiedad nombre_completo: texto {
    obtener { retornar "{este.nombre} {este.apellido}" }
}
publico propiedad activo: booleano {
    obtener { retornar este.edad > 0 }
    establecer(valor) { este.edad = si (valor) 1 sino 0 }
}
```

### 9.4 Rasgos e interfaces (ADR-013: sinónimos)

```nooki
rasgo serializable {
    funcion a_json() -> texto
    funcion desde_json(entrada: texto) -> resultado<Este, error_parseo>
    funcion imprimir() { imprimir(este.a_json()) }     // método por defecto
}

interfaz comparable<T> {
    funcion comparar_con(otro: &T) -> entero
    funcion es_mayor_que(otro: &T) -> booleano { retornar este.comparar_con(otro) > 0 }
}

implementar serializable para perro {
    funcion a_json() -> texto { retornar "{\"raza\": \"{este.raza}\"}" }
    funcion desde_json(entrada: texto) -> resultado<Este, error_parseo> { /* ... */ }
}
```

- La implementación debe cubrir **todos** los métodos sin cuerpo del rasgo.
- Regla de coherencia: solo se puede implementar un rasgo para un tipo si el rasgo **o** el tipo son del módulo actual (regla de huérfanos).

### 9.5 Sobrecarga de operadores

Se hace implementando rasgos de `core.operadores`:

| Rasgo | Operador | Método |
|---|---|---|
| `suma` | `+` | `sumar(otro: &Este) -> Este` |
| `resta` | `-` | `restar(otro: &Este) -> Este` |
| `multiplicacion` | `*` | `multiplicar(otro: &Este) -> Este` |
| `division` | `/` | `dividir(otro: &Este) -> Este` |
| `potencia` | `**` | `potenciar(otro: &Este) -> Este` |
| `negacion` | `-` (unario) | `negar() -> Este` |
| `igualdad` | `==`, `!=` | `es_igual(otro: &Este) -> booleano` |
| `orden` | `<` `>` `<=` `>=` | `comparar_con(otro: &Este) -> entero` |
| `indice<K>` | `[i]` | `indice(i: K) -> &Este` |
| `indice_mutable<K>` | `[i] = v` | `indice_mutable(i: K) -> &mutable Este` |

---

## 10. Memoria — NORMATIVO

### 10.1 Propiedad

1. Todo valor tiene **un único propietario**.
2. Asignar una `estructura` copiable **copia**; asignar una `clase` o un tipo no copiable **mueve** y deja el origen inutilizable.
3. Al salir del ámbito, el propietario libera el valor (`destructor` si existe).
4. `.clonar()` produce una copia profunda explícita.

### 10.2 Préstamos

1. Se permite **cualquier número** de `&T` simultáneos.
2. Se permite **un solo** `&mutable T` a la vez, y **ningún** `&T` concurrente con él.
3. Una referencia nunca sobrevive a su propietario.

```nooki
variable saludo = "hola"
variable r1: &texto = &saludo
variable r2: &texto = &saludo        // correcto
variable r3: &mutable texto = &mutable saludo   // correcto solo si r1 y r2 ya no se usan
```

### 10.3 Tiempos de vida

Se infieren. Reglas de elisión:

1. Cada parámetro de referencia sin anotar recibe un *lifetime* propio.
2. Si hay **un** *lifetime* de entrada, la salida usa ese.
3. Si el método tiene receptor `este`, la salida usa el *lifetime* de `este`.

Anotación explícita cuando sea necesario:

```nooki
funcion el_mas_largo<'v>(a: &'v texto, b: &'v texto) -> &'v texto
```

### 10.4 Memoria insegura

`inseguro { }` habilita punteros crudos, `asm!`, FFI y manipulación directa. No se hereda a bloques anidados de forma implícita.

```nooki
inseguro {
    variable registro: *mutable natural32 = 0xFF00_0000 como *mutable natural32
    *registro = 1
}
```

---

## 11. Errores y pánico — NORMATIVO

Ver ADR-004.

```nooki
funcion leer_config(ruta: texto) -> resultado<config, error_io> {
    variable archivo = abrir(ruta)?
    variable datos = archivo.leer_todo()?
    retornar ok(analizar(datos))
}
```

- `?` exige que el error del llamador sea el mismo tipo o implemente `desde_error<F>`.
- Los pánicos se provocan con `pánico("mensaje")` y se usan para estados irrecuperables. Las palabras
  `intentar`, `atrapar`, `finalmente` y `lanzar` no se reservan (§45).
- Un pánico **no** cruza una frontera `externo "C"`: el proceso aborta con mensaje.

### 11.1 Códigos de diagnóstico — NORMATIVO

Todo diagnóstico del compilador lleva un código estable con el formato `NOKnnnn`, que **no cambia
nunca** entre versiones (los mensajes sí pueden mejorar). El rango indica la fase que lo emite:

| Rango | Fase | Ejemplo |
|---|---|---|
| `NOK0xxx` | Uso del compilador, opciones, archivos | `NOK0001`: no se encuentra el archivo |
| `NOK1xxx` | Léxico | `NOK1001`: palabra reservada escrita con tilde |
| `NOK2xxx` | Sintáctico | `NOK2001`: falta cerrar un paréntesis |
| `NOK3xxx` | Semántico (nombres, módulos, visibilidad) | `NOK3001`: identificador no declarado |
| `NOK4xxx` | Tipos y genéricos | `NOK4001`: tipos incompatibles |
| `NOK5xxx` | Propiedad, préstamos y tiempos de vida | `NOK5001`: uso después de mover |
| `NOK6xxx` | Generación de código y enlazado | `NOK6001`: símbolo no encontrado |
| `NOK7xxx` | FFI y ABI | `NOK7001`: tipo sin `@repr(C)` en la frontera |
| `NOK8xxx` | Advertencias (no impiden compilar) | sin códigos por ahora |
| `NOK9xxx` | Error interno del compilador | `NOK9001`: invariante roto |

Formato de salida en texto:

```
error[NOK5001]: no se puede usar «datos» después de moverla
  --> principal.oki:12:9
   |
12 |     imprimir(datos)
   |               ^^^^^ el valor se movió en la línea 10
   |
   = ayuda: usa «datos.clonar()» o pasa una referencia «&datos»
```

El compilador debe ofrecer además `--diagnosticos=json` con los mismos campos (código, gravedad,
archivo, línea, columna, longitud, mensaje, notas y sugerencias) para las herramientas.

---

## 12. Atributos — NORMATIVO

| Atributo | Aplica a | Efecto |
|---|---|---|
| `@virtual` | método | Permite sobrescritura |
| `@sobrescribir` | método | Obligatorio al sobrescribir |
| `@final` | método | Prohíbe sobrescritura |
| `@sellada` | clase | Prohíbe herencia |
| `@estatico` | función/método | Alternativa a la palabra `estatico` |
| `@repr(C)` | estructura/clase | Layout compatible con C |
| `@derivar(...)` | estructura/clase/enumeración | Genera `igualdad`, `orden`, `clonar`, `depurar`, `serializar` |
| `@prueba` | función | Marca una prueba |
| `@rendimiento` | función | Marca un benchmark |
| `@si(condición)` | cualquier elemento | Compilación condicional (`plataforma = "windows"`, `arquitectura = "arm64"`) |
| `@exportar("nombre")` | función | Exporta con nombre C |
| `@envolver` | función/bloque | Desactiva comprobación de desbordamiento |
| `@rapido` | función | Relaja IEEE-754 (rompe reproducibilidad) |
| `@deprecado("mensaje")` | cualquier elemento | Aviso al usarse |
| `@permitir(...)` / `@avisar(...)` | módulo/función | Control de diagnósticos |
| `@inmutable_sugerido` | variable | Fuerza el aviso de "podría ser constante" |
| `@desnudo` | función | Sin prólogo ni epílogo (manejadores de interrupción, arranque) |
| `@insegura` | función | Toda la función es un bloque `inseguro` (auditada por el linter) |

Un atributo desconocido es **error**, con sugerencia del más parecido.

---

## 13. FFI con C — NORMATIVO

```nooki
externo "C" {
    funcion printf(formato: *caracter, ...) -> entero
    funcion malloc(tamano: tamano) -> *mutable vacio
    funcion free(ptr: *mutable vacio)
}

@repr(C)
estructura punto_c { x: flotante64, y: flotante64 }

@exportar("nooki_sumar")
funcion sumar_c(a: entero32, b: entero32) -> entero32 { retornar a + b }
```

- Sin `@repr(C)`, el *layout* es opaco y el tipo no puede cruzar la frontera (error de compilación).
- Una función `externo "C"` **no toma propiedad** de sus argumentos.
- Solo se admiten variádicas en declaraciones externas.

---

## 14. Ejecución — NORMATIVO

- Punto de entrada: `funcion principal() -> vacio` **o** `funcion principal(argumentos: vector<texto>) -> entero`.
- En el segundo caso, el valor devuelto es el código de salida del proceso.
- `imprimir`, `leer_linea` y `pánico` están en el preludio (no requieren `importar`).

---

## 15. Conformidad — NORMATIVO

Un compilador puede declararse **"Nooki 0.1"** solo si:

- [ ] Acepta la gramática completa de `gramatica.ebnf` sin extensiones.
- [ ] Rechaza con error todo programa que esta especificación prohíbe.
- [ ] Pasa el 100 % de la suite de conformidad (`pruebas/conformidad/`).
- [ ] Emite diagnósticos con código, ubicación y sugerencia, en español.
- [ ] Compila a código nativo para al menos x86_64 (Windows, Linux, macOS).
- [ ] Implementa las comprobaciones de desbordamiento (ADR-003).
- [ ] Implementa el verificador de préstamos (ADR-001, §10).
- [ ] No permite cruzar un pánico por la frontera FFI.

---

## 16. Glosario español → inglés (para implementadores)

| Nooki | Inglés | Nooki | Inglés |
|---|---|---|---|
| `clase` | class | `rasgo` / `interfaz` | trait |
| `estructura` | struct | `implementar` | impl |
| `enumeracion` | enum | `variable` / `constante` | let / const |
| `prestamo` | borrow | `&mutable` | `&mut` |
| `tiempo de vida` | lifetime | `inseguro` | unsafe |
| `coincide` | match | `caso` | arm |
| `desbordamiento` | overflow | `envolver` | wrapping |
| `pánico` | panic | `resultado` / `opcional` | Result / Option |

---

## 17. Restricciones conocidas de la v0.1 (declaradas, no olvidadas)
1. Sin `async`/`await` (ADR-005).
2. Sin doble referencia (`&&T`).
3. Sin etiquetas de bucle (`romper` solo al bucle más interno).
4. Sin argumentos de tipo explícitos en llamadas (ADR-013).
5. Sin literales de estructura en condiciones sin paréntesis.
6. Sin herencia múltiple ni *mixins*.
7. Sin clases de C++ en FFI (solo `extern "C"`).
8. Sin macros de usuario (llegan en v0.7).
9. Sin `no_std` (llega en v0.5).


---

## 18. Ampliación de la v0.2 — NORMATIVO

Todo lo anterior sigue vigente. Esta sección añade lo que el compilador implementa desde el Sprint 17.

### 18.1 Estructuras, clases y métodos

```aura
estructura punto {
    publico x: entero
    publico y: entero

    publico funcion suma(otro: punto) -> entero {
        retornar este.x + este.y + otro.x + otro.y
    }
}
```

- `estructura` y `clase` comparten representación **por valor** en la v0.1/v0.2 (ADR-015). La semántica de referencia de `clase` llega con el modelo de memoria.
- Los campos se declaran `nombre: tipo`; la visibilidad por defecto es `privado`.
- Dentro de un método, `este` designa el objeto actual. Los métodos se traducen a funciones con el objeto como primer parámetro.
- Construcción con campos nombrados: `punto { x: 1, y: 2 }`. Todos los campos son obligatorios.

### 18.2 Enumeraciones y `coincide`

```aura
enumeracion color { rojo, verde, azul }

coincide (c) {
    caso color.rojo => imprimir("rojo")
    caso 1           => imprimir("uno")
    caso _           => imprimir("otro")
}
```

- Los patrones admiten literales enteros y booleanos, variantes de enumeración y el comodín `_`.
- **El comodín es obligatorio**; sin él, el `coincide` es error `NOK4006`.
- El valor examinado se evalúa **una sola vez**.

### 18.3 `Caja<T>`: propiedad y movimiento

```aura
variable c = Caja.nuevo(41)
*c = *c + 1
variable d = c      // movimiento: «c» deja de ser válida
imprimir(*d)        // 42
```

- `Caja<T>` es un valor en el montículo con **un único dueño** (ADR-016).
- Asignar una caja **transfiere** la propiedad. Usar el origen después de moverlo es error `NOK5001`.
- El dueño **libera** al salir del ámbito y antes de cada `retornar`.
- En la v0.2 solo existe `Caja<entero>`; los genéricos llegan con el sistema de tipos completo.

### 18.4 Préstamos

```aura
funcion sumar_a(p: &mutable Caja<entero>, cuanto: entero) -> vacio {
    *p = *p + cuanto
}

funcion leer(p: &Caja<entero>) -> entero {
    retornar *p
}
```

- `&caja` presta **sin mover**: la variable sigue siendo válida y se libera donde siempre.
- **El préstamo vive durante la expresión que lo crea.** Guardarlo en una variable es error `NOK5002` (ADR-017).
- `&mutable` permite escribir a través del préstamo; a través de un préstamo `&` es error `NOK4009`.
- **Exclusividad**: en una misma llamada no se puede pasar `&mutable` y otro préstamo de la misma variable (`NOK5003`).
- Se presta una variable de cualquier tipo (`entero`, `flotante`, `booleano`, `texto`, estructuras, clases, colecciones y cajas); lo que no es un sitio (una expresión calculada) da `NOK4008`.

### 18.5 Códigos nuevos

| Código | Significado |
|---|---|
| `NOK3003` | Tipo inexistente |
| `NOK3004` | Campo inexistente en una construcción |
| `NOK3005` | Campo que falta en una construcción |
| `NOK3006` | Miembro inexistente |
| `NOK3007` | Variante inexistente |
| `NOK4002` | Argumento con tipo incorrecto |
| `NOK4003` | Aridad incorrecta |
| `NOK4004` | Retorno incompatible |
| `NOK4005` | Condición no booleana |
| `NOK4006` | `coincide` sin comodín |
| `NOK4007` | Desreferencia inválida |
| `NOK4008` | No se puede prestar eso (una expresión o un préstamo) |
| `NOK4009` | Escritura a través de un préstamo inmutable |
| `NOK5001` | Uso después de mover |
| `NOK5002` | Préstamo guardado en una variable |
| `NOK5003` | Préstamo mutable y compartido en la misma llamada |


### 18.6 Texto

```aura
variable saludo = "Hola, " + nombre + "!"
imprimir(saludo)
imprimir(saludo.largo())

si (saludo == "Hola, Nooki!") {
    imprimir("igual")
}
```

- `texto` lleva su longitud; `largo()` es constante.
- `+` concatena dos textos; comparar con `==`, `!=`, `<`, `>`, `<=`, `>=` es **por contenido**, no por dirección.
- Los literales no se liberan; las concatenaciones sí. La marca `propio` del runtime (ADR-018) distingue ambos casos.
- Asignar un texto lo **mueve**; usar el origen después es `NOK5001`.
- Mezclar `texto` con `entero` en una operación es `NOK4001`.
- `largo()` cuenta **bytes**, no caracteres.


### 18.7 Genéricos

```aura
funcion identidad<T>(valor: T) -> T {
    retornar valor
}

imprimir(identidad<entero>(42))        // 42
imprimir(identidad<texto>("Nooki"))    // Nooki
```

- Una función puede declarar parámetros de tipo: `funcion nombre<T, U>(...)`.
- **Los argumentos de tipo son explícitos** en cada llamada: `f<entero>(x)`. No hay inferencia
  todavía.
- Cada combinación de tipos produce una función distinta en el binario (instanciación), sin
  despacho en ejecución.
- `T` se puede usar en parámetros, en el tipo de retorno y en declaraciones dentro del cuerpo.


### 18.8 Colecciones

```aura
variable numeros = Vector<entero>.nuevo()
numeros.agregar(3)
numeros.agregar(7)
imprimir(numeros.largo())        // 2
imprimir(numeros.obtener(0))     // 3

para (n en numeros) {
    imprimir(n)
}
```

- `Vector<T>` es una colección dinámica cuyo **dueño es la variable**.
- `agregar`, `obtener` y `largo`. `obtener` comprueba el índice y devuelve el valor cero fuera de rango.
- **`agregar` transfiere la propiedad del elemento**: usar el origen después es `NOK5001`.
- `obtener` devuelve una **vista**: no libera ni duplica el elemento.
- `para (n en coleccion)` recorre por índice con una variable interna que no se expone.
- Pasar una colección a una función se hace con `&Vector<T>` (préstamo); pasarla por valor la mueve.

### 18.9 `Mapa<texto, entero>`

```aura
variable edades = Mapa<texto, entero>.nuevo()
edades.insertar("Ana", 30)
imprimir(edades.obtener("Ana"))    // 30
imprimir(edades.contiene("Eva"))   // 0 (falso)
imprimir(edades.largo())           // 1
```

- `insertar`, `obtener`, `contiene` y `largo`.
- **`insertar` transfiere la propiedad de la clave**; reemplazar un valor existente conserva la clave guardada y libera la nueva.
- `obtener` devuelve `0` si la clave no está; use `contiene` para distinguir el cero de la ausencia.

### 18.10 Módulos

```aura
// matematicas.oki
publico funcion cuadrado(n: entero) -> entero {
    retornar n * n
}

// principal.oki
usar matematicas

imprimir(matematicas.cuadrado(7))
```

- `usar modulo` carga `modulo.oki` desde el **directorio del archivo que lo importa**.
- Los módulos pueden importar otros módulos; el orden no importa y los ciclos se cargan una sola vez.
- **Solo lo marcado `publico` es accesible** desde otro módulo (`NOK3009` si no). Lo que no lleva
  visibilidad es privado.
- Un módulo que no existe es `NOK3008`, con la ruta buscada.
- Las funciones de un módulo viven en su espacio de nombres. **Los tipos y enumeraciones todavía no**:
  comparten un espacio global.

### 18.11 Propiedad en las llamadas

```aura
funcion consumir(t: texto) -> entero {
    retornar t.largo()
}

variable a = "uno" + "!"
variable n = consumir(a)   // 'a' se mueve
imprimir(a)                // NOK5001
```

- Pasar un valor con dueño (`Caja`, `texto`, `Vector`, `Mapa`) a un parámetro que **no es préstamo**
  lo mueve.
- Prestar con `&` o `&mutable` **no** mueve: la variable sigue siendo válida.
- Esta regla es única para todos los tipos con dueño (ADR-020).

### 18.12 Códigos nuevos de la v0.3

| Código | Significado |
|---|---|
| `NOK3008` | Módulo no encontrado |
| `NOK3009` | Símbolo privado de un módulo |


### 18.13 Entrada estándar

```aura
imprimir("¿Cómo te llamas?")
variable nombre = leer_linea()
imprimir("Hola, " + nombre)

variable n = leer_entero()
imprimir(n * 2)
```

- `leer_linea() -> texto` lee una línea **sin el salto** y devuelve un texto con dueño.
- `leer_entero() -> entero` lee una línea y la interpreta como entero con signo; si no contiene
  dígitos, devuelve `0`.
- Al final de la entrada, `leer_linea` devuelve un texto vacío y `leer_entero` devuelve `0`: un
  programa nunca se queda bloqueado ni recibe valores indefinidos.
- Ambas son **integrales del lenguaje**: no se declaran ni se importan.


### 18.14 Tipos de un módulo

```aura
// figuras.oki
publico estructura punto {
    publico x: entero
    publico y: entero
}

publico funcion crear(x: entero, y: entero) -> punto {
    variable p = punto { x: x, y: y }
    retornar p
}
```

```aura
usar figuras

variable a: figuras.punto = figuras.crear(1, 2)
```

- Un tipo exportado se nombra desde fuera como `modulo.tipo`.
- Dentro de su módulo se sigue usando el nombre corto.
- Dos módulos pueden declarar un tipo con el mismo nombre: no chocan.
- `publico` en `estructura`, `clase` o `enumeracion` los hace visibles; sin ella son privados.
- `punto` y `figuras.punto` designan la misma estructura: el compilador compara por definición.


### 18.15 Clases por referencia

```aura
clase contador {
    publico valor: entero

    publico funcion incrementar() -> vacio {
        este.valor = este.valor + 1
    }
}

variable c = nuevo contador { valor: 10 }
c.incrementar()
imprimir(c.valor)     // 11
```

- Una `clase` se crea con `nuevo Tipo { ... }` y vive en el montículo.
- La variable es **dueña** de la referencia: se libera al salir del ámbito.
- Asignarla **mueve**; usar el origen después es `NOK5001`. Prestar con `&` no mueve.
- `estructura` sigue siendo **por valor**: se copia al asignar y no tiene identidad.
- La diferencia es observable: dos variables de estructura con los mismos campos son iguales; dos
  referencias a la misma clase son el mismo objeto.


### 18.16 Herencia y polimorfismo

```aura
clase figura {
    publico nombre: texto
    publico funcion area() -> entero { retornar 0 }
}

clase cuadrado hereda figura {
    publico lado: entero
    publico funcion area() -> entero { retornar este.lado * este.lado }
}

variable c = nuevo cuadrado { nombre: "c", lado: 4 }
imprimir(c.area())    // 16
```

- `clase derivada hereda base` establece una jerarquía simple (una sola base).
- La derivada **hereda los campos y los métodos** de la base; los campos heredados se nombran igual
  en la construcción.
- **Un método es virtual si lo declara la raíz de la jerarquía.** Se despacha por tabla, así que una
  derivada que lo redefine responde con su versión.
- Si la derivada no lo redefine, hereda la implementación de la base.
- Los métodos propios de una derivada que no existen en la base no son virtuales.


### 18.17 `super` y variables de tipo base

```aura
clase cuadrado hereda figura {
    publico funcion describe() -> texto {
        retornar super.describe() + " cuadrada"
    }
}

variable f: figura = nuevo cuadrado { nombre: "c", lado: 4 }
imprimir(f.area())     // despacha a la implementación de cuadrado
```

- `super.metodo(args)` llama a la implementación de la clase base **sin despacho**.
- Un puntero a una clase derivada se puede guardar en una variable de tipo base; la conversión es
  automática y segura porque la base ocupa el principio de la estructura.
- Las llamadas a métodos virtuales a través de la variable base **despachan** a la clase concreta.


### 18.18 Errores como valores

```aura
usar resultado

funcion dividir(a: entero, b: entero) -> resultado {
    si (b == 0) {
        retornar Error("no se puede dividir por cero")
    }
    retornar Ok(a / b)
}

funcion repartir(a: entero, divisor: entero) -> resultado {
    variable cociente = dividir(a, divisor)?
    retornar Ok(cociente + 1)
}
```

- **No hay excepciones.** Un fallo es un valor de una enumeración.
- `resultado` es un **módulo de la biblioteca** escrito en Nooki: `Ok(valor: entero)` y
  `Error(mensaje: texto)`.
- **`?` propaga**: si la variante no es la primera, la función devuelve ese mismo valor; si lo es, la
  expresión vale el contenido de su campo.
- `?` exige que la función devuelva una enumeración **con forma de resultado**: al menos dos
  variantes y la primera con un único campo (`NOK4011`).
- El tratamiento explícito es con `coincide`, ligando el contenido en cada rama.


### 18.19 Operaciones de texto

```aura
variable linea = "nombre:Ana"
variable corte = linea.buscar(":")          // 6
variable clave = linea.subtexto(0, corte)   // "nombre"
variable valor = linea.subtexto(corte + 1, 100)  // "Ana"
```

| Llamada | Devuelve |
|---|---|
| `t.largo()` | bytes del texto |
| `t.buscar(otro)` | posición de la primera aparición, o `-1` |
| `t.subtexto(desde, cuantos)` | texto nuevo, recortado al final si se pide de más |
| `t.contiene(otro)` | booleano |
| `t.empieza_con(prefijo)` | booleano |
| `t.caracter(indice)` | byte en esa posición, o `-1` |
| `t.a_entero()` | dígitos iniciales con signo; `0` si no hay |

- `subtexto` devuelve un texto **con dueño**: se libera al cerrar el ámbito.
- `buscar`, `caracter` y `a_entero` comprueban sus límites y nunca leen fuera del texto.


### 18.20 Variantes con datos

```aura
enumeracion respuesta {
    Bien(valor: entero)
    Mal(mensaje: texto)
}

coincide (comprobar(5)) {
    caso Bien(v) => imprimir(v)
    caso Mal(m)  => imprimir(m)
}
```

- Una variante puede declarar campos: `Bien(valor: entero)`.
- Se construye con su nombre: `Bien(10)`, `Mal("mensaje")`.
- El patrón `caso Bien(v)` **liga** `v` con el valor del campo, y su tipo es el del campo.
- Si están todas las variantes, el `coincide` es exhaustivo sin `caso _`.
- Las enumeraciones **sin datos** siguen siendo enteros con constantes: nada anterior cambia.
- Los campos de texto de una variante se liberan al salir del ámbito.


### 18.21 Más biblioteca

| Llamada | Devuelve |
|---|---|
| `t.dividir(separador)` | `Vector<texto>` con copias de los trozos |
| `t.mayusculas()` | copia en mayúsculas (ASCII) |
| `t.minusculas()` | copia en minúsculas (ASCII) |
| `t.recortar()` | copia sin espacios ni saltos en los extremos |

```aura
usar matematicas

matematicas.maximo(3, 9)      // 9
matematicas.minimo(3, 9)      // 3
matematicas.absoluto(0 - 7)   // 7
matematicas.cuadrado(6)       // 36
```

- El módulo `matematicas` está **escrito en Nooki** y viaja con el compilador, igual que `resultado`.
- `dividir` reparte también el último trozo cuando el separador no aparece al final.


### 18.22 Proyectos y búsqueda de módulos

```bash
$ tree
principal.oki
biblioteca/
    utilidades.oki

$ nooki construir
```

- `usar modulo` busca, en este orden: junto al archivo que importa, en su carpeta `biblioteca/`, y
  subiendo por los directorios padre hasta encontrarlo.
- Los módulos del compilador (`resultado`, `matematicas`) están disponibles sin archivo; un proyecto
  puede sustituirlos con su propia versión en `biblioteca/`.
- `nooki construir` compila el proyecto del directorio actual usando `principal.oki` o
  `fuente/principal.oki` como punto de entrada.


### 18.23 Genéricos de tipos

```aura
estructura par<T> {
    publico primero: T
    publico segundo: T
}

variable numeros = par<entero> { primero: 1, segundo: 2 }
variable textos = par<texto> { primero: "hola", segundo: " mundo" }
```

- Una `estructura` o `clase` puede declarar parámetros de tipo: `<T, U>`.
- Se instancia **explícitamente** al construirla: `par<entero> { ... }`.
- Cada combinación de tipos produce una estructura propia en el binario, sin despacho en
  ejecución, igual que en las funciones genéricas.
- Los campos cuyo tipo es un parámetro se sustituyen por el argumento correspondiente.
- Los métodos de un tipo genérico se instancian por cada combinación de tipos, con `T` sustituido en parámetros, retorno y cuerpo.


### 18.24 Reglas de propiedad en compuestos y saltos

- **Un compuesto con campos con dueño no se puede copiar** (`NOK5004`). Se construye otro o se pasa
  con `&`. Copiarlo compartiría las cadenas y se liberarían dos veces.
- **`romper` y `continuar` liberan** los valores con dueño declarados en el ámbito que abandonan.
- Los compuestos construidos en el sitio o devueltos por una llamada **liberan sus campos** al salir
  del ámbito.


### 18.25 Una llamada que mueve no puede ir anidada

```aura
funcion consumir(t: texto) -> entero { ... }

variable c = "adios"
variable n = consumir(c)     // correcto: c se mueve aquí
imprimir(consumir(c))        // error: no hay dónde vaciar c
```

- Una llamada que **mueve** un valor con dueño (parámetro por valor) solo puede aparecer como
  **sentencia** o como **inicializador de una declaración**.
- Dentro de otra expresión (`f(g(a))`, `imprimir(f(a))`), el compilador no tiene dónde emitir el
  vaciado del origen, así que lo rechaza en lugar de dejar una fuga silenciosa.
- La alternativa es siempre la misma: guardar el resultado en una variable, o prestar el valor con
  `&` si la función lo acepta.


### 18.26 Herramientas del proyecto

```bash
$ nooki nuevo demo          # crea demo/principal.oki y demo/biblioteca/herramientas.oki
$ cd demo
$ nooki construir           # compila el proyecto a un binario
$ nooki probar              # ejecuta pruebas/*.oki y compara con su .esperado
$ nooki limpiar             # borra binarios y artefactos
```

- `nooki probar` considera cada `pruebas/<nombre>.oki` una prueba: lo compila, lo ejecuta y compara
  su salida con `pruebas/<nombre>.oki.esperado`. Sin archivo esperado, basta con que termine bien.
- La comparación ignora los saltos de línea de Windows.
- `nooki limpiar` no toca el código fuente: solo `build/`, `artefactos/` y binarios sueltos.


### 18.27 Rasgos

```aura
rasgo Describible {
    funcion describir() -> texto
}

clase persona implementa Describible {
    publico nombre: texto

    publico funcion describir() -> texto {
        retornar "persona " + este.nombre
    }
}
```

- Un `rasgo` declara **firmas** de métodos, sin cuerpo.
- Un tipo declara `implementa A, B` y se compromete a ofrecer esos métodos.
- El compilador exige que **estén todos** (`NOK3011`) y que la **firma coincida** (`NOK4012`).
- Los rasgos no generan código: son una comprobación de tiempo de compilación.
- Con `&Rasgo` la llamada despacha al tipo concreto: ver §18.28.


### 18.28 `&Rasgo`: despacho por rasgo

```aura
rasgo Saluda {
    funcion saludar() -> texto
}

funcion presentar(quien: &Saluda) -> vacio {
    imprimir(quien.saludar())
}

variable p = nuevo persona { nombre: "Ana" }
presentar(&p)          // despacha a persona.saludar
```

- `&Rasgo` es un tipo: una referencia que lleva el **objeto** y su **tabla de métodos**.
- Se crea con `&objeto` cuando el tipo declara `implementa` ese rasgo.
- La llamada despacha a la implementación del tipo concreto, aunque el tipo no herede de nadie.
- Cada par (tipo, rasgo) genera su tabla y un adaptador por método.
- Sirve para tratar igual a tipos **no emparentados**, que es lo que la herencia no puede dar.


### 18.29 El préstamo que escapa

```aura
funcion malo() -> &texto {
    variable local = "temporal" + ""
    retornar &local          // error: «local» muere al salir
}
```

- **No se puede devolver un préstamo a una variable local** (`NOK5006`).
- **Sí se puede devolver un préstamo recibido como parámetro**: el valor vive en quien llamó.
- Los préstamos pasados como **argumento** no escapan: solo duran la llamada.
- Esto cubre el caso en que una referencia quedaría colgando al volver. La duración de un préstamo
  guardado en una variable se verifica por ámbitos (§18.30).


### 18.30 Duración del préstamo

```aura
variable p = nuevo persona { nombre: "Ana" }
variable d: &Saluda = &p
p = nuevo persona { nombre: "Eva" }   // error NOK5007
```

- **Mientras un valor está prestado, su dueño no se puede mover ni reasignar** (`NOK5007`).
- **Prestar una clase es prestar el objeto**: `&persona` conserva una sola referencia; no hay puntero
  doble.
- La duración de un préstamo entre sentencias del mismo ámbito **ya se verifica**: `variable d: &Clase = &p`
  guarda el préstamo, y mientras viva el dueño no se puede mover ni reasignar (`NOK5007`).
- El préstamo guardado **vive lo que su variable**: al cerrarse su ámbito el dueño queda libre, y el
  préstamo de una función no bloquea a una variable con el mismo nombre en otra.
- El préstamo se puede pasar a otra variable (`variable e = d`): sigue siendo el mismo y el dueño sigue
  sin poder moverse.
- La variable que guarda un préstamo **no se reasigna** (`NOK5009`).
- No se presta un préstamo (`&d` es `NOK4008`) ni se devuelve desde la función (`NOK5006`).


### 18.31 Biblioteca escrita en Nooki

```aura
// biblioteca/textos.oki
publico funcion unir(partes: &Vector<texto>, separador: texto) -> texto { ... }

// principal.oki
usar textos
imprimir(textos.unir(&partes, ", "))
```

- Un módulo de biblioteca es **código Nooki normal**: `biblioteca/<nombre>.oki` con funciones
  `publico`.
- `nooki` lo busca junto al archivo, en `biblioteca/` y subiendo por los directorios padre.
- Un archivo **no puede importarse a sí mismo**: se informa como módulo no encontrado.
- El elemento de un `Vector<texto>` es un `texto`; `*prestamo` de un `&texto` es un `texto`.


### 18.32 Módulos y biblioteca embebida

- `usar m` busca **primero un archivo**: junto al que importa, en `biblioteca/` y subiendo por los
  directorios padre. Si no lo encuentra, usa el módulo de la biblioteca que viaja en el compilador.
- **Un archivo con el nombre de un módulo lo sustituye.** Es intencionado: permite que un proyecto
  reemplace una pieza de la biblioteca, pero conviene saberlo al depurar.
- **Un módulo no puede definir `principal`**: un módulo es una biblioteca y se informa en el módulo.
- Un archivo **no puede importarse a sí mismo**.


### 18.33 La biblioteca estándar

Los módulos viajan dentro del compilador: se usan con «usar» sin copiar ningún archivo.

| Módulo | Contenido |
|---|---|
| `resultado` | `Ok(valor)`, `Error(mensaje)` |
| `matematicas` | `maximo`, `minimo`, `absoluto`, `cuadrado` |
| `textos` | `unir(&Vector<texto>, separador)`, `repetir(&texto, veces)`, `contar(&texto, aguja)` |
| `listas` | `suma`, `mayor`, `menor`, `promedio`, `contiene` sobre `&Vector<entero>` |
| `fechas` | `bisiesto(anio)`, `dias_del_mes(mes, anio)`, `dias_del_anio(anio)` |

Todos están escritos en Nooki y se compilan con el mismo compilador: no hay runtime en C detrás de ellos.


### 18.34 Las vías del movimiento

Un dueño no puede moverse ni reasignarse mientras alguien lo presta. Se comprueba en todas las
vías: la reasignación (`p = ...`), la declaración que mueve (`variable q = p`) y el argumento por
valor (`f(p)`).

- **Reasignar no marca el valor como movido**: sustituye el valor, y la variable sigue siendo válida.
- Prestar un parámetro que es una clase se rechaza: solo se prestan variables locales.


### 18.35 Mover un campo

- Mover un campo a una colección (`vector.agregar(p.nombre)`) transfiere la cadena y deja el campo
  **vacío y válido**: longitud cero, sin puntero colgando.
- Un método heredado cuenta como miembro del tipo, tanto al leer un campo como al llamarlo.
- `imprimir` acepta enteros, textos y booleanos.


### 18.36 Aritmética comprobada

Sumar, restar, multiplicar, dividir, calcular el módulo o negar un `entero` **comprueba el resultado**
(ADR-03). Si desborda, si se divide por cero o si se niega el mínimo del tipo, el programa se detiene:

```
error en ejecucion: desbordamiento al sumar
```

El código de salida es **70** y el mensaje va a la salida de error. Un desbordamiento nunca se
ignora en silencio ni produce un valor equivocado.

- El coste es un salto predicho por operación: con `-O2` el compilador de C lo resuelve en una
  instrucción y una bifurcación.
- `entero` es de 64 bits con signo.


### 18.37 FFI: llamar a C

```aura
externo funcion puts(cadena: &texto) -> booleano
externo funcion time(zona: &entero) -> entero
```

- `externo funcion` **declara** una función de C: no lleva cuerpo y conserva su nombre de C.
- Tipos: `entero` es `long long`, `booleano` es `int`, `caracter` es `char`, `vacio` es `void`.
- `&texto` viaja como `const char*` apuntando a los bytes del texto, que ya terminan en cero: no hay
  copia.
- `&escalar` viaja como puntero al escalar (`const` en el tipo), igual que cualquier otro préstamo
  `&T` (`&Vector<flotante>` es `const nooki_vector_flotante*`); `nulo` es el `NULL` de C.
- La firma declarada debe coincidir con la de C. Si no, el compilador de C informa del conflicto al
  compilar el código generado.
- Se pueden declarar funciones que devuelvan `texto`: en C son `const char*` y el compilador los copia a
  un texto con dueño.
- Las estructuras de C se declaran con `externo estructura` (§44.1) y la biblioteca con `externo "lib"`
  (§44.2).


### 18.38 `inseguro` y `asm!`

```aura
inseguro {
    variable envuelto = grande + 1   // se envuelve: no se comprueba
    asm!("nop")
}
```

- Dentro de un bloque `inseguro { }` la aritmética **no** se comprueba: se emite el operador de C tal
  cual. Es la vía para el código que habla con el hardware.
- **`asm!("...")`** emite ensamblador en línea y **solo se permite dentro de `inseguro`** (`NOK3012`).
- **La propiedad no se desactiva**: dentro del bloque los valores se siguen moviendo al pasar y se
  siguen liberando al salir. Lo único que se apaga es la comprobación aritmética.
- `asm!` necesita un compilador de C que admita ensamblador en línea (GCC, Clang, MinGW). Con `cl.exe`
  el C generado lo dice con un `#error`.
- Los bloques `inseguro` deben documentar por qué están: son la lista de sitios donde el lenguaje no
  garantiza nada.


### 18.39 Manifiesto y dependencias

```toml
# nooki.toml
[proyecto]
nombre = "agenda"
version = "0.1.0"

[dependencias]
saludos = { ruta = "../saludos" }
```

- `nooki.toml` declara el proyecto y sus dependencias por **ruta**.
- `nooki construir` añade a la búsqueda de módulos la raíz y la `biblioteca/` de cada dependencia,
  así que `usar saludos` funciona sin copiar archivos.
- `nooki nuevo` crea el manifiesto con el nombre del proyecto.
- No hay versiones semánticas, descarga desde Git ni registro: son la fase siguiente, y necesitan
  usuarios antes que diseño.


### 18.40 Servidor de lenguaje

`nooki lsp` atiende el protocolo LSP por la entrada y salida estándar:

- `initialize`: capacidades (sincronización completa de documentos).
- `textDocument/didOpen` y `didChange`: reanaliza el documento.
- `textDocument/publishDiagnostics`: envía los diagnósticos con rango, gravedad, código y mensaje.
- `shutdown` y `exit`.

Los diagnósticos llevan la línea y la columna del span, así que el editor subraya exactamente lo que
está mal. Cualquier cliente LSP sirve; no hay una extensión propia.


### 18.41 Archivos y fechas

```aura
usar archivo

coincide (archivo.leer(&ruta)) {
    caso Bien(contenido) => imprimir(contenido)
    caso Mal(motivo) => imprimir(motivo)
}
```

- **`archivo`**: `existe(ruta)`, `leer(ruta)` y `escribir(ruta, contenido)`. Las dos últimas devuelven
  el enumerado `lectura`, con `Bien(contenido)` o `Mal(motivo)`; `?` funciona sobre él.
- **`fechas`**: una fecha es un entero, días desde el 1 de enero de 1970. `a_dias(anio, mes, dia)`,
  `a_anio`, `a_mes`, `a_dia`, `sumar_dias` y `dia_de_la_semana` (0 = lunes).
- Los textos multilínea se escriben con tres comillas: `"""..."""`.


### 18.42 Estabilidad de la biblioteca

- La API pública de los módulos de la biblioteca **está congelada por una prueba**: el programa de
  conformidad `0051-api-biblioteca` llama a todas las funciones públicas. Cambiar una firma sin querer
  rompe `ctest` en lugar de romper a un usuario.
- Al añadir una función pública, añádela también a ese programa.
- La distribución se genera con `herramientas/empaquetar.ps1` (Windows) o `empaquetar.sh` (Linux y
  macOS): binario, documentación, ejemplos, editores, especificación e `INSTALAR.txt`.


### 18.43 Ventanas

```aura
usar ventana

variable v = ventana.abrir(&titulo, 480, 320)
mientras (ventana.viva(v)) {
    si (ventana.siguiente_evento(v) == 1) { romper }
    ventana.pausa(16)
}
ventana.cerrar(v)
```

- `abrir(titulo, ancho, alto)`: devuelve un **manejador** (un entero). **0 significa que no hay
  entorno gráfico**, y el programa decide qué hacer; no es un error del lenguaje.
- `viva(manejador)`: atiende los mensajes pendientes y dice si la ventana sigue abierta.
- `siguiente_evento(manejador)`: 0 nada, 1 cerrar.
- `cerrar(manejador)` y `pausa(milisegundos)`.
- La capa C se compila **solo si el programa usa el módulo** y se enlaza con las bibliotecas del
  sistema: `user32` y `gdi32` en Windows, `X11` en Linux y Unix. macOS necesita su backend.


### 18.44 Dibujo

```aura
ventana.limpiar(v, 0xFFFFFF)
ventana.rectangulo(v, 10, 10, 100, 50, 0xFF0000)
ventana.linea(v, 0, 200, 319, 200, 0x0000FF)
ventana.escribir_texto(v, 20, 100, &saludo, 0x000000)
ventana.presentar(v)
variable color = ventana.color_en(v, 50, 30)
```

- Los colores son enteros `0xRRGGBB`.
- `color_en(x, y)` devuelve el color del píxel: sirve para probar el dibujo, no solo para pintarlo.
- La implementación es la del sistema: **GDI** en Windows y **X11** en Linux. No hay biblioteca de
  gráficos añadida; si algún día hace falta antialiasing, Skia puede entrar detrás de esta misma API.


### 18.45 Layout

```aura
usar diseno

variable c = nuevo columna { x: 0, y: 0, ancho: 480, alto: 320, usado: 0, separacion: 8 }
variable y = c.hueco(40)      // desplazamiento del siguiente hijo
si (c.cabe(40)) { ... }
```

- `columna` y `fila` reparten hijos en su eje y llevan la cuenta de lo usado.
- `hueco(medida)` devuelve el desplazamiento y avanza el cursor; `cabe(medida)` dice si queda sitio;
  `reiniciar()` vuelve al principio.
- `centrar(disponible, medida)` y `repartir(disponible, partes)`.
- Es computación pura: se prueba sin abrir una ventana.


### 18.46 Controles

```aura
usar controles

variable b = nuevo boton { x: 10, y: 10, ancho: 120, alto: 40,
                           contenido: "Aceptar", fondo: 0x89B4FA, color: 0x11111B }
b.dibujar(v)
si (b.pulsado(15, 20)) { ... }
```

- `control`: base con `x`, `y`, `ancho`, `alto` y `contiene(px, py)` — intervalo semiabierto, de modo
  que dos controles pegados no se solapan.
- `etiqueta`, `boton` y `barra` heredan de `control` y sobrescriben `dibujar(pantalla)`.
- `boton.pulsado(px, py)` es lo mismo que `contiene`: la diferencia es de intención.
- La geometría se prueba sin ventana; solo `dibujar` necesita una.


### 18.47 Eventos

```aura
variable e = ventana.evento(v)
mientras (e != 0) {
    si (ventana.es_pulsacion(e)) {
        variable x = ventana.evento_x(v)
        variable y = ventana.evento_y(v)
    }
    e = ventana.evento(v)
}
```

- Clases de evento: 0 nada, 1 cerrar, 2 movimiento, 3 pulsación, 4 liberación, 5 tecla.
- `es_cerrar`, `es_movimiento`, `es_pulsacion`, `es_liberacion` y `es_tecla` evitan usar números
  sueltos en el programa.
- `evento_x`, `evento_y` y `evento_tecla` dan los datos del último evento entregado.
- La cola guarda 64 eventos, así que no se pierde entrada entre fotogramas.


### 18.48 Accesibilidad

```aura
usar accesibilidad

variable color_texto = accesibilidad.texto_sobre(fondo)
si (accesibilidad.legible(texto, fondo)) { ... }

variable estado = nuevo foco { indice: 0, total: 3 }
estado.siguiente()
```

- `luminancia(color)`: 0 (negro) a 255 (blanco), fórmula YIQ con enteros.
- `legible(texto, fondo)`: diferencia de luminancia de al menos 128.
- `texto_sobre(fondo)`: negro o blanco, el que más contraste dé.
- `foco`: índice que envuelve entre controles para navegar con Tab y Mayús+Tab.
- La regla de legibilidad es una **heurística**, no el contraste WCAG exacto: ese exige corrección
  gamma con potencias y aquí no se calcula con coma flotante.


### 18.49 Imágenes

```aura
usar imagenes

variable icono = imagenes.cargar(&ruta)
si (imagenes.cargada(icono)) {
    imagenes.dibujar(pantalla, icono, 10, 10)
    imagenes.soltar(icono)
}
```

- Formatos: **BMP** de 24 o 32 bits sin comprimir y **PNG** (ver §38). Cualquier otro archivo devuelve 0.
- `ancho`, `alto`, `color_en(x, y)` (0xRRGGBB, o -1 fuera de rango) y `soltar`.
- `cargar` devuelve un manejador; hay que llamar a `soltar` cuando ya no se use.


### 18.50 Repintado

```aura
variable pedido = ventana.repintar(v)
si (dibujar || pedido) {
    // volver a dibujar todo
}
```

- `repintar(manejador)` devuelve verdadero cuando el sistema pide volver a dibujar (la ventana quedó
  al descubierto, se redimensionó o se restauró) y limpia la marca.
- Un programa con bucle **debe** redibujar cuando lo pide; si no, el contenido desaparece.
- En Windows lo marca `WM_PAINT` y en X11 `Expose`.


### 18.51 Tensores

```aura
usar tensor

variable a = tensor.lleno(2, 3, 1)
variable p = tensor.producto(a, tensor.transpuesta(a))
imprimir(tensor.leer(p, 0, 0))
```

- Creación: `ceros(filas, columnas)`, `lleno(filas, columnas, valor)`, `identidad(lado)`.
- Forma y acceso: `filas`, `columnas`, `leer(t, i, j)`, `poner(t, i, j, v)`.
- Operaciones: `suma`, `resta`, `escalar`, `producto` (matricial), `transpuesta`, `suma_total`,
  `iguales` y `determinante`.
- Los elementos son enteros de 64 bits.
- Si las formas no encajan, la operación devuelve 0 en lugar de fallar.
- `liberar(t)` cuando ya no se use.


### 18.52 Estadística y activaciones

```aura
imprimir(tensor.media(a))        // por mil: 2500 es 2.5
variable n = tensor.normalizar(a)
variable p = tensor.softmax(x)   // suma 1000
```

- `minimo`, `maximo`, `media`, `varianza`, `desviacion` y `normalizar`.
- `relu`, `sigmoides` y `softmax`.
- **Todo lo que tiene decimales se da por mil**: 2500 significa 2.5, 1118 significa 1.118. Es la
  convención mientras el lenguaje no tenga coma flotante.
- `normalizar` lleva los valores a 0..1000 conservando las proporciones.
- `softmax` devuelve valores que **suman 1000**: los puntos del redondeo se le dan al mayor.


### 18.53 Flotantes

```aura
variable x = 3.5
variable y = x * 2.0           // 7
imprimir(x / 2.0)              // 1,75
variable n = 7 como flotante
variable m = 3.9 como entero   // 3
```

- Tipo `flotante`: literales, variables, parámetros y retornos.
- Operaciones: `+`, `-`, `*`, `/`, comparaciones y negación.
- **No hay conversión implícita**: entre `entero` y `flotante` se convierte con `como`, en las dos
  direcciones. Mezclarlos sin convertir es un error de tipo.
- La división por cero de un flotante da infinito, no un pánico: es aritmética IEEE 754.
- Se imprime con **coma decimal** y sin ceros de más.


### 18.54 PLN

```aura
usar pln

variable palabras = pln.tokenizar(&frase)
variable cuentas = pln.contar(&palabras)
imprimir(pln.distancia(&"casa", &"cama"))   // 1
imprimir(pln.jaccard(&f1, &f2))             // 0..1000
```

- `normalizar`: minúsculas y un solo espacio entre palabras.
- `tokenizar`, `contar` (frecuencias), `unicas`, `distintas`, `cuantas`, `contiene_texto`.
- `distancia`: distancia de edición entre dos textos.
- `jaccard`: parecido por mil, intersección sobre unión de palabras distintas.
- Todo está escrito en Nooki: no hay C detrás.


### 18.55 Tablas (DataFrame)

```aura
usar tabla

variable t = tabla.crear(4)
tabla.columna_texto(t, &"producto")
tabla.columna_entero(t, &"ventas")
tabla.poner_texto(t, 0, 0, &"pan")
tabla.poner_entero(t, 0, 1, 10)
imprimir(tabla.suma(t, 1))
```

- Columnas con nombre, numéricas o de texto.
- `suma`, `media` (por mil), `minimo`, `maximo`.
- `filtrar(t, columna, &valor)` por texto; `ordenar(t, columna)` por número; `contar_por(t, columna)`
  devuelve una tabla con «valor» y «cuenta».
- Las funciones `externo` **pueden devolver `texto`**: el generador copia la cadena de C.


### 18.56 Autograd

```aura
usar autograd

variable x = autograd.dato(2.0)
variable y = autograd.suma(autograd.producto(x, x), autograd.dato(3.0))
autograd.atras(y)
imprimir(autograd.gradiente(x))   // 4
```

- Operaciones: `suma`, `resta`, `producto`, `division`, `relu`, `sigmoides`.
- `atras(y)` calcula los gradientes de todo el grafo con orden topológico.
- `valor(nodo)` y `gradiente(nodo)` para leer el resultado.
- `liberar(nodo)` suelta **todos** los nodos vivos del proceso, no solo los del grafo: no hay
  recolector de basura.


### 18.57 Redes

```aura
usar redes

variable red = redes.nueva(2, 4)
redes.ejemplo(red, 0.0, 1.0, 0.0, 0.0, 1.0)
redes.entrenar(red, 3000, 1.0)
imprimir(redes.predecir(red, 1.0, 0.0, 0.0, 0.0))
```

- Una capa oculta, activación sigmoide y descenso de gradiente por ejemplo.
- `nueva(entradas, ocultas)`, `ejemplo(red, x1..x4, esperado)`, `entrenar(red, vueltas, tasa)`,
  `predecir(red, x1..x4)`, `error(red)` y `liberar(red)`.
- Los pesos iniciales son pseudoaleatorios **deterministas**: el mismo programa da el mismo resultado.
- Los pesos son nodos de `autograd`: no hay un segundo motor de derivadas.


### 18.58 Campo de texto

```aura
usar controles

variable nombre = nuevo campo { x: 20, y: 20, ancho: 280, alto: 40,
                                contenido: "" + "", fondo: 0x313244, color: 0xFFFFFF,
                                marcador: "Escribe" + "" }
nombre.escribir(ventana.evento_letra(v))
nombre.borrar()
```

- `campo` hereda de `control`: `contenido`, `escribir(codigo)`, `borrar()` y `limpiar_campo()`.
- El evento de letra llega con `es_letra(clase)` y `evento_letra(manejador)`. En Windows viene de
  `WM_CHAR` y en X11 de `XLookupString`, que ya traducen teclas y acentos.
- `texto.agregar_codigo(codigo)` codifica UTF-8 y `texto.sin_ultimo()` quita un carácter completo, no
  un byte.


### 18.59 Autocompletado

- `nooki lsp` responde a `textDocument/completion` con las palabras del lenguaje, los tipos, las
  enumeraciones y las funciones del documento.
- La lista se filtra por el prefijo que se está escribiendo.
- El servidor guarda el texto de cada documento abierto para poder analizarlo.
- Ir a la definición (§18.60), el formato (§18.61) y el resaltado semántico (§18.62) están implementados.


### 18.60 Ir a la definición

- `textDocument/definition` devuelve la ubicación de la declaración de la palabra bajo el cursor.
- Resuelve funciones, tipos y enumeraciones del documento con el AST ya analizado.
- El servidor anuncia `definitionProvider` en sus capacidades.

### 18.61 Formato

``bash
nooki formatear <archivo.oki>...            # reescribe con sangría de cuatro espacios
nooki formatear <archivo.oki> --comprobar   # 65 si cambiaría algo
``

- Solo normaliza la sangría y los espacios del final de línea: **no toca** comentarios, textos ni el
  orden del código.
- Las llaves dentro de textos y comentarios no cuentan para la profundidad.
- Es idempotente y `--comprobar` sirve para la integración continua.

### 18.62 Resaltado semántico

- `textDocument/semanticTokens/full` devuelve los tokens semánticos del documento en el formato del
  protocolo: `data` son grupos de cinco enteros (delta de línea, delta de carácter, largo, tipo y
  modificadores).
- El servidor anuncia `semanticTokensProvider` con su leyenda: tipos `namespace`, `type`, `class`, `enum`,
  `interface`, `struct`, `typeParameter`, `parameter`, `variable`, `property`, `enumMember`, `function`,
  `method` y `macro`; modificadores `declaration`, `definition`, `readonly` y `static`.
- Declaraciones: funciones, métodos, clases, estructuras, enumeraciones, variantes, rasgos, alias de tipo,
  campos, propiedades, parámetros, variables, constantes, parámetros de tipo y módulos importados. Llevan
  `declaration` (y `definition` si se definen; `readonly` en constantes; `static` en métodos estáticos).
- Usos: se clasifican por el nombre declarado; tras `.` o `?.` se mira el miembro (campo, propiedad, método,
  variante) y, si no es del documento, la función de un módulo; el campo de una construcción
  (`punto { x: 1 }`) es una propiedad.
- La resolución es por nombre y forma, no por ámbitos: si un nombre local coincide con una función del
  documento, prevalece el local.
- Un documento con errores de sintaxis o de léxico da los tokens que el analizador alcanza a reconocer
  (parciales); si el léxico no produce ningún token, la respuesta es `{ "data": [] }`.

### 18.63 Verificación

``bash
nooki verificar <archivo.oki>   # 0 correcto, 65 con errores, 64 sin archivo
``

- Pasa el archivo por léxico, parser y verificación semántica, **sin generar C**.
- Sirve para la integración continua: comprueba sin dejar binarios.

### 18.64 Formato en el editor

- 	extDocument/formatting devuelve una edición que reemplaza el documento por su versión formateada.
- El servidor y 
ooki formatear comparten la misma implementación (\
ooki::formato::formatear\).

### 18.65 Documentación generada

- `nooki documentar [directorio]` escribe `API.md` con lo que cada archivo expone con `publico`:
  tipos con sus campos, funciones con su firma y variantes de enumeración.
- Un archivo con errores no se documenta.
- `--salida` escribe por la salida estándar en lugar de crear el archivo.

## 19. Ampliación de la v1.1 — NORMATIVO

Todo lo anterior sigue vigente. Esta sección añade lo que el compilador implementa desde la v1.0 y que
las secciones 2 a 17 no describían.

### 19.1 `caracter`

Un `caracter` es un **punto de código**. Su representación es un entero de 64 bits con signo.

```nooki
variable letra: caracter = 'a'      // 97
variable salto: caracter = '\n'     // 10
```

- Literal con comillas simples y exactamente un punto de código, o una secuencia de escape.
- Los escapes admitidos son los mismos que en `texto`: `\n`, `\t`, `\r`, `\0`, `\\`, `\'`.
- Se compara y se opera como un entero. `imprimir` de un `caracter` da su número.

### 19.2 Alias de tipo: `tipo`

```nooki
tipo Dinero = flotante
tipo Contador = entero
```

- `tipo Nombre = <tipo>` declara un **alias**, no un tipo distinto. `Dinero` y `flotante` son
  intercambiables.
- Vale en cualquier posición donde se escriba un tipo: variables, parámetros y devoluciones.
- Un alias puede apoyarse en otro. El compilador los resuelve antes de comprobar.

### 19.3 Constantes de nivel superior

```nooki
constante PI = 3
exportar constante SALUDO = "hola"
```

- Una `constante` en la raíz del archivo vale en todo el programa.
- El valor es un **literal** de tipo `entero`, `flotante`, `texto` o `booleano`. No se admiten
  expresiones: el valor se conoce al compilar.
- No se puede reasignar ni declarar dentro de una función con el mismo nombre.
- `exportar` delante la hace visible desde otros módulos.

### 19.4 `importar` y `exportar`

```nooki
importar textos
importar textos.{de_entero, ordenar}
importar red.tcp
```

- `importar` es sinónimo de `usar`. Carga el módulo entero.
- La forma con llaves nombra lo que se quiere usar; el módulo se carga entero igualmente y las
  comprobaciones de nombres avisan si alguno no existe.
- La forma `importar x como y` da otro nombre al módulo: `y.funcion(...)` (§29.1).
- `exportar` es sinónimo de `publico`, y vale para funciones, tipos y constantes.

### 19.5 `implementar`

`implementar` e `implementa` son sinónimos. La especificación original lista las dos formas; el
compilador acepta cualquiera en la misma posición.

```nooki
clase persona implementar saludable {
    publico funcion saludar() -> texto { retornar "hola" }
}
```

### 19.6 `propiedad`

```nooki
clase persona {
    publico edad: entero

    publico propiedad mayor_edad: booleano {
        retornar este.edad >= 18
    }
}
```

- `propiedad nombre: T { … }` declara un **getter** que se lee como un campo: `p.mayor_edad`.
- El cuerpo es el de un método sin parámetros y con `retornar` de tipo `T`.
- Se admite en clases (receptor por referencia) y en estructuras (receptor por valor).
- Con `obtener { … }` y `establecer(valor) { … }` dentro de las llaves, la propiedad también escribe:
  asignar (`p.activo = verdadero`) llama al `establecer`, que recibe el valor (sin tipo: es el de la
  propiedad). La forma corta, con el cuerpo como getter, sigue valiendo.
- Una propiedad sin `establecer` es de solo lectura: asignarle es `NOK3015`.

### 19.7 Métodos estáticos

```nooki
clase matematicas {
    publico estatico funcion doble(n: entero) -> entero {
        retornar n * 2
    }
}

imprimir(matematicas.doble(21))
```

- Un método `estatico` no recibe `este` y se invoca con el **nombre de la clase**.
- No entra en la tabla virtual: no hay objeto que despachar.
- `este` dentro de un método estático es un error.

### 19.8 Opcionales y `?.`

```nooki
funcion buscar(pista: texto) -> texto? {
    si (pista == "ana") { retornar "Ana" }
    retornar nulo
}

variable nadie: texto? = nulo
imprimir(nadie ?? "sin nombre")
```

- `T?` es el tipo «un `T` o nada». `nulo` es el valor ausente.
- `x ?? valor` da `x` si lo hay, y `valor` si no.
- `x == nulo` y `x != nulo` preguntan si hay.
- `x?.campo` da el opcional del campo: **hay** solo si `x` lo tenía. Se combina con `??`.
- En la v1.1 los opcionales existen para los tipos primitivos (`entero?`, `flotante?`,
  `booleano?`, `texto?`) y para estructuras de campos planos. Un opcional de una **clase** no se
  genera.

### 19.9 `argumentos`

```nooki
usar argumentos

variable cuantos = argumentos.cantidad()
variable primero = argumentos.de(1)
```

- `argumentos.cantidad()` devuelve cuántos hay, incluido el del programa.
- `argumentos.de(i)` devuelve ese argumento, o un texto vacío si el índice se sale.
- El índice 0 es el del programa; lo que pasa el usuario empieza en 1.

### 19.10 Lo que sigue sin especificarse

Reservadas y **no implementadas**: `modulo`, `asincrono`, `esperar`,
`intentar`, `atraer`, `finalmente`, `lanzar`, `macro`, `mixin`, `union`, `donde`, `es`.

Limitaciones conocidas de esta versión, declaradas a propósito:

| Limitación | Efecto |
|---|---|
| Prestar una expresión calculada (`&(a + b)`) | hay que guardarla antes en una variable |
| `nooki formatear` | normaliza la **sangría**, no el espaciado ni los bloques en una línea |

## 20. Ampliación de la v1.2 — NORMATIVO

### 20.1 `nooki bench`

El compilador incluye una orden de medición:

```
nooki bench [carpeta]
```

- En la carpeta (por defecto `pruebas/bench`) cada `X.oki` tiene un gemelo `X.c` escrito a mano.
- Para cada par se mide: compilación con Nooki, compilación del `.c` con el mismo compilador del sistema, y
  ejecución de ambos (tres pasadas, se informa la menor).
- **La salida de los dos tiene que coincidir.** Si no coincide, la comparación no es válida y la orden termina con
  código 65.
- El objetivo de rendimiento del código generado es no superar **1,10 veces** el tiempo del C equivalente. La orden
  informa, no bloquea.

### 20.2 Medición de referencia

Primera medición, en Windows con MSVC 2022 como compilador de C:

| Prueba | Ejecuta .oki | Ejecuta .c | Frente a C |
|---|---|---|---|
| `fib` | 57,1 ms | 53,4 ms | 1,07x |
| `matmul` | 51,6 ms | 44,4 ms | 1,16x |
| `texto` | 75,7 ms | 77,2 ms | 0,98x |

Los números dependen de la máquina; lo normativo es la **metodología**, no los valores.

## 21. Ampliación de la v1.3 — NORMATIVO

### 21.1 Hilos

```nooki
usar hilos

funcion trabajo() -> vacio {
    // ...
}

variable h = hilos.crear(funcion() -> vacio => trabajo())
hilos.unir(h)
```

| Función | Devuelve |
|---|---|
| `hilos.crear(trabajo)` | el identificador del hilo; `0` si no se pudo crear |
| `hilos.unir(id)` | espera a que termine y libera el identificador; con `0`, nada |
| `hilos.procesadores()` | cuántos procesadores hay |

- Lo que ejecuta un hilo es una **función sin capturas**. No puede referirse a variables locales de quien
  la crea.
- **Consecuencia normativa:** dos hilos no pueden compartir un valor con dueño, porque el tipo para hacerlo no
  existe todavía. Compartir estado llega con los canales, que son el apartado siguiente.
- `crear` y `unir` no llevan cerrojo interno: el identificador es del hilo, no de un objeto compartido.
- La capa C se compila solo si el programa usa `hilos`, y se incluye en lo que emite `--emitir-c`.

### 21.2 Lo que falta de concurrencia

- **Canales**: pasar mensajes entre hilos. No existen.
- **`async`/`await`**: diferido a una versión posterior, como ya decía la §9 de este doc.
- **`Send`/`Sync`**: marcas de tipo para decir «esto se puede compartir». No existen porque tampoco existe
  nada que compartir.

## 22. Ampliación de la v1.4 — NORMATIVO

### 22.1 Canal de enteros

```nooki
usar hilos

variable c = hilos.canal_nuevo()
hilos.enviar(c, 42)
imprimir(hilos.recibir(c))
hilos.cerrar_canal(c)
```

| Función | Devuelve |
|---|---|
| `canal_nuevo()` | el identificador del canal; `0` si no se pudo crear |
| `enviar(canal, valor)` | nada; espera si el canal está lleno |
| `recibir(canal)` | el siguiente valor; espera si está vacío |
| `pendientes(canal)` | cuántos hay, sin esperar |
| `cerrar_canal(canal)` | nada; libera la memoria |

- El canal guarda hasta **64** enteros.
- Enviar **copia** el valor: no hay memoria compartida ni dueño que transferir.
- `cerrar_canal` no despierta a quien espera: se llama cuando ya nadie usa el canal.
- No existen canales de textos: el tipo de mensaje es `entero`.

### 22.2 `crear_con`

```nooki
funcion trabajo(canal: entero) -> vacio { ... }

variable h = hilos.crear_con(funcion(n: entero) -> vacio => trabajo(n), canal)
```

- Igual que `crear`, pero le pasa **un entero** por valor.
- Es la forma de que un hilo conozca un canal: una función de hilo no captura variables.

## 23. Ampliación de la v1.5 — NORMATIVO

### 23.1 Sockets TCP

```nooki
usar red

variable servidor = red.escuchar(0)
variable puerto = red.puerto(servidor)
variable cliente = red.conectar("127.0.0.1", puerto)
variable atencion = red.aceptar(servidor)
red.enviar(cliente, "hola\n")
imprimir(red.recibir(atencion))
```

| Función | Devuelve |
|---|---|
| `red.escuchar(puerto)` | el identificador del servidor; `0` si falló |
| `red.puerto(servidor)` | el puerto asignado (útil con `0`) |
| `red.aceptar(servidor)` | el identificador de la conexión aceptada |
| `red.conectar(host, puerto)` | el identificador de la conexión; `0` si falló |
| `red.enviar(conexion, mensaje)` | cuántos bytes salieron, o `-1` |
| `red.recibir(conexion)` | una línea sin el salto; vacío si se cerró |
| `red.cerrar(conexion)` | nada; cierra y libera |

- El servidor ata a **loopback** (`127.0.0.1`). Abrir a la red exterior no está previsto en esta versión.
- `escuchar(0)` pide un puerto libre al sistema operativo.
- `recibir` lee hasta el salto de línea, hasta 4096 bytes. El salto no se incluye.
- No hay UDP ni `async`. `red` no habla TLS; `http` sí, también en el servidor (§50). Un servidor con
  varios clientes usa `hilos.crear_con`.

## 24. Ampliación de la v1.7 — NORMATIVO

### 24.1 Módulo `json`

```nooki
usar json

variable doc = json.analizar(&entrada)
imprimir(json.como_texto(doc, "usuario.nombre"))
imprimir(json.como_entero(doc, "items[1]"))
json.liberar(doc)
```

| Función | Devuelve |
|---|---|
| `analizar(&texto)` | el documento, o `0` si el texto no es JSON válido |
| `liberar(doc)` | nada |
| `categoria(doc, ruta)` | 0 nulo, 1 booleano, 2 número, 3 texto, 4 lista, 5 objeto, -1 si no hay ruta |
| `hay(doc, ruta)` | booleano |
| `como_texto(doc, ruta)` | el texto; vacío si no es texto o no hay ruta |
| `como_entero(doc, ruta)` | el número como entero; 0 si no es número |
| `como_flotante(doc, ruta)` | el número como flotante |
| `como_booleano(doc, ruta)` | el booleano |
| `largo(doc, ruta)` | elementos de la lista u objeto |
| `elemento(doc, ruta, i)` | el nodo del elemento `i` |
| `clave_de(doc, ruta, i)` | la clave `i` de un objeto |
| `campo(doc, ruta, clave)` | el nodo del campo `clave` |
| `escribir(doc)` / `bonito(doc)` | el documento como texto, compacto o indentado |
| `objeto()` / `lista()` | un nodo vacío |
| `de_texto`, `de_entero`, `de_flotante`, `de_booleano`, `de_nulo` | un valor escalar |
| `poner(destino, clave, hijo)` / `anadir(destino, hijo)` | cuelga el hijo |

- Las rutas usan puntos e índices: `"usuario.nombre"`, `"items[2].id"`.
- Un documento es un identificador; quien lo analiza o lo construye debe liberarlo.
- `poner` y `anadir` toman la propiedad del hijo: no se libera aparte.
- Un documento no se modifica tras analizarlo.

## 25. Ampliación de la v1.8 — NORMATIVO

### 25.1 Módulo `http`

```nooki
usar http

variable r = http.traer(&url)
coincide (r) {
    caso Respuesta(estado, cuerpo, cabeceras) => { ... }
    caso Fallo(motivo) => { ... }
}
```

### 25.2 Cliente

| Función | Devuelve |
|---|---|
| `traer(&url)` | `respuesta_http` de una petición GET |
| `pedir(&metodo, &url, &cuerpo, &cabeceras)` | `respuesta_http` de cualquier método |
| `Respuesta(estado, cuerpo, cabeceras)` | variante con la respuesta |
| `Fallo(motivo)` | variante cuando no se pudo completar la petición |

- El cuerpo es un `texto`; las cabeceras son el bloque crudo (cada línea con `\r\n`).
- Una URL es `http://` o `https://` con `host[:puerto]/ruta`; el puerto es 80 o 443 por defecto.
- Con `https://` se valida el certificado del servidor y el nombre del host (§43).
- La conexión se cierra tras la respuesta (`Connection: close`).

### 25.3 Servidor

| Función | Devuelve |
|---|---|
| `escuchar(puerto)` | identificador del servidor; `0` si falló; `0` como puerto pide uno libre |
| `escuchar_seguro(puerto, &certificado, &clave)` | como `escuchar`, pero cada conexión habla TLS; `0` si no pudo abrir (§50) |
| `puerto(servidor)` | el puerto asignado |
| `atender(servidor)` | el identificador de una petición; `0` si falló |
| `metodo(peticion)`, `ruta(peticion)`, `cuerpo(peticion)`, `cabeceras(peticion)` | sobre la petición |
| `responder(peticion, estado, &texto)` | envía la respuesta y cierra la conexión |
| `liberar(peticion)` | suelta la petición |
| `cerrar(servidor)` | cierra el servidor |

- Solo se atiende a través de **loopback** (`127.0.0.1`).
- Una petición por conexión; `responder` cierra la conexión.
- Con `escuchar_seguro` el servidor habla TLS (§50); `escuchar` sigue siendo HTTP. No hay
  `Transfer-Encoding: chunked` en las peticiones que recibe.

### 25.4 Variantes con varios campos

Desde esta versión, una variante puede llevar **varios campos** y el `union` de la enumeración reserva una
estructura por variante. El liberador de cualquier enumeración con un campo de texto se genera y se usa
automáticamente.

## 26. Ampliación de la v1.9 — NORMATIVO

### 26.1 Resolución de nombres entre módulos

Dos módulos pueden definir funciones con el mismo nombre (`textos.de_entero` y `json.de_entero`). Una llamada
**sin calificar** dentro de un módulo resuelve primero a una función de **su propio módulo**; si no hay, al mapa
general (funciones del programa y de los módulos cargados). Desde fuera de un módulo, la llamada va calificada:
`textos.de_entero(x)`.

### 26.2 Las constantes no se mueven

Una `constante` de nivel superior no es una variable local: usarla no la vacía y no recibe propiedad. Copiar una
constante de texto a una variable deja una vista sin dueño, que no se libera.

### 26.3 Enumeraciones con texto por valor

Pasar por valor una enumeración que tiene un campo de texto **mueve** su propiedad: el origen queda vacío y no
debe liberarse. El mismo criterio que rige para `texto`, `Vector<T>` y `Caja<T>`.

## 27. Ampliación de la v1.10 — NORMATIVO

### 27.1 Vistas y copia

Un valor que viene de una **vista** —un campo (`a.nombre`), un elemento (`v[i]`) o `*prestamo`— no es dueño de
su búfer. Cuando ese valor se guarda o se pasa **por valor** a alguien que toma la propiedad (un campo de una
estructura, una variable, un parámetro que no es préstamo), el compilador lo **copia**. Si no, el dueño antiguo y
el nuevo liberarían el mismo búfer.

Esto se aplica a los tipos con dueño: `texto`, `Vector<T>`, `Mapa<A, B>`, `Caja<T>`, estructuras con campos con
dueño y enumeraciones con un campo de texto.

## 28. Ampliación de la v1.11 — NORMATIVO

### 28.1 Opcional de una clase

Un tipo `Clase?` es el opcional de una clase: guarda una referencia o nada. Se construye con `nulo` o con una
instancia, se comprueba con `== nulo` / `!= nulo` y se accede a un campo con `?.`:

```nooki
variable p = buscar(verdadero)
imprimir(p?.x ?? 0)
```

- El acceso plano `p.x` sobre un opcional no es válido: se usa `p?.x`.
- El opcional es dueño de la referencia cuando la hay: al salir de su ámbito libera el objeto.
- El acceso `?.` a un campo con dueño produce un opcional de ese campo (una vista; `??` copia).

## 29. Ampliación de la v1.12 — NORMATIVO

### 29.1 Alias de módulo

```nooki
importar textos como t

imprimir(t.de_entero(5))
```

- `importar modulo como alias` carga el módulo y da al alias el valor de su nombre.
- `alias.funcion(args)` resuelve a la función del módulo.
- El alias no se puede usar como nombre de variable conflictivo: una variable local con ese nombre tiene
  prioridad en la expresión.
- El alias también vale para tipos y enumeraciones: `t.Tipo` (§42).

### 29.2 Nombres importados sin calificar

```nooki
importar textos.{de_entero}

imprimir(de_entero(5))
```

- Cada nombre de la lista queda ligado a su módulo: una llamada sin calificar `de_entero(...)` va a la función
  de `textos`, aunque otro módulo cargado tenga una función con el mismo nombre.
- Dentro de un módulo, una función propia con el mismo nombre tiene prioridad.

### 29.3 Constructor y destructor

```nooki
clase contador {
    publico valor: entero

    constructor() {
        este.valor = 0
    }

    destructor() {
        // ...
    }
}
```

- `constructor()` se ejecuta en `nuevo Clase { ... }`, **después** de asignar los campos de la
  construcción.
- `destructor()` se ejecuta al liberar el objeto, **antes** de soltar sus campos.
- Ambos se buscan en la jerarquía de la clase (el más derivado que los defina).
- El constructor de la base se llama con `super(...)`; ver §30.1.
- Desde la v1.13 el constructor admite parámetros; el destructor sigue sin ellos.
- En el cuerpo se accede a los campos con `este.campo`.

## 30. Ampliación de la v1.13 — NORMATIVO

### 30.1 Constructores con parámetros

```nooki
clase animal {
    publico nombre: texto

    constructor(nombre: texto) {
        este.nombre = nombre
    }
}

clase perro hereda animal {
    publico raza: texto

    constructor(nombre: texto, raza: texto) {
        super(nombre)
        este.raza = raza
    }
}

variable p = nuevo perro("Rex", "labrador")
```

- `nuevo Clase(args)` llama al constructor con esos argumentos (aridad y tipos comprobados).
- `nuevo Clase { campos }` sigue siendo válido cuando la clase no tiene constructor con parámetros; si lo
  tiene, es error `NOK4003` y se sugiere la forma `nuevo Clase(...)`.
- `super(args)` llama al constructor de la clase base; `this` se pasa como la base.
- Un constructor o destructor **no** se sobrescribe ni entra en la tabla virtual. En la jerarquía, el
  constructor y el destructor que corren son los de la clase más derivada que los defina.
- El destructor no lleva parámetros (`NOK4003`).

### 30.2 Constantes de módulo

Una `constante` marcada `publico` en un módulo se ve en el archivo que lo importa sin calificar; las
constantes privadas no se ven.

### 30.3 Código nuevo

| Código | Significado |
|---|---|
| `NOK3014` | Acceso a un campo o método de un opcional; hay que usar `?.` |

## 31. Ampliación de la v1.14 — NORMATIVO

### 31.1 `json.quitar`

```nooki
variable texto_json = "{\"items\":[10,20,30]}" + ""
variable doc = json.analizar(&texto_json)
json.quitar(doc, "items", 1)    // quita el 20; verdadero
```

- `json.quitar(doc, ruta, indice) -> booleano`: quita el elemento `indice` de la lista (o el miembro
  `indice` del objeto) que hay en `ruta`, y suelta el nodo. La ruta vacía es el documento.
- Devuelve verdadero si lo quitó; falso si la ruta no existe o el índice está fuera de rango.

## 32. Ampliación de la v1.15 — NORMATIVO

### 32.1 Cabeceras por cabecera

```nooki
variable valor = http.cabecera(&cabeceras, "content-type")
```

- `http.cabecera(cabeceras, nombre) -> texto` devuelve el valor de la cabecera `nombre`, sin distinguir
  mayúsculas, y `""` si no está. `cabeceras` es el texto que dan `http.cabeceras` (servidor) o la variante
  `Respuesta(..., cabeceras)`.
- `http.responder_con(peticion, estado, cuerpo, cabeceras) -> vacio` contesta con esas cabeceras propias
  (sin `Content-Length` ni `Connection`, que los pone el servidor). `http.responder` mantiene
  `Content-Type: text/plain; charset=utf-8`.

### 32.2 Keep-alive

- Si la petición pide `Connection: keep-alive`, o es HTTP/1.1 sin `Connection: close`, la respuesta lleva
  `Connection: keep-alive` y la conexión sigue abierta: `http.atender` devuelve la siguiente petición que
  llegue por ella. Con `Connection: close` o HTTP/1.0 sin keep-alive, la respuesta lo dice y la conexión se
  cierra.
- El servidor guarda hasta 24 conexiones abiertas y un búfer por conexión para lo que llegue de más
  (peticiones encadenadas). Sin cupo, una conexión nueva se rechaza al cerrarla.
- `http.atender` no devuelve otra petición de una conexión mientras la anterior siga sin responder.
- El cliente (`http.pedir`/`http.traer`) sigue pidiendo una petición por conexión (`Connection: close`).

## 33. Ampliación de la v1.16 — NORMATIVO

### 33.1 `textos.de_url`

```nooki
textos.de_url("caf%C3%A9+con+leche")   // «café con leche»
```

- Decodifica el valor de un campo de formulario o de una URL: `+` es un espacio y `%XX` un byte. Si los
  bytes son una secuencia UTF-8, se juntan en un carácter.
- Un `%` que no va seguido de dos cifras hexadecimales, o una secuencia UTF-8 incompleta, se deja como está
  (el byte suelto, sin romper la salida).

### 33.2 Asignar a través de un préstamo mutable

```nooki
funcion poner(destino: &mutable texto) -> vacio {
    destino = "hola" + ""
}
```

- Asignar a un parámetro `&mutable T` escribe lo apuntado (no el puntero). En `&mutable texto` se reemplaza
  el texto apuntado; el búfer viejo lo suelta quien prestó la variable.
- Los cierres de una función son de esa función: un nombre local de otra función no choca con ellos.

## 34. Ampliación de la v1.17 — NORMATIVO

### 34.1 La especificación al día

Esta versión no cambia el lenguaje: quita de la especificación lo que ya no era cierto. Lo que figuraba
como pendiente y ya se implementa:

- `constructor` y `destructor` (§30).
- Devolver una clase por valor; lo que se copia al pasar por valor es una vista (§27).
- Opcionales de clase (`T?`, `?.`, `??`) (§28).
- `importar modulo como alias` (§29.1) y los nombres importados sin calificar (§29.2).
- Despacho por rasgo con `&Rasgo` (§18.28).
- Mover un campo a una colección deja el campo vacío (§18.35).
- Funciones `externo` que devuelven `texto`.
- `bucle`, `paso` y `sinosi`, que ya se usaban.
- `textos.de_url` y `json.quitar` (§31, §33).
- Ir a la definición y el formato en el LSP (§18.60, §18.61).

### 34.2 Lo que sigue sin implementarse

| Hueco | Estado |
|---|---|
| Volver a macOS | no se valida; está aparcado |

Siguen reservadas, sin sintaxis en la implementación, `abstracta` (clases abstractas), `Este` (tipo propio) y `flotante32` (flotante de 32 bits), de la especificación. Las demás palabras que la especificación reservaba para formas no implementadas ya no se reservan (§45, §46).

## 35. Ampliación de la v1.18 — NORMATIVO

### 35.1 `Transfer-Encoding: chunked`

El cliente de `http` entiende respuestas con trozos: junta los trozos y entrega el cuerpo sin los marcos
(`tamaño\r\n…\r\n`). Una respuesta sin `Content-Length` ni trozos se lee hasta que el servidor cierre.

### 35.2 Sesión de cliente

```nooki
variable sesion = http.conectar("127.0.0.1", 8080)
variable r = http.pedir_en(sesion, &metodo, &ruta, &cuerpo, &cabeceras)
http.cerrar_sesion(sesion)
```

- `http.conectar(host, puerto) -> entero`: abre una conexión y la deja lista para varias peticiones; `0` si
  no pudo.
- `http.pedir_en(sesion, metodo, ruta, cuerpo, cabeceras) -> respuesta_http`: manda una petición con
  `Connection: keep-alive` (salvo que las cabeceras digan otra cosa) y devuelve la respuesta. `ruta` es la
  parte que va tras el host (`/tareas`); si no empieza por `/`, se le pone.
- Si el servidor cerró la conexión (respuesta con `Connection: close` o cierre inesperado), la siguiente
  petición la vuelve a abrir. Se reintenta una vez.
- `http.cerrar_sesion(sesion) -> vacio`: cierra y suelta la conexión.
- `http.conectar_seguro(host, puerto) -> entero` es igual con TLS (§43).

### 35.3 Caducidad y cupo del servidor

- Las conexiones que llevan más de 30 s sin uso se cierran.
- Con las 24 conexiones ocupadas, la conexión inactiva más antigua se cierra para hacer sitio; si ninguna
  está inactiva, la conexión nueva se rechaza al cerrarla.

## 36. Ampliación de la v1.19 — NORMATIVO

### 36.1 Propiedades con `obtener` y `establecer`

```nooki
publico propiedad activo: booleano {
    obtener { retornar este.edad > 0 }
    establecer(valor) {
        si (valor) {
            este.edad = 1
        } sino {
            este.edad = 0
        }
    }
}
```

- `propiedad` admite dos formas: el cuerpo es el getter (`propiedad p: T { ... }`), o dentro van
  `obtener { ... }` y, opcionalmente, `establecer(valor) { ... }`.
- El parámetro de `establecer` puede llevar tipo (`establecer(valor: T)`) o no; sin tipo es el de la
  propiedad.
- Asignar a la propiedad (`p.activo = verdadero`) llama al `establecer` con el valor. La lectura sigue
  yendo al getter.
- Una propiedad sin `establecer` es de solo lectura: la asignación da `NOK3015`.
- Se admite en clases (receptor por referencia) y en estructuras (receptor por valor).

### 36.2 Código nuevo

| Código | Significado |
|---|---|
| `NOK3015` | Asignar a una propiedad que no tiene `establecer` |

## 37. Ampliación de la v1.20 — NORMATIVO

### 37.1 Métodos de tipos genéricos

```nooki
estructura par<T> {
    publico primero: T
    publico segundo: T

    publico funcion doble() -> T {
        retornar este.primero
    }

    publico funcion cambiar(valor: T) -> T {
        variable viejo: T = este.segundo
        este.segundo = valor
        retornar viejo
    }
}
```

- Cada combinación de tipos instancia también los métodos: `par<entero>` y `par<texto>` tienen su
  `doble` y su `cambiar` con `T` sustituido en parámetros, retorno, declaraciones del cuerpo y campos.
- En el cuerpo, `T` vale como cualquier tipo declarado (`variable x: T = ...`).
- La llamada `p.metodo(...)` sobre una instancia tiene el tipo de retorno con `T` sustituido.
- Los métodos se emiten con el nombre de la instancia (`nooki_parentero_doble`) y llevan prototipo.

### 37.2 Préstamos de cualquier variable

```nooki
funcion doblar(x: &mutable entero) -> vacio {
    *x = *x + *x
}

funcion leer(x: &entero) -> entero {
    retornar *x
}
```

- `&x` y `&mutable x` valen para cualquier variable (`entero`, `flotante`, `booleano`, `texto`, estructuras,
  clases, colecciones, cajas). Una expresión que no es un sitio da `NOK4008`.
- `*x` tiene el tipo de lo apuntado.
- Se escribe con `*x = ...`. Escribir a través de un `&` inmutable es `NOK4009`, con `*` o sin él.
- El préstamo que se pasa tiene que ser del mismo tipo de lo prestado (`NOK4002`); `&` no vale donde se pide
  `&mutable`. Los rasgos (`&Rasgo`) y las clases no se comparan así.

## 38. Ampliación de la v1.21 — NORMATIVO

### 38.1 PNG en `imagenes`

`imagenes.cargar` reconoce además de BMP un **PNG** sin entrelazar:

- Tipos de color 0 (gris), 2 (RGB), 3 (paleta), 4 (gris con alfa) y 6 (RGBA).
- Profundidades: 1, 2, 4, 8 y 16 en gris; 1, 2, 4 y 8 en paleta; 8 y 16 en RGB, gris con alfa y RGBA.
- Los cinco filtros de PNG (ninguno, Sub, Up, Average, Paeth).
- El descompresor DEFLATE (bloques sin comprimir, fijos y dinámicos) va dentro del compilador: no se
  enlaza contra zlib.
- El canal alfa se descarta (los píxeles son 0xRRGGBB, como en BMP).
- Un PNG **entrelazado (Adam7)**, con un tipo de color o profundidad no admitidos, o dañado, devuelve 0.

## 39. Ampliación de la v1.22 — NORMATIVO

### 39.1 `--emitir-c` con todas las capas

- El C que emite `--emitir-c` se basta solo también para programas que usan `tensor`, `tabla`, `autograd`,
  `redes`, `ventana`, `controles` o `hilos`: incluye sus capas C.
- Las funciones externas de esas capas devuelven exactamente lo que declaran sus módulos (`long long` para
  `entero`, `int` para `booleano`, `double` para `flotante`).
- La capa de IA usa el `nooki_vector_flotante` del preludio: su unidad de compilación incluye la cabecera
  del preludio y no una «vista» aparte.
- Un préstamo `&T` en una declaración `externo` viaja como `const T*`.
- Los nombres internos de la capa de hilos llevan prefijo (`nooki_hilo_trabajo`, `nooki_hilo_trampolin`,
  `nooki_hilo_canal`) para no chocar con una función del programa llamada `trabajo`, `trampolin` o `canal`.

## 40. Ampliación de la v1.23 — NORMATIVO

### 40.1 Resaltado semántico en el LSP

- `textDocument/semanticTokens/full` existe y devuelve `{ "data": [...] }`; `initialize` anuncia
  `semanticTokensProvider` con `full` y la leyenda descrita en §18.62.
- Los tokens cubren declaraciones y usos de funciones, métodos, clases, estructuras, enumeraciones,
  variantes, rasgos, alias de tipo, campos, propiedades, parámetros, variables, constantes, parámetros de
  tipo y módulos (ver §18.62 para la lista exacta).
- Con errores de sintaxis o de léxico se devuelven los tokens reconocidos hasta el error; sin tokens del
  léxico, `{ "data": [] }`.

## 41. Ampliación de la v1.24 — NORMATIVO

### 41.1 La duración del préstamo guardado en una variable

- `variable d: &Clase = &p` (o `&Rasgo`) guarda el préstamo en `d`; dura lo que `d`: hasta el final del
  ámbito de `d`.
- Mientras el préstamo viva, `p` no se puede mover ni reasignar (`NOK5007`); el aviso nombra la variable que
  guarda el préstamo.
- El préstamo se pasa a otra variable con `variable e = d`: `e` pasa a ser la que lo guarda y `d` queda
  movida (`NOK5001` si se usa).
- La variable que guarda un préstamo no se reasigna (`NOK5009`); `d = &q` y `d = otro` son `NOK5009`.
- Un préstamo no se presta (`&d` es `NOK4008`) ni se devuelve desde la función (`NOK5006`).
- La duración es léxica: el préstamo se conserva hasta cerrar el ámbito, aunque la variable no se vuelva a
  usar.

## 42. Ampliación de la v1.25 — NORMATIVO

### 42.1 Nombres de módulo para tipos y enumeraciones

```nooki
usar figuras
usar mapas

variable a: figuras.punto = figuras.punto { x: 3, y: 4 }
variable b: mapas.punto = mapas.punto { x: 1, y: 2 }
variable c: figuras.color = figuras.color.rojo
```

- Un tipo o una enumeración de un módulo se nombra `modulo.tipo`; con `importar modulo como alias` vale
  `alias.tipo`.
- Los nombres calificados valen en anotaciones, construcciones (`modulo.tipo { ... }`), `nuevo modulo.clase`
  (con campos o con constructor), accesos a variantes (`modulo.color.rojo`) y patrones (`caso
  modulo.color.rojo`).
- Sin calificar:
  - dentro de un módulo, el tipo del propio módulo tiene prioridad;
  - después, el del programa;
  - si no, el del único módulo que lo defina.
- Si dos módulos lo definen y no se califica, es `NOK3016`. Un tipo privado (sin `publico`) de otro módulo es
  `NOK3009`.
- Los nombres de C de un tipo o una enumeración de módulo llevan el módulo por delante
  (`nooki_modulo_color`, `NOOKI_MODULO_COLOR_ROJO`), así que dos módulos pueden tener tipos y variantes
  homónimos.

## 43. Ampliación de la v1.26 — NORMATIVO

### 43.1 HTTPS en el cliente

```nooki
variable url = "https://example.com/estado" + ""
variable r = http.traer(&url)
variable sesion = http.conectar_seguro(&host, 443)
```

- `http.pedir` y `http.traer` aceptan `https://host[:puerto]/ruta`; el puerto por defecto es 443.
- El certificado del servidor se valida contra el almacén del sistema y el nombre del host tiene que
  coincidir. Si no, la petición devuelve `Fallo` (no se manda la petición).
- `http.conectar_seguro(host, puerto) -> entero` es como `http.conectar` pero con TLS; `pedir_en` y
  `cerrar_sesion` valen igual.
- El servidor también puede hablar TLS: `escuchar_seguro` (§50). `escuchar` sigue siendo HTTP.
- Se usa la librería TLS del sistema: OpenSSL en Unix (`libssl`/`libcrypto`) y SChannel en Windows. El
  programa generado se enlaza con esas bibliotecas cuando usa `http` (`-lssl -lcrypto` /
  `-lsecur32`); el C que imprime `--emitir-c` necesita las mismas.
- En Unix los certificados de confianza son los de OpenSSL: `SSL_CERT_FILE` y `SSL_CERT_DIR` deciden
  dónde se buscan.
- Se habla TLS 1.2 o superior.

## 44. Ampliación de la v1.27 — NORMATIVO

### 44.1 Estructuras de C en `externo`

```nooki
externo estructura intervalo {
    publico inicio: entero
    publico fin: entero
}

externo funcion consumir(p: &intervalo) -> entero
```

- `externo estructura N { campos }` declara la forma de un `struct` de C: conserva el nombre de C (`N` es
  `struct N`) y los campos van en el mismo orden que en C.
- Los campos pueden ser escalares: `entero` (`long long`), `flotante` (`double`), `booleano` (`int`),
  `caracter` (`char`), u otra `externo estructura` (§49.1). Otro tipo es `NOK3017`.
- La estructura es un tipo normal de Nooki: se construye con `N { campo: valor }`, se copia por valor y
  se presta con `&`. En las firmas `externo` viaja como `struct N`; un préstamo `&N` como
  `const struct N*`.
- Los campos llevan `publico`; sin eso son privados.
- El compilador no comprueba que el layout coincida con el de la biblioteca: si no coincide, el
  comportamiento es indefinido.

### 44.2 Elegir biblioteca

```nooki
externo "m" funcion sqrt(x: flotante) -> flotante
```

- `externo "lib" funcion ...` añade `-llib` al enlace del programa. `"C"` (o nada) es la biblioteca de C,
  que ya está enlazada.
- El nombre de la biblioteca solo puede llevar letras, cifras, `_`, `-`, `+` y `.`; otro es `NOK2002`.
- Varias declaraciones pueden pedir bibliotecas distintas: cada una se enlaza una vez.
- Con `--emitir-c` hay que añadir `-llib` a mano al compilar el C.
- La biblioteca vale para las funciones; escribir `externo "lib" estructura` es `NOK2002`.

## 45. Ampliación de la v1.28 — NORMATIVO

### 45.1 Palabras reservadas que se liberan

- La implementación deja de reservar once palabras que no tenían sintaxis: `modulo`, `donde`, `es`,
  `intentar`, `atrapar`, `finalmente`, `lanzar`, `asincrono`, `esperar`, `macro` y `mixin`. Ahora pueden
  usarse como nombres de variables, parámetros, funciones, tipos y campos.
- `union` sigue reservada en la v1.28 porque es palabra clave de C y el generador emite los nombres de
  variables y campos tal cual; la v1.29 la libera escapando esos nombres (§46).
- Siguen reservadas las 74 palabras de §2.3 (53 palabras clave y 21 tipos). Las formas de la
  especificación que usaban las palabras liberadas (la declaración `modulo`, las cláusulas `donde`, `es`,
  el manejo de errores con `intentar`/`atrapar`/`finalmente`/`lanzar`, `asincrono`/`esperar`, macros y
  `mixin`) no forman parte de la implementación.

## 46. Ampliación de la v1.29 — NORMATIVO

### 46.1 Identificadores que son palabras clave de C

- `union` deja de estar reservada: es un identificador normal en cualquier posición (campo, variable,
  parámetro, variante, método, ligadura, parámetro de lambda o variable de bucle).
- En el C generado, una variable, un parámetro, un campo o una variante cuyo nombre es palabra clave de C
  se emite con el prefijo `nooki_id_` (`union` → `nooki_id_union`). Así valen como nombres `int`, `long`,
  `union`, `for`…, que antes rompían el C generado con `NOK6002`.
- Las funciones y los tipos ya llevan prefijo (`nooki_`, `nooki_<modulo>_`). El nombre de una
  `externo estructura` que sea palabra clave de C se prefija igual (`union` → `struct nooki_id_union`).
- La tabla virtual de clases y rasgos y el despacho por tabla de rasgo usan el mismo escape.
- Total de palabras reservadas: 73 (52 palabras clave y 21 tipos).

## 47. Ampliación de la v1.30 — NORMATIVO

### 47.1 Copiar una estructura conserva su tipo

- `variable b = a`, con `a` una estructura o un campo suyo (también `externo estructura`), recuerda el
  tipo: `b` se puede prestar (`&b`) y pasar por valor (`f(b)`) igual que `a`.
- Antes solo la construcción y el retorno de una llamada recordaban el tipo, así que pasar `b` por
  valor daba `NOK4002` («otro tipo»).

## 48. Ampliación de la v1.31 — NORMATIVO

### 48.1 Reasignar una variable de clase

- `p = nuevo X { … }` (o `p = llamada()`) suelta el objeto que `p` tenía antes de asignar el nuevo.
- `p = q`, con `q` otra variable de clase dueña, es un **movimiento**: `q` queda vacía y usarla como
  valor después es `NOK5001`. `p = p` no hace nada.

## 49. Ampliación de la v1.32 — NORMATIVO

### 49.1 Estructuras de C dentro de otras

- Un campo de una `externo estructura` puede ser otra `externo estructura`, además de un escalar.
- El orden de declaración no importa: el generador emite las estructuras de C en orden de dependencia.
  Una que se contiene a sí misma, directa o indirectamente, no se traduce (`NOK6003`).
- `NOK3017` es el error de un campo que no es escalar ni otra `externo estructura`.
- Se accede igual que a los escalares (`r.origen.a`) y se copia por valor con el resto de la estructura.

## 50. Ampliación de la v1.33 — NORMATIVO

### 50.1 Servidor TLS

```nooki
variable servidor = http.escuchar_seguro(8443, &certificado, &clave)
```

- `http.escuchar_seguro(puerto, &certificado, &clave) -> entero` abre un servidor como `escuchar`, pero
  cada conexión habla TLS. Devuelve `0` si no pudo abrir (certificado o clave ilegibles, contraseña
  equivocada...).
- `atender`, `responder`, `responder_con`, `cerrar` y las funciones de consulta valen igual. No se pide
  certificado al cliente.
- En Unix `certificado` y `clave` son archivos PEM. En Windows `certificado` es un PFX (PKCS#12) y
  `clave` su contraseña. Se habla TLS 1.2 o superior con la librería del sistema (OpenSSL / SChannel).
- El programa que usa `http` en Windows se enlaza también con `crypt32` (`-lcrypt32`); en Unix sigue
  necesitando `-lssl -lcrypto`.

## 51. Ampliación de la v1.34 — NORMATIVO

### 51.1 Recomendador de juguete — INFORMATIVO

- Esta versión no cambia el lenguaje. Añade el ejemplo ejecutable `ejemplos/20-recomendador/`: lee un
  CSV sintético, normaliza, aparta una parte para prueba, entrena una red de dos capas ocultas, la
  evalúa, guarda el modelo y lo usa para recomendar un nivel de seguimiento (MANUAL §23).
- La aplicación tiene cuatro modos: prueba automática (sin argumentos), `entrenar`, `ventana` y
  `recomendar`.

### 51.2 Asignar una vista de texto copia — NORMATIVO

- Asignar a una variable o a un campo de tipo `texto` un valor que es una **vista** de otro (un campo, un
  elemento o `*prestamo`) copia el texto: el dueño conserva el suyo.
- Antes el C generado se adueñaba del búfer de la vista y el original quedaba colgando; al reasignar el
  campo o al repintar un `campo` de la interfaz se liberaba dos veces.
- Asignar un `texto` desde una variable lo mueve (`NOK5001` si se usa después); desde una llamada o una
  construcción fresca se adopta el valor.
- En una construcción, solo se mueve lo que se pasa **directo** a un campo o parámetro con dueño.
  Pasar `&variable` o usar la variable dentro de una concatenación no la vacía.

## 52. Ampliación de la v1.35 — NORMATIVO

### 52.1 Redes configurables

```nooki
variable datos = redes.conjunto(5, 3)
redes.conjunto_clase(datos, &x, 2)
variable red = redes.clasificador(5, 3, 7)
redes.agregar_capa(red, 32, "relu")
redes.agregar_capa(red, 16, "tanh")
redes.optimizador(red, "adam", 0.001)
redes.lotes(red, 32)
redes.regularizacion(red, 0.0001, 0.2)
redes.parada(red, 10, 0.001)
redes.entrenar_validando(red, datos, validacion, 1000)
```

- `redes.clasificador(entradas, clases, semilla) -> entero` y
  `redes.regresor(entradas, salidas, semilla) -> entero` crean una red sin capas ocultas: la primera con
  salida softmax y pérdida de entropía, la segunda con salida lineal y error cuadrático medio.
  `redes.agregar_capa(red, neuronas, activacion)` añade capas ocultas antes de la salida; la activación
  es `lineal`, `sigmoide`, `tanh` o `relu` (softmax solo en la salida).
- `redes.salida(red, activacion)` y `redes.perdida(red, nombre)` eligen la activación final y la
  pérdida. Combinaciones válidas: `softmax` con `entropia`, `sigmoide` con `binaria`, y `lineal`,
  `sigmoide`, `tanh` o `relu` con `mse`.
- `redes.optimizador(red, nombre, tasa)` acepta `sgd`, `momento`, `rmsprop` o `adam`.
  `redes.lotes(red, n)` fija el tamaño de lote. `redes.regularizacion(red, l2, dropout)` aplica L2 a los
  pesos y dropout a las capas ocultas. La semilla decide inicialización, barajado y máscaras de dropout:
  el mismo programa da el mismo resultado.
- `redes.parada(red, paciencia, mejora)` configura la parada temprana de
  `redes.entrenar_validando(red, entrenamiento, validacion, vueltas)`, que restaura los pesos de la
  mejor época. `redes.pesos_clase(red, &pesos)` pondera las clases en la entropía cruzada.
- Los datos van en un conjunto aparte: `redes.conjunto(entradas, salidas)`,
  `redes.conjunto_clase(conjunto, &x, clase)`, `redes.conjunto_fila(conjunto, &x, &y)`,
  `redes.conjunto_filas(conjunto)` y `redes.liberar_conjunto(conjunto)`. La red no guarda las muestras.
  `redes.entrenar_conjunto(red, conjunto, vueltas)` devuelve las épocas hechas o `-1` si algo no cuadra.
- `redes.error_conjunto`, `redes.exactitud`, `redes.clasificar`, `redes.valores` y
  `redes.probabilidades` evalúan y consultan. `redes.comprobar_gradiente(red, conjunto)` devuelve el
  error relativo máximo entre el gradiente analítico y una diferencia finita (con ReLU en 0 la derivada
  no existe y puede no cuadrar).
- `redes.guardar_modelo(red, ruta)` guarda pesos y configuración sin muestras;
  `redes.guardar_modelo_con_datos(red, conjunto, ruta)` guarda además el conjunto;
  `redes.cargar_modelo(ruta)` lo recupera y `redes.conjunto_de_modelo(red)` devuelve el conjunto incluido
  (si lo hay; es de la red) o `0`. `redes.liberar_red(red)` libera todo.
- Los topes de las redes clásicas (64 entradas u ocultas, 16 clases, dos capas ocultas del mismo ancho,
  semilla fija) desaparecen: las capas son dinámicas y solo se comprueban tamaños para no desbordar.
- `redes.nueva`, `redes.nueva_clases` y `redes.nueva_profunda` siguen existiendo con su comportamiento
  clásico, incluidas las muestras guardadas en el modelo.

## 53. Ampliación de la v1.36 — NORMATIVO

### 53.1 Azar reproducible

El módulo `aleatorio` guarda un generador xorshift de 64 bits:

- `semilla(n) -> vacio` fija el estado. La misma semilla y las mismas llamadas producen la misma
  secuencia.
- `numero(desde, hasta) -> entero` es uniforme en el intervalo cerrado `[desde, hasta]`; si
  `hasta < desde`, se intercambian. `decimal() -> flotante` es uniforme en `[0, 1)`.
- `normal(media, desviacion) -> flotante` es una normal aproximada (suma de doce uniformes).
- `barajar(&Vector<flotante>)`, `barajar_enteros(&Vector<entero>)` y
  `barajar_textos(&Vector<texto>)` barajan en el sitio con Fisher-Yates usando el generador global.
- Los nombres `numero` y `decimal` se usan porque `entero` y `flotante` son palabras reservadas.

### 53.2 Más funciones de `redes`

- `conjunto_entradas(conjunto)` y `conjunto_salidas(conjunto)` devuelven las dimensiones.
  `conjunto_entrada(conjunto, fila, indice)` y `conjunto_salida(conjunto, fila, indice)` leen un
  valor; fuera de rango devuelven `0.0`.
- `conjunto_clase_de(conjunto, fila)` devuelve `0` o `1` si hay una sola salida, y el índice del
  valor mayor en otro caso.
- `subconjunto(conjunto, &indices) -> entero` crea un conjunto nuevo con las filas indicadas, o `0`
  si un índice no vale.
- `clasificar_fila(red, conjunto, fila)`, `probabilidad_fila(red, conjunto, fila, clase)` y
  `prediccion_fila(red, conjunto, fila, salida)` evalúan una fila sin construir un vector.
- `clonar(red) -> entero` copia en profundidad pesos, sesgos, configuración y estado del optimizador.
  No copia el conjunto que un modelo guardado pudiera traer dentro.
- `tipo_perdida(red) -> entero` devuelve `0` para entropía, `1` para binaria y `2` para MSE.

### 53.3 Preparación de datos y métricas (`ml`)

- `partir(conjunto, proporcion, semilla) -> particion` reparte las filas en `entrenamiento` y
  `prueba` tras barajarlas. El número de filas de entrenamiento es `truncar(n * proporcion)`
  limitado a `[1, n-1]`. `estratificar` hace lo mismo clase a clase (conjuntos de clasificación);
  si el reparto deja un lado vacío o hay menos de dos clases, recurre a `partir`.
- `validacion_cruzada(red, conjunto, pliegues, vueltas, semilla) -> Vector<flotante>` baraja las
  filas, forma `pliegues` partes y, en cada una, clona `red`, entrena con el resto y anota la
  exactitud sobre la parte reservada. Devuelve la exactitud de cada pliegue en orden, o `-1.0` si
  no se pudo preparar. Debe pasarse una red configurada (normalmente sin entrenar). Con regresión
  la exactitud no aplica y los valores son `-1.0`.
- Las particiones y la validación cruzada usan un generador local (Park-Miller) y no alteran el
  estado global de `aleatorio`.
- `ml` declara `usar datos` para el puente con DuckDB; el motor solo se carga al usarlo.

Normalización y faltantes:

- `ajustar_minmax(conjunto) -> normalizador` y `ajustar_z(conjunto) -> normalizador` aprenden
  mínimos/máximos o media/desviación por columna. Los faltantes (NaN) se ignoran; una columna sin
  datos queda con media `0`, desviación `0`, mínimo `0` y máximo `1`.
- `aplicar(norm, &x) -> Vector<flotante>`, `aplicar_conjunto(norm, conjunto) -> entero`: aplican los
  parámetros aprendidos. Un faltante se reemplaza por la media de su columna; un rango o una
  desviación nula producen `0`.
- `faltante() -> flotante` devuelve un NaN; `es_faltante(v)` lo reconoce.
  `imputar_medias(conjunto) -> entero` devuelve un conjunto nuevo con cada faltante reemplazado
  por la media de su columna (calculada sin contar los faltantes).
- `uno_caliente(clase, clases) -> Vector<flotante>`, `clase_de(&x) -> entero` y
  `pesos_balanceados(conjunto) -> Vector<flotante>` (peso `n / (clases * frecuencia)`, `0` en
  clases ausentes).

Métricas:

- `exactitud(red, conjunto)` equivale a `redes.exactitud`.
  `matriz_confusion(red, conjunto) -> Vector<entero>` es plana, fila = clase real y columna =
  predicha; queda vacía si la red no es de clasificación.
- `sensibilidad`, `especificidad`, `precision`, `f1` reciben la clase; `exactitud_balanceada` es la
  media de las sensibilidades de las clases con ejemplos. `auc` y `brier` son de una clase contra
  el resto. En `entropia` el número de clases es `salidas`; en `binaria` de una salida se
  consideran dos clases. Los denominadores nulos devuelven `0.0`; `auc` devuelve `-1.0` si falta
  una de las dos partes; `brier` devuelve `-1.0` si no es clasificación.
- `mae`, `rmse` y `r2` exigen pérdida MSE (si no, devuelven `-1.0`). `r2` es global: `1 - SSE/SST`
  sobre todos los valores; si `SST` es cero, devuelve `0.0`.

### 53.4 CSV y puente con DuckDB

- `csv.a_linea(&campos, &separador) -> texto` une los campos y entrecomilla (doblando las comillas
  internas) los que contienen el separador, una comilla o un salto de línea.
- `csv.escribir(&ruta, &filas) -> booleano` escribe una fila por línea con salto final; devuelve
  `falso` si no puede escribir.
- `ml.conjunto_de_tabla(tabla: datos.Tabla, &entradas, &salidas) -> entero` crea un conjunto con
  las columnas indicadas (por índice) de una tabla de DuckDB.
  `ml.conjunto_clase_de_tabla(tabla, &entradas, columna, clases)` crea un conjunto de clasificación
  leyendo la clase de esa columna. Ninguna de las dos libera la tabla.

### 53.5 Corrección de tipos en parámetros vectoriales

Un parámetro `&Vector<flotante>` (o `Vector<flotante>`) conserva ahora el tipo de sus elementos:
`obtener` devuelve `flotante`. Antes se trataba como `entero` dentro del cuerpo, lo que
truncaba los valores en funciones propias. El cambio es obligatorio para implementaciones que
declaren `ml` y para las funciones de usuario que reciben vectores de flotantes.

## 54. Ampliación de la v1.37 — NORMATIVO

### 54.1 Tensor flotante (`tensorf`)

- Un tensor de `tensorf` tiene rango, forma (dimensiones), total de elementos, precisión (32 o 64) y
  datos en orden de fila mayor. El rango va de 0 a 16; las dimensiones son enteras positivas y su
  producto no puede pasar de 100 000 000. Un tensor de rango 0 tiene forma vacía y un elemento. Los
  constructores devuelven 0 si algo no cumple.
- `ceros(forma, precision)`, `lleno(forma, valor, precision)`, `identidad(lado, precision)` y
  `desde(datos, forma, precision)` crean tensores nuevos; `desde` exige que `datos.largo()` sea el
  total. La precisión es 32 o 64 bits y se guarda de verdad en ese ancho.
- `rango`, `total`, `precision`, `dim(t, i)` y `forma(t)` consultan. `leer_plano`, `poner_plano`,
  `leer(t, &indices)` y `poner(t, &indices, valor)` acceden; un índice fuera de rango devuelve `0.0`
  o se ignora, y un tensor de rango 0 se indexa con un vector vacío. `a_escalar(t)` devuelve el
  elemento si el total es 1 y `0.0` en otro caso; `a_vector(t)` devuelve los datos en orden de fila
  mayor.
- `reformar(t, forma)` exige el mismo total y devuelve un tensor nuevo con los mismos datos;
  `transpuesta(t)` invierte el orden de los ejes. Ninguna operación comparte datos: todas devuelven
  un tensor nuevo que se libera con `liberar`.
- `suma`, `resta`, `multiplicacion` y `division` actúan elemento a elemento con broadcasting por la
  derecha (dimensiones iguales o una de ellas 1; un tensor de rango 0 se difunde a cualquier forma).
  `escalar` multiplica y `sumar_escalar` suma un flotante.
- `producto(a, b)` es el producto matricial con las convenciones de NumPy: un vector se promociona a
  fila o columna, las dimensiones de lote se difunden y el resultado omite las dimensiones añadidas;
  vector por vector da un tensor de rango 0. Dimensiones incompatibles dan 0.
- `suma_total`, `media`, `minimo`, `maximo`, `varianza` y `desviacion` reducen todo el tensor
  (varianza y desviación poblacionales). `suma_eje`, `media_eje`, `maximo_eje` y `minimo_eje`
  reducen el eje indicado (negativo cuenta desde el final) y quitan ese eje; un eje inválido da 0.
- `relu`, `sigmoide` y `tanh` se aplican elemento a elemento; `softmax` actúa sobre la última
  dimensión. `sigmoide` y `tanh` son estables en los extremos y `softmax` resta el máximo antes de
  exponenciar. `softmax` exige rango al menos 1.
- Precisión: las operaciones binarias y el producto matricial promocionan a 64 si algún operando es
  64 y a 32 si ambos son 32; `escalar`, `sumar_escalar`, las activaciones, `reformar`, `transpuesta`
  y las reducciones por eje conservan la precisión; las reducciones globales devuelven `flotante`
  (doble). `a_precision(t, p)` copia redondeando a 32 o 64.
- La división sigue IEEE 754: dividir por cero produce infinito o NaN, sin pánico.
- El módulo `tensor` (matrices de enteros en milésimas) y el módulo `autograd` (escalar) no cambian.

## 55. Ampliación de la v1.38 — NORMATIVO

### 55.1 Autograd sobre tensores (`autogradf`)

- Un nodo de `autogradf` envuelve un tensor flotante. `hoja(t)` crea una hoja con una **copia** de
  `t`; el tensor original sigue siendo del llamante. `fijar(nodo, t)` cambia el valor de una hoja por
  una copia y limpia su gradiente; devuelve falso si el nodo no es hoja. Tras `fijar` hay que construir
  un grafo nuevo: las operaciones ya creadas conservan sus valores calculados.
- `valor(nodo)` y `gradiente(nodo)` devuelven **copias** que se liberan con `tensorf.liberar`;
  `gradiente` devuelve 0 si no se ha ejecutado `atras`. `valor_escalar(nodo)` devuelve el único
  elemento si el total es 1 y `0.0` en otro caso; `es_hoja(nodo)` consulta si es una hoja.
- Operaciones diferenciables: `suma`, `resta`, `multiplicacion`, `division`, `producto`, `relu`,
  `sigmoide`, `tanh`, `softmax`, `transpuesta`, `escalar`, `sumar_escalar`, `suma_total`, `media`,
  `suma_eje`, `media_eje`, `maximo_eje`, `minimo_eje`, `reformar` y `a_precision`. El valor de cada nodo
  coincide con el de la operación homónima de `tensorf`; los fallos devuelven 0.
- `atras(nodo)` borra los gradientes de todos los nodos vivos y propaga desde `nodo`. El gradiente de
  la raíz se siembra con `1.0` en todos sus elementos (equivale a derivar la suma de las salidas; si la
  raíz es un escalar, es `1.0`). No libera nodos; un `atras` posterior vuelve a limpiar los gradientes.
- Los gradientes se guardan con la precisión del valor de su nodo. Las contribuciones se reducen a la
  forma y precisión del padre, sumando las dimensiones que se difundieron. `suma_total` y `media`
  producen un tensor de rango 0 en precisión 64; las reducciones por eje conservan la precisión.
- El gradiente de `producto` sigue las convenciones de NumPy: vectores 1D y broadcasting de lotes.
  El de `maximo_eje`/`minimo_eje` va a la primera posición que alcanza el máximo o el mínimo. El de
  `reformar` y `transpuesta` deshace la forma; el de `a_precision` redondea el gradiente a la
  precisión del padre.
- `marca()` devuelve una marca opaca del grafo actual; `soltar_hasta(marca)` libera los nodos creados
  después de esa marca y sus tensores, dejando vivos los anteriores. `liberar(nodo)` libera todos los
  nodos y sus tensores; los manejadores dejan de ser válidos. Una marca deja de valer si se liberan
  los nodos a los que apunta.
- Las hojas, los valores y los gradientes son tensores de `tensorf`; se aplican los mismos límites de
  rango y total. El módulo `autograd` escalar y el módulo `tensorf` no cambian.

## 56. Ampliación de la v1.39 — NORMATIVO

### 56.1 Capas y modelos secuenciales (`capas`)

- Una capa es un manejador opaco de `capas`. `densa(entradas, salidas, semilla)` crea una capa
  densa en precisión 64 con pesos de forma `(entradas, salidas)` y sesgo de forma `(salidas)`. Los
  pesos se inicializan con Xavier uniforme a partir de una semilla local; el sesgo empieza en cero.
  La misma terna de argumentos produce los mismos tensores. `relu()`, `sigmoide()`, `tanh()` y
  `softmax()` crean capas de activación sin parámetros.
- `dropout(tasa, semilla)` crea una capa que, en modo de entrenamiento, multiplica cada elemento por
  una máscara de 0 o `1/(1-tasa)` generada con su semilla local; `0 <= tasa < 1`. `modo(objeto,
  entrenar)` activa o desactiva el dropout recursivamente; las capas nuevas empiezan entrenando. En
  modo de evaluación, `adelante` devuelve el nodo de entrada sin cambios.
- `secuencial()` crea un modelo vacío. `agregar(modelo, capa)` añade una capa al final; no se admiten
  modelos dentro de modelos ni la misma capa dos veces. Si devuelve verdadero, el modelo pasa a ser
  dueño de la capa. `adelante(objeto, x)` aplica una capa o un modelo secuencial sobre un nodo de
  `autogradf` y devuelve el nodo de salida; un modelo vacío devuelve `x`.
- Las capas densas usan las operaciones de `autogradf`: `producto(x, pesos) + sesgo`. Las capas de
  activación usan `relu`, `sigmoide`, `tanh` y `softmax` de `autogradf`. El dropout multiplica por un
  nodo hoja que contiene la máscara; ese nodo pertenece al grafo y se libera con él.
- `parametros(objeto)` devuelve los nodos hoja de `autogradf` que son parámetros de la capa o del
  modelo: por cada densa, primero los pesos y luego el sesgo; las activaciones y el dropout no
  aportan parámetros. Los nodos no se liberan desde `capas`; pertenecen al grafo de `autogradf`.
- `descenso(objeto, tasa)` ejecuta un paso de descenso de gradiente (SGD) sobre los parámetros densos
  usando los gradientes calculados por `autogradf.atras`; devuelve cuántos tensores de parámetros
  actualizó. No guarda estado de optimizador. Después de actualizar hay que construir un grafo nuevo.
- `liberar(objeto)` libera la estructura de la capa y, en un modelo, las capas que contiene. No libera
  los nodos de `autogradf` ni sus tensores: eso se hace con `autogradf.liberar` o con
  `autogradf.marca`/`soltar_hasta`. Las capas y sus parámetros deben crearse antes de tomar una marca;
  una marca solo debe liberar el grafo de cada paso.

## 57. Ampliación de la v1.40 — NORMATIVO

### 57.1 Propiedad de vectores y mapas

- Asignar una colección (`Vector<T>` o `Mapa<...>`) desde una llamada libera el búfer anterior del
  destino; el valor devuelto por la llamada se evalúa antes de soltar el destino. Asignar una
  colección desde otra variable o campo sigue siendo un movimiento que vacía el origen, y la
  autoasignación (`v = v`) no libera ni mueve nada. Los mapas vacían su campo `cubetas`; los
  vectores de estructuras usan el mismo ayudante `_asignar`.
- Un vector o mapa devuelto por una llamada que se presta con `&` a un parámetro
  (`&f()`, `&Vector<T>.nuevo()`, `&tensorf.forma(x)`) se materializa en un temporal de la sentencia
  y se libera al final de esta. El destinatario lo recibe como préstamo y no se convierte en su
  dueño. Esto elimina la fuga de búferes en los préstamos de temporales con dueño.

### 57.2 Extremos globales en `autogradf`

- `autogradf.maximo(nodo)` y `autogradf.minimo(nodo)` añaden un nodo escalar de rango 0 y precisión 64
  cuyo valor coincide con `tensorf.maximo` y `tensorf.minimo`. En `atras`, la contribución se envía a
  la primera posición que alcanza el máximo o el mínimo; las demás posiciones reciben cero. Si hay
  empate, gana la primera.

### 57.3 Capas densas con precisión configurable

- `capas.densa_precision(entradas, salidas, semilla, precision)` crea una capa densa con pesos y
  sesgo en precisión 32 o 64; cualquier otro valor devuelve 0. `capas.densa` sigue siendo la variante
  de precisión 64. Los pesos conservan la inicialización Xavier uniforme por semilla y el sesgo
  empieza en cero.
- Al aplicar una capa densa, si el nodo de entrada no tiene la precisión de sus pesos se inserta una
  conversión de precisión; la salida y los gradientes de la capa quedan en la precisión de los pesos.
  Las activaciones y el dropout conservan la precisión de su entrada.

## 58. Ampliación de la v1.41 — NORMATIVO

### 58.1 Operaciones de forma y reunión en `tensorf`

- `tensorf.rebanar(t, eje, inicio, fin)` conserva el rango y el eje, con longitud `fin - inicio` en
  ese eje; exige `0 <= inicio < fin <= dimension`. `tensorf.tomar(t, eje, indice)` elige un índice y
  elimina el eje. Ambos aceptan ejes negativos, devuelven un tensor nuevo y fallan con 0 si el eje o
  el rango no valen. Conservan la precisión.
- `tensorf.concatenar(a, b, eje)` exige el mismo rango, dimensiones iguales salvo en el eje, y
  devuelve la suma de longitudes en ese eje. La precisión de salida es la mayor de las dos entradas.
- `tensorf.reunir(tabla, indices)` reúne filas de `tabla` según `indices`. `tabla` tiene rango al menos
  1; `indices` es un tensor flotante con valores enteros en `[0, tabla.forma[0])`; la salida tiene
  forma `indices.forma + tabla.forma[1..]` y la precisión de `tabla`. Un índice fuera de rango o no
  entero devuelve 0. Se admiten tablas de rango 1 e índices de rango 0.
- `tensorf.im2col(t, kh, kw, paso_h, paso_w, relleno_h, relleno_w)` exige una entrada de rango 4 en
  formato NHWC `(N, H, W, C)`, kernel y pasos positivos y relleno no negativo. Devuelve forma
  `(N, out_h * out_w, kh * kw * C)` con `out_h = (H + 2*relleno_h - kh)/paso_h + 1` y análogo para
  `out_w`; las celdas de relleno valen cero. Devuelve 0 si el kernel no cabe o se superan los límites.
  Conserva la precisión.
- Todas devuelven tensores nuevos (no vistas) y respetan los límites de rango 16 y 100 000 000
  elementos.

### 58.2 Autograd de las operaciones nuevas

- `autogradf.rebanar`, `tomar`, `concatenar`, `reunir` e `im2col` tienen la misma forma, valores y
  errores que sus homónimas de `tensorf`, y añaden nodos al grafo.
- El gradiente de `rebanar` coloca el gradiente de la rebanada en la región correspondiente y deja
  ceros fuera; el de `tomar` hace lo mismo en el índice elegido. El de `concatenar` reparte el
  gradiente entre las dos entradas. El de `reunir` acumula las filas en la tabla (los índices no
  reciben gradiente); si un índice se repite, sus contribuciones se suman. El de `im2col` deshace la
  ventana sumando cada posición en la entrada, sin contribuir en las celdas de relleno.
- Las contribuciones se reducen a la forma y precisión de cada padre como en el resto de
  `autogradf`; las operaciones se liberan con `liberar` o con `marca`/`soltar_hasta`.

## 59. Ampliación de la v1.42 — NORMATIVO

### 59.1 Intercambio de los dos últimos ejes

- `tensorf.transpuesta_ultimos(t)` exige rango al menos 2 e intercambia los dos últimos ejes; la
  precisión se conserva. `autogradf.transpuesta_ultimos` añade el nodo correspondiente y su gradiente
  aplica la misma operación.

### 59.2 Capas de embedding, convolución y recurrentes

- `capas.embedding(vocabulario, dimension, semilla)` crea una tabla `(vocabulario, dimension)` con
  Xavier uniforme. La entrada es un tensor flotante de índices enteros válidos; la salida tiene forma
  `indices.forma + (dimension,)`. Tiene un parámetro (la tabla), que recibe el gradiente.
- `capas.convolucion2d(entradas, salidas, kh, kw, salto, relleno, semilla)` opera sobre NHWC
  `(N, H, W, entradas)` con kernel `kh x kw`, paso y relleno iguales en ambos ejes, y devuelve
  `(N, out_h, out_w, salidas)`. Guarda dos parámetros: pesos `(kh, kw, entradas, salidas)` y sesgo
  `(salidas)`. Los pesos usan Xavier uniforme y el sesgo empieza en cero.
- `capas.rnn(entradas, ocultas, semilla)`, `capas.lstm(...)` y `capas.gru(...)` procesan una secuencia
  `(lote, tiempo, entradas)` y devuelven `(lote, tiempo, ocultas)`. La memoria inicial `h0` (y `c0`
  en LSTM) es cero. RNN usa una única puerta `tanh`; LSTM usa cuatro puertas en orden entrada,
  olvido, candidato y salida; GRU usa actualización, reinicio y candidato. Los parámetros son los
  pesos y sesgos de las proyecciones (2 en RNN y LSTM; 6 en GRU); el estado inicial no son parámetros.
- `capas.residual(objeto, x)` devuelve `x + objeto(x)`.
- `capas.atencion(dimension, cabezas, semilla)` aplica autoatención multi-cabeza completa (sin máscara)
  sobre `(lote, tiempo, dimension)`; exige que `dimension` sea divisible por `cabezas` y conserva la
  forma. Guarda 8 parámetros: proyecciones y sesgos de consulta, clave, valor y salida.
- `capas.transformer(dimension, cabezas, ocultas, semilla)` aplica autoatención, suma residual,
  un feed-forward `dimension -> ocultas -> dimension` con `relu` en la capa oculta y una segunda suma
  residual. Guarda 12 parámetros y no incluye normalización de capa ni dropout.
- Todas las capas nuevas comparten `parametros`, `descenso`, `modo` y `liberar`: `parametros` incluye
  sus hojas, `descenso` actualiza todas las que tengan gradiente y `liberar` libera la estructura (y
  las capas hijas) sin liberar los nodos de `autogradf`. Las formas de entrada incompatibles devuelven
  0 y las salidas son tensores nuevos.

## 60. Ampliación de la v1.43 — NORMATIVO

### 60.1 Puente de migración de `redes` a `capas`

- `redes.a_capas(red)` exporta una red configurable (`clasificador`/`regresor`) a un modelo
  `secuencial` de `capas` con capas densas, activaciones y dropout equivalentes, y devuelve el
  manejador del modelo. `redes.a_capas_simple(red)`, `redes.a_capas_clase(red)` y
  `redes.a_capas_profunda(red)` hacen lo mismo con las redes de `nueva`, `nueva_clases` y
  `nueva_profunda`.
- La conversión copia los pesos y sesgos actuales; la red antigua no cambia y se libera por separado.
  El modelo nuevo es independiente y se libera con `capas.liberar`; sus nodos pertenecen a
  `autogradf` y se liberan con `autogradf.liberar` o `marca`/`soltar_hasta`. Devuelve 0 si el
  manejador no corresponde a esa familia o la red configurable no es válida.
- Las activaciones se traducen a las capas de `capas` (sigmoide, tanh, relu, softmax; lineal no
  añade capa). El dropout configurable se conserva como capas de dropout, pero el modelo devuelto
  queda en modo de evaluación (`capas.modo(..., falso)`); para seguir entrenándolo hay que activarlo.
- El puente no transfiere la configuración de pérdida, optimizador, lotes, parada temprana ni pesos
  de clase: el modelo resultante es de `capas`/`autogradf` y se entrena con esas herramientas. La API
  antigua de `redes` sigue funcionando sin cambios; esta ampliación es una ruta de migración
  compatible, no una sustitución del backend por defecto.

## 61. Ampliación de la v1.44 — NORMATIVO

### 61.1 Módulo `confianza`

- `confianza.confianza_media(red, grupo)` devuelve la media de la probabilidad de la clase predicha.
  `red` es una red configurable de clasificación y `grupo` un conjunto de `redes`. Devuelve -1 si la
  red no es de clasificación, si el conjunto está vacío o si no cuadran.
- `confianza.ece(red, grupo, cubos)` devuelve el error de calibración esperado: divide las
  predicciones en `cubos` intervalos de confianza, compara la confianza media con la exactitud de
  cada intervalo y promedia con el peso de cada uno. `cubos` debe ser al menos 1; los errores de
  argumento devuelven -1.
- `confianza.cobertura(red, grupo, umbral)` es la fracción de filas cuya confianza alcanza `umbral`.
  `confianza.precision_cobertura(red, grupo, umbral)` es la exactitud entre esas filas (0 si ninguna
  alcanza el umbral). Ambas devuelven -1 si la red no es de clasificación o el conjunto no vale.
- `confianza.importancias(red, grupo, repeticiones, semilla)` devuelve un vector con una importancia
  por columna de entrada. En clasificación mide la caída media de la exactitud al permutar esa
  columna; en regresión, el aumento medio del error. La permutación usa un generador local
  determinista derivado de `semilla` y no toca el azar global. Si la red no es válida, la pérdida no
  es de clasificación/regresión o `repeticiones` es menor que 1, devuelve un vector vacío.

## 62. Ampliación de la v1.45 — NORMATIVO

### 62.1 Exportación ONNX

- `capas.exportar_onnx(objeto, ruta)` exporta un modelo `secuencial` formado por capas densas,
  activaciones (`relu`, `sigmoide`, `tanh`, `softmax`) y capas de dropout. El dropout se omite porque
  el archivo representa la inferencia. La entrada es `[lote, entradas]` con el lote dinámico y la
  salida `[lote, salidas]`; los pesos se escriben como `FLOAT` (32 bits). Devuelve verdadero si
  escribe el archivo y falso si el modelo tiene capas no soportadas o no es un secuencial válido.
- `redes.exportar_onnx(red, ruta)` hace lo mismo con una red configurable (`clasificador` o
  `regresor`), usando sus capas y activaciones actuales. El archivo contiene solo inferencia: no
  incluye pérdida, optimizador, lotes ni pesos de clase.
- Los archivos usan ONNX IR versión 8, opset 13, productor `nooki`; las operaciones emitidas son
  `MatMul`, `Add`, `Relu`, `Sigmoid`, `Tanh` y `Softmax`. Las redes simples, de clases y profundas
  pueden exportarse convirtiéndolas antes con `redes.a_capas*`.

## 63. Ampliación de la v1.46 — NORMATIVO

### 63.1 Producto de tensores en paralelo

- `tensorf.paralelo(activo)` activa o desactiva el producto matricial con varios hilos y devuelve el
  estado anterior (verdadero si estaba activo). Por defecto está activo.
- Solo se paralela el caso sin dimensiones de lote (`total_lote == 1`) cuando el número de
  operaciones `filas * columnas * interior` es al menos 500000 y hay al menos dos salidas. Se usan
  hasta 16 hilos; cada hilo escribe un rango disjunto de salidas.
- Cada elemento de salida se calcula en un único hilo con el recorrido interior en el mismo orden
  que el modo secuencial. Por tanto, el resultado es determinista e idéntico al producto secuencial.
  El resto de productos (con lotes o por debajo del umbral) sigue el camino secuencial.
- En Windows el runtime enlaza pthread (winpthreads de MinGW); en Linux/macOS se enlaza `-lpthread`.

## 64. Ampliación de la v1.48 (temperatura y grupos) — NORMATIVO

### 64.1 Temperatura y métricas por grupo en `confianza`

- `confianza.temperatura(red, grupo)` busca en la rejilla `0.05, 0.10, ..., 20.0` la temperatura
  que minimiza la pérdida de entropía cruzada media del conjunto y la devuelve. Para clasificación
  binaria se usan las dos probabilidades (p y 1-p). Devuelve -1 si la red no es de clasificación, el
  conjunto está vacío o no cuadra. Conviene ajustarla con un conjunto de validación que contenga
  errores.
- `confianza.probabilidad_calibrada(red, x, temperatura, cual)` aplica esa temperatura a las
  probabilidades de una entrada y devuelve la probabilidad de la clase `cual`; con temperatura 1
  coincide con la probabilidad original.
- `confianza.exactitud_por_grupo(red, grupo, etiquetas, grupos)` devuelve un vector de exactitud por
  grupo (0..grupos-1), usando `etiquetas[i]` como grupo de la fila i; las posiciones sin filas valen
  -1. Si la red no es de clasificación o faltan etiquetas devuelve un vector vacío.
- `confianza.brecha_grupos(red, grupo, etiquetas, grupos)` devuelve la diferencia entre la máxima y
  la mínima exactitud de los grupos con filas; -1 si no hay grupos válidos.

## 65. Ampliación de la v1.48 (privacidad) — NORMATIVO

### 65.1 Módulo `privacidad`

- `privacidad.laplace(valor, sensibilidad, epsilon)` devuelve `valor` más ruido de Laplace de escala
  `sensibilidad / epsilon`. `sensibilidad` negativa se trata como cero; con `epsilon <= 0` devuelve el
  valor sin ruido.
- `privacidad.gaussiana(valor, sensibilidad, epsilon, delta)` aplica el mecanismo gaussiano con
  `sigma = sensibilidad * sqrt(2 ln(1.25 / delta)) / epsilon`. Exige `delta` en (0, 1) y `epsilon > 0`;
  si no, devuelve el valor sin ruido.
- `privacidad.media_privada(valores, minimo, maximo, epsilon)` acota cada valor a `[minimo, maximo]`,
  calcula la media y le aplica Laplace con sensibilidad `(maximo - minimo) / n`. Devuelve 0 si el
  vector está vacío, `epsilon <= 0` o el intervalo es inválido.
- El ruido usa el generador global de `aleatorio`; para resultados reproducibles se fija su semilla con
  `aleatorio.semilla`. Los mecanismos son bloques para consultas escalares: la composicion de
  presupuestos y el entrenamiento con privacidad diferencial quedan fuera de esta biblioteca.

## 66. Ampliación de la v1.48 (cuantización) — NORMATIVO

- `capas.cuantizar(objeto, bits)` y `redes.cuantizar(red, bits)` aplican cuantizacion
  post-entrenamiento simetrica por tensor: cada tensor de parametros de la capa o red se redondea a
  la rejilla de `2^(bits-1)-1` niveles positivos y negativos. `bits` debe estar entre 2 y 16; en otro
  caso devuelve falso sin modificar el modelo.
- En `redes` se cuantizan pesos y sesgos de las capas ocultas y de salida; en `capas` se cuantizan
  todos los tensores de parametros del arbol de capas. Los valores siguen almacenados como flotante
  (64 bits); esta operacion no reduce el archivo ni produce un modelo int8.
- El objetivo es medir la perdida de exactitud y preparar una cuantizacion real posterior; despues de
  cuantizar se puede seguir evaluando con `ml`/`redes` o exportando con ONNX.

## 67. Ampliación de la v1.49 — NORMATIVO

### 67.1 Importación ONNX

- `capas.cargar_onnx(ruta)` lee un ONNX y devuelve un modelo `secuencial` de `capas` equivalente, o
  0 si no puede importarlo. Admite una cadena lineal de capas densas: `MatMul` seguido de `Add`
  opcional, o `Gemm` (con `transB`, `alpha` y `beta`); activaciones `Relu`, `Sigmoid`, `Tanh` y
  `Softmax`; y `Identity`/`Dropout` de inferencia. Los pesos pueden venir en `FLOAT`/`DOUBLE`, en
  `raw_data` o en los campos tipados.
- Exige exactamente una entrada real (se descartan inicializadores que figuran como entradas) y una
  salida. Rechaza grafos con ramas, sumas residuales, convoluciones, constantes u otras operaciones.
  Los pesos importados se guardan en precision 64 y el modelo resultante se usa como cualquier
  secuencial de `capas`.

## 68. Ampliación de la v1.50 — NORMATIVO

### 68.1 Entrenamiento con recorte y ruido (DP-SGD)

- `redes.entrenar_privado(red, grupo, vueltas, recorte, ruido)` entrena una red configurable con
  DP-SGD: calcula el gradiente de cada ejemplo, lo recorta a norma L2 `recorte`, suma los gradientes
  recortados del lote y añade ruido gaussiano de desviacion `recorte * ruido` a cada componente antes
  del optimizador. `recorte` debe ser positivo y `ruido` no negativo; devuelve las vueltas hechas o
  -1 si los argumentos o el conjunto no son validos.
- El ruido usa el generador de entrenamiento de la red y es reproducible con la semilla de creacion.
  Se respetan el optimizador, el lote, el dropout, los pesos de clase y la regularizacion L2
  existentes. La contabilidad del presupuesto de privacidad (epsilon/delta) no se calcula aqui y
  debe hacerse en el llamador.

## 69. Ampliación de la v1.51 — NORMATIVO

### 69.1 Contabilidad de privacidad

- `privacidad.epsilon_dp(ruido, pasos, delta)` devuelve una cota superior de `epsilon` para DP-SGD
  con recorte C y ruido `sigma = ruido * C`, usando la composicion de RDP del mecanismo gaussiano:
  por paso RDP(alpha) = 2 alpha / ruido^2 y, tras `pasos` pasos, se convierte con
  `epsilon = RDP + ln(1/delta)/(alpha-1)` minimizando sobre alpha entero 2..64. No modela
  amplificacion por muestreo; es una cota conservadora. Devuelve -1 si los argumentos no valen.
- `privacidad.ruido_dp(epsilon, pasos, delta)` busca por binaria el menor multiplicador de ruido que
  hace que `epsilon_dp` no supere `epsilon`; devuelve -1 si no lo encuentra.

## 70. Ampliación de la v1.52 — NORMATIVO

### 70.1 Producto de tensores con SSE2

- `tensorf.simd(activo)` activa o desactiva el camino SIMD SSE2 del producto matricial de 64 bits
  y devuelve el estado anterior. Por defecto esta activo.
- El camino SSE2 solo se usa para productos 64 bits sin dimensiones de lote y con ambos operandos
  matriciales; el resto sigue el camino generico. Cada salida conserva el orden de suma interior, y
  el resultado es identico al camino escalar. Si la plataforma no soporta SSE2, el interruptor no
  cambia el comportamiento. La paralelizacion se rige por `tensorf.paralelo`.

## 71. Ampliación de la v1.53 — NORMATIVO

### 71.1 Modelo int8 real

- `redes.cuantizar_int8(red)` crea una copia de inferencia de una red configurable con los pesos en
  `signed char` y una escala simetrica por capa; los sesgos se guardan como `float`. La red original
  no se modifica. Devuelve 0 si la red no es valida. No entrena ni guarda archivo.
- `redes.salidas_cuantizada(modelo)`, `redes.probabilidades_cuantizada(modelo, x)`,
  `redes.clasificar_cuantizada(modelo, x)` y `redes.liberar_cuantizada(modelo)` consultan y liberan
  el modelo cuantizado; la clasificacion conserva la semantica de la red original.
- `redes.cuantizar(red, bits)` sigue siendo la cuantizacion simulada in-place; este modelo separado
  es la representacion int8 real.

## 72. Ampliación de la v1.54 — NORMATIVO

### 72.1 Migración interna de la red simple

- La familia `redes.nueva`/`ejemplo`/`ejemplos`/`entrenar`/`predecir`/`error`/`liberar`/`guardar`/
  `cargar` usa internamente `capas` y `autogradf`: capas densas con sigmoide, descenso de gradiente
  por ejemplo y perdida cuadratica. La API y el formato `NOOKIRED` no cambian.
- La inicializacion aleatoria y el tratamiento de ejemplos y archivos se conservan; `a_capas_simple`
  sigue devolviendo un modelo `capas` independiente.
- Las familias de clases, profunda y configurable siguen en su backend historico.

## 73. Ampliación de la v1.55 — NORMATIVO

### 73.1 Migración interna de la red de clases

- La familia `redes.nueva_clases` y sus funciones de ejemplo, entrenamiento, prediccion,
  probabilidad, aciertos, total, guardar/cargar, datos y liberacion usan internamente `capas` y
  `autogradf`: densa + sigmoide + densa + softmax, entropia cruzada y descenso por ejemplo. La API y
  el formato `NOOKICLS` no cambian.
- `a_capas_clase` devuelve una copia independiente del modelo ya construido sobre `capas`.

### 73.2 `autogradf.log`

- `autogradf.log(nodo)` aplica el logaritmo natural elemento a elemento; su derivada es `1/x`.
  Se usa para construir perdidas de entropia cruzada y queda disponible como operacion publica.

## 74. Ampliación de la v1.56 — NORMATIVO

### 74.1 Migración interna de la red profunda

- La familia `redes.nueva_profunda` y sus funciones de ejemplo, entrenamiento (incluido el
  entrenamiento por lotes con momento), prediccion, confianza, aciertos, total, evaluar,
  guardar/cargar y liberacion usan internamente `capas` y `autogradf`: tres capas densas con dos
  sigmoides y softmax, entropia cruzada y descenso. La API y el formato `NOOKIPRF` no cambian.
- El entrenamiento por lotes conserva los argumentos y la semantica de momento; `a_capas_profunda`
  devuelve una copia independiente del modelo ya construido sobre `capas`.

## 75. Ampliación de la v1.57 — NORMATIVO

### 75.1 BLAS CPU opcional

- `tensorf.blas(activo)` activa o desactiva el uso de CBLAS para el producto de matrices de 64 bits
  y devuelve el estado anterior; por defecto esta desactivado. `tensorf.blas_disponible()` indica si
  se encontro una biblioteca CBLAS.
- La biblioteca se carga en ejecucion (OpenBLAS, CBLAS o BLAS con `cblas_dgemm`), sin enlazarla al
  programa generado. `NOOKI_BLAS` puede indicar una ruta concreta. Solo se usa sin lotes, con ambos
  operandos matriciales y a partir de 250000 operaciones; si no hay biblioteca, se vuelve al camino
  SIMD/hilos. El resultado de BLAS puede diferir del escalar en los ultimos bits.

## 76. Ampliación de la v1.58 — NORMATIVO

### 76.1 GPU opcional con cuBLAS (Windows)

- `tensorf.gpu(activo)` activa el producto de matrices de 64 bits en GPU y devuelve el estado
  anterior; por defecto esta desactivado. `tensorf.gpu_disponible()` indica si se encontro una GPU y
  cuBLAS cargables.
- En Windows la biblioteca se carga en ejecucion (`cudart64_*.dll`, `cublas64_*.dll`), sin enlazarla
  al programa generado; `NOOKI_CUDART` y `NOOKI_CUBLAS` pueden fijar rutas. Solo se usa sin lotes,
  con ambos operandos matriciales y desde 500000 operaciones. Si no hay CUDA/GPU o falla una llamada,
  se vuelve a BLAS/SIMD/hilos. En otras plataformas `gpu_disponible` devuelve falso.

## 77. Ampliación de la v1.59 — NORMATIVO

### 77.1 oneDNN opcional

- `tensorf.onednn(activo)` activa oneDNN para el producto de matrices de precision simple (f32) y
  devuelve el estado anterior; por defecto esta desactivado. `tensorf.onednn_disponible()` indica si
  se encontro una biblioteca con `dnnl_sgemm`.
- La biblioteca se carga en ejecucion (`dnnl.dll`/`libdnnl.so` y variantes); `NOOKI_ONEDNN` puede
  fijar una ruta. Se usa con ambos operandos f32, sin lotes y desde 250000 operaciones; si no hay
  biblioteca o `dnnl_sgemm` devuelve error, se vuelve al camino generico. `dnnl_sgemm` es de fila
  mayor.

## 78. Ampliación de la v1.60 — NORMATIVO

### 78.1 Entrenamiento de la red configurable sobre capas

- `redes.entrenar_conjunto` y `redes.entrenar_validando` calculan el avance y los gradientes con
  `capas`/`autogradf` (densas, activaciones, dropout, perdidas de entropia, binaria y MSE), y
  actualizan los pesos y el estado de los optimizadores SGD, momento, RMSProp y Adam en la red
  configurable. Conservan lotes, barajado, L2, pesos de clase, parada temprana, API y formato
  `NOOKIGEN`.
- La inferencia publica y las utilidades auxiliares (ONNX, cuantizacion, int8 y entrenamiento
  privado) siguen usando el backend historico de la red configurable.

## 79. Ampliación de la v1.61 — NORMATIVO

### 79.1 Inferencia y evaluación configurables sobre capas

- `redes.clasificar`, `redes.probabilidades`, `redes.valores`, `redes.probabilidad_fila`,
  `redes.clasificar_fila`, `redes.prediccion_fila`, `redes.error_conjunto` y `redes.exactitud`
  evaluan la red configurable con un modelo `capas` cacheado por red, construido a partir de sus
  pesos y configuracion. La caché se invalida al entrenar, cuantizar, entrenar con privacidad o
  liberar.
- Los formatos `NOOKIGEN`, ONNX, la cuantizacion simulada, el modelo int8 y el entrenamiento
  privado siguen usando los datos historicos sincronizados de la red.

## 80. Ampliación de la v1.62 — NORMATIVO

### 80.1 Entrenamiento privado configurable sobre capas

- `redes.entrenar_privado` calcula los gradientes por ejemplo con `capas`/`autogradf` y el dropout
  configurable, los recorta por norma L2, suma ruido gaussiano con `sigma = recorte * ruido` y
  aplica la actualizacion de los optimizadores, lotes, L2 y pesos de clase configurados.
- La validacion temprana, la comprobacion de gradientes, ONNX, la cuantizacion simulada y el modelo
  int8 siguen usando la representacion historica sincronizada de la red.

## 81. Ampliación de la v1.63 — NORMATIVO

### 81.1 Utilidades configurables sobre capas

- La exportacion ONNX de la red configurable usa el modelo `capas` cacheado; la cuantizacion
  simulada cuantiza sus hojas y sincroniza los datos historicos; el modelo int8 se construye desde
  esas mismas hojas. Se conservan los formatos y la API.
- La validacion temprana y la comprobacion de gradientes siguen usando la representacion historica
  sincronizada, por compatibilidad.

## 82. Ampliación de la v1.64 — NORMATIVO

### 82.1 Validacion y gradientes configurables sobre capas

- `redes.entrenar_validando` calcula la perdida de validacion que decide la parada temprana con el
  modelo `capas`; `redes.comprobar_gradiente` compara los gradientes de `autogradf` con diferencias
  finitas sobre ese mismo modelo. Se rechaza la comprobacion si hay dropout.
- Se corrige la acumulacion del error cuadratico medio, que dividia el total acumulado por salidas
  en cada muestra; la suma por muestra se divide una sola vez.

## 83. Ampliación de la v1.65 — NORMATIVO

### 83.1 Persistencia del modelo int8

- `redes.guardar_cuantizada(modelo, ruta)` escribe el modelo int8 real en el formato
  `NOOKIINT`: cabecera con version, dimensiones, capas y perdida, y por capa su anchura,
  activacion, escala, pesos `signed char` y sesgos `float`.
- `redes.cargar_cuantizada(ruta)` reconstruye el modelo; devuelve 0 si la cabecera, las
  dimensiones o los datos no son validos. La inferencia del modelo cargado coincide con la del
  original.

## 84. Ampliación de la v1.66 — NORMATIVO

### 84.1 QAT del modelo int8

- `redes.entrenar_cuantizada(modelo, grupo, vueltas, tasa)` ajusta un modelo int8 con pesos
  maestros en `double`, cuantizacion simetrica simulada por capa en cada avance y SGD por
  ejemplo. Los gradientes atraviesan la cuantizacion como identidad (STE).
- Devuelve las vueltas hechas o -1 si el modelo, el conjunto o la tasa no son validos.
- Al terminar actualiza pesos int8, escalas y sesgos del modelo. Los pesos maestros no se
  guardan; `guardar_cuantizada` guarda el modelo int8 resultante.

## 85. Ampliación de la v1.67 — NORMATIVO

### 85.1 Contabilidad RDP con muestreo sin reemplazo

- `privacidad.epsilon_dp(ruido, pasos, delta, muestra)` y
  `privacidad.ruido_dp_muestreo(epsilon, pasos, delta, muestra)` usan la cota RDP del mecanismo
  gaussiano con muestreo uniforme sin reemplazo de fraccion `muestra` por paso (teorema 27 de
  Wang, Balle y Kasiviswanathan). `muestra` debe estar en `(0, 1]`; con `muestra = 1` coincide con
  la cota sin muestreo `epsilon_dp`. Se conserva el mismo factor conservador de la cota historica.
- `epsilon_dp_muestreo` devuelve la cota de epsilon y `ruido_dp_muestreo` busca por binaria el menor
  multiplicador de ruido que la cumple. Devuelven -1 si los argumentos no valen.

## 86. Ampliación de la v1.68 — NORMATIVO

### 86.1 Importacion ONNX de grafos

- `capas.cargar_onnx` importa grafos de capas densas con ramas, conexiones residuales `Add` entre
  dos tensores dinamicos y multiples entradas/salidas; conserva la cadena secuencial para los
  modelos lineales compatibles.
- `capas.salidas_modelo(modelo)` devuelve el numero de salidas y
  `capas.adelante_varias(modelo, entradas)` evalua un grafo con varias entradas y devuelve una
  salida por nodo de salida. `capas.adelante` sigue funcionando para un grafo de una entrada; con
  varias salidas devuelve la primera.
- No cubre todavia convoluciones, pooling, aplanado, `Add` con una constante dentro de un grafo ni
  operaciones distintas de `MatMul`, `Gemm`, `Add`, activaciones, `Identity` y `Dropout`.

### 86.2 Bibliotecas externas opcionales

- Nooki no empaqueta ni enlaza CBLAS, oneDNN ni CUDA/cuBLAS; BLAS, oneDNN y GPU son
  aceleradores opcionales cargados en ejecucion con los interruptores y variables de entorno
  documentados. Si no estan, se usa el camino SIMD/hilos/genérico. La decision se detalla en
  `docs/guias/BIBLIOTECAS_OPCIONALES.md`.

## 87. Ampliación de la v1.69 — NORMATIVO

### 87.1 Conv, pooling y flatten en el importador ONNX

- `capas.cargar_onnx` importa `Conv` 2D con entrada NCHW, pesos OIHW, sesgo opcional, paso y
  relleno simetricos, `group = 1` y dilatacion 1; convierte internamente a NHWC y de vuelta a NCHW.
- Importa `MaxPool` y `AveragePool` 2D sin relleno y con `ceil_mode = 0`, sobre entrada NCHW.
- Importa `Flatten` con el eje indicado (por defecto 1).
- Importa `Sub` y `Mul` entre dos tensores dinamicos, y `Add` entre un tensor y una constante
  inicializadora. Los modelos lineales siguen usando el camino secuencial.

### 87.2 Limitaciones del importador

- No cubre todavia pooling con relleno, `AveragePool` con `count_include_pad = 0` y relleno,
  `BatchNormalization`, `Pad`, `Reshape` dinamico ni la exportacion de grafos importados.

## 88. Ampliación de la v1.70 — NORMATIVO

### 88.1 Pooling con relleno

- `MaxPool` y `AveragePool` 2D aceptan relleno simetrico. En `MaxPool` las posiciones fuera
  del tensor valen menos infinito; en `AveragePool` se respeta `count_include_pad`: con 1 el
  divisor es el area del kernel y con 0 solo las posiciones validas.
- Se mantienen las limitaciones de `ceil_mode = 0`, relleno simetrico y `auto_pad = NOTSET`; no se
  cubren todavia `BatchNormalization`, `Pad`, `Reshape` dinamico ni exportar grafos importados.

## 89. Ampliación de la v1.71 — NORMATIVO

### 89.1 BatchNormalization de inferencia

- `capas.cargar_onnx` importa `BatchNormalization` con `training_mode = 0`: precomputa
  `escala / sqrt(varianza + epsilon)` y `sesgo - media * escala / sqrt(...)` por canal y los
  aplica como una transformacion afina sobre la entrada NCHW.
- No cubre `training_mode = 1` ni actualizacion de estadisticas. Siguen pendientes `Pad`,
  `Reshape` dinamico y exportar grafos importados.

## 90. Ampliación de la v1.72 — NORMATIVO

### 90.1 Pad y Reshape

- `capas.cargar_onnx` importa `Pad` en modo constante con relleno no negativo por eje y valor
  constante (incluido un inicializador opcional); no admite `axes`, relleno negativo ni modos
  `reflect`/`edge`.
- Importa `Reshape` con forma inicializadora o con forma dinamica de otra salida del grafo. Se
  respetan `0` (copia la dimension de entrada, salvo `allowzero = 1`) y `-1` (dimension inferida).
- Sigue pendiente exportar grafos importados.

## 91. Ampliación de la v1.73 — NORMATIVO

### 91.1 DP-SGD con muestreo independiente

- `redes.entrenar_privado_muestreo(red, grupo, pasos, lote, recorte, ruido)` ejecuta `pasos`
  actualizaciones; en cada una elige un subconjunto uniforme de `lote` ejemplos distintos, calcula
  gradientes por ejemplo con `capas`/`autogradf`, los recorta, suma ruido y aplica el optimizador.
- Devuelve los pasos hechos o -1 si `lote` no esta en `[1, cuantas]` o los argumentos no valen.
  Para la contabilidad, `privacidad.epsilon_dp_muestreo(ruido, pasos, delta, lote / cuantas)` usa
  exactamente el supuesto de muestreo sin reemplazo de este entrenador.
- `redes.entrenar_privado` conserva su comportamiento por epocas y lotes barajados.

## 92. Ampliación de la v1.74 — NORMATIVO

### 92.1 Exportacion de grafos importados

- `capas.exportar_onnx(modelo, ruta)` exporta tambien modelos `grafo` creados por
  `capas.cargar_onnx`: densas, activaciones, Conv NCHW, MaxPool/AveragePool, Flatten,
  BatchNormalization de inferencia, Pad constante, Reshape, Add/Sub/Mul y conexiones residuales, con
  multiples entradas y salidas.
- El archivo exportado conserva pesos, sesgos, constantes, atributos y topologia. Las formas de
  entrada y salida **no** se escriben; un motor que las exija debera anotarlas.
- No se exportan capas de embedding, recurrentes, atencion ni transformer.
