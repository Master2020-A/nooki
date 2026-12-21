# Ejemplos de Nooki

Veinte programas que se compilan y se ejecutan. Todos usan solo lo que el compilador soporta hoy.

## Preparar el compilador

Si aún no tienes `nooki` en el `PATH`:

```powershell
# Windows (PowerShell), desde la raíz del repositorio
$env:Path += ";$PWD\build\windows-mingw\compilador"
nooki --version
```

```bash
# Linux y macOS, desde la raíz del repositorio
export PATH="$PWD/build/linux/compilador:$PATH"
nooki --version
```

Para dejarlo fijo, añade esa carpeta al `PATH` de tu sistema.

## Los ejemplos

| Carpeta | Qué muestra |
|---|---|
| `01-hola` | lo mínimo: imprimir y salir |
| `02-notas` | textos, colecciones y funciones |
| `03-inventario` | estructuras, mapas y módulos |
| `04-saludos` | rasgos y despacho dinámico |
| `05-ventana` | una ventana con dibujo |
| `06-tareas` | aplicación con ratón y teclado |
| `07-formulario` | campo de texto editable |
| **`08-red`** | **una red neuronal que aprende un círculo** |
| `17-servidor` | aplicación completa: API de tareas con HTTP, JSON y persistencia |
| `18-gastos` | aplicación completa: CLI de gastos con JSON y persistencia |
| `19-sitio` | aplicación completa: servidor con páginas HTML escritas a mano |
| **`20-recomendador`** | **aplicación completa: recomendador médico con red neuronal, validación, métricas, CSV y formulario** |

### 17 — Servidor de tareas

Una API HTTP en un solo programa: `GET /tareas` (lista en JSON), `POST /tareas`
(`{"descripcion": "..."}`) y `GET /salud`. Guarda en `tareas.json`.

```bash
$ nooki ejecutar ejemplos/17-servidor/principal.oki servir 8080
$ curl http://127.0.0.1:8080/tareas
```

Sin argumentos hace una prueba de extremo a extremo: servidor en un hilo, un POST y un GET.
Usa `http`, `hilos`, `json`, `archivo`, `argumentos` y `textos`.


### 18 — Gastos

Un CLI que guarda una lista de gastos en `gastos.json`: `agregar`, `listar`, `total`, `borrar` y
`limpiar`. La lógica de datos (cargar, guardar, crear un gasto) está separada de las órdenes.

```bash
$ nooki ejecutar ejemplos/18-gastos/principal.oki agregar 12,5 "cafe"
$ nooki ejecutar ejemplos/18-gastos/principal.oki listar
$ nooki ejecutar ejemplos/18-gastos/principal.oki total
```

Sin argumentos hace una prueba de extremo a extremo sobre la lista (la deja vacía): es determinista.
Usa `archivo`, `json`, `argumentos` y `textos`.

### 19 — Sitio

Un servidor con páginas HTML escritas a mano (sin plantillas): `GET /` (la lista de tareas con un
formulario), `POST /nueva` (añade una tarea y redirige con 303), `GET /tareas` (la misma lista en JSON) y
`GET /estilo.css`. El texto del formulario se decodifica con `textos.de_url` y se escapa antes de meterlo en
la página. Guarda en `tareas.json`.

```bash
$ nooki ejecutar ejemplos/19-sitio/principal.oki servir 8080
$ curl http://127.0.0.1:8080/
```

Sin argumentos hace una prueba de extremo a extremo: servidor en un hilo, un GET, un POST del formulario, la
página otra vez y el JSON. Usa `http`, `hilos`, `json`, `archivo`, `argumentos` y `textos`.

### 20 — Recomendador médico

Un recomendador de seguimiento escrito entero en Nooki: lee `datos.csv` (sintético), normaliza, separa
entrenamiento, validación y prueba, entrena una red de dos capas ocultas con parada temprana, mide en
la prueba exactitud, sensibilidad, especificidad, AUC, Brier y matriz de confusión, guarda `modelo.red`
(sin las muestras) y recomienda un nivel.
Tiene cuatro modos:

```bash
$ nooki ejecutar ejemplos/20-recomendador/principal.oki                # prueba automática
$ nooki ejecutar ejemplos/20-recomendador/principal.oki entrenar       # entrena y guarda
$ nooki ejecutar ejemplos/20-recomendador/principal.oki ventana        # formulario
$ nooki ejecutar ejemplos/20-recomendador/principal.oki recomendar 72 165 180 280 34
```

Sin argumentos imprime la evaluación y dos recomendaciones; es determinista. El aviso va en el código y
en el formulario: **datos sintéticos, no es una herramienta clínica**. Usa `redes`, `ml`, `csv`, `textos`,
`argumentos`, `ventana`, `controles` y `accesibilidad`.

### 01 — Hola

```bash
$ nooki ejecutar ejemplos/01-hola/principal.oki
¡Hola, Nooki!
```

El programa mínimo: una función `principal` que devuelve un entero.

### 02 — Notas

Lee líneas `nombre:nota` de la entrada estándar y cuenta cuántas valen, cuántas se rechazan y cuánto
suman.

```bash
$ cd ejemplos/02-notas
$ nooki construir
$ printf "Ana:30\nLuis:25\nmalo\nEva:999\n" | ./principal
2       ← dos notas válidas
2       ← dos rechazadas (sin separador, y fuera de rango)
55      ← suma de las válidas
```

Usa un módulo propio (`biblioteca/notas.oki`), errores como valores (`fallo` con `Vale`/`Falla`) y
`coincide` con ligaduras.

### 03 — Inventario

Clases, herencia y polimorfismo:

```bash
$ nooki ejecutar ejemplos/03-inventario/principal.oki
producto
perecedero
10
10
```

`perecedero` hereda de `producto` y sobrescribe `describir` y `costo`. La llamada `leche.costo()`
despacha a la implementación del hijo.

### 04 — Saludos

Rasgos: el mismo mensaje a dos tipos que no comparten padre.

```bash
$ nooki ejecutar ejemplos/04-saludos/principal.oki
Hola, soy Ana
Bip. Unidad R2
```

`persona` y `robot` implementan `Saluda`; `presentar` recibe `&Saluda` y despacha a cada uno.

### 05 — Ventana

Una ventana real con una interfaz colocada por el módulo de diseño: título, subtítulo, tres botones y
una barra de progreso. Se cierra sola a los dos segundos, o al cerrarla.

```bash
$ nooki ejecutar ejemplos/05-ventana/principal.oki
ventana cerrada
```

Sin entorno gráfico (un servidor, un contenedor) imprime `sin entorno grafico` y termina bien: el
programa decide qué hacer cuando no hay pantalla.

### 06 — Tareas

Una aplicación completa: lista de tareas con casillas, barra de progreso, foco que se recorre con
**Tab**, marcar con **Intro** y salir con **Esc**. Usa los cinco módulos de interfaz.

```bash
$ nooki ejecutar ejemplos/06-tareas/principal.oki
```

![La aplicación de tareas](../docs/captura-tareas.png)

La captura la genera `herramientas/capturar.ps1`, que abre el programa, espera a su ventana, la
fotografía y lo cierra.

## Crear uno propio

```bash
$ nooki nuevo mio
$ cd mio
$ nooki construir
$ ./principal
Hola, Nooki
```

La estructura que crea es la que espera `nooki construir`:

```
mio/
  principal.oki
  biblioteca/
    herramientas.oki
```

Y para probarlo:

```
mio/
  pruebas/
    saludo.oki
    saludo.oki.esperado
```

```bash
$ nooki probar
ok    pruebas/saludo.oki
todas las pruebas pasaron
```

## Si algo no compila

El compilador explica qué pasa, dónde y cómo arreglarlo:

```
error[NOK5001]: no se puede usar «a»: el valor se movió antes
  --> ejemplo.oki:3:15
  |
3 |     imprimir(a)
  |               ^
  |
   = ayuda: se movió a otro sitio: use «&» para prestarlo sin transferirlo
```

La [guía](../GUIA.md) explica cada concepto con su programa y su salida real.
