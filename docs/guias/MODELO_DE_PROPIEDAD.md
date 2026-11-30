# Modelo de propiedad del código generado

Este documento fija **quién es dueño de qué** en el C que genera Nooki. Existe porque los últimos arreglos de
memoria se han hecho uno a uno, y los dos que quedan —y la tabla virtual— chocan siempre con la misma pregunta:
¿este valor es una vista o un dueño?

La regla de oro: **un valor se libera si y solo si es dueño, y ser dueño significa que nadie más lo tiene.**

## 1. Las cuatro clases

| clase | qué es | quién lo libera |
|---|---|---|
| **dueño** | una reserva propia: `texto` de un literal concatenado, `Vector`/`Mapa` de `nuevo()`, `Caja`, `Compartido`, clase de `nuevo`, estructura con copia propia | el que lo tiene, al salir de su ámbito |
| **vista** | apunta a memoria de otro: `*prestamo`, `subtexto`/`obtener` de un vector, `&texto` | **nadie**: su dueño |
| **temporal** | un dueño que nace y muere dentro de una expresión | el código de la expresión, al terminar la sentencia |
| **movido** | un dueño que se ha entregado a otra variable | el que lo recibió |

Los cuatro están hoy en el generador, pero **no de forma explícita**: cada caso se decide en el sitio donde se
emite, con condiciones ad hoc. De ahí los arreglos que se pisan entre sí.

## 2. Los invariantes

Escritos como lo que debe cumplirse siempre, no como lo que hace hoy el código:

1. **Un dueño se libera exactamente una vez.** Ni cero (fuga) ni dos (doble liberación).
2. **Una vista no se libera nunca.** Liberarla es doble liberación futura, siempre.
3. **Un temporal se libera al final de la sentencia que lo creó.** No antes: la expresión puede usarlo. No
   después: se acumula.
4. **Una asignación mueve.** El origen queda vacío y no se libera al salir.
5. **Una devolución por valor es dueño nuevo.** Si la función devuelve una vista, tiene que devolver una **copia**
   — si no, el llamante liberaría memoria ajena.
6. **Un parámetro por valor es dueño en el cuerpo.** El llamante le pasa la propiedad (y vacía su variable si
   quiere seguir usándola).
7. **Un parámetro prestado (`&T`) es vista.** Ni el llamante ni el cuerpo lo liberan.

El invariante 5 es el que hoy no se cumple en las estructuras compuestas, y es la raíz de los tres intentos
fallidos: `retornar` de una estructura con campos con dueño devuelve una **copia superficial**, así que nadie
puede decir con seguridad si liberarla.

## 3. Lo que hay que cambiar, en orden

### 3.0. Los ayudantes de una estructura simple (bloqueante)

Una estructura **simple** con campos con dueño no tiene `_copiar` ni `_soltar`: el C generado solo lleva el
`typedef`. Los ayudantes existen únicamente para las estructuras **genéricas** (`par<texto>`) y, de refilón, para
la estructura que aparece dentro de un `Vector<ficha>`: ahí los emite `emitir_copia_de` (que corre en la fase de
los cuerpos) para poder copiar los elementos del vector.

Por eso no se puede simplemente añadirlos en el bucle de estructuras: **salen duplicados**
(`redefinition of 'nooki_ficha_copiar'`) en cuanto la estructura se usa en un vector, que es el caso de
`0089-vector-fichas`, `0105-equipos` y `0113-mapa-en-ficha` — tres casos que hoy están en verde.

Lo que hay que hacer, y es lo único que hace falta para desbloquear todo lo demás:

1. Un conjunto miembro `estructuras_con_ayudantes_` en el generador.
2. `emitir_copia_de(tipo)` inserta en el conjunto cuando emite.
3. El bucle de estructuras emite `_soltar` y `_copiar` **solo si el tipo no está** en el conjunto.
4. Verificar con `0089`, `0105`, `0113` (estructura en vector) **y** con `0123`–`0126` (devolución simple).

Ese es el paso 0 de verdad. Sin él, cualquier intento de copia profunda en la devolución o de registro de
locales choca con lo mismo.

### 3.1. Devolver copia profunda (primero)

En `retornar`, si el tipo es una estructura con campos con dueño, envolver en `<tipo>_copiar(...)` y **liberar**
el local del que sale. Así toda devolución por valor es dueña y el llamante puede liberar siempre.

Lo que hoy falla: `0038` y `0039` devuelven `par<texto>` y estructuras cuyos textos vienen de otras estructuras;
al liberarlos, el que los recibió se queda con punteros liberados y su propio `soltar` deja de ser inocuo. Con
copia profunda en la devolución, el llamante tiene reservas propias y el problema desaparece.

**Antes de tocar nada**: un caso por cada forma de devolución de estructura —

- devolver una estructura construida en la función;
- devolver un campo de otra estructura;
- devolver `lista.obtener(i)`;
- devolver el resultado de otra llamada.

Los cuatro tienen que quedar limpios **y** sin doble liberación (ASan lo distingue: `double-free` frente a
`leak`).

### 3.2. Registrar al llamante (después)

Con 3.1 hecho, todo local de estructura que venga de una construcción o de una llamada es dueño y se registra
con `<tipo>_liberar`. El caso `0115-celda-ficha` (12 B) cae con esto.

### 3.3. Temporales de las sentencias (el general)

Un temporal que aparece como argumento de un `&T` hoy se materializa en un literal compuesto
(`(&((nooki_texto[]){ f() })[0])`) y se filtra, que es `0081-prestamo-llamada` (4 B). La solución:

1. Antes de emitir una sentencia, recorrerla y anotar los **temporales** que se van a necesitar.
2. Declararlos como locales con nombre al principio de la sentencia.
3. Emitir la sentencia usando los nombres.
4. Al final, liberar los que sean dueños.

Esto resuelve también `0115` en su forma general y es la pieza que hoy falta.

## 4. La tabla virtual, encima de esto

Una vez que la propiedad es explícita, la tabla virtual es sencilla: el objeto guarda su destructor y liberar
por una base es preguntarle al objeto.

Lo que ya se sabe (tres intentos, tres reversiones):

1. **Orden de emisión.** El campo `vtabla` va dentro de la clase, pero la tabla se define en `generar_cuerpos`,
   que corre después. Referenciarla desde `_nuevo` no compila (`unknown type name`), y declararla adelantada
   (`static const X_tabla;` + definición con inicializador) compila pero deja el puntero en la definición vacía:
   revienta al primer despacho.
2. **El diseño que hay que probar** es un envoltorio: `_nuevo` no toca `vtabla`; la construcción
   (`nuevo hija { … }`) se envuelve en `hija_con_tabla(hija_nuevo(…))`, emitida después de la tabla.
3. **Ancla del parche.** El cierre `"};\n\n"; }` aparece dos veces —la tabla del **rasgo** y la de la **clase**—.
   Hay que anclar en el bucle de clases, no en el texto. Ese fue el fallo de la 1.0.57.

Condición para darla por buena: un programa mínimo

```nooki
clase base {
    publico nombre: texto
}

clase hija hereda base {
    publico apellido: texto
}

funcion principal() -> entero {
    variable h: base = nuevo hija { nombre: "Ana" + "", apellido: "Perez" + "" }
    imprimir(h.nombre)
    retornar 0
}
```

tiene que imprimir `Ana` **y** quedar limpio en ASan, en Windows y en Linux. El intento de la 1.0.54 pasaba lo
segundo y fallaba lo primero.

## 5. Cómo verificar

- **Por caso, no por total.** Un arreglo que baja el total y sube dos casos es un arreglo malo: pasó en esta
  serie con el registro de estructuras (16 B → 51 B).
- **ASan distingue el tipo de fallo**: `leak` es propiedad perdida; `double-free`/`heap-use-after-free` es
  propiedad de más. Los dos hay que mirarlos.
- **La barrera es el contrato**: `herramientas/memoria-base.txt` solo lleva lo que de verdad fuga, y un caso que
  no está en la lista falla si empieza a fugar.
- **En Windows también.** La comprobación de Linux no vio el fallo de la 1.0.54.
