# Manual del lenguaje Nooki

Un recorrido completo, de lo más simple a lo más avanzado. Cada capítulo trae programas completos que
se pueden copiar, compilar y ejecutar tal cual.

> **Los ejemplos están verificados.** Todos los bloques marcados como `nooki` son programas completos
> que la suite de pruebas compila en cada `ctest`: si uno deja de ser válido, la documentación falla.

## Índice

1. [Antes de empezar](#antes-de-empezar)
2. [La forma de un programa](#la-forma-de-un-programa)
3. [Valores y variables](#valores-y-variables)
4. [Operadores](#operadores)
5. [Textos](#textos)
6. [Decisiones](#decisiones)
7. [Bucles](#bucles)
8. [Funciones](#funciones)
9. [Colecciones](#colecciones)
10. [Estructuras](#estructuras)
11. [Clases y herencia](#clases-y-herencia)
12. [Rasgos](#rasgos)
13. [Enumeraciones y `coincide`](#enumeraciones-y-coincide)
14. [Opcionales y `?.`](#opcionales-y-)
15. [Errores como valores](#errores-como-valores)
16. [Genéricos](#genéricos)
17. [Módulos y proyectos](#módulos-y-proyectos)
18. [Memoria: propiedad y préstamos](#memoria-propiedad-y-préstamos)
19. [Llamar a C](#llamar-a-c)
20. [`inseguro` y `asm!`](#inseguro-y-asm)
21. [La biblioteca estándar](#la-biblioteca-estándar)
22. [Interfaz gráfica](#interfaz-gráfica)
23. [Inteligencia artificial](#inteligencia-artificial)
24. [Las herramientas](#las-herramientas)
25. [Errores frecuentes](#errores-frecuentes)
26. [Apéndice: palabras reservadas](#apéndice-palabras-reservadas)

27. [Índice de recetas](#27-índice-de-recetas)
## 1. Antes de empezar

### Qué es Nooki

Un lenguaje **compilado**: el código se traduce a C y ese C se entrega a un compilador del sistema. El
resultado es un ejecutable nativo, sin máquina virtual ni intérprete.

Tres cosas lo distinguen:

- **Se escribe en español**: `funcion`, `variable`, `mientras`, `retornar`. Sin tildes en las palabras
  del lenguaje (los identificadores sí pueden llevarlas).
- **La memoria es determinista**: sin recolector de basura y sin excepciones. El compilador sabe en
  todo momento quién es el dueño de cada valor, y cuando no puede garantizarlo, **lo rechaza**.
- **Trae interfaz gráfica e IA en la biblioteca**: no hay que buscar dependencias.

### Instalar

Necesitas un compilador de C en el `PATH` (`cc`, `gcc`, `clang` o MSVC): es lo único que Nooki no
incluye, porque usa el que ya tengas.

```bash
# comprobar que está
cc --version
```

Y el compilador. Si tienes el paquete de la distribución, un comando lo deja en el `PATH`:

```powershell
.\herramientas\instalar.ps1
```

```bash
# comprobar que Nooki está (después de cerrar y abrir la terminal)
nooki version
```

En Linux, para programas con ventana, hace falta además `libx11-dev`.

### El primer programa

Crea un archivo `hola.oki`:

```nooki
funcion principal() -> entero {
    imprimir("¡Hola, Nooki!")
    retornar 0
}
```

Y ejecútalo:

```bash
$ nooki ejecutar hola.oki
¡Hola, Nooki!
```

Eso es todo: no hay proyecto, ni configuración, ni archivo de dependencias.

### Compilar a un ejecutable

```bash
$ nooki compilar hola.oki
$ ./hola
¡Hola, Nooki!
```

El ejecutable tiene el mismo nombre que el fuente, junto a él. Con `-o` se elige otro nombre.

---

## 2. La forma de un programa

### El archivo

Los archivos de Nooki terminan en **`.oki`** y se escriben en UTF-8.

### `funcion principal`

Todo programa empieza a ejecutarse en `principal`. Devuelve un `entero`, que es el código de salida del
proceso: `0` significa que fue bien.

```nooki
funcion principal() -> entero {
    imprimir("empieza")
    retornar 0
}
```

Si el programa termina sin `retornar`, sale con `0`.

### Declaraciones de primer nivel

Fuera de las funciones solo puede haber **declaraciones**: funciones, estructuras, clases, rasgos y
enumeraciones. No hay variables globales.

```nooki
// Tipos
estructura punto {
    publico x: entero
    publico y: entero
}

// Funciones
funcion distancia(p: punto) -> entero {
    retornar p.x + p.y
}

funcion principal() -> entero {
    variable p = punto { x: 3, y: 4 }
    imprimir(distancia(p))
    retornar 0
}
```

### Comentarios

```nooki
// Un comentario de línea

/* Y un comentario
   de varias líneas */

funcion principal() -> entero {
    imprimir("texto con // dentro de comillas") // sí, esto es un comentario
    retornar 0
}
```

### La sentencia termina al final de la línea

Nooki **no usa punto y coma**. Cada sentencia ocupa su línea, y los bloques se delimitan con llaves.

```nooki
funcion principal() -> entero {
    variable a = 1
    variable b = 2
    imprimir(a + b)
    retornar 0
}
```

### Salida por pantalla

`imprimir` acepta un `entero`, un `flotante`, un `booleano` o un `texto`, y añade un salto de línea:

```nooki
funcion principal() -> entero {
    imprimir(42)
    imprimir(3.5)
    imprimir(verdadero)
    imprimir("una frase")
    retornar 0
}
```

---

## 3. Valores y variables

### `variable` y `constante`

`variable` declara un valor que puede cambiar. `constante`, uno que no:

```nooki
funcion principal() -> entero {
    variable contador = 0
    contador = contador + 1        // se puede

    constante limite = 10          // no se puede reasignar
    imprimir(contador + limite)
    retornar 0
}
```

Asignar a una `constante` es un error de compilación (`NOK2001`), no un aviso.

### Los cuatro tipos básicos

```nooki
funcion principal() -> entero {
    variable entero_pequeno = 42
    variable grande = 9_000_000_000        // los guiones bajos son para leerlo mejor
    variable decimal = 3.1416
    variable cierto = verdadero
    variable frase = "hola"

    imprimir(entero_pequeno)
    imprimir(grande)
    imprimir(decimal)
    imprimir(cierto)
    imprimir(frase)
    retornar 0
}
```

| Tipo | Qué guarda | Ejemplos |
|---|---|---|
| `entero` | números enteros de 64 bits | `0`, `42`, `-7`, `9_000_000_000` |
| `flotante` | números con decimales (doble precisión) | `3.14`, `-0.5`, `2.0` |
| `booleano` | `verdadero` o `falso` | `verdadero` |
| `texto` | cadenas de caracteres | `"hola"`, `"línea\nnueva"` |

### Anotar el tipo

Normalmente el tipo se deduce del valor. Se puede escribir cuando aclara algo:

```nooki
funcion principal() -> entero {
    variable precio: flotante = 19.99
    variable cantidad: entero = 3
    variable total: flotante = precio * (cantidad como flotante)
    imprimir(total)
    retornar 0
}
```

### Convertir entre tipos: `como`

**No hay conversión automática** entre `entero` y `flotante`: se pide con `como`.

```nooki
funcion principal() -> entero {
    variable a = 7 como flotante      // 7.0
    variable b = 3.9 como entero      // 3: trunca
    imprimir(a)
    imprimir(b)
    retornar 0
}
```

Mezclar `entero` y `flotante` sin convertir es un error de tipo (`NOK4001`). Es a propósito: un lenguaje
que convierte solo donde le conviene deja de avisar donde importa.

### Alcance

Una variable vive desde donde se declara hasta el final del bloque `{ }` que la contiene:

```nooki
funcion principal() -> entero {
    si (verdadero) {
        variable dentro = 1
        imprimir(dentro)
    }
    // aquí «dentro» ya no existe
    retornar 0
}
```

---

### `caracter`

Un `caracter` es un **punto de código**. `'a'` vale 97.

```nooki
funcion principal() -> entero {
    variable letra: caracter = 'a'
    variable salto = '\n'

    imprimir(letra)                         // 97
    imprimir(salto)                         // 10
    si (letra == 'a') {
        imprimir("es la a")
    }
    retornar 0
}
```

### Constantes de nivel superior

Una `constante` puede ir en la raíz del archivo, y entonces vale en todo el programa. Solo admite un
**literal**: su valor se conoce al compilar y no reserva memoria.

```nooki
exportar constante SALUDO = "hola"
constante PI = 3

funcion principal() -> entero {
    imprimir(SALUDO)
    imprimir(PI)
    retornar 0
}
```

### Dar nombre a un tipo: `tipo`

```nooki
tipo Dinero = flotante
tipo Contador = entero

funcion total(precio: Dinero, cuantos: Contador) -> Dinero {
    retornar precio * (cuantos como flotante)
}

funcion principal() -> entero {
    imprimir(total(2.5, 3))
    retornar 0
}
```

Es un alias, no un tipo nuevo: vale para que la firma diga más, no para impedir errores.


## 4. Operadores

### Aritméticos

| Operador | Qué hace | Ejemplo |
|---|---|---|
| `+` | suma (y concatena textos) | `2 + 3` → `5` |
| `-` | resta | `5 - 2` → `3` |
| `*` | multiplicación | `4 * 3` → `12` |
| `/` | división entera | `7 / 2` → `3` |
| `%` | resto | `7 % 2` → `1` |
| `**` | potencia | `2 ** 10` → `1024` |

Con `flotante`, `/` da el resultado exacto:

```nooki
funcion principal() -> entero {
    imprimir(7 / 2)          // 3   (división entera)
    imprimir(7.0 / 2.0)      // 3,5
    imprimir(2 ** 10)        // 1024
    imprimir(7 % 2)          // 1
    retornar 0
}
```

**La aritmética entera está comprobada**: sumar hasta desbordar un `entero` no da la vuelta en
silencio, detiene el programa con un mensaje (`NOK5xxx` no: es un pánico en ejecución, código de salida
70). Dividir entre cero, también.

### Comparación

```nooki
funcion principal() -> entero {
    variable a = 5
    variable b = 3
    imprimir(a == b)     // falso
    imprimir(a != b)     // verdadero
    imprimir(a > b)      // verdadero
    imprimir(a >= b)     // verdadero
    imprimir(a < b)      // falso
    imprimir(a <= b)     // falso
    retornar 0
}
```

### Lógicos

```nooki
funcion principal() -> entero {
    variable hay_sol = verdadero
    variable hace_frio = falso
    imprimir(hay_sol && !hace_frio)    // verdadero: las dos se cumplen
    imprimir(hay_sol || hace_frio)     // verdadero: al menos una
    imprimir(!hay_sol)                 // falso
    retornar 0
}
```

`&&` y `||` **cortocircuitan**: si el primer lado decide, el segundo no se evalúa.

### Rangos

`..` excluye el final y `..=` lo incluye. Se usan en los bucles:

```nooki
funcion principal() -> entero {
    para (i en 0..3) {
        imprimir(i)      // 0, 1, 2
    }
    para (j en 1..=3) {
        imprimir(j)      // 1, 2, 3
    }
    retornar 0
}
```

### Precedencia

De mayor a menor: unarios (`!`, `-`), `**`, `* / %`, `+ -`, comparaciones, `&&`, `||`. Los paréntesis
mandan.

```nooki
funcion principal() -> entero {
    imprimir(2 + 3 * 4)        // 14, no 20
    imprimir((2 + 3) * 4)      // 20
    retornar 0
}
```

---

## 5. Textos

### Literales

Se escriben entre comillas dobles. Las comillas simples son para un **carácter**: `'a'`, `'\n'`.

```nooki
funcion principal() -> entero {
    variable simple = "hola"
    variable con_escapado = "una línea\ny otra"       // \n es un salto de línea
    variable con_comillas = "dijo \"hola\""
    variable con_tab = "a\tb"
    imprimir(simple)
    imprimir(con_escapado)
    imprimir(con_comillas)
    imprimir(con_tab)
    retornar 0
}
```

Escapes disponibles: `\n`, `\t`, `\\`, `\"`.

### Textos de varias líneas

Con tres comillas se escribe texto tal cual, **sin escapar nada**:

```nooki
funcion principal() -> entero {
    variable poema = """primera línea
segunda línea
    con sangría"""
    imprimir(poema)
    retornar 0
}
```

Todo lo que hay entre `"""` y `"""` es contenido, incluida la sangría. El formateador no lo toca.

### Concatenar y comparar

`+` une textos. `==`, `!=`, `<`, `>` comparan **por contenido**:

```nooki
funcion principal() -> entero {
    variable nombre = "Ana"
    variable saludo = "Hola, " + nombre
    imprimir(saludo)

    si (nombre == "Ana") {
        imprimir("es Ana")
    }
    si ("abeja" < "barco") {
        imprimir("va antes por orden alfabético")
    }
    retornar 0
}
```

Concatenar un `entero` no está permitido: `"" + 42` es un error de tipo. Para pasar números a texto hay
que esperar a que exista la conversión (está en la lista de pendientes).

### Métodos de texto

| Método | Devuelve | Qué hace |
|---|---|---|
| `largo()` | `entero` | número de bytes |
| `subtexto(desde, cuantos)` | `texto` | un trozo |
| `buscar(&texto)` | `entero` | posición, o `-1` si no está |
| `contiene(&texto)` | `booleano` | si aparece |
| `empieza_con(&texto)` | `booleano` | si empieza así |
| `mayusculas()` | `texto` | en mayúsculas |
| `minusculas()` | `texto` | en minúsculas |
| `recortar()` | `texto` | sin espacios en los extremos |
| `dividir(&separador)` | `Vector<texto>` | trozos |
| `caracter(i)` | `entero` | el byte en esa posición, o `-1` |
| `a_entero()` | `entero` | convierte un número escrito |
| `agregar_codigo(codigo)` | `texto` | añade un carácter (UTF-8) |
| `sin_ultimo()` | `texto` | quita el último carácter |

```nooki
funcion principal() -> entero {
    variable frase = "  Hola, Mundo  "
    imprimir(frase.largo())
    imprimir(frase.recortar())
    imprimir(frase.recortar().mayusculas())
    imprimir(frase.recortar().minusculas())

    variable limpia = frase.recortar()
    variable coma = ","
    imprimir(limpia.buscar(&coma))
    si (limpia.contiene(&coma)) {
        imprimir("tiene coma")
    }
    imprimir(limpia.subtexto(0, 4))

    variable numero = "42"
    imprimir(numero.a_entero() + 1)
    retornar 0
}
```

### Dividir en palabras

`dividir` devuelve un `Vector<texto>`:

```nooki
funcion principal() -> entero {
    variable frase = "uno dos tres"
    variable espacio = " "
    variable partes = frase.dividir(&espacio)

    variable i = 0
    mientras (i < partes.largo()) {
        imprimir(partes.obtener(i))
        i = i + 1
    }
    retornar 0
}
```

---

### Ordenar

`textos.ordenar` ordena un vector **en el sitio**, de menor a mayor:

```nooki
usar textos

funcion principal() -> entero {
    variable frutas = textos.dividir("pera,manzana,kiwi", ",")
    textos.ordenar(&frutas)

    variable i = 0
    mientras (i < frutas.largo()) {
        imprimir(frutas.obtener(i))
        i = i + 1
    }
    retornar 0
}
```

Es la forma de que la salida de un programa sea reproducible cuando viene de un `Mapa`, que no
garantiza ningún orden.


## 6. Decisiones

### `si` / `sino`

La condición tiene que ser un `booleano`. Un número no vale como condición:

```nooki
funcion principal() -> entero {
    variable edad = 18

    si (edad >= 18) {
        imprimir("mayor de edad")
    } sino {
        imprimir("menor")
    }

    // Encadenar es tan simple como anidar
    si (edad < 13) {
        imprimir("niño")
    } sino si (edad < 18) {
        imprimir("adolescente")
    } sino {
        imprimir("adulto")
    }
    retornar 0
}
```

### Decidir sobre varios valores: `coincide`

Se explica en el capítulo 13, con las enumeraciones, que es donde más se usa. Con números y textos
también funciona:

```nooki
funcion principal() -> entero {
    variable dia = 3

    coincide (dia) {
        caso 1 => imprimir("lunes")
        caso 2 => imprimir("martes")
        caso 3 => imprimir("miércoles")
        caso _ => imprimir("otro día")
    }
    retornar 0
}
```

`_` es el comodín: cubre lo que no hayan cubierto los demás casos. **Sin él, el `coincide` tiene que ser
exhaustivo** o no compila.

---

## 7. Bucles

### `mientras`

Repite mientras la condición sea verdadera:

```nooki
funcion principal() -> entero {
    variable n = 0
    mientras (n < 5) {
        imprimir(n)
        n = n + 1
    }
    retornar 0
}
```

### `para` con un rango

Recorre números. `..` excluye el final, `..=` lo incluye:

```nooki
funcion principal() -> entero {
    para (i en 0..3) {
        imprimir(i)          // 0, 1, 2
    }
    para (i en 1..=3) {
        imprimir(i)          // 1, 2, 3
    }
    retornar 0
}
```

### `para` con una colección

Recorre un `Vector`, elemento a elemento:

```nooki
funcion principal() -> entero {
    variable nombres = Vector<texto>.nuevo()
    nombres.agregar("Ana")
    nombres.agregar("Luis")

    para (nombre en nombres) {
        imprimir("Hola, " + nombre)
    }
    retornar 0
}
```

### Vectores de estructuras

Un vector puede guardar tus propias estructuras:

```nooki
estructura punto {
    publico x: entero
    publico y: entero
}

funcion principal() -> entero {
    variable puntos = Vector<punto>.nuevo()
    puntos.agregar(punto { x: 1, y: 2 })
    puntos.agregar(punto { x: 10, y: 20 })

    variable p = puntos.obtener(1)
    imprimir(p.x)

    variable suma = 0
    para (i, q en puntos) {
        suma = suma + q.x
    }
    imprimir(suma)
    retornar 0
}
```

El vector se queda con el valor que le das (como `Vector<texto>`), así que no lo uses después de
meterlo. La estructura puede tener campos de `texto`: el vector guarda su propia copia y la libera, así que
la variable de la que salió sigue siendo tuya:

```nooki
estructura ficha {
    publico nombre: texto
    publico edad: entero
}

funcion principal() -> entero {
    variable lista = Vector<ficha>.nuevo()
    lista.agregar(ficha { nombre: "Ana" + "", edad: 30 })

    variable primera = lista.obtener(0)
    imprimir(primera.nombre)   // Ana
    lista.soltar()
    retornar 0
}
```

La estructura puede llevar **colecciones dentro**, y el vector guarda una copia profunda de cada una:

```nooki
usar textos

estructura equipo {
    publico nombre: texto
    publico miembros: Vector<texto>
}

funcion principal() -> entero {
    variable e1 = Vector<texto>.nuevo()
    e1.agregar("Ana" + "")

    // Se mira antes de moverlo: pasarlo al compuesto lo mueve.
    imprimir(textos.de_entero(e1.largo()))   // 1

    variable lista = Vector<equipo>.nuevo()
    lista.agregar(equipo { nombre: "rojo" + "", miembros: e1 })

    variable primero = lista.obtener(0)
    imprimir(primero.nombre)                             // rojo
    imprimir(textos.de_entero(primero.miembros.largo()))  // 1

    lista.soltar()
    retornar 0
}
```

También un `Mapa` dentro de la estructura, y también con copia profunda: el vector se queda con su copia de las
entradas y libera las suyas.

```nooki
usar textos

estructura ficha {
    publico nombre: texto
    publico notas: Mapa<texto, texto>
}

funcion principal() -> entero {
    variable notas = Mapa<texto, texto>.nuevo()
    notas.insertar("mate" + "", "suspenso" + "")

    // Se mira antes de moverlo al compuesto, que lo mueve.
    imprimir(textos.de_entero(notas.largo()))   // 1

    variable lista = Vector<ficha>.nuevo()
    lista.agregar(ficha { nombre: "Ana" + "", notas: notas })

    variable primera = lista.obtener(0)
    imprimir(textos.de_entero(primera.notas.largo()))   // 1

    lista.soltar()
    imprimir(textos.de_entero(lista.largo()))   // 0
    retornar 0
}
```

`obtener` devuelve una **vista**: el texto es del vector mientras no lo modifiques ni lo vacíes.

**Un aviso sobre el CSV**: los flotantes se escriben con coma (`3,5`), que es la convención del lenguaje
también al imprimir. En un CSV la coma separa campos, así que una columna con decimales escrita con
`textos.de_flotante` y guardada con `datos.guardar` **rompe la tabla**. Mientras eso no esté resuelto, los
números que vayan a un CSV se dejan salir de DuckDB (que usa punto), o se convierten en la consulta con
`CAST(x AS VARCHAR)`. Y eso tiene
una consecuencia que se paga cara: **una función que devuelve `v.obtener(i)` y cuya `v` es local devuelve
una vista a memoria que ya no existe**. Si el llamante la usa, lee basura.

```nooki
// Mal: el vector es local y muere al salir; la vista apunta a memoria liberada.
funcion nombre_malo(n: entero) -> texto {
    variable d = Vector<texto>.nuevo()
    d.agregar("Ana")
    retornar d.obtener(n)
}

// Bien: se copia el texto antes de devolverlo.
funcion nombre_bueno(n: entero) -> texto {
    variable d = Vector<texto>.nuevo()
    d.agregar("Ana")
    variable copia = d.obtener(n) + ""
    retornar copia
}
```

La regla, mientras no haya análisis de escape: **si un texto sale de una función y venía de un vector
local, se copia con `+ ""`**. Las estructuras con una colección o una caja dentro (`Vector`, `Mapa`,
`Caja`) sí se admiten.

### Con el índice

Si además del elemento hace falta la posición, se piden las dos:

```nooki
funcion principal() -> entero {
    variable nombres = Vector<texto>.nuevo()
    nombres.agregar("Ana")
    nombres.agregar("Luis")

    para (i, nombre en nombres) {
        imprimir(i)
        imprimir(nombre)
    }
    retornar 0
}
```

El índice empieza en 0 y es un `entero`.

### `hacer` ... `mientras`

Ejecuta el cuerpo al menos una vez:

```nooki
funcion principal() -> entero {
    variable n = 10
    hacer {
        imprimir(n)
        n = n + 1
    } mientras (n < 3)
    retornar 0
}
```

### `romper` y `continuar`

`romper` sale del bucle; `continuar` salta a la siguiente vuelta:

```nooki
funcion principal() -> entero {
    variable i = 0
    mientras (verdadero) {
        i = i + 1
        si (i == 2) {
            continuar          // salta esta vuelta
        }
        si (i > 4) {
            romper             // sale del bucle
        }
        imprimir(i)            // 1, 3, 4
    }
    retornar 0
}
```

---

## 8. Funciones

### Declarar y llamar

```nooki
funcion sumar(a: entero, b: entero) -> entero {
    retornar a + b
}

funcion saludar(nombre: texto) -> vacio {
    imprimir("Hola, " + nombre)
}

funcion principal() -> entero {
    imprimir(sumar(2, 3))
    saludar("Ana")
    retornar 0
}
```

`-> vacio` (o nada) significa que no devuelve valor.

### Parámetros prestados

Un parámetro con `&` **presta** el valor en lugar de moverlo: la función lo lee sin quedarse con él.
Es obligatorio para tipos que tienen dueño (`texto`, `Vector`, `Mapa`, clases).

```nooki
funcion longitud(frase: &texto) -> entero {
    retornar frase.largo()
}

funcion principal() -> entero {
    variable saludo = "hola mundo"
    imprimir(longitud(&saludo))
    imprimir(saludo)        // sigue siendo mío: solo se prestó
    retornar 0
}
```

Se llama con `&` delante del nombre. Esa es la diferencia con pasar por valor, que **mueve**.

### Parámetros mutables

`&mutable` presta para **leer y escribir**:

```nooki
funcion sumar_a(contador: &mutable Caja<entero>, cuanto: entero) -> vacio {
    contador.poner(contador.sacar() + cuanto)
}

funcion principal() -> entero {
    variable caja = Caja<entero>.nuevo(0)
    sumar_a(&mutable caja, 5)
    sumar_a(&mutable caja, 3)
    imprimir(caja.sacar())
    retornar 0
}
```

### Recursión

```nooki
funcion factorial(n: entero) -> entero {
    si (n <= 1) {
        retornar 1
    }
    retornar n * factorial(n - 1)
}

funcion principal() -> entero {
    imprimir(factorial(5))
    retornar 0
}
```

### Devolver varios valores

Una función devuelve **un** valor, pero ese valor puede ser una estructura o una variante:

```nooki
estructura division {
    publico cociente: entero
    publico resto: entero
}

funcion dividir(a: entero, b: entero) -> division {
    retornar division { cociente: a / b, resto: a % b }
}

funcion principal() -> entero {
    variable d = dividir(17, 5)
    imprimir(d.cociente)
    imprimir(d.resto)
    retornar 0
}
```

---

## 9. Colecciones

### `Vector`

Una lista que crece. `Vector<entero>` o `Vector<texto>`:

```nooki
funcion principal() -> entero {
    variable numeros = Vector<entero>.nuevo()
    numeros.agregar(10)
    numeros.agregar(20)
    numeros.agregar(30)

    imprimir(numeros.largo())
    imprimir(numeros.obtener(1))

    numeros.modificar(0, 99)
    imprimir(numeros.obtener(0))

    variable suma = 0
    para (n en numeros) {
        suma = suma + n
    }
    imprimir(suma)
    retornar 0
}
```

| Método | Qué hace |
|---|---|
| `agregar(valor)` | añade al final |
| `obtener(i)` | lee la posición |
| `modificar(i, valor)` | cambia una posición |
| `largo()` | cuántos hay |
| `vaciar()` | los quita todos |

### `Mapa`

Un diccionario de `texto` a `entero`:

```nooki
funcion principal() -> entero {
    variable edades = Mapa<texto, entero>.nuevo()

    variable ana = "Ana"
    variable luis = "Luis"
    edades.insertar(&ana, 30)
    edades.insertar(&luis, 25)

    imprimir(edades.largo())
    imprimir(edades.obtener(&ana))

    si (edades.contiene(&ana)) {
        imprimir("Ana está")
    }

    edades.quitar(&luis)
    imprimir(edades.largo())
    retornar 0
}
```

El mapa **copia la clave**: la variable que usaste sigue siendo tuya. El valor puede ser `entero`,
`flotante` o `texto`:

```nooki
funcion principal() -> entero {
    variable agenda = Mapa<texto, texto>.nuevo()
    variable ana = "Ana" + ""
    variable telefono = "555-1234" + ""
    agenda.insertar(&ana, telefono)
    imprimir(agenda.obtener(&ana))
    retornar 0
}
```

Con valores de texto, `obtener` devuelve una **vista**: el texto pertenece al mapa, así que no hay que
liberarlo ni se puede modificar por ahí.

### `Caja`

Un valor con dueño dentro de una variable prestable:

```nooki
funcion leer(caja: &Caja<entero>) -> entero {
    retornar caja.sacar()
}

funcion principal() -> entero {
    variable caja = Caja<entero>.nuevo(7)
    imprimir(leer(&caja))
    retornar 0
}
```

---

## 10. Estructuras

Agrupan datos y se pasan **por valor**: al asignarlas, se copian.

```nooki
estructura punto {
    publico x: entero
    publico y: entero
}

funcion sumar(a: punto, b: punto) -> punto {
    retornar punto { x: a.x + b.x, y: a.y + b.y }
}

funcion principal() -> entero {
    variable a = punto { x: 1, y: 2 }
    variable b = punto { x: 10, y: 20 }
    variable c = sumar(a, b)

    imprimir(c.x)
    imprimir(c.y)

    // Cambiar la copia no toca el original
    c.x = 99
    imprimir(a.x)      // 1
    imprimir(c.x)      // 99
    retornar 0
}
```

Los campos se declaran con `publico` o `privado`:

```nooki
estructura cuenta {
    publico titular: texto
    privado saldo: entero
}

funcion principal() -> entero {
    variable c = cuenta { titular: "Ana", saldo: 100 }
    imprimir(c.titular)
    // imprimir(c.saldo)   // error: «saldo» es privado
    retornar 0
}
```

Una estructura **no puede heredar** ni tener métodos virtuales: para eso están las clases.

---

## 11. Clases y herencia

Una **clase** es como una estructura, pero se pasa **por referencia** (el valor vive en el montículo y
la variable es un puntero) y admite herencia y polimorfismo.

### Declarar y usar

```nooki
clase persona {
    publico nombre: texto
    publico edad: entero

    publico funcion saludar() -> texto {
        retornar "Hola, soy " + este.nombre
    }
}

funcion principal() -> entero {
    variable p = nuevo persona { nombre: "Ana", edad: 30 }
    imprimir(p.saludar())
    imprimir(p.edad)
    retornar 0
}
```

Dos diferencias con una `estructura`:

- Se crea con **`nuevo`**.
- Dentro de un método, **`este`** se refiere al objeto.

### Constructor y destructor

```nooki
clase contador {
    publico valor: entero

    constructor() {
        este.valor = 0
    }

    destructor() {
        imprimir("adios")
    }

    publico funcion sumar() -> vacio {
        este.valor = este.valor + 1
    }
}

funcion principal() -> entero {
    variable c = nuevo contador { valor: 5 }   // el constructor deja valor en 0
    c.sumar()
    imprimir(c.valor)                         // 1
    retornar 0                                // al salir del ámbito: «adios»
}
```

El **constructor** corre al crear el objeto (después de los campos de `nuevo ... { ... }`, si el
constructor no lleva parámetros) y el **destructor** al liberarlo, con los campos todavía vivos. Los dos
se buscan en la jerarquía y el destructor no lleva parámetros. En su cuerpo los campos se tocan con
`este.campo`.

Con **parámetros**, el objeto se crea con la forma `nuevo Clase(args)` y la clase base se inicializa con
`super(...)`:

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

funcion principal() -> entero {
    variable p = nuevo perro("Rex", "labrador")
    imprimir(p.nombre)     // Rex
    retornar 0
}
```

Un constructor no se sobrescribe (cada clase tiene el suyo); si se usa `nuevo Clase { ... }` con una clase
cuyo constructor lleva parámetros, el error lo dice y sugiere `nuevo Clase(...)`.

### Herencia

`clase hija hereda base`. La hija hereda campos y métodos, y puede **redefinir** los métodos:

```nooki
clase animal {
    publico nombre: texto

    publico funcion hablar() -> texto {
        retornar "..."
    }
}

clase perro hereda animal {
    publico funcion hablar() -> texto {
        retornar "Guau"
    }
}

clase gato hereda animal {
    publico funcion hablar() -> texto {
        retornar "Miau"
    }
}

funcion principal() -> entero {
    variable a = nuevo animal { nombre: "Bicho" }
    variable p = nuevo perro { nombre: "Toby" }
    variable g = nuevo gato { nombre: "Michi" }

    imprimir(a.hablar())
    imprimir(p.hablar())
    imprimir(g.hablar())
    retornar 0
}
```

### Polimorfismo

Una variable declarada con el tipo **base** puede apuntar a un objeto de la clase hija, y la llamada va
a la implementación de la hija:

```nooki
clase figura {
    publico funcion area() -> entero {
        retornar 0
    }
}

clase cuadrado hereda figura {
    publico lado: entero

    publico funcion area() -> entero {
        retornar este.lado * este.lado
    }
}

clase rectangulo hereda figura {
    publico ancho: entero
    publico alto: entero

    publico funcion area() -> entero {
        retornar este.ancho * este.alto
    }
}

funcion principal() -> entero {
    variable c = nuevo cuadrado { lado: 3 }
    variable r = nuevo rectangulo { ancho: 2, alto: 5 }

    variable f: figura = c
    imprimir(f.area())      // 9: la de cuadrado

    f = r
    imprimir(f.area())      // 10: la de rectangulo
    retornar 0
}
```

La llamada se resuelve en ejecución por la tabla de la clase: es **despacho dinámico** de verdad, no una
decisión del compilador.

### `super`

Para llamar a la implementación de la base:

```nooki
clase animal {
    publico nombre: texto

    publico funcion presentarse() -> texto {
        retornar "Soy un animal"
    }
}

clase perro hereda animal {
    publico funcion presentarse() -> texto {
        retornar super.presentarse() + " y ladro"
    }
}

funcion principal() -> entero {
    variable p = nuevo perro { nombre: "Toby" }
    imprimir(p.presentarse())
    retornar 0
}
```

### Clases y estructuras: cuándo usar cada una

| | `estructura` | `clase` |
|---|---|---|
| Paso de valores | por valor (copia) | por referencia |
| Creación | `punto { x: 1 }` | `nuevo punto { x: 1 }` |
| Herencia | no | sí |
| Métodos virtuales | no | sí |
| Cuándo usarla | datos pequeños, sin identidad | objetos con identidad y jerarquía |

---

### Propiedades

Una `propiedad` se lee como un campo, pero es un método. Sirve para poner lógica detrás de un nombre
sin cambiar cómo se usa.

```nooki
clase persona {
    publico edad: entero

    publico propiedad mayor_edad: booleano {
        retornar este.edad >= 18
    }

    publico propiedad decada: entero {
        retornar este.edad / 10
    }
}

funcion principal() -> entero {
    variable p = nuevo persona { edad: 30 }

    si (p.mayor_edad) {
        imprimir("mayor de edad")
    }
    imprimir(p.decada)          // 3
    retornar 0
}
```

La forma corta (`propiedad nombre: T { ... }`) es el getter: se lee como un campo. Con `obtener` y
`establecer` dentro de las llaves, la propiedad también se **escribe**: asignar llama al `establecer`, que
recibe el valor nuevo (el tipo se puede escribir o dejar; sin tipo es el de la propiedad).

```nooki
clase persona {
    publico edad: entero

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
}

funcion principal() -> entero {
    variable p = nuevo persona { edad: 0 }
    p.activo = verdadero      // llama a establecer
    imprimir(p.activo)        // 1
    retornar 0
}
```

Una propiedad sin `establecer` es de solo lectura: asignarle es el error `NOK3015`.

### Métodos estáticos

Un método `estatico` no lleva `este` y se llama con el **nombre de la clase**:

```nooki
clase matematicas {
    publico estatico funcion doble(n: entero) -> entero {
        retornar n * 2
    }
}

funcion principal() -> entero {
    imprimir(matematicas.doble(21))     // 42
    retornar 0
}
```

No entra en la tabla virtual: no hay objeto que despachar.


## 12. Rasgos

Un **rasgo** es un contrato: una lista de métodos que un tipo se compromete a tener. Sirve para tratar
igual a tipos que **no comparten padre**.

```nooki
rasgo Saluda {
    funcion saludar() -> texto
}

clase persona implementa Saluda {
    publico nombre: texto

    publico funcion saludar() -> texto {
        retornar "Hola, soy " + este.nombre
    }
}

clase robot implementa Saluda {
    publico modelo: texto

    publico funcion saludar() -> texto {
        retornar "Bip. Unidad " + este.modelo
    }
}

funcion presentar(quien: &Saluda) -> vacio {
    imprimir(quien.saludar())
}

funcion principal() -> entero {
    variable p = nuevo persona { nombre: "Ana" }
    variable r = nuevo robot { modelo: "R2" }
    presentar(&p)
    presentar(&r)
    retornar 0
}
```

- El compilador **verifica** que la clase tiene todos los métodos del rasgo, con la firma correcta. Si
  falta uno, no compila.
- Un parámetro `&Rasgo` acepta cualquier tipo que implemente ese rasgo.
- Una clase puede implementar **varios** rasgos: `clase cuadrado implementa Describible, Medible`.

### Herencia y rasgos a la vez

Una clase puede heredar y cumplir rasgos, en cualquier orden:

```nooki
rasgo Describible {
    funcion describir() -> texto
}

clase animal {
    publico nombre: texto
}

clase gato hereda animal implementa Describible {
    publico funcion describir() -> texto {
        retornar "gato " + este.nombre
    }
}

funcion presentar(d: &Describible) -> vacio {
    imprimir(d.describir())
}

funcion principal() -> entero {
    variable g = nuevo gato { nombre: "Michi" }
    presentar(&g)
    retornar 0
}
```

---

### `implementar` e `implementa`

Los dos valen. La especificación lista los dos y el compilador acepta cualquiera:

```nooki
interfaz saludable {
    funcion saludar() -> texto
}

clase persona implementar saludable {
    publico funcion saludar() -> texto {
        retornar "hola"
    }
}

funcion principal() -> entero {
    variable p = nuevo persona {}
    variable s: &saludable = &p
    imprimir(s.saludar())
    retornar 0
}
```


## 13. Enumeraciones y `coincide`

Una **enumeración** es un tipo cuyos valores son un conjunto cerrado de variantes, y cada variante puede
llevar datos.

```nooki
enumeracion forma {
    circulo(radio: entero)
    cuadrado(lado: entero)
    sin_forma
}

funcion area(f: forma) -> entero {
    coincide (f) {
        // Para devolver desde una rama hace falta un bloque
        caso circulo(r) => {
            retornar 3 * r * r
        }
        caso cuadrado(l) => {
            retornar l * l
        }
        caso forma.sin_forma => {
            retornar 0
        }
    }
}

funcion principal() -> entero {
    variable c = circulo(2)
    variable q = cuadrado(4)
    variable n = forma.sin_forma

    imprimir(area(c))
    imprimir(area(q))
    imprimir(area(n))
    retornar 0
}
```

### `coincide` es exhaustivo

Si falta una variante, **no compila**. Es lo que evita el clásico «olvidé un caso».

```nooki
enumeracion color {
    rojo,
    verde,
}

funcion nombre(c: color) -> texto {
    coincide (c) {
        caso color.rojo => {
            retornar "rojo"
        }
        caso color.verde => {
            retornar "verde"
        }
    }
}

funcion principal() -> entero {
    variable c = color.rojo
    imprimir(nombre(c))
    retornar 0
}
```

El comodín `_` cubre el resto cuando no quieres enumerar todas.

### Con textos y números

```nooki
funcion principal() -> entero {
    variable dia = 2

    coincide (dia) {
        caso 1 => imprimir("lunes")
        caso 2 => imprimir("martes")
        caso _ => imprimir("otro")
    }

    variable nombre = "Ana"
    coincide (nombre) {
        caso "Ana" => imprimir("hola Ana")
        caso _ => imprimir("hola desconocido")
    }
    retornar 0
}
```

---

## 14. Opcionales y `?.`

Un tipo con `?` significa «puede que no haya nada». Es la forma de decir «esto puede fallar» sin
lanzar una excepción.

```nooki
funcion buscar(pista: texto) -> texto? {
    si (pista == "ana") {
        retornar "Ana"
    }
    retornar nulo
}

funcion principal() -> entero {
    variable nadie: texto? = nulo
    variable alguien = buscar("ana")

    imprimir(nadie ?? "sin nombre")
    imprimir(alguien ?? "sin nombre")

    si (alguien == nulo) {
        imprimir("no hay")
    } sino {
        imprimir("hay")
    }
    retornar 0
}
```

| Pieza | Qué hace |
|---|---|
| `entero?` | el tipo: un entero o nada |
| `nulo` | el «no hay nada» |
| `x ?? valor` | `x` si lo hay, `valor` si no |
| `x == nulo` | comprobar si hay |

### Encadenar con `?.`

Si `p` puede ser nulo y se quiere leer un campo suyo, `?.` no falla cuando no hay: el resultado es
nulo.

```nooki
estructura ficha {
    publico nombre: texto
    publico edad: entero
}

funcion principal() -> entero {
    variable nadie: ficha? = nulo
    variable ana: ficha? = ficha { nombre: "Ana", edad: 30 }

    imprimir(nadie?.nombre ?? "no hay nadie")
    imprimir(ana?.nombre ?? "no hay nadie")
    imprimir(ana?.edad ?? 0)

    si (nadie?.edad == nulo) {
        imprimir("sin edad")
    }
    retornar 0
}
```

Los opcionales funcionan con los tipos primitivos, con las **estructuras** y con las **clases**. Un
acceso plano `p.campo` sobre un opcional es el error `NOK3014`: hay que escribirlo con `p?.campo`. Un opcional de
clase guarda el puntero (o `nulo`), se libera al salir de su ámbito y se accede a un campo con `?.`:

```nooki
clase punto {
    publico x: entero
}

funcion buscar(hay: booleano) -> punto? {
    si (hay) {
        retornar nuevo punto { x: 3 }
    }
    retornar nulo
}

funcion principal() -> entero {
    variable p = buscar(verdadero)
    imprimir(p?.x ?? 0)      // 3
    retornar 0
}
```


## 15. Errores como valores

Nooki **no tiene excepciones**. Una operación que puede fallar devuelve un `resultado`: o el valor, o el
motivo del fallo.

### `Ok` y `Error`

```nooki
usar resultado

funcion dividir(a: entero, b: entero) -> resultado {
    si (b == 0) {
        retornar Error("no se puede dividir entre cero")
    }
    retornar Ok(a / b)
}

funcion principal() -> entero {
    coincide (dividir(10, 2)) {
        caso Ok(v) => imprimir(v)
        caso Error(motivo) => imprimir(motivo)
    }

    coincide (dividir(10, 0)) {
        caso Ok(v) => imprimir(v)
        caso Error(motivo) => imprimir(motivo)
    }
    retornar 0
}
```

### El operador `?`

Propaga el error sin escribir el `coincide`: si el resultado es `Mal`, la función devuelve ese error tal
cual; si es `Bien`, sigue con el valor.

```nooki
usar resultado

funcion dividir(a: entero, b: entero) -> resultado {
    si (b == 0) {
        retornar Error("división entre cero")
    }
    retornar Ok(a / b)
}

funcion mitad(a: entero) -> resultado {
    variable resultado = dividir(a, 2)?
    retornar Ok(resultado)
}

funcion principal() -> entero {
    coincide (mitad(10)) {
        caso Ok(v) => imprimir(v)
        caso Error(motivo) => imprimir(motivo)
    }
    coincide (mitad(3)) {
        caso Ok(v) => imprimir(v)
        caso Error(motivo) => imprimir(motivo)
    }
    retornar 0
}
```

`?` es la forma corta de: «si esto falló, devuelve el fallo; si no, dame el valor».

### Por qué así

Sin excepciones, el compilador sabe exactamente dónde puede fallar algo mirando la firma. Y no hay
`try`/`catch` que se pueda olvidar.

---

## 16. Genéricos

Un tipo puede llevar un parámetro de tipo. Se instancia **explícitamente**, con el tipo entre ángulos:

```nooki
estructura par<T> {
    publico primero: T
    publico segundo: T
}

funcion principal() -> entero {
    variable p = par<entero> { primero: 1, segundo: 2 }
    imprimir(p.primero + p.segundo)

    variable q = par<texto> { primero: "a", segundo: "b" }
    imprimir(q.primero + q.segundo)
    retornar 0
}
```

Cada combinación de tipos genera su propia versión del tipo en C. No hay borrado de tipos ni coste en
ejecución.

Los **métodos** del tipo genérico también se instancian: cada combinación tiene su versión con `T`
sustituido. El cuerpo puede recibir `T`, guardarlo y devolverlo:

```nooki
estructura par<T> {
    publico primero: T
    publico funcion doble() -> T {
        retornar este.primero
    }
}

funcion principal() -> entero {
    variable p = par<entero> { primero: 3 }
    imprimir(p.doble() + 1)      // 4
    retornar 0
}
```

Los genéricos de la biblioteca son `Vector<T>`, `Mapa<texto, entero>` y `Caja<T>`.

---

## 17. Módulos y proyectos

### Un archivo puede usar otro

`usar` importa un módulo. Un módulo es un archivo `.oki` que **no tiene `principal`**:

```text
geometria.oki
    publico funcion area_cuadrado(lado: entero) -> entero {
        retornar lado * lado
    }

principal.oki
    usar geometria

    funcion principal() -> entero {
        imprimir(geometria.area_cuadrado(4))
        retornar 0
    }
```

El primer archivo no tiene `principal`: es un módulo. El segundo lo importa y llama a su función
pública.

Un programa completo que usa la biblioteca estándar:

```nooki
usar matematicas

funcion principal() -> entero {
    imprimir(matematicas.maximo(3, 9))
    imprimir(matematicas.cuadrado(5))
    retornar 0
}
```

Para que la función se pueda usar desde fuera tiene que ser **`publico`**. Lo que no lleva `publico` es
privado del módulo.

Los **tipos** y las **enumeraciones** se nombran igual. Si un módulo declara `estructura punto` y
`enumeracion color`, el programa los usa con su módulo: `figuras.punto`, `figuras.punto { x: 1 }`,
`nuevo figuras.persona`, `figuras.color.rojo` o `caso figuras.color.rojo`. Con
`importar figuras como f` vale `f.punto`. Sin calificar vale el del único módulo que lo defina; si lo
definen varios es `NOK3016` (hay que calificarlo) y un tipo privado de otro módulo es `NOK3009`. Dentro de
un módulo, su propio tipo tiene prioridad.

### Dónde busca el compilador

1. Junto al archivo que hace el `usar`.
2. En una carpeta `biblioteca/` del proyecto.
3. Subiendo por las carpetas padre.
4. En las dependencias del `nooki.toml`.
5. En la biblioteca estándar, que va dentro del compilador.

### Un proyecto

```bash
$ nooki nuevo demo
$ cd demo
$ nooki construir
```

`nooki nuevo` crea:

```
demo/
├── nooki.toml          el manifiesto
├── principal.oki       el programa
├── biblioteca/         aquí van los módulos del proyecto
└── pruebas/            aquí van las pruebas
```

El manifiesto (explicado a fondo en [`docs/PROYECTO.md`](docs/PROYECTO.md)):

```text
[proyecto]
nombre = "demo"
version = "0.1.0"

[dependencias]
utilidades = { ruta = "../utilidades" }
```

### Pruebas del proyecto

`nooki probar` ejecuta los archivos de `pruebas/` y compara su salida con el `.esperado` de al lado:

```
pruebas/
├── suma.oki
└── suma.esperado
```

---

### `importar` y `exportar`

`importar` es la forma que describe la especificación, y hace lo mismo que `usar`. Con llaves se
indican los nombres que se quieren, aunque el módulo se carga entero:

```nooki
importar textos.{de_entero, ordenar}

funcion principal() -> entero {
    imprimir(de_entero(42))
    retornar 0
}
```

Con `como` se le da otro nombre al módulo:

```nooki
importar textos como t

funcion principal() -> entero {
    imprimir(t.de_entero(42))
    retornar 0
}
```

`exportar` es `publico`: lo que se marca así se ve desde otros módulos. Una `constante` marcada
`publico` en un módulo se ve sin calificar en el archivo que lo importa (las privadas no).

```nooki
exportar funcion doble(n: entero) -> entero {
    retornar n * 2
}

exportar constante LIMITE = 10
```


## 18. Memoria: propiedad y préstamos

Esta es la parte que hace a Nooki distinto. Se lee una vez y se entiende para siempre.

### La regla: cada valor tiene un dueño

Un valor con dueño —`texto`, `Vector`, `Mapa`, `Caja` y las clases— pertenece **a una sola variable** en
cada momento. Cuando lo pasas a otro sitio, **se mueve**: el original deja de valer.

```nooki
funcion principal() -> entero {
    variable original = "hola"
    variable copia = original          // se MUEVE: «original» queda vacío
    imprimir(copia)
    retornar 0
}
```

Usar `original` después de moverlo es un error de compilación (`NOK5001`):

```text
funcion principal() -> entero {
    variable original = "hola"
    variable copia = original
    imprimir(original)      // error[NOK5001]: el valor se movió antes
    retornar 0
}
```

Es el mismo mecanismo que un `std::move` de C++, pero sin escribirlo y comprobado por el compilador.

### Prestar en lugar de mover: `&`

Si solo quieres **leer**, presta:

```nooki
funcion longitud(frase: &texto) -> entero {
    retornar frase.largo()
}

funcion principal() -> entero {
    variable saludo = "hola"
    imprimir(longitud(&saludo))
    imprimir(saludo)        // sigue siendo mío
    retornar 0
}
```

### Prestar para escribir: `&mutable`

```nooki
funcion sumar_a(contador: &mutable Caja<entero>, cuanto: entero) -> vacio {
    contador.poner(contador.sacar() + cuanto)
}

funcion principal() -> entero {
    variable caja = Caja<entero>.nuevo(0)
    sumar_a(&mutable caja, 1)
    imprimir(caja.sacar())
    retornar 0
}
```

Dentro de la función, el parámetro prestado es un **puntero**: para usar el valor como tal se
desreferencia con `*`:

```nooki
funcion longitud(frase: &texto) -> entero {
    variable copia = *frase      // se copia el valor prestado
    retornar copia.largo()
}

funcion principal() -> entero {
    variable saludo = "hola"
    imprimir(longitud(&saludo))
    retornar 0
}
```

Se presta una variable de **cualquier tipo**, no solo una caja: un `entero`, un `flotante`... Se escribe a
través de ella con `*`:

```nooki
funcion doblar(x: &mutable entero) -> vacio {
    *x = *x + *x
}

funcion principal() -> entero {
    variable n = 3
    doblar(&mutable n)
    imprimir(n)          // 6
    retornar 0
}
```

Un préstamo normal no deja modificar:

```text
funcion cambiar(frase: &texto) -> vacio {
    frase = "otra"      // error: no se puede escribir en un préstamo inmutable (NOK4009)
}
```

Un préstamo también se puede **guardar en una variable** (`variable d: &persona = &p`). Dura lo que esa
variable, y mientras viva el dueño no se puede mover ni reasignar. El préstamo se puede pasar a otra variable
(`variable e = d`), pero no se reasigna (`d = &q` es `NOK5009`); devolverlo es `NOK5006` y prestarlo otra vez
(`&d`) es `NOK4008`.

```nooki
clase persona { publico nombre: texto }

funcion principal() -> entero {
    variable p = nuevo persona { nombre: "Ana" + "" }
    variable d: &persona = &p
    imprimir(d.nombre)      // Ana
    // Mientras d viva, p no se puede mover: sería NOK5007.
    retornar 0
}
```

### Las reglas, en una tabla

| Regla | Qué evita | Código si se rompe |
|---|---|---|
| Un solo dueño | dos liberaciones del mismo valor | `NOK5004` |
| Pasar por valor mueve | copias caras invisibles | — |
| No se usa lo movido | leer memoria liberada | `NOK5001` |
| No se mueve mientras está prestado | referencias colgando | `NOK5007` |
| No se guarda un préstamo | préstamos que sobreviven al dueño | `NOK5002` |
| No escapa un préstamo local | devolver algo que muere | `NOK5006` |
| Un préstamo mutable, solo | escrituras simultáneas | `NOK5003` |
| Un préstamo guardado no se reasigna | dueños que cambian sin avisar | `NOK5009` |

**Cuando el compilador no puede garantizar algo, lo rechaza.** No hay casos «ya veremos en ejecución».

### Qué hace el compilador por ti

- Libera los textos y colecciones al final del bloque, al salir de un bucle con `romper` y al volver de
  una función.
- Al asignar una colección, libera la que hubiera en el destino y mueve la nueva.
- Al asignar un texto, libera el búfer viejo.

No tienes que escribir `free` ni `liberar`. Y si te olvidas de algo, no compila.

---

## 19. Llamar a C

`externo funcion` declara una función de C. Nooki genera la llamada y deja que el enlazador la resuelva
contra la biblioteca del sistema.

```nooki
// La libc está enlazada siempre: strlen cuenta los bytes de una cadena.
externo funcion strlen(cadena: &texto) -> entero

funcion principal() -> entero {
    variable saludo = "hola"
    imprimir(strlen(&saludo))
    retornar 0
}
```

### Cómo se traducen los tipos

| Nooki | C |
|---|---|
| `entero` | `long long` |
| `flotante` | `double` |
| `booleano` | `int` |
| `texto` (ida) | `const char*` |
| `texto` (vuelta) | `const char*` — Nooki copia la cadena |
| `&texto` | `const char*` |
| `&entero` | `long long*` |
| `X` (de `externo estructura`) | `struct X` |
| `&X` (de `externo estructura`) | `const struct X*` |
| `nulo` | `NULL` |

```nooki
// Una función de C que devuelve un texto: Nooki se queda con una copia.
externo funcion getenv(nombre: &texto) -> texto

funcion principal() -> entero {
    variable cual = "PATH"
    variable ruta = getenv(&cual)
    si (ruta.largo() > 0) {
        imprimir("hay PATH")
    }
    retornar 0
}
```

### Estructuras de C

`externo estructura` describe un `struct` de C para usarlo desde Nooki: el nombre de C es el mismo
(`intervalo` es `struct intervalo`) y los campos van en el mismo orden. Los campos pueden ser escalares
(`entero`, `flotante`, `booleano`, `caracter`) u otra `externo estructura` (el generador las ordena por
dependencia); otro tipo es el error `NOK3017`.

```nooki
externo estructura intervalo {
    publico inicio: entero
    publico fin: entero
}

externo funcion consumir(p: &intervalo) -> entero

funcion tamano_de(v: &intervalo) -> entero {
    retornar v.fin - v.inicio
}

funcion principal() -> entero {
    variable i = intervalo { inicio: 2, fin: 7 }
    imprimir(tamano_de(&i))
    retornar 0
}
```

La estructura es un tipo normal de Nooki: se construye con `intervalo { inicio: 2, fin: 7 }`, se copia
por valor y se presta con `&`. El compilador no puede comprobar que el layout coincida con el de la
biblioteca: si no coincide, el resultado es indefinido. Un préstamo `&intervalo` viaja como
`const struct intervalo*`.

### Elegir biblioteca

El texto que va tras `externo` es la biblioteca del enlazador: `externo "m"` pide `-lm`. `"C"` es la
biblioteca de C, que ya está enlazada. El nombre solo lleva letras, cifras, `_`, `-`, `+` y `.`.

```nooki
externo "m" funcion sqrt(x: flotante) -> flotante

funcion principal() -> entero {
    variable r = sqrt(16.0)
    si (r == 4.0) {
        imprimir("la raiz de 16 es 4")
    }
    retornar 0
}
```

### Para la biblioteca estándar

Los módulos de `archivo` usan esta vía para leer y escribir archivos: `externo` a `fopen`/`fread`, y una
envoltura en Nooki que devuelve `Bien` o `Mal`.

---

## 20. `inseguro` y `asm!`

### `inseguro`

Dentro de un bloque `inseguro { }` se desactivan **las comprobaciones de la aritmética entera**. Nada
más: la propiedad y los tipos siguen comprobándose igual.

```nooki
funcion principal() -> entero {
    variable a = 1

    inseguro {
        // Aquí un desbordamiento no detiene el programa: da la vuelta.
        a = a + 1
    }

    imprimir(a)
    retornar 0
}
```

Sirve para código que sabe lo que hace con los números —un hash, un decodificador— y no quiere pagar la
comprobación en cada suma.

### `asm!`

### Una tabla en memoria

`datos.tabla(sql)` devuelve una **`Tabla`**: el resultado ya cargado, con el que se trabaja fila a fila en
lugar de leer texto.

```nooki
usar datos
usar textos

funcion principal() -> entero {
    variable consulta = "SELECT ciudad, SUM(unidades) AS u FROM read_csv('ventas.csv') GROUP BY ciudad" + ""
    variable t = datos.tabla(&consulta)

    si (!datos.hay(t)) {
        imprimir(datos.error())
        retornar 1
    }

    variable total = 0
    variable f = 0
    mientras (f < datos.filas(t)) {
        variable ciudad = datos.valor(t, f, 0)
        variable unidades = datos.entero_de(t, f, 1)
        imprimir(ciudad + ": " + textos.de_entero(unidades))
        total = total + unidades
        f = f + 1
    }
    imprimir(textos.de_entero(total))

    datos.liberar(t)
    retornar 0
}
```

Y se le pueden **añadir columnas calculadas**: se construye un `Vector<texto>` con un bucle —lo que en pandas
sería un `apply`— y se añade a la tabla.

```nooki
usar datos
usar textos

funcion principal() -> entero {
    variable consulta = "SELECT * FROM (VALUES ('Madrid', 10, 5), ('Lima', 7, 4)) AS v(ciudad, unidades, precio)" + ""
    variable t = datos.tabla(&consulta)

    variable importes = Vector<texto>.nuevo()
    variable f = 0
    mientras (f < datos.filas(t)) {
        variable unidades = datos.entero_de(t, f, 1)
        variable precio = datos.numero(t, f, 2)
        importes.agregar(textos.de_flotante((unidades como flotante) * precio) + "")
        f = f + 1
    }

    variable nombre = "importe" + ""
    si (datos.agregar_columna(t, &nombre, importes)) {
        imprimir(datos.a_texto(t))
    }
    datos.liberar(t)
    retornar 0
}
```

Y se puede pedir una columna **por su nombre**, que es lo más cómodo: `indice_columna(t, "unidades")` da su
posición (o `-1`), `hay_columna(t, "unidades")` dice si está, y `columna_por_nombre`, `valor_por_nombre`,
`numero_por_nombre` y `entero_por_nombre` leen directamente sin llevar el índice a mano. La tabla se guarda
con `guardar(t, &ruta)`.

Los accesos: `filas(t)`, `columnas(t)`, `nombre_columna(t, c)`, `valor(t, f, c)` (texto),
`numero(t, f, c)` y `entero_de(t, f, c)` (ya convertidos), `columna(t, c)` (un `Vector<texto>` con la
columna entera) y `a_texto(t)` (la tabla en CSV). Hay que **liberarla** con `datos.liberar(t)`: la tabla
vive en memoria del programa, no en la base de datos.

### Funciones como argumento

Una función se puede pasar a otra, siempre que su tipo encaje. Se escribe con `funcion(...) -> tipo`:

```nooki
usar textos

funcion es_par(n: entero) -> booleano {
    retornar n % 2 == 0
}

funcion filtrar(numeros: &Vector<entero>, cumple: funcion(entero) -> booleano) -> Vector<entero> {
    variable salida = Vector<entero>.nuevo()
    variable i = 0
    mientras (i < numeros.largo()) {
        si (cumple(numeros.obtener(i))) {
            salida.agregar(numeros.obtener(i))
        }
        i = i + 1
    }
    retornar salida
}

funcion principal() -> entero {
    variable numeros = Vector<entero>.nuevo()
    numeros.agregar(1)
    numeros.agregar(2)
    numeros.agregar(3)
    numeros.agregar(4)

    variable pares = filtrar(&numeros, es_par)
    variable k = 0
    mientras (k < pares.largo()) {
        imprimir(textos.de_entero(pares.obtener(k)))
        k = k + 1
    }
    retornar 0
}
```

Dentro de la función que la recibe, el parámetro se llama como cualquier función.

Y una función se puede **guardar en una variable**, escribiendo su tipo:

```nooki
funcion doblar(n: entero) -> entero {
    retornar n * 2
}

funcion sumar_uno(n: entero) -> entero {
    retornar n + 1
}

funcion principal() -> entero {
    variable f: funcion(entero) -> entero = doblar
    imprimir(f(21))

    f = sumar_uno
    imprimir(f(21))
    retornar 0
}
```

Y se puede escribir **ahí mismo**, sin declararla aparte, con una lambda:

```nooki
funcion aplicar(valor: entero, cambio: funcion(entero) -> entero) -> entero {
    retornar cambio(valor)
}

funcion principal() -> entero {
    imprimir(aplicar(21, funcion(n: entero) -> entero => n * 2))

    variable triple = funcion(n: entero) -> entero => n * 3
    imprimir(triple(5))
    retornar 0
}
```

La forma es `funcion(parámetros) -> tipo => expresión`, y el cuerpo es **una sola expresión**.

Si la lambda usa una variable de fuera, se la **lleva copiada**: eso es un **cierre**, y su tipo es
`cierre(A) -> R`.

```nooki
usar textos

funcion principal() -> entero {
    variable base = 10
    variable saludo = "hola " + ""

    variable suma = funcion(n: entero) -> entero => n + base
    variable saluda = funcion(nombre: texto) -> texto => saludo + nombre

    imprimir(textos.de_entero(suma(5)))   // 15
    imprimir(saluda("Ana"))               // hola Ana
    retornar 0
}
```

El cierre **es dueño de lo que capturó** y lo libera al salir del ámbito, igual que un `Vector`. Se copia
el valor en el momento de crear la lambda: si después cambias `base`, el cierre sigue con el valor viejo, y
dentro de un bucle cada vuelta captura lo suyo.

Un cierre se puede **devolver** desde una función —lo que da fábricas de callbacks— escribiendo su tipo:

```nooki
usar textos

funcion sumador(base: entero) -> cierre(entero) -> entero {
    retornar funcion(n: entero) -> entero => n + base
}

funcion principal() -> entero {
    variable mas_cinco: cierre(entero) -> entero = sumador(5)
    imprimir(textos.de_entero(mas_cinco(2)))   // 7
    retornar 0
}
```

Cada llamada a la fábrica da un entorno nuevo, así que dos sumadores no se pisan.

Y se puede **pasar a otra función** que espere un `cierre(...)`:

```nooki
usar textos

funcion sumador(base: entero) -> cierre(entero) -> entero {
    retornar funcion(n: entero) -> entero => n + base
}

funcion aplicar(f: cierre(entero) -> entero, n: entero) -> entero {
    retornar f(n)
}

funcion principal() -> entero {
    variable mas_cinco: cierre(entero) -> entero = sumador(5)
    imprimir(textos.de_entero(aplicar(mas_cinco, 10)))   // 15

    // Y una lambda sin capturas va directa, sin declararla:
    imprimir(textos.de_entero(aplicar(funcion(n: entero) -> entero => n * 2, 21)))   // 42
    retornar 0
}
```

Al pasarlo, el cierre **no se copia**: el parámetro lo usa y el dueño sigue siendo el que lo creó.

También se puede **cambiar** el cierre de una variable ya declarada; el entorno viejo se libera y se queda el
nuevo:

```nooki
usar textos

funcion principal() -> entero {
    variable base = 1
    variable f = funcion(n: entero) -> entero => n + base
    imprimir(textos.de_entero(f(10)))    // 11

    base = 100
    f = funcion(n: entero) -> entero => n * base
    imprimir(textos.de_entero(f(10)))    // 1000, con el valor nuevo de base
    retornar 0
}
```

Y un cierre se puede **pasar de una variable a otra**, moviéndolo:

```nooki
usar textos

funcion principal() -> entero {
    variable uno = 1
    variable dos = 2

    variable a = funcion(n: entero) -> entero => n + uno
    variable b = funcion(n: entero) -> entero => n * dos
    imprimir(textos.de_entero(b(10)))   // 20

    b = a                               // el entorno de «a» pasa a «b»
    imprimir(textos.de_entero(b(10)))   // 11
    retornar 0
}
```

Después de moverlo, la variable de origen ya no vale: usar `a` da `NOK5001: el valor se movió antes`. El
entorno viejo de `b` se libera en el momento.

Después de moverlo, la variable de origen ya no vale, y el compilador lo dice en la línea exacta. El entorno
viejo de `b` se libera en el momento.

Lo único que sigue sin poder hacerse es **capturar `Vector`, `Mapa` o `Caja`**: se mueven, no se copian, y
compartirlas con un cierre que pueda sobrevivirlas no está resuelto (`NOK6003` lo dice). Mientras tanto, el
estado se pasa como valor:

```nooki
usar textos

funcion principal() -> entero {
    variable estado = 0
    variable siguiente = funcion(n: entero) -> entero => n + 1
    estado = siguiente(estado)     // 1
    estado = siguiente(estado)     // 2
    imprimir(textos.de_entero(estado))
    retornar 0
}
```

Es explícito y no cuesta nada en ejecución. Y cuando el estado tiene que ser **compartido**, hay una celda con
recuento de referencias, `Compartido<T>`:

```nooki
usar textos

funcion principal() -> entero {
    variable cuenta = Compartido<entero>.nuevo(0)

    variable sube = funcion() -> entero => cuenta.sacar() + 1
    variable baja = funcion() -> entero => cuenta.sacar() - 1

    cuenta.poner(sube())
    cuenta.poner(sube())
    cuenta.poner(baja())

    imprimir(textos.de_entero(cuenta.sacar()))   // 1
    retornar 0
}
```

Los dos cierres ven **la misma** celda, así que el contador acumula. `Compartido` cuenta sus referencias: el
ámbito tiene una, cada cierre que la captura suma otra, y el valor se libera cuando la última se suelta. Por
eso se puede capturar, al revés que una `Caja`, que es de un solo dueño.

`Compartido` tiene tres formas: **de entero**, **de texto** y **de una estructura sin campos con dueño**.

```nooki
usar textos

funcion principal() -> entero {
    variable eco = Compartido<texto>.nuevo("hola" + "")
    variable saluda = funcion(v: texto) -> texto => eco.sacar() + " " + v

    eco.poner(saluda("Ana"))
    imprimir(eco.sacar())    // hola Ana
    retornar 0
}
```

`sacar()` devuelve una **copia** del texto, así que no se queda colgando si después se escribe. `poner(...)`
copia lo que le llegan y libera el texto anterior.

Y de una estructura, con su tipo escrito:

```nooki
usar textos

estructura punto {
    publico x: entero
    publico y: entero
}

funcion principal() -> entero {
    variable centro: Compartido<punto> = Compartido<punto>.nuevo(punto { x: 1, y: 2 })
    variable leer = funcion() -> punto => centro.sacar()
    variable mover = funcion(dx: entero) -> vacio => centro.poner(punto { x: centro.sacar().x + dx, y: 0 })

    imprimir(textos.de_entero(leer().x))   // 1
    mover(10)
    imprimir(textos.de_entero(leer().x))   // 11
    retornar 0
}
```

Y puede llevar campos con dueño dentro: la celda guarda una **copia en profundidad** y la libera con los
ayudantes de copia de la estructura —los mismos que usa un `Vector`—, así que `sacar` devuelve una copia que es
de quien la recibe:

```nooki
usar textos

estructura ficha {
    publico nombre: texto
    publico edad: entero
}

funcion principal() -> entero {
    variable c: Compartido<ficha> = Compartido<ficha>.nuevo(ficha { nombre: "Ana" + "", edad: 30 })
    variable leer = funcion() -> ficha => c.sacar()
    variable cambiar = funcion(nombre: texto) -> vacio => c.poner(ficha { nombre: nombre, edad: 31 })

    variable f = leer()
    cambiar("Bea" + "")
    imprimir(leer().nombre)   // Bea
    imprimir(f.nombre)        // Ana: la copia es suya
    retornar 0
}
```

El tipo hay que escribirlo (`variable centro: Compartido<punto> = ...`), igual que con un cierre que sale de una
fábrica: sin él, el compilador no sabe qué celda es.

`Caja<T>` sigue guardando **solo un entero**: con `Caja<flotante>` el valor se convertía sin avisar —2,5
truncaba a 2—, así que desde la 1.0.23 es `NOK2004`. Para compartir está `Compartido`; `Caja` se queda como la
celda barata de un solo dueño.

### Recibir argumentos

Un programa puede leer con qué argumentos se lanzó:

```nooki
usar sistema

funcion principal() -> entero {
    variable lista = sistema.argumentos()
    variable i = 0
    mientras (i < lista.largo()) {
        imprimir(lista.obtener(i))
        i = i + 1
    }
    si (sistema.cuantos_argumentos() > 0) {
        imprimir("el primero es " + sistema.argumento(0))
    }
    retornar 0
}
```

Con `nooki ejecutar programa.oki uno dos`, `argumentos()` devuelve los dos y el nombre del programa no
aparece. Lo que va detrás del fuente son argumentos del programa; las opciones del compilador empiezan por
guion y van antes.

### Análisis de datos con SQL

Para lo que en pandas sería un `groupby`, un `pivot_table`, un `merge` o un `rolling`, hay un módulo `datos`
con SQL y un motor de verdad detrás:

```nooki
usar datos

funcion principal() -> entero {
    variable consulta = "SELECT ciudad, SUM(unidades) AS total FROM read_csv('ventas.csv', delim=';') GROUP BY ciudad" + ""
    imprimir(datos.consultar(&consulta))
    retornar 0
}
```

`consultar` devuelve el resultado en CSV; `a_csv` y `a_parquet` lo guardan en un archivo.

La biblioteca de **DuckDB** viaja con la distribución (`duckdb.dll` junto al ejecutable, o
`libduckdb.so`), y el programa la carga la primera vez que la usa: si no analizas datos, no se abre. Si
prefieres la tuya, apunta `NOOKI_DUCKDB` a su ruta. Y si lo que necesitas es Python con pandas —un
`apply` con una función tuya, una gráfica—, usa `sistema` con el guion de Python: las dos cosas conviven.

### Hablar con otro programa

A veces la herramienta existe ya y no tiene sentido reescribirla: un guion de Python con pandas, un
programa del sistema, un conversor. El módulo `sistema` lanza la orden y recoge lo que responda:

```nooki
usar sistema

funcion principal() -> entero {
    variable listado = sistema.capturar("echo hola")
    imprimir(listado)

    variable codigo = sistema.ejecutar("python analisis.py datos.csv salida.csv")
    si (codigo != 0) {
        imprimir("el guion falló")
    }
    retornar 0
}
```

La orden es una **línea de comandos**: se ejecuta con el intérprete del sistema (`cmd` en Windows, `sh` en
Linux), y las comillas de las rutas con espacios son cosa de quien la escribe. `capturar` devuelve la salida
estándar; `ejecutar`, el código de salida.

### Punteros y memoria manual

Dentro de `inseguro` también se puede pedir memoria y tocarla. Es lo que hace falta para hablar con el
hardware o con una biblioteca de C:

```nooki
funcion principal() -> entero {
    variable total = 0
    inseguro {
        variable p = reservar(16)
        escribir_en(p, 0, 42)
        escribir_en(p, 8, 100)
        total = leer_en(p, 0) + leer_en(p, 8)
        liberar(p)
    }
    imprimir(total)
    retornar 0
}
```

`desde_direccion(n)` construye un puntero a una dirección concreta, que es como se leen y escriben los
registros de un dispositivo; `direccion_de(p)` la devuelve. **No hay comprobación de límites ni libertad
automática**: si te sales de lo reservado o liberas dos veces, el programa se rompe, y eso es lo que
significa `inseguro`.

Permite insertar ensamblador en línea. **Solo dentro de `inseguro`**; fuera es un error (`NOK3012`).

```nooki
funcion principal() -> entero {
    variable resultado = 0

    inseguro {
        asm!("nop")
    }

    imprimir(resultado)
    retornar 0
}
```

El texto se copia tal cual al C generado como `__asm__(...)`, así que funciona con GCC, Clang y MinGW, y
**no** con MSVC (que rechaza compilarlo).

---

## 21. La biblioteca estándar

Dieciséis módulos, todos escritos en Nooki. Se usan con `usar` y el nombre.

### Datos y textos

| Módulo | Contenido |
|---|---|
| `resultado` | `Ok(valor)`, `Error(mensaje)` |
| `matematicas` | `maximo(a, b)`, `minimo(a, b)`, `absoluto(n)`, `cuadrado(n)` |
| `textos` | `unir(&partes, separador)`, `repetir(&pieza, veces)`, `contar(&frase, &aguja)` |
| `listas` | `suma(&v)`, `mayor(&v)`, `menor(&v)`, `promedio(&v)`, `contiene(&v, valor)` |
| `fechas` | `bisiesto(a)`, `dias_del_mes(m, a)`, `dias_del_anio(a)`, `a_dias(a, m, d)`, `a_anio(dias)`, `a_mes(dias)`, `a_dia(dias)`, `sumar_dias(dias, n)`, `dia_de_la_semana(dias)` |
| `archivo` | `existe(&ruta)`, `leer(&ruta)`, `escribir(&ruta, &contenido)` |
| `pln` | `normalizar(&frase)`, `tokenizar(&frase)`, `contar(&palabras)`, `unicas(&palabras)`, `distintas(&palabras)`, `distancia(&a, &b)`, `jaccard(&a, &b)`, `contiene_texto(&palabras, &buscada)`, `cuantas(&palabras)` |

```nooki
usar matematicas
usar textos

funcion principal() -> entero {
    imprimir(matematicas.maximo(3, 9))
    imprimir(matematicas.absoluto(0 - 7))

    variable trozo = "ab"
    imprimir(textos.repetir(&trozo, 3))
    retornar 0
}
```

### Leer datos de un archivo CSV

```nooki
usar csv

funcion principal() -> entero {
    variable ruta = "notas.csv" + ""

    variable filas = csv.filas(&ruta)
    variable punto_coma = ";" + ""

    variable i = 1
    mientras (i < filas.largo()) {
        variable fila = filas.obtener(i)
        variable campos = csv.campos_con(&fila, &punto_coma)
        variable nombre = campos.obtener(0)
        variable nota = campos.obtener(2)
        imprimir(nombre)
        imprimir(csv.a_numero(&nota))
        i = i + 1
    }
    retornar 0
}
```

`csv.campos` separa por comas; `csv.campos_con` admite otro separador, que es lo que hace falta cuando los
números llevan coma decimal y el archivo usa `;`. La primera fila suele ser la cabecera: empieza en 1.

### Interfaz gráfica

| Módulo | Contenido |
|---|---|
| `ventana` | `abrir`, `viva`, `evento`, `evento_x/y/tecla/letra`, `es_*`, `limpiar`, `rectangulo`, `linea`, `escribir_texto`, `presentar`, `color_en`, `cerrar`, `pausa`, `repintar` |
| `diseno` | `columna`, `fila`, `centrar`, `repartir` |
| `controles` | `etiqueta`, `boton`, `barra`, `campo` |
| `accesibilidad` | `luminancia`, `legible`, `texto_sobre`, `foco` |
| `imagenes` | `cargar`, `cargada`, `ancho`, `alto`, `color_en`, `dibujar`, `soltar` |

`imagenes.cargar` lee **BMP** (24 o 32 bits) y **PNG** (gris, RGB, paleta, gris con alfa y RGBA; profundidades
de 1 a 16 bits; los cinco filtros de PNG; sin entrelazar). El alfa se descarta y los píxeles quedan en
`0xRRGGBB`, como en BMP.

### Inteligencia artificial

| Módulo | Contenido |
|---|---|
| `tensor` | `ceros`, `lleno`, `identidad`, `leer`, `poner`, `suma`, `resta`, `escalar`, `producto`, `transpuesta`, `determinante`, `media`, `varianza`, `normalizar`, `relu`, `sigmoides`, `softmax` |
| `tabla` | `crear`, `columna_entero`, `columna_texto`, `poner_*`, `valor_*`, `filtrar`, `ordenar`, `contar_por`, `suma`, `media`, `minimo`, `maximo` |
| `autograd` | `dato`, `valor`, `gradiente`, `suma`, `resta`, `producto`, `division`, `relu`, `sigmoides`, `atras`, `liberar` |
| `redes` | `nueva`, `ejemplo`, `ejemplos`, `entrenar`, `predecir`, `error`, `liberar` |

---

### Hilos

Un hilo ejecuta una función **sin capturas**: no puede referirse a variables locales de quien lo crea. Por eso
dos hilos no comparten nada, y no hace falta un verificador de carreras.

```nooki
usar hilos

funcion trabajo() -> vacio {
    variable suma = 0
    variable i = 0
    mientras (i < 1000) {
        suma = suma + i
        i = i + 1
    }
}

funcion principal() -> entero {
    variable h = hilos.crear(funcion() -> vacio => trabajo())
    hilos.unir(h)
    imprimir("hecho")
    retornar 0
}
```

| Función | Qué hace |
|---|---|
| `hilos.crear(trabajo)` | arranca el hilo; devuelve su identificador |
| `hilos.unir(id)` | espera a que termine y lo libera |
| `hilos.procesadores()` | cuántos hay, para dimensionar el paralelismo |

Compartir estado se hace **pasando mensajes** por un canal. El hilo que produce recibe el identificador del
canal con `crear_con`, que le pasa un entero (las funciones de hilo no capturan variables):

```nooki
usar hilos

funcion productor(canal: entero) -> vacio {
    hilos.enviar(canal, 42)
}

funcion principal() -> entero {
    variable c = hilos.canal_nuevo()
    variable h = hilos.crear_con(funcion(n: entero) -> vacio => productor(n), c)
    imprimir(hilos.recibir(c))       // 42
    hilos.unir(h)
    hilos.cerrar_canal(c)
    retornar 0
}
```

| Función | Qué hace |
|---|---|
| `hilos.canal_nuevo()` | crea el canal (hasta 64 enteros) |
| `hilos.enviar(canal, valor)` | mete un entero; espera si está lleno |
| `hilos.recibir(canal)` | saca el siguiente; espera si está vacío |
| `hilos.pendientes(canal)` | cuántos hay, sin esperar |
| `hilos.cerrar_canal(canal)` | lo libera |

El canal **copia** números: no hay memoria compartida que proteger. Un canal de textos todavía no existe.

### JSON

```nooki
usar json

funcion principal() -> entero {
    variable entrada = "{ \"nombre\": \"Ana\", \"edad\": 30 }" + ""
    variable doc = json.analizar(&entrada)
    si (doc == 0) {
        imprimir("no es JSON")
        retornar 1
    }
    imprimir(json.como_texto(doc, "nombre"))   // Ana
    imprimir(json.como_entero(doc, "edad"))    // 30
    variable salida = json.escribir(doc)
    imprimir(salida)
    json.liberar(doc)
    retornar 0
}
```

| Lectura | Qué hace |
|---|---|
| `json.analizar(&texto)` | el documento (0 si no es JSON válido) |
| `json.categoria(doc, ruta)` | 0 nulo, 1 booleano, 2 número, 3 texto, 4 lista, 5 objeto |
| `json.hay(doc, ruta)` | si existe la ruta |
| `json.como_texto`, `como_entero`, `como_flotante`, `como_booleano` | el valor |
| `json.largo(doc, ruta)` | elementos de una lista u objeto |
| `json.escribir(doc)` / `json.bonito(doc)` | a texto |
| `json.quitar(doc, ruta, i)` | quita el elemento (o miembro) `i`; verdadero si lo quitó |
| `json.liberar(doc)` | suelta el documento |

Para construir: `json.objeto()`, `json.lista()`, `json.de_texto`/`de_entero`/`de_flotante`/`de_booleano`/`de_nulo`,
y `json.poner(destino, clave, hijo)` / `json.anadir(destino, hijo)`. Las rutas usan puntos e índices:
`"usuario.nombre"`, `"items[2]"`.

### HTTP

Sobre `red` y `hilos`, el módulo `http` habla HTTP/1.1 con `Content-Length`.

```nooki
usar http

funcion principal() -> entero {
    variable url = "http://127.0.0.1:8080/saludo" + ""
    variable r = http.traer(&url)
    coincide (r) {
        caso Respuesta(estado, cuerpo, cabeceras) => {
            imprimir(estado)
            imprimir(cuerpo)
        }
        caso Fallo(motivo) => {
            imprimir(motivo)
        }
    }
    retornar 0
}
```

| Cliente | Qué hace |
|---|---|
| `http.traer(&url)` | GET; devuelve `respuesta_http` |
| `http.pedir(&metodo, &url, &cuerpo, &cabeceras)` | cualquier método |
| `http.conectar(host, puerto)` | una conexión para varias peticiones (0 si no puede) |
| `http.conectar_seguro(host, puerto)` | como `conectar`, pero con TLS |
| `http.pedir_en(sesion, &metodo, &ruta, &cuerpo, &cabeceras)` | una petición por esa conexión |
| `http.cerrar_sesion(sesion)` | suelta la conexión |
| `Respuesta(estado, cuerpo, cabeceras)` / `Fallo(motivo)` | las variantes |

| Servidor | Qué hace |
|---|---|
| `http.escuchar(puerto)` | abre el servidor en loopback; `0` pide un puerto libre |
| `http.escuchar_seguro(puerto, &certificado, &clave)` | como `escuchar`, pero con TLS (PEM en Unix; PFX y su contraseña en Windows) |
| `http.puerto(servidor)` | el puerto |
| `http.atender(servidor)` | espera una petición |
| `http.metodo`, `http.ruta`, `http.cuerpo`, `http.cabeceras` | consulta la petición |
| `http.cabecera(&cabeceras, &nombre)` | una cabecera por su nombre (sin distinguir mayúsculas) |
| `http.responder(peticion, estado, &texto)` | contesta con `Content-Type: text/plain` |
| `http.responder_con(peticion, estado, &texto, &cabeceras)` | contesta con cabeceras propias |
| `http.liberar(peticion)`, `http.cerrar(servidor)` | sueltan memoria |

El cliente habla `http://` y `https://`; el servidor escucha en loopback. Con `escuchar_seguro` cada
conexión del servidor habla TLS (certificado y clave PEM en Unix; un PFX y su contraseña en Windows); con
`escuchar` sigue siendo HTTP. Con `https://` se valida el certificado del servidor y el nombre del host
(OpenSSL en Unix, SChannel en Windows); si no cuadra, la petición devuelve `Fallo`. Con `Connection: keep-alive` (o HTTP/1.1 sin
`Connection: close`) la conexión sigue abierta para más peticiones; el cliente sigue pidiendo una por conexión
si usa `pedir`/`traer`, y **reutiliza la conexión** con `conectar` + `pedir_en` (si el servidor la cierra, la
vuelve a abrir). Un cuerpo con `Transfer-Encoding: chunked` se junta antes de entregarlo. El servidor cierra
las conexiones que llevan más de 30 s sin uso y, con el cupo lleno, hace sitio cerrando la inactiva más
antigua.

Un servidor TLS se abre igual, con `escuchar_seguro`:

```nooki
usar http

funcion principal() -> entero {
    variable certificado = "certificado.pem" + ""   // en Windows, un .pfx
    variable clave = "clave.pem" + ""              // en Windows, su contraseña
    variable servidor = http.escuchar_seguro(8443, &certificado, &clave)
    variable peticion = http.atender(servidor)
    variable cuerpo = "hola" + ""
    http.responder(peticion, 200, &cuerpo)
    http.liberar(peticion)
    http.cerrar(servidor)
    retornar 0
}
```

### Red: sockets TCP

```nooki
usar red

funcion principal() -> entero {
    variable servidor = red.escuchar(0)       // 0: el sistema elige un puerto libre
    variable puerto = red.puerto(servidor)
    variable cliente = red.conectar("127.0.0.1", puerto)
    variable atencion = red.aceptar(servidor)

    red.enviar(cliente, "hola\n" + "")
    imprimir(red.recibir(atencion))          // hola

    red.cerrar(cliente)
    red.cerrar(atencion)
    red.cerrar(servidor)
    retornar 0
}
```

| Función | Qué hace |
|---|---|
| `red.escuchar(puerto)` | abre un servidor en loopback; `0` pide un puerto libre |
| `red.puerto(servidor)` | el puerto asignado |
| `red.aceptar(servidor)` | espera una conexión |
| `red.conectar(host, puerto)` | abre una conexión de cliente |
| `red.enviar(conexion, mensaje)` | manda el texto; devuelve los bytes |
| `red.recibir(conexion)` | lee **una línea**; vacío si se cerró |
| `red.cerrar(conexion)` | cierra y libera |

Solo TCP, solo loopback, sin TLS (`http` sí lo tiene, también en el servidor). Un servidor que atienda a
varios clientes a la vez usa `hilos.crear_con`.

### Los argumentos de la línea de órdenes

```nooki
usar argumentos
usar textos

funcion principal() -> entero {
    variable cuantos = argumentos.cantidad()
    imprimir("hay " + textos.de_entero(cuantos))

    variable i = 1
    mientras (i < cuantos) {
        imprimir(argumentos.de(i))
        i = i + 1
    }
    retornar 0
}
```

| Función | Devuelve |
|---|---|
| `argumentos.cantidad()` | cuántos hay, incluido el del programa |
| `argumentos.de(i)` | ese argumento, o vacío si el índice se sale |

El primero es siempre el del programa, así que lo que pasa el usuario empieza en 1.


## 22. Interfaz gráfica

Una ventana con un botón y un campo de texto, que responde al ratón y al teclado:

```nooki
usar ventana
usar controles

funcion principal() -> entero {
    variable titulo = "Nooki"
    variable v = ventana.abrir(&titulo, 400, 300)

    si (v == 0) {
        imprimir("sin entorno gráfico")
        retornar 0
    }

    variable nombre = nuevo campo { x: 20, y: 20, ancho: 240, alto: 40,
                                    contenido: "", fondo: 0x313244, color: 0xF5E0DC,
                                    marcador: "Escribe tu nombre" }

    variable saludar = nuevo boton { x: 20, y: 80, ancho: 120, alto: 40,
                                     contenido: "Saludar", fondo: 0x89B4FA, color: 0x11111B }

    variable dibujar = verdadero
    mientras (ventana.viva(v)) {
        si (dibujar || ventana.repintar(v)) {
            ventana.limpiar(v, 0x1E1E2E)
            nombre.dibujar(v)
            saludar.dibujar(v)
            ventana.presentar(v)
            dibujar = falso
        }

        variable e = ventana.evento(v)
        mientras (e != 0) {
            si (ventana.es_letra(e)) {
                nombre.escribir(ventana.evento_letra(v))
                dibujar = verdadero
            }
            si (ventana.es_pulsacion(e)) {
                si (saludar.pulsado(ventana.evento_x(v), ventana.evento_y(v))) {
                    imprimir("Hola, " + nombre.contenido)
                }
                dibujar = verdadero
            }
            si (ventana.es_cerrar(e)) {
                romper
            }
            e = ventana.evento(v)
        }
        ventana.pausa(16)
    }

    ventana.cerrar(v)
    retornar 0
}
```

Las cinco trampas —repintar, `presentar`, `abrir` devuelve 0, `libx11-dev` y las palabras reservadas—
están explicadas en [`docs/INTERFAZ.md`](docs/INTERFAZ.md).

---

## 23. Inteligencia artificial

### Tensores enteros

```nooki
usar tensor

funcion principal() -> entero {
    variable a = tensor.lleno(2, 2, 1)
    tensor.poner(a, 0, 0, 2)

    imprimir(tensor.filas(a))
    imprimir(tensor.leer(a, 0, 0))
    imprimir(tensor.suma_total(a))
    imprimir(tensor.determinante(a))
    tensor.liberar(a)
    retornar 0
}
```

### Tensores flotantes

El módulo `tensorf` es el tensor de coma flotante: guarda los datos en 32 o 64 bits, tiene forma
(rango hasta 16), admite broadcasting, producto matricial con lotes y reducciones globales o por eje.
El módulo `tensor` de enteros en milésimas sigue igual, y el autograd escalar de `autograd` también.

```nooki
usar tensorf
usar textos

funcion principal() -> entero {
    variable forma = Vector<entero>.nuevo()
    forma.agregar(2)
    forma.agregar(3)
    variable datos = Vector<flotante>.nuevo()
    datos.agregar(1.0)
    datos.agregar(2.0)
    datos.agregar(3.0)
    datos.agregar(4.0)
    datos.agregar(5.0)
    datos.agregar(6.0)
    variable a = tensorf.desde(&datos, &forma, 64)
    variable forma_fila = Vector<entero>.nuevo()
    forma_fila.agregar(3)
    variable fila = tensorf.lleno(&forma_fila, 10.0, 64)
    variable b = tensorf.suma(a, fila)
    variable identidad = tensorf.identidad(3, 64)
    variable p = tensorf.producto(b, identidad)
    variable pr = tensorf.softmax(p)
    imprimir(textos.de_flotante(tensorf.suma_total(pr)))
    imprimir(textos.de_entero((tensorf.media(p) * 1000.0) como entero))
    variable b32 = tensorf.a_precision(b, 32)
    imprimir(textos.de_entero(tensorf.precision(b32)))
    variable tr = tensorf.transpuesta(b)
    imprimir(textos.de_entero(tensorf.total(tr)))
    variable s = tensorf.suma_eje(b, 0)
    imprimir(textos.de_flotante(tensorf.leer_plano(s, 0)))
    tensorf.liberar(s)
    tensorf.liberar(tr)
    tensorf.liberar(b32)
    tensorf.liberar(pr)
    tensorf.liberar(p)
    tensorf.liberar(identidad)
    tensorf.liberar(b)
    tensorf.liberar(fila)
    tensorf.liberar(a)
    retornar 0
}
```

Todas las operaciones devuelven un tensor nuevo; no hay vistas: `reformar` y `transpuesta` copian.
Los constructores y las operaciones devuelven 0 (o 0.0) si la forma, los índices o los manejadores no
valen. Los límites son rango 16 y 100 000 000 elementos. `producto` sigue las convenciones de NumPy:
vector por vector es un escalar de rango 0 y las dimensiones de lote se difunden; `softmax` actúa
sobre la última dimensión. La precisión 32 redondea de verdad a float32 y las operaciones binarias
promocionan a 64 si alguno de los operandos es 64.

### Rebanar, concatenar, reunir e im2col

`rebanar(t, eje, inicio, fin)` recorta un eje sin quitarlo y `tomar(t, eje, indice)` elige un índice
y quita ese eje. `concatenar(a, b, eje)` une dos tensores del mismo rango por un eje; `reunir(tabla,
indices)` reúne filas de una tabla usando un tensor de índices enteros; e `im2col` extrae ventanas de
una entrada NHWC `(N, H, W, C)` y devuelve `(N, out_h * out_w, kh * kw * C)`. Todas devuelven un
tensor nuevo y tienen su versión diferenciable en `autogradf`.

```nooki
usar tensorf
usar textos

funcion principal() -> entero {
    variable forma = Vector<entero>.nuevo()
    forma.agregar(2)
    forma.agregar(3)
    variable datos = Vector<flotante>.nuevo()
    datos.agregar(1.0)
    datos.agregar(2.0)
    datos.agregar(3.0)
    datos.agregar(4.0)
    datos.agregar(5.0)
    datos.agregar(6.0)
    variable x = tensorf.desde(&datos, &forma, 64)
    variable r = tensorf.rebanar(x, 1, 1, 3)
    variable t = tensorf.tomar(x, 0, 1)
    variable c = tensorf.concatenar(x, r, 1)
    imprimir(textos.de_entero(tensorf.total(r)))
    imprimir(textos.de_entero(tensorf.total(t)))
    imprimir(textos.de_entero(tensorf.total(c)))
    tensorf.liberar(c)
    tensorf.liberar(t)
    tensorf.liberar(r)
    tensorf.liberar(x)
    retornar 0
}
```

En `autogradf`, el gradiente de `rebanar` y `tomar` vuelve a las posiciones originales, el de
`concatenar` se reparte entre las entradas y el de `reunir` se acumula en la tabla (los índices no
reciben gradiente). El de `im2col` suma cada ventana en su posición de la entrada; las celdas de
relleno no aportan. `reunir` exige índices enteros en rango y `im2col` exige rango 4 y un kernel que
quepa.

### Producto en paralelo

`tensorf.paralelo(activo)` activa o desactiva el producto matricial con varios hilos y devuelve el
estado anterior. Está activo por defecto. Solo se paralela el producto sin lotes cuando supera
500000 operaciones; cada salida se calcula en un hilo con el mismo orden de suma que el modo
secuencial, así que los resultados son deterministas. Se usan hasta 16 hilos.

```nooki
usar tensorf
usar textos

funcion principal() -> entero {
    variable forma = Vector<entero>.nuevo()
    forma.agregar(128)
    forma.agregar(128)
    variable a = tensorf.lleno(&forma, 1.0, 64)
    variable b = tensorf.lleno(&forma, 1.0, 64)
    variable p = tensorf.producto(a, b)
    variable antes = tensorf.paralelo(falso)
    variable q = tensorf.producto(a, b)
    tensorf.paralelo(antes)
    imprimir(textos.de_flotante(tensorf.leer_plano(p, 0)))
    imprimir(textos.de_flotante(tensorf.leer_plano(q, 0)))
    tensorf.liberar(q)
    tensorf.liberar(p)
    tensorf.liberar(a)
    tensorf.liberar(b)
    retornar 0
}
```

### SIMD

`tensorf.simd(activo)` activa o desactiva el camino SSE2 del producto matricial de 64 bits y
devuelve el estado anterior. Solo se usa para productos sin lotes con ambos operandos matriciales; el
resultado es idéntico al escalar y la paralelización sigue controlada por `tensorf.paralelo`. Si la
plataforma no tiene SSE2, el interruptor no cambia nada.

```nooki
usar tensorf
usar textos

funcion principal() -> entero {
    variable f = Vector<entero>.nuevo()
    f.agregar(2)
    f.agregar(2)
    variable a = tensorf.lleno(&f, 1.0, 64)
    variable b = tensorf.lleno(&f, 1.0, 64)
    variable p = tensorf.producto(a, b)
    variable antes = tensorf.simd(falso)
    variable q = tensorf.producto(a, b)
    tensorf.simd(antes)
    imprimir(textos.de_flotante(tensorf.leer_plano(p, 0)))
    imprimir(textos.de_flotante(tensorf.leer_plano(q, 0)))
    tensorf.liberar(q)
    tensorf.liberar(p)
    tensorf.liberar(a)
    tensorf.liberar(b)
    retornar 0
}
```

### BLAS CPU opcional

`tensorf.blas(activo)` activa CBLAS para el producto matricial 64 bits (desactivado por defecto) y
devuelve el estado anterior; `tensorf.blas_disponible()` dice si existe una biblioteca. Se carga en
ejecución (OpenBLAS, CBLAS o BLAS con `cblas_dgemm`); `NOOKI_BLAS` puede fijar su ruta. Solo se usa
sin lotes y a partir de 250000 operaciones; si no hay biblioteca se sigue con SIMD/hilos.

```nooki
usar tensorf
usar textos

funcion principal() -> entero {
    variable f = Vector<entero>.nuevo()
    f.agregar(2)
    f.agregar(2)
    variable a = tensorf.lleno(&f, 1.0, 64)
    variable b = tensorf.lleno(&f, 2.0, 64)
    variable antes = tensorf.blas(verdadero)
    variable p = tensorf.producto(a, b)
    imprimir(textos.de_flotante(tensorf.leer_plano(p, 0)))
    tensorf.blas(antes)
    tensorf.liberar(p)
    tensorf.liberar(a)
    tensorf.liberar(b)
    retornar 0
}
```

### GPU (Windows)

`tensorf.gpu(activo)` activa cuBLAS para el producto matricial 64 bits (desactivado por defecto) y
devuelve el estado anterior; `tensorf.gpu_disponible()` dice si hay CUDA y GPU cargables. En
Windows carga `cudart64_*.dll` y `cublas64_*.dll` en ejecución; `NOOKI_CUDART` y `NOOKI_CUBLAS`
pueden fijar sus rutas. Solo se usa sin lotes y a partir de 500000 operaciones; si no hay biblioteca
o falla una llamada, se sigue con BLAS/SIMD/hilos. En Linux/macOS devuelve falso.

```nooki
usar tensorf
usar textos

funcion principal() -> entero {
    variable f = Vector<entero>.nuevo()
    f.agregar(2)
    f.agregar(2)
    variable a = tensorf.lleno(&f, 1.0, 64)
    variable b = tensorf.lleno(&f, 2.0, 64)
    variable antes = tensorf.gpu(verdadero)
    variable p = tensorf.producto(a, b)
    imprimir(textos.de_flotante(tensorf.leer_plano(p, 0)))
    tensorf.gpu(antes)
    tensorf.liberar(p)
    tensorf.liberar(a)
    tensorf.liberar(b)
    retornar 0
}
```

### oneDNN

`tensorf.onednn(activo)` activa oneDNN (`dnnl_sgemm`, fila mayor) para el producto f32
(desactivado por defecto) y devuelve el estado anterior; `tensorf.onednn_disponible()` dice si hay
biblioteca. Se carga en ejecución (`dnnl.dll`/`libdnnl.so`); `NOOKI_ONEDNN` puede fijar su ruta. Se
usa sin lotes y a partir de 250000 operaciones; si no hay biblioteca o falla, se sigue con el camino
genérico. No cubre f64.

Nooki **no empaqueta** BLAS, oneDNN ni GPU/cuBLAS: la decisión, la carga opcional y la verificación
están en [`docs/guias/BIBLIOTECAS_OPCIONALES.md`](docs/guias/BIBLIOTECAS_OPCIONALES.md).

```nooki
usar tensorf
usar textos

funcion principal() -> entero {
    variable f = Vector<entero>.nuevo()
    f.agregar(2)
    f.agregar(2)
    variable a = tensorf.lleno(&f, 1.0, 32)
    variable b = tensorf.lleno(&f, 2.0, 32)
    variable antes = tensorf.onednn(verdadero)
    variable p = tensorf.producto(a, b)
    imprimir(textos.de_flotante(tensorf.leer_plano(p, 0)))
    tensorf.onednn(antes)
    tensorf.liberar(p)
    tensorf.liberar(a)
    tensorf.liberar(b)
    retornar 0
}
```

### Autograd sobre tensores

`autogradf` envuelve tensores de `tensorf` en un grafo de operaciones. `hoja(t)` crea una hoja con una
copia del tensor; `suma`, `resta`, `multiplicacion`, `division`, `producto`, `relu`, `sigmoide`,
`tanh`, `softmax`, `log`, las reducciones, `rebanar`, `tomar`, `concatenar`, `reunir`, `im2col`,
`reformar`, `transpuesta`, `transpuesta_ultimos` y `a_precision` añaden nodos con el
mismo valor que en `tensorf`. `atras(nodo)` recorre el grafo, limpia los gradientes anteriores y los
propaga; `gradiente(nodo)` y `valor(nodo)` devuelven copias de los tensores. `fijar` cambia el tensor
de una hoja y `marca`/`soltar_hasta` liberan los nodos temporales de cada paso sin tocar las hojas.

```nooki
usar tensorf
usar autogradf
usar textos

funcion principal() -> entero {
    variable forma = Vector<entero>.nuevo()
    forma.agregar(2)
    forma.agregar(2)
    variable datos = Vector<flotante>.nuevo()
    datos.agregar(1.0)
    datos.agregar(2.0)
    datos.agregar(3.0)
    datos.agregar(4.0)
    variable t = tensorf.desde(&datos, &forma, 64)
    variable x = autogradf.hoja(t)
    tensorf.liberar(t)
    variable salida = autogradf.suma_total(autogradf.relu(x))
    autogradf.atras(salida)
    imprimir(autogradf.valor_escalar(salida))
    variable g = autogradf.gradiente(x)
    variable gv: Vector<flotante> = tensorf.a_vector(g)
    tensorf.liberar(g)
    imprimir(textos.de_flotante(gv.obtener(0)))
    autogradf.liberar(salida)
    retornar 0
}
```

`atras` toma como objetivo la suma de todas las salidas de la raíz: si el nodo vale un escalar, su
gradiente inicial es 1.0; si vale un tensor, se siembra un 1.0 en cada elemento. El gradiente de
`producto` cubre vectores y lotes con broadcasting, y las contribuciones se reducen a la forma del
padre. El gradiente de `log` es `1/x`. `valor` y `gradiente` son copias: se liberan con `tensorf.liberar`; los nodos y sus tensores se
liberan con `liberar` (todos) o con `marca` y `soltar_hasta` (solo lo creado después de la marca). El
autograd escalar de `autograd` sigue igual. Los extremos globales `maximo(nodo)` y `minimo(nodo)` también son diferenciables: su gradiente va a la primera posición que alcanza el extremo.

### Capas y modelos secuenciales

`capas` construye bloques sobre `autogradf`. `densa(entradas, salidas, semilla)` crea una capa con
pesos Xavier y sesgo en precisión 64; `densa_precision(..., precision)` permite elegir 32 o 64 y
convierte la entrada a la precisión de sus pesos; `relu()`, `sigmoide()`, `tanh()` y `softmax()` crean capas de activación;
`dropout(tasa, semilla)` crea una capa de dropout con su propia máscara. Un modelo `secuencial()`
aplica sus capas en orden. Los parámetros son hojas de `autogradf`: `capas.parametros` las devuelve,
`capas.descenso` da un paso de SGD tras `autogradf.atras` y `capas.modo` activa o desactiva el dropout.

```nooki
usar tensorf
usar autogradf
usar capas
usar textos

funcion principal() -> entero {
    variable forma = Vector<entero>.nuevo()
    forma.agregar(2)
    forma.agregar(2)
    variable datos = Vector<flotante>.nuevo()
    datos.agregar(1.0)
    datos.agregar(2.0)
    datos.agregar(3.0)
    datos.agregar(4.0)
    variable t = tensorf.desde(&datos, &forma, 64)
    variable x = autogradf.hoja(t)
    tensorf.liberar(t)
    variable modelo = capas.secuencial()
    variable d1 = capas.densa(2, 4, 1)
    variable d2 = capas.densa(4, 1, 2)
    variable a1 = capas.agregar(modelo, d1)
    variable a2 = capas.agregar(modelo, capas.relu())
    variable a3 = capas.agregar(modelo, d2)
    variable salida = capas.adelante(modelo, x)
    variable v = autogradf.valor(salida)
    variable r = tensorf.rango(v)
    tensorf.liberar(v)
    variable params = capas.parametros(modelo)
    imprimir("rango " + textos.de_entero(r) + ", parametros " + textos.de_entero(params.largo()))
    capas.liberar(modelo)
    autogradf.liberar(0)
    retornar 0
}
```

`agregar` transfiere la propiedad de la capa al modelo: si devuelve verdadero, no hay que liberar la
capa por separado. `liberar` libera las estructuras de las capas, no los nodos de `autogradf`; para
esos están `autogradf.liberar` o `autogradf.marca`/`soltar_hasta`. Las capas y sus parámetros se
crean antes de tomar la marca de cada paso: la marca solo debe liberar el grafo temporal. Tras
`capas.descenso` hay que construir un grafo nuevo, porque las hojas actualizadas ya no coinciden con
los valores guardados en las operaciones anteriores. `dropout` genera una máscara nueva en cada
`adelante` de entrenamiento; `modo(..., falso)` lo desactiva para evaluar. Las activaciones y el
dropout conservan la precisión de su entrada.

### Atención y transformer

Además de las capas densas y de activación, `capas` incluye `embedding(vocabulario, dimension,
semilla)` (tabla con índices enteros; la salida añade la dimensión), `convolucion2d(entradas,
salidas, kh, kw, salto, relleno, semilla)` (entrada NHWC, kernel `kh x kw` y paso/relleno iguales en
ambos ejes), `rnn`, `lstm` y `gru` (secuencia `(lote, tiempo, entradas)` a `(lote, tiempo, ocultas)`,
con memoria inicial cero), `atencion(dimension, cabezas, semilla)` (autoatención multi-cabeza
completa, sin máscara) y `transformer(dimension, cabezas, ocultas, semilla)` (atención, residual,
feed-forward con `relu` y segundo residual; sin normalización de capa ni dropout). `residual(objeto,
x)` devuelve `x + objeto(x)`. Los parámetros y el descenso son los mismos para todas las capas.

```nooki
usar tensorf
usar autogradf
usar capas
usar textos

funcion principal() -> entero {
    variable forma = Vector<entero>.nuevo()
    forma.agregar(1)
    forma.agregar(2)
    forma.agregar(2)
    variable datos = Vector<flotante>.nuevo()
    datos.agregar(1.0)
    datos.agregar(0.0)
    datos.agregar(0.0)
    datos.agregar(1.0)
    variable t = tensorf.desde(&datos, &forma, 64)
    variable x = autogradf.hoja(t)
    tensorf.liberar(t)
    variable bloque = capas.transformer(2, 2, 4, 1)
    variable salida = capas.adelante(bloque, x)
    variable v = autogradf.valor(salida)
    variable forma_salida = tensorf.forma(v)
    tensorf.liberar(v)
    variable params = capas.parametros(bloque)
    imprimir("salida " + textos.de_entero(forma_salida.obtener(0)) + " " + textos.de_entero(forma_salida.obtener(1)) + " " + textos.de_entero(forma_salida.obtener(2)) + ", parametros " + textos.de_entero(params.largo()))
    capas.liberar(bloque)
    autogradf.liberar(0)
    retornar 0
}
```

La secuencia de un transformer es `(lote, tiempo, dimension)` y los índices de `embedding` deben ser
enteros en rango; `reunir` y `im2col` hacen el trabajo pesado y las capas nuevas solo encadenan
operaciones de `autogradf`. `parametros` incluye todas las hojas de estas capas (1 en embedding, 2 en
convolución, RNN y LSTM, 6 en GRU, 8 en atención y 12 en transformer).

### Migración de redes

Las redes simple, de clases y profunda ya corren sobre `capas`/`autogradf` (v1.54-v1.56), con su misma API y formatos `NOOKIRED`, `NOOKICLS` y `NOOKIPRF`. La red configurable usa `capas`/`autogradf` para entrenamiento, validacion, inferencia/evaluacion, comprobacion de gradientes, entrenamiento privado, ONNX, cuantizacion e int8 (v1.60-v1.64). Para llevarlas a la base nueva, `redes.a_capas(red)`,
`redes.a_capas_simple(red)`, `redes.a_capas_clase(red)` y `redes.a_capas_profunda(red)` devuelven un
modelo `capas` equivalente con los pesos y activaciones actuales. La red antigua y el modelo nuevo son
independientes; el puente no copia pérdida, optimizador ni parada temprana, y el dropout exportado
queda desactivado. La evaluación y el plan de migración están en
`docs/guias/MIGRACION_REDES.md`.

```nooki
usar tensorf
usar autogradf
usar capas
usar redes
usar textos

funcion principal() -> entero {
    variable red = redes.nueva(2, 3)
    variable modelo = redes.a_capas_simple(red)
    variable forma = Vector<entero>.nuevo()
    forma.agregar(2)
    variable datos = Vector<flotante>.nuevo()
    datos.agregar(0.1)
    datos.agregar(0.2)
    variable t = tensorf.desde(&datos, &forma, 64)
    variable x = autogradf.hoja(t)
    tensorf.liberar(t)
    variable y = capas.adelante(modelo, x)
    variable v = autogradf.valor(y)
    imprimir(textos.de_flotante(tensorf.a_escalar(v)))
    tensorf.liberar(v)
    capas.liberar(modelo)
    redes.liberar(red)
    autogradf.liberar(0)
    retornar 0
}
```

### Una red que aprende

```nooki
usar redes

funcion principal() -> entero {
    variable red = redes.nueva(2, 4)

    redes.ejemplo(red, 0.0, 0.0, 0.0, 0.0, 0.0)
    redes.ejemplo(red, 0.0, 1.0, 0.0, 0.0, 1.0)
    redes.ejemplo(red, 1.0, 0.0, 0.0, 0.0, 1.0)
    redes.ejemplo(red, 1.0, 1.0, 0.0, 0.0, 0.0)

    redes.entrenar(red, 3000, 1.0)

    imprimir(redes.predecir(red, 1.0, 0.0, 0.0, 0.0))
    redes.liberar(red)
    retornar 0
}
```

Eso aprende XOR. Los detalles de cada módulo están en la referencia.

### Dos capas ocultas

Cuando una capa no basta —problemas que necesitan combinar rasgos en dos niveles— hay otra red, con dos:

```nooki
usar redes

funcion principal() -> entero {
    variable red = redes.nueva_profunda(2, 12, 3)

    variable datos = Vector<flotante>.nuevo()
    datos.agregar(0.5)
    datos.agregar(0.5)
    redes.ejemplo_profunda(red, &datos, 2)

    redes.entrenar_profunda(red, 10000, 0.3)
    imprimir(redes.predecir_profunda(red, &datos))
    redes.liberar_profunda(red)
    retornar 0
}
```

La tasa de aprendizaje importa más que en la de una capa: con `1.0` se queda atascada en la clase
mayoritaria y con `0.3` aprende.

### Guardar lo aprendido

Entrenar cuesta tiempo; el resultado se puede guardar y recuperar:

```nooki
usar redes

funcion principal() -> entero {
    variable archivo = "modelo.red" + ""

    variable red = redes.cargar(&archivo)
    si (red == 0) {
        // La primera vez: se crea y se entrena.
        red = redes.nueva(2, 4)
        redes.ejemplo(red, 0.0, 0.0, 0.0, 0.0, 0.0)
        redes.ejemplo(red, 0.0, 1.0, 0.0, 0.0, 1.0)
        redes.ejemplo(red, 1.0, 0.0, 0.0, 0.0, 1.0)
        redes.ejemplo(red, 1.0, 1.0, 0.0, 0.0, 0.0)
        redes.entrenar(red, 1500, 1.0)
        si (!redes.guardar(red, &archivo)) {
            imprimir("no se pudo guardar")
        }
    }

    imprimir(redes.predecir(red, 1.0, 0.0, 0.0, 0.0))
    redes.liberar(red)
    retornar 0
}
```

La segunda vez que se ejecuta, la red ya viene entrenada del archivo. Con los pesos viajan también los
ejemplos, así que se puede **seguir entrenando** donde se dejó.

### Redes a medida

Las redes de las secciones anteriores tienen una arquitectura fija. Para elegir las capas, la
activación, la pérdida y el optimizador hay otra API; los datos viven en un **conjunto** aparte y la red
ya no guarda las muestras:

```nooki
usar redes

funcion principal() -> entero {
    variable datos = redes.conjunto(2, 2)
    variable a = Vector<flotante>.nuevo()
    a.agregar(0.0)
    a.agregar(0.0)
    variable b = Vector<flotante>.nuevo()
    b.agregar(0.0)
    b.agregar(1.0)
    variable c = Vector<flotante>.nuevo()
    c.agregar(1.0)
    c.agregar(0.0)
    variable d = Vector<flotante>.nuevo()
    d.agregar(1.0)
    d.agregar(1.0)
    redes.conjunto_clase(datos, &a, 0)
    redes.conjunto_clase(datos, &b, 1)
    redes.conjunto_clase(datos, &c, 1)
    redes.conjunto_clase(datos, &d, 0)

    variable red = redes.clasificador(2, 2, 7)
    redes.agregar_capa(red, 8, "tanh")
    redes.optimizador(red, "adam", 0.05)
    redes.lotes(red, 4)
    redes.regularizacion(red, 0.0001, 0.0)
    redes.entrenar_conjunto(red, datos, 300)
    imprimir((redes.exactitud(red, datos) * 100.0) como entero)
    redes.liberar_red(red)
    redes.liberar_conjunto(datos)
    retornar 0
}
```

`clasificador(entradas, clases, semilla)` y `regresor(entradas, salidas, semilla)` crean la red;
`agregar_capa(red, neuronas, activacion)` añade capas ocultas (`lineal`, `sigmoide`, `tanh` o `relu`;
`softmax` se queda para la salida). Con `salida` y `perdida` se eligen la activación final
(`lineal`, `sigmoide`, `tanh`, `relu` o `softmax`) y la pérdida (`entropia`, `binaria` o `mse`);
`optimizador(red, nombre, tasa)` acepta `sgd`, `momento`, `rmsprop` o `adam`. `regularizacion` fija L2 y
dropout, `parada` configura la parada temprana de `entrenar_validando` y `pesos_clase` pondera las
clases. `comprobar_gradiente` compara los gradientes con diferencias finitas.

`guardar_modelo` guarda pesos y configuración **sin las muestras** (con `guardar_modelo_con_datos` se
guardan también) y `cargar_modelo` lo recupera. `nueva`, `nueva_clases` y `nueva_profunda` siguen
existiendo como antes, con sus muestras dentro del modelo.

### Azar reproducible

El módulo `aleatorio` guarda un generador xorshift de 64 bits. `semilla(n)` fija el estado: la misma
semilla y las mismas llamadas dan la misma secuencia. `numero(desde, hasta)` devuelve un entero
uniforme en el intervalo cerrado; `decimal()` un flotante en [0, 1); `normal(media, desviacion)` una
normal aproximada; `barajar`, `barajar_enteros` y `barajar_textos` reordenan un vector en el sitio.
`numero` y `decimal` se llaman así porque `entero` y `flotante` son palabras reservadas.

```nooki
usar aleatorio

funcion principal() -> entero {
    aleatorio.semilla(2026)
    imprimir(aleatorio.numero(1, 6))
    variable f = aleatorio.decimal()
    variable z = aleatorio.normal(0.0, 1.0)
    variable v = Vector<flotante>.nuevo()
    v.agregar(1.0)
    v.agregar(2.0)
    v.agregar(3.0)
    aleatorio.barajar(&v)
    retornar 0
}
```

### Preparar, normalizar y medir

`ml` trabaja con los conjuntos de `redes`. `partir` deja una `particion` con `entrenamiento` y
`prueba`; `estratificar` reparte cada clase y `validacion_cruzada` clona la red y devuelve la exactitud
de cada pliegue. `ajustar_minmax` y `ajustar_z` aprenden los parámetros en un conjunto de
entrenamiento; `aplicar` los usa en un vector y `aplicar_conjunto` en un conjunto entero. Los
faltantes (`faltante()` y `es_faltante`) se ignoran al ajustar, se reemplazan por la media de su
columna al aplicar y se pueden imputar con `imputar_medias`. `uno_caliente` codifica una clase,
`clase_de` la recupera y `pesos_balanceados` reparte el peso entre clases desbalanceadas.

`matriz_confusion` devuelve una matriz plana (fila = clase real, columna = predicha); `sensibilidad`,
`especificidad`, `precision`, `f1`, `exactitud_balanceada`, `auc` y `brier` miden la clasificación, y
`mae`, `rmse` y `r2` la regresión. `csv.a_linea` y `csv.escribir` escriben resultados;
`conjunto_de_tabla` y `conjunto_clase_de_tabla` pasan una consulta de DuckDB a un conjunto si el
motor está disponible.

```nooki
usar redes
usar ml
usar textos

funcion principal() -> entero {
    variable datos = redes.conjunto(1, 2)
    variable i = 0
    mientras (i < 8) {
        variable x = Vector<flotante>.nuevo()
        si (i < 4) {
            x.agregar((i como flotante) / 10.0)
        } sino {
            x.agregar(0.4 + ((i - 3) como flotante) / 10.0)
        }
        variable nivel = 0
        si (i >= 4) {
            nivel = 1
        }
        redes.conjunto_clase(datos, &x, nivel)
        i = i + 1
    }
    variable p1 = ml.estratificar(datos, 0.75, 7)
    variable p2 = ml.estratificar(p1.entrenamiento, 0.823529, 11)
    variable norm = ml.ajustar_z(p2.entrenamiento)
    variable entrena = ml.aplicar_conjunto(norm, p2.entrenamiento)
    variable valida = ml.aplicar_conjunto(norm, p2.prueba)
    variable prueba = ml.aplicar_conjunto(norm, p1.prueba)
    variable red = redes.clasificador(1, 2, 7)
    redes.agregar_capa(red, 4, "tanh")
    redes.optimizador(red, "adam", 0.05)
    redes.lotes(red, 4)
    redes.parada(red, 50, 0.0001)
    redes.entrenar_validando(red, entrena, valida, 3000)
    imprimir("exactitud en prueba: " + textos.de_entero((ml.exactitud(red, prueba) * 100.0) como entero) + "%")
    imprimir("clase 1: sensibilidad " + textos.de_entero((ml.sensibilidad(red, prueba, 1) * 100.0) como entero) + "%, especificidad " + textos.de_entero((ml.especificidad(red, prueba, 1) * 100.0) como entero) + "%, AUC " + textos.de_entero((ml.auc(red, prueba, 1) * 100.0) como entero))
    variable m = ml.matriz_confusion(red, prueba)
    imprimir("errores: " + textos.de_entero(m.obtener(1) + m.obtener(2)))
    redes.liberar_red(red)
    redes.liberar_conjunto(prueba)
    redes.liberar_conjunto(valida)
    redes.liberar_conjunto(entrena)
    redes.liberar_conjunto(p2.prueba)
    redes.liberar_conjunto(p2.entrenamiento)
    redes.liberar_conjunto(p1.prueba)
    redes.liberar_conjunto(p1.entrenamiento)
    redes.liberar_conjunto(datos)
    retornar 0
}
```

### Confianza

`confianza` mide cuánto se puede creer en las probabilidades de una red configurable. `ece(red,
grupo, cubos)` agrupa las predicciones por confianza y compara la confianza media con la exactitud
(error de calibración esperado); `confianza_media` da la confianza media, y `cobertura` y
`precision_cobertura` resumen el compromiso a un umbral. `importancias(red, grupo, repeticiones,
semilla)` baraja cada columna de entrada y mide cuánto cae la exactitud (o cuánto sube el error en
regresión). Las métricas de calibración solo aceptan redes de clasificación.

`temperatura(red, grupo)` busca una temperatura que minimiza la pérdida de entropía cruzada (útil
con un conjunto de validación que tenga errores); `probabilidad_calibrada(red, x, temperatura, cual)`
aplica esa temperatura a una entrada. `exactitud_por_grupo(red, grupo, etiquetas, grupos)` y
`brecha_grupos(...)` miden la exactitud por grupo y su diferencia máxima; las etiquetas de grupo son
un `Vector<entero>` con una entrada por fila.

```nooki
usar redes
usar confianza
usar textos

funcion principal() -> entero {
    variable d = redes.conjunto(2, 2)
    variable r = 0
    mientras (r < 8) {
        variable x = Vector<flotante>.nuevo()
        x.agregar((r como flotante - 3.5) / 4.0)
        x.agregar(0.5)
        variable cual = 0
        si (r >= 4) { cual = 1 }
        redes.conjunto_clase(d, &x, cual)
        r = r + 1
    }
    variable red = redes.clasificador(2, 2, 7)
    redes.agregar_capa(red, 4, "relu")
    redes.optimizador(red, "adam", 0.05)
    redes.entrenar_conjunto(red, d, 100)
    imprimir("ece " + textos.de_flotante(confianza.ece(red, d, 4)))
    imprimir("cobertura " + textos.de_flotante(confianza.cobertura(red, d, 0.5)))
    variable imp = confianza.importancias(red, d, 2, 1)
    imprimir("importancias " + textos.de_entero(imp.largo()))
    imprimir("temperatura " + textos.de_flotante(confianza.temperatura(red, d)))
    variable grupos = Vector<entero>.nuevo()
    grupos.agregar(0)
    grupos.agregar(1)
    grupos.agregar(0)
    grupos.agregar(1)
    grupos.agregar(0)
    grupos.agregar(1)
    grupos.agregar(0)
    grupos.agregar(1)
    variable acc = confianza.exactitud_por_grupo(red, d, &grupos, 2)
    imprimir("grupos " + textos.de_entero(acc.largo()) + " brecha " + textos.de_flotante(confianza.brecha_grupos(red, d, &grupos, 2)))
    redes.liberar_red(red)
    redes.liberar_conjunto(d)
    retornar 0
}
```

### Privacidad

`privacidad` ofrece mecanismos para consultas escalares: `laplace(valor, sensibilidad, epsilon)`,
`gaussiana(valor, sensibilidad, epsilon, delta)` y `media_privada(valores, minimo, maximo, epsilon)`.
El ruido usa el generador global de `aleatorio`, así que fijar `aleatorio.semilla` hace reproducibles
las pruebas. Son bloques de privacidad diferencial; la composición de presupuestos y el entrenamiento
privado no están incluidos. Con `epsilon <= 0` o un `delta` inválido no se añade ruido.

```nooki
usar aleatorio
usar privacidad
usar textos

funcion principal() -> entero {
    aleatorio.semilla(7)
    variable v = Vector<flotante>.nuevo()
    v.agregar(1.0)
    v.agregar(2.0)
    v.agregar(3.0)
    v.agregar(4.0)
    imprimir(textos.de_flotante(privacidad.laplace(10.0, 1.0, 1.0)))
    imprimir(textos.de_flotante(privacidad.gaussiana(0.0, 1.0, 0.5, 0.000001)))
    imprimir(textos.de_flotante(privacidad.media_privada(&v, 0.0, 10.0, 1.0)))
    retornar 0
}
```

### Entrenamiento privado

`redes.entrenar_privado(red, grupo, vueltas, recorte, ruido)` aplica DP-SGD: recorta el gradiente de
cada ejemplo a norma `recorte`, suma los del lote y añade ruido gaussiano de desviación
`recorte * ruido` antes del optimizador. Devuelve las vueltas hechas o -1 si los argumentos no valen.
La contabilidad del presupuesto de privacidad no se hace aquí; `ruido` es el multiplicador sigma.

`redes.entrenar_privado_muestreo(red, grupo, pasos, lote, recorte, ruido)` hace lo mismo pero
muestrea de forma independiente un subconjunto uniforme de `lote` ejemplos distintos en cada paso.
Así la contabilidad coincide exactamente con
`privacidad.epsilon_dp_muestreo(ruido, pasos, delta, lote / cuantas)`.

```nooki
usar redes
usar textos

funcion principal() -> entero {
    variable d = redes.conjunto(2, 2)
    variable r = 0
    mientras (r < 8) {
        variable x = Vector<flotante>.nuevo()
        x.agregar((r como flotante - 3.5) / 4.0)
        x.agregar(0.5)
        variable cual = 0
        si (r >= 4) { cual = 1 }
        redes.conjunto_clase(d, &x, cual)
        r = r + 1
    }
    variable red = redes.clasificador(2, 2, 7)
    redes.agregar_capa(red, 4, "relu")
    redes.optimizador(red, "adam", 0.05)
    redes.lotes(red, 4)
    imprimir(redes.entrenar_privado(red, d, 50, 1.0, 0.1))
    imprimir(redes.exactitud(red, d))
    redes.liberar_red(red)
    redes.liberar_conjunto(d)
    retornar 0
}
```

### Contabilidad de privacidad

`privacidad.epsilon_dp(ruido, pasos, delta)` da una cota conservadora de epsilon para DP-SGD con
recorte C y ruido `sigma = ruido * C` (sin amplificación por muestreo), usando composición de RDP del
mecanismo gaussiano. `privacidad.ruido_dp(epsilon, pasos, delta)` busca el menor multiplicador de
ruido que cumple ese presupuesto. `pasos` es el número de actualizaciones por lote.

`privacidad.epsilon_dp_muestreo(ruido, pasos, delta, muestra)` y
`privacidad.ruido_dp_muestreo(epsilon, pasos, delta, muestra)` incorporan la amplificación por
muestreo uniforme sin reemplazo de una fracción `muestra` por paso (teorema 27 de Wang, Balle y
Kasiviswanathan). Con `redes.lotes` se usa normalmente `muestra = lote / cuantas`; `muestra = 1`
coincide con `epsilon_dp`. Ambas devuelven -1 si los argumentos no valen.

```nooki
usar privacidad
usar textos

funcion principal() -> entero {
    imprimir(textos.de_flotante(privacidad.epsilon_dp(2.0, 10, 0.00001)))
    imprimir(textos.de_flotante(privacidad.ruido_dp(1.0, 10, 0.00001)))
    imprimir(textos.de_flotante(privacidad.epsilon_dp_muestreo(2.0, 10, 0.00001, 0.1)))
    imprimir(textos.de_flotante(privacidad.ruido_dp_muestreo(1.0, 10, 0.00001, 0.1)))
    retornar 0
}
```

### Interoperabilidad: ONNX

`capas.exportar_onnx(modelo, ruta)` y `redes.exportar_onnx(red, ruta)` escriben el modelo actual como
ONNX para usarlo desde otro motor. Se soportan modelos secuenciales de capas densas, activaciones
`relu`/`sigmoide`/`tanh`/`softmax` y dropout (que se omite en la inferencia); la entrada es
`[lote, entradas]` y la salida `[lote, salidas]`, con pesos `FLOAT`. Si el modelo tiene capas no
soportadas, la función devuelve falso. El archivo no incluye pérdida, optimizador, lotes ni pesos de
clase. Las redes simple, de clases y profunda se exportan convirtiéndolas con `redes.a_capas*`.

Desde la v1.74 tambien se exportan los grafos importados con `capas.cargar_onnx`: densas,
activaciones, Conv NCHW, pooling, Flatten, BatchNormalization de inferencia, Pad constante, Reshape,
Add/Sub/Mul y residuales, con multiples entradas y salidas. El archivo conserva topologia, pesos,
sesgos, constantes y atributos, pero no las formas de entrada/salida; el motor destino puede
necesitar anotarlas. No se exportan embedding, RNN/LSTM/GRU, atencion ni transformer.

```nooki
usar tensorf
usar autogradf
usar capas
usar textos

funcion principal() -> entero {
    variable modelo = capas.secuencial()
    capas.agregar(modelo, capas.densa(2, 3, 1))
    capas.agregar(modelo, capas.relu())
    capas.agregar(modelo, capas.densa(3, 2, 2))
    capas.agregar(modelo, capas.softmax())
    imprimir(capas.exportar_onnx(modelo, "modelo.onnx"))
    capas.liberar(modelo)
    autogradf.liberar(0)
    retornar 0
}
```

### Importación ONNX

`capas.cargar_onnx(ruta)` importa una cadena lineal de capas densas desde ONNX y devuelve un modelo
`secuencial` de `capas` (o 0 si no lo soporta). Admite `MatMul`+`Add`, `Gemm` con `transB`/`alpha`/
`beta`, activaciones `relu`, `sigmoide`, `tanh` y `softmax`, e `Identity`/`Dropout`. Los pesos se
guardan en precisión 64.

Desde la v1.68 tambien importa grafos con ramas, conexiones residuales `Add` entre dos tensores y
varias entradas o salidas. Para esos modelos se usa `capas.salidas_modelo(modelo)` y
`capas.adelante_varias(modelo, entradas)`, que devuelve un nodo por salida; `capas.adelante` sigue
sirviendo para una entrada y devuelve la primera salida.

Desde la v1.69 importa `Conv` 2D NCHW/OIHW (paso y relleno simetricos, `group = 1`, dilatacion 1),
`MaxPool`/`AveragePool` y `Flatten`, ademas de `Sub`/`Mul` entre tensores dinamicos y `Add` con una
constante. Desde la v1.70 el pooling admite relleno simetrico y `AveragePool` respeta
`count_include_pad`; desde la v1.71 importa `BatchNormalization` de inferencia
(`training_mode = 0`); desde la v1.72 importa `Pad` constante y `Reshape` con forma constante o
dinamica. Sigue sin cubrir `Pad` con `axes`, relleno negativo, `reflect`/`edge`, `ceil_mode`,
`auto_pad`, entrenamiento de `BatchNormalization` ni exportar capas recurrentes o de atencion.

```nooki
usar tensorf
usar autogradf
usar capas
usar textos

funcion principal() -> entero {
    variable modelo = capas.secuencial()
    capas.agregar(modelo, capas.densa(2, 3, 1))
    capas.agregar(modelo, capas.relu())
    capas.agregar(modelo, capas.densa(3, 2, 2))
    capas.agregar(modelo, capas.softmax())
    capas.exportar_onnx(modelo, "modelo.onnx")
    variable importado = capas.cargar_onnx("modelo.onnx")
    variable importa = "no"
    si (importado != 0) { importa = "si" }
    imprimir("importa " + importa)
    capas.liberar(importado)
    capas.liberar(modelo)
    autogradf.liberar(0)
    retornar 0
}
```

### Cuantización

`redes.cuantizar(red, bits)` y `capas.cuantizar(objeto, bits)` hacen una cuantización
post-entrenamiento simétrica por tensor: redondean pesos y sesgos a una rejilla de 2..16 bits. Los
valores siguen almacenados como flotante, así que esta versión no comprime el archivo todavía; sirve
para medir la pérdida de exactitud antes de cuantizar de verdad. Los bits fuera de rango se rechazan
sin modificar el modelo.

```nooki
usar tensorf
usar autogradf
usar capas
usar textos

funcion principal() -> entero {
    variable modelo = capas.secuencial()
    capas.agregar(modelo, capas.densa(2, 3, 1))
    capas.agregar(modelo, capas.relu())
    capas.agregar(modelo, capas.densa(3, 2, 2))
    imprimir(capas.cuantizar(modelo, 8))
    capas.liberar(modelo)
    autogradf.liberar(0)
    retornar 0
}
```

### Cuantización int8 real

`redes.cuantizar_int8(red)` crea una copia de inferencia con pesos `signed char` y una escala
simétrica por capa; los sesgos siguen en `float`. La red original no se modifica. Se consulta con
`salidas_cuantizada`, `probabilidades_cuantizada` y `clasificar_cuantizada`, se guarda con
`guardar_cuantizada`, se recupera con `cargar_cuantizada`, se ajusta con
`entrenar_cuantizada(modelo, grupo, vueltas, tasa)` y se libera con `liberar_cuantizada`. El ajuste
es QAT: mantiene pesos maestros en doble, cuantiza de forma simulada en cada avance y aplica SGD por
ejemplo con STE; al terminar actualiza pesos int8, escalas y sesgos. Los pesos maestros no se
guardan. La cuantización in-place `redes.cuantizar` sigue siendo la versión simulada.

```nooki
usar redes
usar textos

funcion principal() -> entero {
    variable d = redes.conjunto(2, 2)
    variable r = 0
    mientras (r < 8) {
        variable x = Vector<flotante>.nuevo()
        x.agregar((r como flotante - 3.5) / 4.0)
        x.agregar(0.5)
        variable cual = 0
        si (r >= 4) { cual = 1 }
        redes.conjunto_clase(d, &x, cual)
        r = r + 1
    }
    variable red = redes.clasificador(2, 2, 7)
    redes.agregar_capa(red, 4, "relu")
    redes.optimizador(red, "adam", 0.05)
    redes.entrenar_conjunto(red, d, 50)
    variable q = redes.cuantizar_int8(red)
    imprimir(textos.de_entero(redes.entrenar_cuantizada(q, d, 20, 0.05)))
    variable consulta = Vector<flotante>.nuevo()
    consulta.agregar(0.5)
    consulta.agregar(0.5)
    imprimir(textos.de_entero(redes.probabilidades_cuantizada(q, &consulta).largo()))
    redes.liberar_cuantizada(q)
    redes.liberar_red(red)
    redes.liberar_conjunto(d)
    retornar 0
}
```

### Un ejemplo completo: recomendador médico

[`ejemplos/20-recomendador`](ejemplos/20-recomendador/principal.oki) junta todo el recorrido: lee un
CSV con datos sintéticos, separa entrenamiento, validación y prueba con `ml.estratificar`, entrena una
red de dos capas ocultas con parada temprana y mide en la prueba exactitud, sensibilidad,
especificidad, AUC, Brier y matriz de confusión; guarda el modelo (sin muestras) y recomienda un nivel
de seguimiento con un formulario gráfico, por línea de órdenes o en modo de prueba. El código está en
el archivo enlazado. Sirve de base para una aplicación real, pero el modelo de juguete no es un
dispositivo médico.

Lo importante no está en la red, sino en lo que la rodea: normalizar sin mirar la prueba, no entrenar
ni parar con el conjunto con el que se mide, guardar los pesos sin las muestras, y presentar la salida
como una sugerencia y no como un diagnóstico.

---

## 24. Las herramientas

| Comando | Qué hace |
|---|---|
| `nooki nuevo <nombre>` | crea un proyecto |
| `nooki construir` | compila el proyecto actual |
| `nooki compilar <archivo>` | compila un archivo (`-o` para el nombre) |
| `nooki ejecutar <archivo>` | compila y ejecuta |
| `nooki probar` | ejecuta las pruebas del proyecto |
| `nooki verificar <archivo>` | comprueba sin generar C |
| `nooki formatear <archivo>` | sangría canónica (`--comprobar` para la CI); el espaciado no se toca |
| `nooki documentar` | genera `API.md` con lo público |
| `nooki lsp` | servidor de lenguaje para el editor |
| `nooki ast <archivo>` | muestra el árbol de sintaxis |
| `nooki limpiar` | borra artefactos |
| `nooki ayuda` | lista los comandos |
| `nooki version` | la versión |

Códigos de salida: **0** bien, **64** uso incorrecto, **65** error en el código, **69** no disponible, **70**
pánico en ejecución.

---

## 25. Errores frecuentes

| Código | Qué significa | Cómo se arregla |
|---|---|---|
| `NOK2002` | el analizador esperaba otra cosa | mirar el símbolo marcado |
| `NOK2004` | construcción no soportada todavía | evitar esa forma |
| `NOK3001` | nombre no declarado | declararlo antes, o revisar la tilde |
| `NOK3003` | tipo desconocido | revisar el nombre del tipo |
| `NOK3008` | módulo no encontrado | revisar la ruta o el `nooki.toml` |
| `NOK3011` | falta un método del rasgo | implementarlo con la firma exacta |
| `NOK3016` | el tipo lo definen varios módulos | calificarlo con su módulo (`modulo.tipo`) |
| `NOK4001` | tipo incompatible | convertir con `como` o cambiar el valor |
| `NOK4005` | la condición de `si` no es booleana | comparar: `si (n != 0)` |
| `NOK4006` | `coincide` sin cubrir todos los casos | añadir la variante que falta o `caso _` |
| `NOK4008` | se intenta prestar algo que no se puede | prestar una variable, no una expresión |
| `NOK4012` | firma distinta a la del rasgo | copiar la firma del rasgo |
| `NOK5001` | usar un valor movido | prestar con `&` en vez de mover |
| `NOK5002` | guardar un préstamo en una variable | pasarlo directo como argumento |
| `NOK5004` | copiar algo con dueño | prestar, o mover |
| `NOK5006` | devolver un préstamo local | devolver por valor |
| `NOK5007` | mover mientras está prestado | terminar el préstamo antes |
| `NOK6003` | el backend no traduce algo | evitar esa construcción |
| `NOK8001` | *(retirado)* | — |

### Las tres causas más comunes

**1. Las palabras reservadas.** `texto`, `clase`, `retornar`, `vacio`, `interna`, `tamano`… no
pueden ser nombres de variable. El error es `NOK2002`.

```nooki
funcion principal() -> entero {
    // variable clase = 1     // error: «clase» es palabra reservada
    variable categoria = 1
    imprimir(categoria)
    retornar 0
}
```

**2. Olvidar prestar.** Pasar un `texto` mueve; si lo usas después, `NOK5001`.

```nooki
funcion saludar(nombre: &texto) -> vacio {
    // Para usar el texto prestado como valor se desreferencia con «*»
    imprimir("Hola, " + *nombre)
}

funcion principal() -> entero {
    variable quien = "Ana"
    saludar(&quien)          // prestado: sigue siendo mío
    imprimir(quien)
    retornar 0
}
```

**3. Comparar con `=` en vez de `==`.** `=` asigna; la condición se comprueba con `==`.

---

## 26. Apéndice: palabras reservadas

Estas palabras **no** pueden usarse como nombres:

```text
variable  constante  funcion  clase  estructura  rasgo  interfaz
enumeracion  tipo  importar  exportar  implementar  externo  usar

si  sino  mientras  para  en  hacer  romper  continuar  retornar
coincide  caso

nuevo  este  Este  super  hereda  implementa
constructor  destructor  propiedad  obtener  establecer

publico  privado  protegido  interna  mutable  estatico  abstracta

inseguro  asm

como

verdadero  falso  nulo

entero  entero8  entero16  entero32  entero64  entero128
natural  natural8  natural16  natural32  natural64  natural128
flotante  flotante32  booleano  texto  caracter  vacio  byte
tamano  tamano_signado

```

Las palabras que son clave de C (`union`, `int`, `long`, `for`…) se pueden usar como nombres: el C
generado las prefija. Ya no se reservan `modulo`, `donde`, `es`, `intentar`, `atrapar`, `finalmente`,
`lanzar`, `asincrono`, `esperar`, `macro` ni `mixin`. (Y `abstracta`, `Este` y `flotante32` siguen
reservadas por ser de la especificación.)

Son **73**. La lista exacta, agrupada y generada desde el compilador, está en
[`docs/referencia/palabras.md`](docs/referencia/palabras.md); y la tabla completa de los 52
diagnósticos, en [`docs/referencia/diagnosticos.md`](docs/referencia/diagnosticos.md).

Los **identificadores sí pueden llevar tildes**: `año`, `número`, `más`. Lo que no puede es tener una
palabra reservada con tilde donde el lenguaje espera una sin ella —`variable` sin tilde es la palabra;
`variáble` no existe—.

---

## 27. Índice de recetas

La referencia está completa, pero no se puede leer por tareas. Esto sí: busque lo que quiere hacer
y vaya al capítulo, donde el ejemplo está verificado.

### Empezar

| Quiero… | Dónde |
|---|---|
| escribir mi primer programa | [2](#2-la-forma-de-un-programa) |
| compilar y ejecutar desde la terminal | [2](#2-la-forma-de-un-programa), [24](#24-las-herramientas) |
| saber qué tipos hay | [3](#3-valores-y-variables) |
| convertir un número a texto y al revés | [5](#5-textos) (`textos.de_entero`, `a_entero`) |
| dar un nombre a un tipo | [3](#3-valores-y-variables) (`tipo`) |
| declarar una constante global | [3](#3-valores-y-variables) (`constante`) |

### Textos

| Quiero… | Método o función |
|---|---|
| quitar espacios de los extremos | `texto.recortar()` |
| saber cuánto mide | `texto.largo()` (bytes) |
| cortar un trozo | `texto.subtexto(desde, cuantos)` |
| buscar dentro | `texto.buscar(&aguja)`, `texto.contiene(&aguja)` |
| cambiar mayúsculas | `texto.mayusculas()` (solo ASCII) |
| partir por un separador | `texto.dividir(&separador)` |
| unir un vector | `textos.unir(&partes, separador)` |
| sustituir todas las apariciones | `textos.reemplazar(&cadena, &viejo, &nuevo)` |
| ordenar una lista de textos | `textos.ordenar(&vector)` |
| decodificar un valor de URL o formulario | `textos.de_url(&texto)` |
| recorrer un texto carácter a carácter | `texto.caracter(i)` da el byte |

### Colecciones

| Quiero… | Dónde |
|---|---|
| guardar una lista | [9](#9-colecciones) (`Vector<T>`) |
| guardar clave → valor | [9](#9-colecciones) (`Mapa<K, V>`) |
| recorrer un mapa en orden estable | [9](#9-colecciones): ordene `claves()` |
| saber si una clave existe | `mapa.obtener(clave)` devuelve el valor cero si no está |

### Decisiones y bucles

| Quiero… | Dónde |
|---|---|
| tomar una decisión | [6](#6-decisiones) (`si` / `sino`) |
| repetir mientras se cumpla algo | [7](#7-bucles) (`mientras`) |
| repetir un número de veces | [7](#7-bucles) (`para (i en 0..n)`) |
| salir de un bucle / saltar una vuelta | [7](#7-bucles) (`romper`, `continuar`) |
| reaccionar a una variante con datos | [13](#13-enumeraciones-y-coincide) (`coincide`) |

### Objetos

| Quiero… | Dónde |
|---|---|
| agrupar datos con nombre | [10](#10-estructuras) (`estructura`) |
| crear un objeto con métodos | [11](#11-clases-y-herencia) (`clase` + `nuevo`) |
| poner lógica detrás de un nombre | [11](#11-clases-y-herencia) (`propiedad`) |
| una función de clase sin instancia | [11](#11-clases-y-herencia) (`estatico`) |
| heredar y sobrescribir | [11](#11-clases-y-herencia) (`hereda`) |
| decir «esto se comporta así» | [12](#12-rasgos) (`interfaz` + `implementa`) |
| un valor que puede faltar | [14](#14-opcionales-y-) (`texto?`, `nulo`, `??`) |
| leer un campo que puede faltar | [14](#14-opcionales-y-) (`?.`) |
| devolver un error en vez de lanzarlo | [15](#15-errores-como-valores) |

### Ficheros y programas

| Quiero… | Dónde |
|---|---|
| leer un fichero | [21](#21-la-biblioteca-estándar) (`archivo.leer` + `coincide`) |
| escribir un fichero | `archivo.escribir(&ruta, &contenido)` |
| añadir al final | `archivo.agregar(&ruta, &contenido)` |
| saber si un fichero existe | `archivo.existe(&ruta)` |
| leer un CSV | [21](#21-la-biblioteca-estándar) (`csv.filas`, `csv.campos`) |
| recibir argumentos de la terminal | [21](#21-la-biblioteca-estándar) (`argumentos.cantidad`, `argumentos.de`) |
| usar código de otro archivo | [17](#17-módulos-y-proyectos) (`importar`, `usar`) |

### Memoria y bajo nivel

| Quiero… | Dónde |
|---|---|
| entender qué pasa cuando paso un valor | [18](#18-memoria-propiedad-y-préstamos) |
| prestar sin copiar | [18](#18-memoria-propiedad-y-préstamos) (`&`) |
| dejar que una función modifique mi valor | [18](#18-memoria-propiedad-y-préstamos) (`&mutable`) |
| llamar a una función de C | [19](#19-llamar-a-c) (`externo`) |
| reservar memoria a mano | [20](#20-inseguro-y-asm) (`reservar`, `inseguro`) |
| escribir ensamblador | [20](#20-inseguro-y-asm) (`asm!`) |

### Cuando algo falla

| Síntoma | Dónde mirar |
|---|---|
| «no se puede usar X: el valor se movió antes» | [18](#18-memoria-propiedad-y-préstamos): pasó el valor y ya no es suyo |
| «no se ha declarado X» | revise el nombre y que el módulo esté importado |
| un `NOK` concreto | `docs/referencia/diagnosticos.md` |
| el programa termina con 70 | desbordamiento o división por cero: es intencionado |
| el C generado no compila | añada `--emitir-c` y mire el archivo |

---


## Y ahora qué

- La **[guía](GUIA.md)** enseña lo mismo con más calma, capítulo a capítulo.
- La **[especificación](spec/especificacion-v0.1.md)** es el documento normativo, si necesitas el detalle
  exacto de algo.
- Los **[ejemplos](ejemplos/)** son programas completos, del «hola mundo» a una lista de tareas.
- Si algo no funciona como dice este manual, es un fallo: los ejemplos de aquí se compilan en cada
  `ctest`.
