# Historial de cambios

El formato sigue [Keep a Changelog](https://keepachangelog.com/es-ES/1.1.0/) y el proyecto usa
[versionado semántico](https://semver.org/lang/es/).

## [1.74.0] — 2027-01-01

### Sprint 320 — Exportacion de grafos ONNX (2027-01-01)

- `capas.exportar_onnx` exporta los grafos creados por `capas.cargar_onnx`: densas, activaciones,
  Conv NCHW, pooling, Flatten, BatchNormalization de inferencia, Pad constante, Reshape,
  Add/Sub/Mul y residuales, con multiples entradas/salidas.
- Se corrige la mascara de average pooling con relleno: ya no se cachea una hoja de autograd que
  `soltar_hasta` puede liberar.
- Caso `0253-onnx-exportar-grafo`; 323 casos de conformidad, 252 medidos en memoria, 148 ejemplos
  del manual, 31 modulos y 525 firmas.
- Documentacion: spec §92, manual §23 (ONNX), guia del usuario, LEEME, referencia regenerada y
  CHANGELOG.

## [1.73.0] — 2026-12-31


### Sprint 319 — DP-SGD con muestreo independiente (2026-12-31)

- `redes.entrenar_privado_muestreo` muestrea de forma independiente un subconjunto uniforme de
  `lote` ejemplos por paso, con recorte, ruido y optimizador; la contabilidad coincide con
  `privacidad.epsilon_dp_muestreo(ruido, pasos, delta, lote / cuantas)`.
- Caso `0252-privacidad-muestreo-entrenar`; 322 casos de conformidad, 251 medidos en memoria, 148
  ejemplos del manual, 31 modulos y 525 firmas.
- Documentacion: spec §91, manual §23 (privacidad), guia del usuario, LEEME, referencia
  regenerada y CHANGELOG.

## [1.72.0] — 2026-12-31


### Sprint 318 — Pad y Reshape en ONNX (2026-12-31)

- `capas.cargar_onnx` importa `Pad` constante con relleno no negativo por eje y valor opcional, y
  `Reshape` con forma constante o dinamica, con soporte de 0/-1 y `allowzero`.
- El parser de tensores ONNX admite inicializadores int32/int64 (pads y shape).
- Casos `0250-onnx-pad` y `0251-onnx-reshape`; 321 casos de conformidad, 250 medidos en memoria,
  148 ejemplos del manual, 31 modulos y 524 firmas.
- Documentacion: spec §90, manual §23 (ONNX), guia del usuario, LEEME, referencia regenerada y
  CHANGELOG.

## [1.71.0] — 2026-12-31


### Sprint 317 — BatchNormalization de inferencia en ONNX (2026-12-31)

- `capas.cargar_onnx` importa `BatchNormalization` con `training_mode = 0`: precomputa la
  transformacion afina por canal y la aplica a la entrada NCHW.
- Caso `0249-onnx-batchnorm`; 319 casos de conformidad, 248 medidos en memoria, 148 ejemplos del
  manual, 31 modulos y 524 firmas.
- Documentacion: spec §89, manual §23 (ONNX), guia del usuario, LEEME, referencia regenerada y
  CHANGELOG.

## [1.70.0] — 2026-12-31


### Sprint 316 — Pooling con relleno y count_include_pad (2026-12-31)

- `MaxPool` y `AveragePool` importados de ONNX aceptan relleno simetrico; `MaxPool` rellena con
  menos infinito y `AveragePool` respeta `count_include_pad` (0: solo posiciones validas; 1: area
  completa del kernel).
- Se añaden variantes de `im2col` con valor de relleno y una mascara de posiciones validas.
- Caso `0248-onnx-pool-relleno`; 318 casos de conformidad, 247 medidos en memoria, 148 ejemplos del
  manual, 31 modulos y 524 firmas.
- Documentacion: spec §88, manual §23 (ONNX), guia del usuario, LEEME, referencia regenerada y
  CHANGELOG.

## [1.69.0] — 2026-12-30


### Sprint 315 — Conv, pooling y flatten en ONNX (2026-12-30)

- `capas.cargar_onnx` importa `Conv` 2D NCHW/OIHW, `MaxPool`/`AveragePool` sin relleno y
  `Flatten`; los pesos se transponen a la disposicion interna de `capas`.
- Importa `Sub`/`Mul` entre tensores dinamicos y `Add` con una constante; los modelos lineales
  siguen usando el camino secuencial.
- Casos `0246-onnx-conv-pool` y `0247-onnx-ops`; 317 casos de conformidad, 246 medidos en memoria,
  148 ejemplos del manual, 31 modulos y 524 firmas.
- Documentacion: spec §87, manual §23 (ONNX), guia del usuario, LEEME, referencia regenerada y
  CHANGELOG.

## [1.68.0] — 2026-12-30


### Sprint 314 — Importador ONNX de grafos y decisión sobre bibliotecas (2026-12-30)

- `capas.cargar_onnx` importa grafos con ramas, residuales `Add`, múltiples entradas y múltiples
  salidas; `capas.adelante_varias` y `capas.salidas_modelo` exponen la evaluación y el número de
  salidas. Los modelos lineales siguen usando el camino secuencial.
- Decisión documentada: BLAS CBLAS, oneDNN y GPU/cuBLAS son opcionales, se cargan en ejecución y no
  se empaquetan; ver `docs/guias/BIBLIOTECAS_OPCIONALES.md`.
- Caso `0245-onnx-grafo`; 315 casos de conformidad, 244 medidos en memoria, 148 ejemplos del manual,
  31 módulos y 524 firmas.
- Documentación: spec §86, manual §23, guía del usuario, guía de bibliotecas opcionales, LEEME,
  referencia regenerada y CHANGELOG.

## [1.67.0] — 2026-12-30


### Sprint 313 — Contabilidad RDP con muestreo (2026-12-30)

- `privacidad.epsilon_dp_muestreo` y `privacidad.ruido_dp_muestreo` usan la cota RDP del mecanismo
  gaussiano con muestreo sin reemplazo (teorema 27 de Wang, Balle y Kasiviswanathan); `muestra`
  debe estar en `(0, 1]` y con 1 coincide con la cota sin muestreo.
- Caso `0244-privacidad-muestreo`; 314 casos de conformidad, 243 medidos en memoria, 148 ejemplos
  del manual, 31 modulos y 522 firmas.
- Documentacion: spec §85, manual §23 (privacidad), guia, LEEME, referencia regenerada y
  CHANGELOG.

## [1.66.0] — 2026-12-30


### Sprint 312 — QAT del modelo int8 (2026-12-30)

- `redes.entrenar_cuantizada` ajusta el modelo int8 con pesos maestros en doble, cuantizacion
  simetrica simulada por capa, STE y SGD por ejemplo; al terminar actualiza pesos, escalas y sesgos.
- Caso `0243-int8-entrenar`; 313 casos de conformidad, 242 medidos en memoria, 148 ejemplos del
  manual, 31 modulos y 520 firmas.
- Documentacion: spec §84, manual §23 (int8), guia, evaluacion de migracion, LEEME, referencia
  regenerada y CHANGELOG.

## [1.65.0] — 2026-12-29


### Sprint 311 — Persistencia del modelo int8 (2026-12-29)

- `guardar_cuantizada`/`cargar_cuantizada` y formato `NOOKIINT` con version, dimensiones,
  activaciones, escalas, pesos int8 y sesgos float.
- La inferencia del modelo cargado coincide con la del original; se rechazan archivos invalidos.
- Caso `0242-int8-guardar`; 312 casos de conformidad, 241 medidos en memoria, 148 ejemplos del
  manual, 31 modulos y 519 firmas.
- Documentacion: spec §83, manual §23 (int8), guia, LEEME, referencia regenerada y CHANGELOG.

## [1.64.0] — 2026-12-28


### Sprint 310 — Validacion y gradientes configurables sobre capas (2026-12-28)

- `entrenar_validando` calcula la perdida de validacion con `capas`; `comprobar_gradiente` usa
  gradientes de `autogradf` y diferencias finitas sobre el mismo modelo.
- Se corrige la acumulacion MSE, que dividia el total acumulado por salidas en cada muestra.
- 311 casos de conformidad, 240 medidos en memoria, 148 ejemplos del manual, 31 modulos y 517
  firmas.
- Documentacion: spec §82, manual §23, evaluacion de migracion actualizada, guia, LEEME y
  CHANGELOG.

## [1.63.0] — 2026-12-28


### Sprint 309 — Utilidades configurables sobre capas (2026-12-28)

- ONNX configurable exportado desde el modelo `capas`, cuantizacion simulada sobre sus hojas y
  sincronizacion con los datos historicos, y modelo int8 construido desde esas hojas.
- La validacion temprana y la comprobacion de gradientes mantienen el camino historico.
- 311 casos de conformidad, 240 medidos en memoria, 148 ejemplos del manual, 31 modulos y 517
  firmas.
- Documentacion: spec §81, manual §23 (migracion), evaluacion de migracion actualizada, guia,
  LEEME y CHANGELOG.

## [1.62.0] — 2026-12-28


### Sprint 308 — Entrenamiento privado configurable sobre capas (2026-12-28)

- `redes.entrenar_privado` calcula los gradientes por ejemplo con `capas`/`autogradf`, los recorta
  por norma L2, suma ruido gaussiano y aplica optimizadores, lotes, L2 y pesos de clase.
- La validacion temprana, la comprobacion de gradientes, ONNX, cuantizacion e int8 siguen usando la
  representacion historica sincronizada.
- 311 casos de conformidad, 240 medidos en memoria, 148 ejemplos del manual, 31 modulos y 517
  firmas.
- Documentacion: spec §80, manual §23 (migracion), evaluacion de migracion actualizada, guia,
  LEEME y CHANGELOG.

## [1.61.0] — 2026-12-28


### Sprint 307 — Inferencia configurable sobre capas (2026-12-28)

- `redes.clasificar`, `probabilidades`, `valores`, `error_conjunto`, `exactitud` y las variantes por
  fila usan una cache de modelo `capas` por red; se invalida al entrenar, cuantizar, entrenar con
  privacidad o liberar.
- ONNX, cuantizacion simulada, int8 y entrenamiento privado siguen usando los datos historicos
  sincronizados.
- Caso `0241-configurable-inferencia`; 311 casos de conformidad, 240 medidos en memoria, 148
  ejemplos del manual, 31 modulos y 517 firmas.
- Documentacion: spec §79, manual §23 (migracion), evaluacion de migracion actualizada, guia,
  LEEME, referencia regenerada y CHANGELOG.

## [1.60.0] — 2026-12-28


### Sprint 306 — Entrenamiento configurable sobre capas (2026-12-28)

- `redes.entrenar_conjunto` y `redes.entrenar_validando` usan `capas`/`autogradf` para el avance,
  las perdidas y los gradientes; conservan optimizadores, lotes, L2, dropout, parada temprana,
  pesos de clase, API y formato `NOOKIGEN`.
- La inferencia publica, ONNX, cuantizacion, int8 y entrenamiento privado siguen en el backend
  historico.
- Caso `0240-configurable-capas`; 310 casos de conformidad, 239 medidos en memoria, 148 ejemplos
  del manual, 31 modulos y 517 firmas.
- Documentacion: spec §78, manual §23 (migracion), evaluacion de migracion actualizada, guia,
  LEEME, referencia regenerada y CHANGELOG.

## [1.59.0] — 2026-12-28


### Sprint 305 — oneDNN opcional (2026-12-28)

- `tensorf.onednn(activo)` y `tensorf.onednn_disponible()`: producto f32 con `dnnl_sgemm` cargado
  dinamicamente (`dnnl.dll`/`libdnnl.so`), ruta por `NOOKI_ONEDNN`, desactivado por defecto y con
  fallback al camino generico.
- Solo se aplica con ambos operandos f32, sin lotes y desde 250000 operaciones; `dnnl_sgemm` es de
  fila mayor. Validado con un shim de `dnnl_sgemm` en Linux y con el fallback en Windows.
- Caso `0239-onednn`; 309 casos de conformidad, 238 medidos en memoria, 148 ejemplos del manual, 31
  modulos y 517 firmas.
- Documentacion: spec §77, manual §23 (oneDNN), guia, LEEME, referencia regenerada y CHANGELOG.

## [1.58.0] — 2026-12-28


### Sprint 304 — GPU opcional con cuBLAS en Windows (2026-12-28)

- `tensorf.gpu(activo)` y `tensorf.gpu_disponible()`: producto 64 bits en GPU con carga dinamica de
  `cudart64_*.dll`/`cublas64_*.dll`, rutas por `NOOKI_CUDART`/`NOOKI_CUBLAS`, desactivado por
  defecto y con fallback a BLAS/SIMD/hilos.
- Solo se aplica sin lotes, con ambos operandos matriciales y desde 500000 operaciones. Validado en
  Windows con RTX 3070 y CUDA 12.3; en Linux/macOS el interruptor no se activa.
- Caso `0238-gpu`; 308 casos de conformidad, 237 medidos en memoria, 147 ejemplos del manual, 31
  modulos y 515 firmas.
- Documentacion: spec §76, manual §23 (GPU), guia, LEEME, referencia regenerada y CHANGELOG.

## [1.57.0] — 2026-12-26


### Sprint 303 — BLAS CPU opcional (2026-12-26)

- `tensorf.blas(activo)` y `tensorf.blas_disponible()`: integracion opcional de CBLAS con carga
  dinamica (OpenBLAS/CBLAS/BLAS), ruta por `NOOKI_BLAS`, desactivada por defecto y con fallback
  SIMD/hilos.
- Solo se aplica al producto 64 bits sin lotes con ambos operandos matriciales y >=250000
  operaciones; validado con un shim de CBLAS en Linux y con el fallback en Windows.
- Caso `0237-blas`; 307 casos de conformidad, 236 medidos en memoria, 146 ejemplos del manual, 31
  modulos y 513 firmas.
- Documentacion: spec §75, manual §23 (BLAS), guia, LEEME, referencia regenerada y CHANGELOG.

## [1.56.0] — 2026-12-26


### Sprint 302 — Migracion interna de la red profunda (2026-12-26)

- `redes.nueva_profunda` y su familia usan `capas`/`autogradf`; conservan inicializacion, API,
  formato `NOOKIPRF`, entrenamiento por lotes con momento y el puente `a_capas_profunda`.
- Caso `0236-profunda-capas`; 306 casos de conformidad, 235 medidos en memoria, 145 ejemplos del
  manual, 31 modulos y 511 firmas.
- Documentacion: spec §74, manual §23 (migracion), evaluacion de migracion actualizada, guia,
  LEEME, referencia regenerada y CHANGELOG.

## [1.55.0] — 2026-12-23


### Sprint 301 — Migracion interna de la red de clases (2026-12-23)

- `redes.nueva_clases` y su familia usan `capas`/`autogradf`; conservan inicializacion, API,
  formato `NOOKICLS` y el puente `a_capas_clase`.
- `autogradf.log`: logaritmo natural diferenciable (derivada `1/x`), usado por la entropia cruzada.
- Casos 0234-autograd-log y 0235-clases-capas; 305 casos de conformidad, 234 medidos en memoria,
  145 ejemplos del manual, 31 modulos y 511 firmas.
- Documentacion: spec §73, manual §23 (log y migracion), evaluacion de migracion actualizada, guia,
  LEEME, referencia regenerada y CHANGELOG.

## [1.54.0] — 2026-12-22


### Sprint 300 — Migracion interna de la red simple (2026-12-22)

- `redes.nueva` y su familia usan internamente `capas`/`autogradf`; conservan la inicializacion
  historica, la API y el formato `NOOKIRED`.
- `a_capas_simple` devuelve una copia independiente del modelo ya sobre `capas`. Las familias de
  clases, profunda y configurable siguen en su backend anterior.
- Caso `0233-red-simple-capas`; 303 casos de conformidad, 232 medidos en memoria, 145 ejemplos del
  manual, 31 modulos y 510 firmas.
- Documentacion: spec §72, manual §23 (migracion), evaluacion de migracion actualizada, guia,
  LEEME, referencia regenerada y CHANGELOG.

## [1.53.0] — 2026-12-22


### Sprint 299 — Cuantizacion int8 real (2026-12-22)

- `redes.cuantizar_int8(red)` crea un modelo de inferencia con pesos en `signed char` y escala
  simetrica por capa; sesgos en `float`; la red original no se modifica.
- `salidas_cuantizada`, `probabilidades_cuantizada`, `clasificar_cuantizada` y
  `liberar_cuantizada` consultan y liberan la copia. No entrena ni guarda archivo; la cuantizacion
  simulada in-place sigue siendo `redes.cuantizar`.
- Caso `0232-int8-real`; 302 casos de conformidad, 231 medidos en memoria, 145 ejemplos del manual,
  31 modulos y 510 firmas.
- Documentacion: spec §71, manual §23 (cuantizacion int8 real), guia, LEEME, referencia regenerada y
  CHANGELOG.

## [1.52.0] — 2026-12-22


### Sprint 298 — Escala: producto 64 bits con SSE2 (2026-12-22)

- `tensorf.simd(activo)` activa o desactiva el camino SSE2 del producto de matrices de 64 bits; por
  defecto esta activo. Solo se usa sin lotes y con ambos operandos matriciales; el resultado es
  identico al escalar y la paralelizacion sigue en `tensorf.paralelo`.
- Medido localmente en tres productos 512x512: ~0.32 s con SIMD desactivado y ~0.08 s activado.
- Caso `0231-tensor-simd`; 301 casos de conformidad, 230 medidos en memoria, 144 ejemplos del manual,
  31 modulos y 505 firmas.
- Documentacion: spec §70, manual §23 (SIMD), guia, LEEME, referencia regenerada y CHANGELOG.

## [1.51.0] — 2026-12-22


### Sprint 297 — Contabilidad de privacidad (2026-12-22)

- `privacidad.epsilon_dp(ruido, pasos, delta)` devuelve una cota RDP conservadora de epsilon para
  DP-SGD con recorte C y ruido sigma=ruido*C, sin amplificacion por muestreo.
- `privacidad.ruido_dp(epsilon, pasos, delta)` busca por binaria el menor multiplicador de ruido que
  cumple el presupuesto.
- Caso `0230-privacidad-contabilidad`; 300 casos de conformidad, 229 medidos en memoria, 143
  ejemplos del manual, 31 modulos y 504 firmas.
- Documentacion: spec §69, manual §23 (contabilidad de privacidad), guia, LEEME, referencia
  regenerada y CHANGELOG.

## [1.50.0] — 2026-12-21


### Sprint 296 — Entrenamiento privado (DP-SGD) (2026-12-21)

- `redes.entrenar_privado(red, grupo, vueltas, recorte, ruido)` entrena redes configurables con
  DP-SGD: recorte L2 por ejemplo, suma de gradientes del lote y ruido gaussiano de desviacion
  `recorte * ruido`; respeta optimizador, lote, dropout, pesos de clase y L2.
- El ruido es reproducible con la semilla de la red; la contabilidad de epsilon/delta no se incluye
  y queda en el llamador.
- Caso `0229-entrenar-privado`; 299 casos de conformidad, 228 medidos en memoria, 142 ejemplos del
  manual, 31 modulos y 502 firmas.
- Documentacion: spec §68, manual §23 (entrenamiento privado), guia, LEEME, referencia regenerada y
  CHANGELOG.

## [1.49.0] — 2026-12-21


### Sprint 295 — Importación ONNX (2026-12-21)

- `capas.cargar_onnx(ruta)` importa cadenas lineales de capas densas desde ONNX: `MatMul`/`Add`,
  `Gemm` con `transB`/`alpha`/`beta`, y activaciones `Relu`/`Sigmoid`/`Tanh`/`Softmax`; ignora
  `Identity` y `Dropout`. Devuelve un modelo `secuencial` de `capas` o 0 si el grafo no es compatible.
- Lector protobuf propio sin dependencias; admite pesos `FLOAT`/`DOUBLE` en `raw_data` o campos
  tipados. Validado con un grafo externo con `Gemm` generado con Python y comprobado con ONNX Runtime,
  ademas del round-trip exportar/importar.
- Caso `0228-onnx-importar`; 298 casos de conformidad, 227 medidos en memoria, 141 ejemplos del
  manual, 31 modulos y 501 firmas.
- Documentacion: spec §67, manual §23 (importacion ONNX), guia, LEEME, referencia regenerada y
  CHANGELOG.

## [1.48.0] — 2026-12-21


### Sprint 294 — Cuantizacion post-entrenamiento (2026-12-21)

- `redes.cuantizar(red, bits)` y `capas.cuantizar(objeto, bits)` redondean pesos y sesgos a una
  rejilla simetrica por tensor de 2..16 bits; los valores siguen en flotante (sin compresion real
  todavia). Sirve para medir la perdida de exactitud antes de una cuantizacion int8.
- Caso `0227-cuantizacion`; 297 casos de conformidad, 226 medidos en memoria, 140 ejemplos del manual,
  31 modulos y 500 firmas.
- Documentacion: spec §66, manual §23 (cuantizacion), guia, LEEME, referencia regenerada y CHANGELOG.

### Sprint 293 — Privacidad: mecanismos diferenciales (2026-12-21)

- Nuevo módulo `privacidad`: `laplace(valor, sensibilidad, epsilon)`,
  `gaussiana(valor, sensibilidad, epsilon, delta)` y
  `media_privada(valores, minimo, maximo, epsilon)`.
- El ruido usa el generador global de `aleatorio`; la semilla de `aleatorio` hace reproducibles las
  pruebas. Los mecanismos son bloques para consultas escalares; no incluyen contabilidad de
  presupuestos ni entrenamiento con privacidad diferencial.
- Caso `0226-privacidad`; 296 casos de conformidad, 225 medidos en memoria, 139 ejemplos del manual,
  31 módulos y 498 firmas.
- Documentación: spec §65, manual §23 (privacidad), guía, LEEME, referencia regenerada y CHANGELOG.

### Sprint 292 — Confianza: temperatura y métricas por grupo (2026-12-21)

- `confianza.temperatura(red, grupo)` ajusta por rejilla (0.05..20.0) la temperatura que minimiza
  la entropía cruzada del conjunto; `probabilidad_calibrada(red, x, temperatura, cual)` aplica esa
  temperatura a una entrada.
- `exactitud_por_grupo(red, grupo, etiquetas, grupos)` y `brecha_grupos(...)` miden la exactitud por
  grupo y la diferencia máxima entre grupos para analizar sesgo/equidad.
- Caso `0225-confianza-temperatura`; 295 casos de conformidad, 224 medidos en memoria, 138 ejemplos
  del manual, 30 módulos y 495 firmas.
- Documentación: spec §64, manual §23 (confianza), guía, LEEME, referencia regenerada y CHANGELOG.

## [1.46.0] — 2026-12-21


### Sprint 291 — Escala: producto de tensores en paralelo (2026-12-21)

- `tensorf.paralelo(activo)` activa o desactiva el producto matricial multiproceso y devuelve el
  estado anterior; por defecto está activo.
- Se paralela el producto sin lotes con al menos 500000 operaciones y dos salidas. Se usan hasta 16
  hilos, cada uno con un rango disjunto de salidas y el mismo orden de suma interior; el resultado
  es determinista e idéntico al secuencial.
- Runtime con pthread en Windows (winpthreads de MinGW) y Linux/macOS; el compilador enlaza
  `-lpthread` cuando el runtime IA está presente. Medido localmente: tres productos 512×512 pasan
  de ~1,08 s a ~0,23 s con 48 procesadores lógicos (16 hilos).
- Caso `0224-tensor-paralelo`; 294 casos de conformidad, 223 medidos en memoria, 138 ejemplos del
  manual, 30 módulos y 491 firmas.
- Documentación: spec §63, manual §23 (producto en paralelo), guía, LEEME, referencia regenerada y
  CHANGELOG.

## [1.45.0] — 2026-12-21


### Sprint 290 — Interoperabilidad: exportación ONNX (2026-12-21)

- `capas.exportar_onnx(modelo, ruta)` exporta modelos secuenciales de capas densas y activaciones
  (relu, sigmoide, tanh, softmax) con dropout ignorado en inferencia.
- `redes.exportar_onnx(red, ruta)` exporta redes configurables; las demás familias se convierten antes
  con `redes.a_capas*`.
- Escritor ONNX propio (IR 8, opset 13): MatMul/Add/Relu/Sigmoid/Tanh/Softmax, entrada y salida con
  lote dinámico, pesos FLOAT; sin dependencias externas. Validado con ONNX Runtime comparando salidas
  de Nooki y del modelo exportado (diferencia ~4e-7 por FLOAT32).
- Casos `0222-onnx-capas` (incluye rechazo de capas no soportadas) y `0223-onnx-redes` (incluye el
  puente `a_capas`); 293 casos de conformidad, 222 medidos en memoria, 137 ejemplos del manual, 30
  módulos y 490 firmas.
- Documentación: spec §62, manual §23 (ONNX), guía, LEEME, referencia regenerada y CHANGELOG.

## [1.44.0] — 2026-12-21


### Sprint 289 — Confianza: calibración, cobertura y explicabilidad (2026-12-21)

- Nuevo módulo `confianza`: `confianza_media`, `ece` (error de calibración esperado),
  `cobertura`, `precision_cobertura` e `importancias` (importancia por permutación para clasificación
  y regresión).
- Las métricas de calibración solo aceptan redes configurables de clasificación; la importancia usa
  un generador local determinista y no toca el azar global.
- Casos `0220-confianza-calibracion` y `0221-confianza-regresion`; 291 casos de conformidad, 220
  medidos en memoria, 136 ejemplos del manual, 30 módulos y 488 firmas.
- Documentación: spec §61, manual §23 (confianza), guía, LEEME, referencia regenerada y CHANGELOG.

## [1.43.0] — 2026-12-21


### Sprint 288 — Puente de migración de redes (2026-12-21)

- `redes.a_capas_simple`, `redes.a_capas_clase`, `redes.a_capas_profunda` y `redes.a_capas` exportan
  las cuatro familias de `redes` a un modelo `capas.secuencial` con los mismos pesos y activaciones.
  La red antigua no se modifica; el modelo nuevo se libera con `capas.liberar` y sus nodos con
  `autogradf`.
- El dropout configurable se conserva como capas de dropout y el modelo exportado queda en modo
  evaluación. El puente no transfiere pérdida, optimizador, lotes, parada temprana ni pesos de clase;
  la API antigua sigue intacta.
- Evaluación de la migración en `docs/guias/MIGRACION_REDES.md`: inventario, riesgos de compatibilidad
  y plan por etapas. Caso `0219-migrar-redes`, que compara las salidas de las cuatro familias antes y
  después de convertir; 289 casos de conformidad, 218 medidos en memoria, 135 ejemplos del manual,
  29 módulos y 483 firmas.
- Documentación: spec §60, manual §23 (migración), guía, LEEME, referencia regenerada y CHANGELOG.

## [1.42.0] — 2026-12-21


### Sprint 287 — Embedding, convolución, recurrentes y transformer (2026-12-21)

- `tensorf` y `autogradf` añaden `transpuesta_ultimos`, que intercambia los dos últimos ejes.
- `capas` añade `embedding(vocabulario, dimension, semilla)`, `convolucion2d(entradas, salidas, kh,
  kw, salto, relleno, semilla)` sobre NHWC, `rnn`, `lstm` y `gru` para secuencias `(lote, tiempo,
  entradas)`, `atencion(dimension, cabezas, semilla)` multi-cabeza completa, `transformer(dimension,
  cabezas, ocultas, semilla)` con residual y feed-forward, y `residual(objeto, x)`.
- El manejo de parámetros de `capas` pasa a un arreglo genérico: `parametros` y `descenso` funcionan
  para todas las capas nuevas; `liberar` libera sus estructuras sin soltar los nodos de autogradf.
- Casos `0213-capas-embedding`, `0214-capas-convolucion`, `0215-capas-recurrentes`,
  `0216-transpuesta-ultimos`, `0217-capas-atencion` y `0218-capas-transformer`; 288 casos de
  conformidad, 217 medidos en memoria, 134 ejemplos del manual, 29 módulos y 479 firmas.
- Documentación: spec §59, manual §23, guía, LEEME, referencia regenerada y CHANGELOG.

## [1.41.0] — 2026-12-21


### Sprint 286 — Operaciones de tensor (2026-12-21)

- `tensorf` añade `rebanar(t, eje, inicio, fin)`, `tomar(t, eje, indice)`, `concatenar(a, b, eje)`,
  `reunir(tabla, indices)` e `im2col(t, kh, kw, paso_h, paso_w, relleno_h, relleno_w)`. Todas
  devuelven tensores nuevos: rebanar conserva el eje, tomar lo elimina, concatenar promociona la
  precisión, reunir trabaja con índices enteros en rango (tabla 1D e índices de rango 0 incluidos) e
  im2col usa NHWC y produce `(N, out_h*out_w, kh*kw*C)`.
- `autogradf` añade las cinco operaciones con retropropagación: rebanar y tomar recolocan el
  gradiente, concatenar lo reparte, reunir lo acumula en la tabla (sin gradiente para los índices) e
  im2col lo suma en cada ventana sin tocar el relleno.
- Casos `0211-tensorf-formas` (formas, valores, ejes negativos, tabla 1D, stride, padding e
  inválidas) y `0212-autograd-formas` (gradientes ponderados, concatenación por dos ejes,
  índices repetidos, im2col con y sin padding y stride); 282 casos de conformidad, 211 medidos en
  memoria, 133 ejemplos del manual, 29 módulos y 469 firmas.
- Documentación: spec §58, manual §23, guía, LEEME, referencia regenerada y CHANGELOG.

## [1.40.0] — 2026-12-20


### Sprint 285 — Propiedad, extremos y precisión (2026-12-20)

- Propiedad de colecciones: asignar un `Vector` o un `Mapa` desde una llamada libera el búfer
  anterior; la autoasignación no se mueve ni se libera; los mapas vacían `cubetas` y los vectores de
  estructuras tienen su `_asignar`. Un vector o mapa temporal prestado con `&` (llamada a función,
  `Vector<T>.nuevo()`, `tensorf.forma()`) se materializa y se libera al final de la sentencia.
- `autogradf.maximo` y `autogradf.minimo` globales: nodo escalar de rango 0 y precisión 64, gradiente
  a la primera posición que alcanza el extremo.
- `capas.densa_precision` elige precisión 32 o 64 para pesos, sesgo y salida; al aplicar la densa se
  convierte la entrada a la precisión de sus pesos. `capas.densa` sigue en 64 bits.
- Casos `0207-vector-reasignacion`, `0208-temporal-vector-prestado`, `0209-autograd-extremos` y
  `0210-capas-precision`; 280 casos de conformidad, 209 medidos en memoria, 132 ejemplos del manual y
  29 módulos.
- Documentación: spec §57, manual §23, guía, LEEME (280 casos), referencia regenerada (459 firmas) y
  CHANGELOG.

## [1.39.0] — 2026-12-20


### Sprint 284 — Capas genéricas (2026-12-20)

- Nuevo módulo `capas`: `densa(entradas, salidas, semilla)` con pesos Xavier uniformes y sesgo en
  precisión 64, capas `relu`, `sigmoide`, `tanh` y `softmax`, `dropout(tasa, semilla)` con máscara
  local y modo entrenamiento/evaluación, y modelos `secuencial` con `agregar` y `adelante`.
- `parametros(objeto)` devuelve las hojas de `autogradf` de los parámetros (pesos y sesgo por cada
  densa; nada para activaciones y dropout). `descenso(objeto, tasa)` hace un paso de SGD tras
  `autogradf.atras` y devuelve cuántos parámetros actualizó. `modo` propaga entrenamiento/evaluación.
- Propiedad: `agregar` transfiere la capa al modelo; `liberar` libera las estructuras de capas y no
  los nodos de autogradf. Las capas y sus parámetros se crean antes de `marca`/`soltar_hasta`.
- Casos `0204-capas-secuencial` (MLP entrenado en XOR con SGD), `0205-capas-densa` (formas, fórmula,
  semilla y parámetros) y `0206-capas-dropout` (máscara reproducible, escala, gradiente, evaluación y
  modo del modelo); 276 casos de conformidad, 205 medidos en memoria.
- Documentación: spec §56, manual §23 (capas y modelos secuenciales), guía, LEEME (29 módulos) y
  referencia regenerada.

## [1.38.0] — 2026-12-20


### Sprint 283 — Autograd sobre tensores (2026-12-20)

- Nuevo módulo `autogradf`: hojas sobre `tensorf` (copia), `fijar`, `valor`/`gradiente` (copias),
  `valor_escalar`, `es_hoja`, `atras`, `marca`/`soltar_hasta` y `liberar`.
- Operaciones diferenciables: `suma`, `resta`, `multiplicacion`, `division`, `producto` (vectores 1D,
  lotes y broadcasting), `relu`, `sigmoide`, `tanh`, `softmax`, `transpuesta`, `escalar`,
  `sumar_escalar`, `suma_total`, `media`, `suma_eje`, `media_eje`, `maximo_eje`, `minimo_eje`,
  `reformar` y `a_precision`.
- `atras` siembra 1.0 en todos los elementos de la raíz (suma de las salidas; 1.0 si es un escalar),
  limpia los gradientes y los propaga reduciendo el broadcasting; los gradientes se guardan con la
  precisión del nodo. `maximo_eje`/`minimo_eje` van a la primera posición del extremo.
- Grafos por pasos con `marca`/`soltar_hasta`; `fijar` actualiza hojas y `liberar` suelta todo.
  `valor`/`gradiente` devuelven copias y los nodos poseen sus tensores.
- Casos `0199-autograd-basico`, `0200-autograd-activaciones`, `0201-autograd-producto`,
  `0202-autograd-gradiente-numerico` y `0203-autograd-entrenar`; 273 casos de conformidad, 202
  medidos en memoria.
- Documentación: spec §55, manual §23 (autograd sobre tensores), guía, LEEME (28 módulos) y
  referencia regenerada.

## [1.37.0] — 2026-12-20


### Sprint 282 — Tensores flotantes (2026-12-20)

- Nuevo módulo `tensorf`: tensor de coma flotante float32/float64 con rango dinámico (hasta 16),
  forma, total y datos en orden de fila mayor; `ceros`, `lleno`, `identidad` y `desde`; acceso por
  índice o plano, `leer`/`poner`, `reformar`, `transpuesta`, `a_precision` y `liberar`.
- Broadcasting elemento a elemento (`suma`, `resta`, `multiplicacion`, `division`); escalares y
  `sumar_escalar`; `producto` matricial con promoción de vectores 1D y broadcasting de lotes.
- Reducciones globales (`suma_total`, `media`, `minimo`, `maximo`, `varianza`, `desviacion`) y por
  eje (`suma_eje`, `media_eje`, `maximo_eje`, `minimo_eje`, con eje negativo y sin conservar el eje);
  activaciones `relu`, `sigmoide`, `tanh` y `softmax` estable sobre la última dimensión.
- Límites: rango 16, dimensiones positivas y total 100 000 000; los fallos devuelven 0 o 0.0. Cada
  operación devuelve un tensor nuevo; no hay vistas.
- El tensor de enteros (`tensor`) y el autograd escalar (`autograd`) se mantienen sin cambios.
- Casos `0196-tensorf-formas`, `0197-tensorf-broadcast` y `0198-tensorf-reducciones`; 268 casos de
  conformidad, 197 medidos en memoria.
- Documentación: spec §54, manual §23 (tensores flotantes), guía, LEEME (27 módulos) y referencia
  regenerada.

## [1.36.0] — 2026-12-20


### Sprint 281 — Datos, azar y métricas (2026-12-20)

- Módulo `aleatorio` (xorshift de 64 bits): `semilla`, `numero`, `decimal`, `normal` (suma de doce
  uniformes) y `barajar`/`barajar_enteros`/`barajar_textos`. `numero` y `decimal` esquivan los nombres
  reservados `entero` y `flotante`. La misma semilla reproduce la misma secuencia.
- Módulo `ml`: `partir`/`estratificar`, `validacion_cruzada` (clona la red en cada pliegue),
  `ajustar_minmax`/`ajustar_z`/`aplicar`/`aplicar_conjunto` (normalización con parámetros aprendidos),
  `faltante`/`es_faltante`/`imputar_medias`, `uno_caliente`/`clase_de`, `pesos_balanceados`, y las
  métricas `exactitud`, `matriz_confusion`, `sensibilidad`, `especificidad`, `precision`, `f1`,
  `exactitud_balanceada`, `auc`, `brier`, `mae`, `rmse` y `r2`; puente
  `conjunto_de_tabla`/`conjunto_clase_de_tabla` con `datos` (DuckDB).
- `csv.a_linea` y `csv.escribir`, con entrecomillado de separadores, comillas y saltos de línea.
- `redes`: accesos por fila (`conjunto_entradas`, `conjunto_salidas`, `conjunto_entrada`,
  `conjunto_salida`, `conjunto_clase_de`), `subconjunto`, `clasificar_fila`, `probabilidad_fila`,
  `prediccion_fila`, `tipo_perdida` y `clonar` (copia profunda; no copia el conjunto incluido).
- Semántica: un parámetro `&Vector<flotante>` conserva el tipo de sus elementos y `obtener` devuelve
  `flotante` dentro de la función; antes se veía como `entero` y truncaba los valores.
- `ejemplos/20-recomendador` pasa a la API configurable: reparto 70/15/15 estratificado, parada
  temprana con validación, modelo sin muestras y, en la prueba, exactitud, sensibilidad,
  especificidad, AUC y Brier por nivel y matriz de confusión; el paciente de ejemplo 1 pasa a nivel
  medio.
- Casos válidos `0191-aleatorio`, `0192-ml-particiones`, `0193-ml-preparacion`, `0194-ml-metricas` y
  `0195-ml-datos` (puente comprobado si DuckDB está disponible; escritura CSV).
- Documentación: spec §53, manual §23 (azar, particiones, normalización y métricas), guía, LEEME
  (26 módulos) y referencia regenerada.
- Herramientas: generar-referencia.py entiende literales de cadena adyacentes, necesario para los
  módulos troceados.
- **Batería: 194 casos medidos en memoria, 0 bytes.**

## [1.35.0] — 2026-12-20


### Sprint 280 — Redes configurables (2026-12-20)

- API nueva en `redes`: `clasificador`, `regresor`, `agregar_capa`, `salida`, `perdida`, `optimizador`,
  `lotes`, `regularizacion`, `parada`, `pesos_clase`, `capas`, `parametros`, `salidas`; conjuntos de datos
  aparte (`conjunto`, `conjunto_clase`, `conjunto_fila`, `conjunto_filas`, `liberar_conjunto`);
  `entrenar_conjunto`, `entrenar_validando`, `error_conjunto`, `exactitud`, `comprobar_gradiente`,
  `clasificar`, `valores`, `probabilidades`; `guardar_modelo` (sin muestras), `guardar_modelo_con_datos`,
  `cargar_modelo`, `conjunto_de_modelo` y `liberar_red`.
- Capas dinámicas sin los topes de 64/16 ni la limitación a dos capas ocultas del mismo ancho;
  activaciones lineal, sigmoide, tanh, relu y softmax; pérdidas entropía cruzada, binaria y error
  cuadrático; optimizadores SGD, momento, RMSProp y Adam; lotes, L2, dropout, parada temprana con
  validación, pesos por clase y semilla de verdad (barajado y dropout reproducibles). El modelo guarda
  pesos y configuración, no las muestras, con opción de guardar también el conjunto.
- `redes.nueva`, `nueva_clases` y `nueva_profunda` se conservan como estaban.
- Casos válidos `0185-red-configurable` (100 entradas, 5 capas, 20 clases), `0186-red-gradiente`,
  `0187-red-optimizadores`, `0188-red-datos-modelo`, `0189-red-regresion` y `0190-red-pesos-binaria`.
- Documentación: spec §52, manual §23, guía, referencia regenerada y LEEME.
- **Batería: 189 casos medidos en memoria, 0 bytes.**

## [1.34.0] — 2026-12-20


### Sprint 279 — Recomendador médico de juguete (2026-12-20)

- Nuevo ejemplo ejecutable `ejemplos/20-recomendador/`: lee `datos.csv` (120 filas sintéticas: edad,
  presión, glucosa, colesterol, IMC → nivel 0/1/2), normaliza, parte 3/4 entrenamiento y 1/4 prueba,
  entrena una red de dos capas ocultas con lotes y momento, evalúa con datos que no vio, guarda
  `modelo.red` y recomienda un nivel de seguimiento.
- Modos: prueba automática sin argumentos (con `esperado.txt`), `entrenar`, `ventana` (formulario con
  cinco campos) y `recomendar edad presion glucosa colesterol imc`.
- **Arreglo del generador**: asignar a una variable o campo de tipo `texto` una vista (un campo, un
  elemento o `*prestamo`) ahora **copia** el texto. Antes se adueñaba del búfer de la vista: el campo
  quedaba colgando y al reasignarlo o al repintar un `campo` de la interfaz se liberaba dos veces (lo
  destapó ASan con el formulario del ejemplo; el mismo patrón estaba en `controles`).
- **Arreglo del generador al construir**: solo se mueve lo que se pasa directo a un campo o parámetro
  con dueño. Antes se vaciaban todos los identificadores que aparecían en la construcción, aunque
  fueran prestados (`nuevo X(&variable)`) o usados en una concatenación (`ficha { campo: "a" + nombre }`),
  y la variable quedaba vacía y su búfer se fugaba.
- Casos válidos `0183-vista-texto-copia` y `0184-construccion-prestamo`.
- Documentación: `ejemplos/LEEME.md`, MANUAL §23 (un ejemplo completo), LEEME, guía y spec §51
  (nueva). `.gitignore` deja de ignorar `ejemplos/20-recomendador/datos.csv` (entrada).
- La suite de ejemplos ejecuta el nuevo programa (7 ejemplos con salida esperada).
- **Batería: 183 casos medidos en memoria, 0 bytes.**

## [1.33.0] — 2026-12-19


### Sprint 278 — TLS de servidor en `http` (2026-12-19)

- `http.escuchar_seguro(puerto, &certificado, &clave) -> entero` abre un servidor cuyas conexiones hablan
  TLS; `atender`, `responder`, `responder_con`, `cerrar` y la consulta valen igual. Devuelve `0` si no
  pudo abrir.
- OpenSSL en Unix (certificado y clave PEM; TLS 1.2 o superior) y SChannel en Windows (el certificado es
  un PFX y la clave su contraseña). El servidor no pide certificado al cliente. Windows enlaza ahora
  también `crypt32`.
- El runtime guarda el estado TLS por conexión (`nooki_ht_conexion.tls`), lo usa para recibir y responder
  y lo libera al cerrar cada conexión o el servidor; las peticiones recuerdan el TLS de su conexión.
- Prueba local en `herramientas/probar-tls.sh`: servidor TLS de Nooki atendiendo a un cliente Nooki por
  https (además de las pruebas de cliente existentes).
- Caso válido `0182-http-servidor-seguro` (certificado inexistente: `0`).
- Documentación: spec §25.2/§25.3/§43.1 y nueva §50; manual (tabla, párrafo y ejemplo); `docs/referencia`
  regenerada.
- **Batería: 181 casos medidos en memoria, 0 bytes.**

## [1.32.0] — 2026-12-19


### Sprint 277 — Gramáticas de editores y estructuras de C anidadas (2026-12-19)

- Las gramáticas de VS Code y JetBrains salen ahora del léxico: `generar-gramaticas.py` lee las palabras
  reservadas de `lexer.cpp`, las agrupa y falla si alguna queda sin clasificar. Aparecen las que faltaban
  (`constructor`, `destructor`, `propiedad`, `obtener`, `establecer`, `mutable`, `estatico`, `abstracta`,
  `sinosi`, `paso`, `bucle`, `como`, los 21 tipos y los 21 de enumeraciones con sus variantes) y
  desaparecen `modulo`, `defecto`, `lista` y `esperar`. `verificar-gramatica.py` comprueba que todas las
  reservadas del compilador se resaltan como palabra clave y que ninguna liberada lo hace.
- Un campo de una `externo estructura` puede ser otra `externo estructura` (además de escalares). El
  generador emite las estructuras de C en orden de dependencia, así que el orden de declaración no
  importa; una que se contiene a sí misma da `NOK6003`. `NOK3017` actualiza su texto.
- Caso válido `0181-externo-anidado`.
- Documentación: spec §44.1 y nueva §49; manual §19; guía (NOK3017); `docs/referencia` regenerada.
- **Batería: 180 casos medidos en memoria, 0 bytes.**

## [1.31.0] — 2026-12-19


### Sprint 276 — Reasignar una variable de clase (2026-12-19)

- `p = nuevo X { … }` (o `p = llamada()`) suelta el objeto que `p` tenía antes: antes se filtraba.
- `p = q`, con `q` otra variable de clase dueña, es un movimiento: se suelta el objeto viejo de `p`,
  se asigna el de `q` y `q` queda vacía (`NOK5001` si se usa como valor después). Antes `p = q` dejaba
  dos dueños del mismo objeto y doble liberación (use-after-free visto con ASan). `p = p` no hace nada.
- La asignación de clase se resuelve en el generador (soltar y mover); el verificador marca movida la
  variable origen.
- Caso válido `0180-clase-reasignar` e inválido `0060-clase-movida` (`NOK5001`).
- Documentación: spec nueva §48 y fila de §34.2 retirada; versión y LEEME.
- **Batería: 179 casos medidos en memoria, 0 bytes.**

## [1.30.0] — 2026-12-19


### Sprint 275 — Copiar una estructura conserva su tipo (2026-12-19)

- `variable b = a` (con `a` una estructura, un `externo estructura` o un campo suyo) recuerda el tipo:
  `b` se puede prestar y pasar por valor igual que `a`. Antes solo la construcción y el retorno de una
  llamada lo recordaban, y pasar `b` por valor daba `NOK4002` («otro tipo»).
- La verificación semántica usa `estructura_de` también para la copia; el generador ya emitía el tipo
  correcto, así que el cambio es solo del verificador.
- Caso válido `0179-copia-estructura` (copia de estructura, de `externo estructura`, préstamo y paso por
  valor; con una modificación posterior de la copia).
- Documentación: spec nueva §47; versión y LEEME.
- **Batería: 178 casos medidos en memoria, 0 bytes.**

## [1.29.0] — 2026-12-19


### Sprint 274 — Identificadores que son palabras clave de C (2026-12-19)

- `union` deja de estar reservada: es un identificador normal en cualquier posición (campo, variable,
  parámetro, variante, método, ligadura, parámetro de lambda o variable de bucle).
- El C generado prefija con `nooki_id_` las variables, parámetros, campos y variantes cuyo nombre es
  palabra clave de C (`union` → `nooki_id_union`); antes `variable int` o `variable union` rompían el C
  con `NOK6002`. Las funciones y los tipos ya llevaban prefijo, y las `externo estructura` cuyo nombre sea
  palabra clave de C también se prefijan (`struct nooki_id_union`).
- La tabla virtual de clases y rasgos y el despacho por tabla de rasgo usan el mismo escape.
- **73** palabras reservadas (52 palabras clave y 21 tipos). La especificación §2.3, §34.2 y una §46
  nueva; §45 se anota como superada en lo de `union`.
- Manual (§26), guías y `docs/referencia` regenerada.
- Casos válidos `0177-union-libre` y `0178-c-palabras-clave`.
- **Batería: 177 casos medidos en memoria, 0 bytes.**

## [1.28.0] — 2026-12-19


### Sprint 273 — Palabras reservadas que se liberan (2026-12-19)

- Dejan de reservarse once palabras que no tenían sintaxis: `modulo`, `donde`, `es`, `intentar`,
  `atrapar`, `finalmente`, `lanzar`, `asincrono`, `esperar`, `macro` y `mixin`. Ahora valen como nombres de
  variables, parámetros, funciones, tipos y campos.
- `union` sigue reservada: es palabra clave de C y el generador emite los nombres de variables y campos
  tal cual (el mismo agujero, sin reservarla, afecta a `int`, `long`, `for`… y queda anotado en §34.2).
- Siguen reservadas, sin sintaxis, `abstracta`, `Este` y `flotante32` (de la especificación).
- **74** palabras reservadas (53 palabras clave y 21 tipos; antes 85). La especificación §2.3 actualiza la
  lista y el total; §3, §4.4, §7.2, §11 y §34.2 se ajustan a que esas formas no forman parte de la
  implementación; nueva §45.
- Manual (§26 y las trampas de las palabras reservadas), guías, `docs/referencia` regenerada y una fila
  nueva en §34.2 para los identificadores que son palabras clave de C.
- Caso válido `0176-palabras-libres` (las once palabras como nombres) e inválido `0059-palabra-reservada`
  (`variable a = mientras` → `NOK2002`).
- **Batería: 175 casos medidos en memoria, 0 bytes.**

## [1.27.0] — 2026-12-19


### Sprint 272 — Estructuras de C en `externo` y biblioteca (2026-12-19)

- `externo estructura N { campos }`: declara la forma de un `struct` de C. Conserva el nombre de C
  (`struct N`) y los campos van en el mismo orden. Solo admite escalares (`entero`, `flotante`,
  `booleano`, `caracter`); otro tipo es el nuevo `NOK3017`.
- La estructura es un tipo de Nooki normal: construcción `N { campo: valor }`, copia por valor, préstamo
  `&N` (`const struct N*`), y sus campos se leen y escriben. Su opcional también se genera.
- `externo "lib" funcion ...`: el texto tras `externo` elige la biblioteca del enlazador (`-llib`); `"C"`
  o nada es la de C. El nombre solo admite letras, cifras, `_`, `-`, `+` y `.` (otro es `NOK2002`); las
  bibliotecas se enlazan una vez cada una. Con `--emitir-c` hay que añadir `-llib` a mano.
- El generador resuelve una `externo estructura` como `struct N` en firmas, campos, vectores y opcionales.
- Caso de conformidad `0175-externo-c` (con `-lm` y `sqrt`) y los inválidos `0057-externo-campo`
  (`NOK3017`) y `0058-externo-biblioteca` (`NOK2002`).
- El arnés de conformidad ejecuta los programas con la entrada estándar cerrada (`NUL`/`/dev/null`):
  `0024-entrada` ya no se cuelga cuando la terminal deja abierta la entrada.
- Documentación: spec §18.37, §34.2 y nueva §44; manual (§19); guía con `NOK3017`; referencia regenerada.
- **Batería: 174 casos medidos en memoria, 0 bytes.**

## [1.26.0] — 2026-12-19


### Sprint 271 — TLS en `http` (2026-12-19)

- `http.pedir` y `http.traer` aceptan `https://host[:puerto]/ruta` (puerto 443 por defecto) y validan el
  certificado del servidor y el nombre del host; si no cuadra, `Fallo`.
- Nuevo `http.conectar_seguro(host, puerto)`: sesión de cliente con TLS (`pedir_en`/`cerrar_sesion` igual).
- TLS con la librería del sistema: OpenSSL en Unix y SChannel en Windows (validación automática contra el
  almacén). TLS 1.2 o superior. En Unix, `SSL_CERT_FILE`/`SSL_CERT_DIR` deciden los certificados de confianza.
- El enlace de los programas que usan `http` añade `-lssl -lcrypto` (Unix) o `-lsecur32` (Windows); el C de
  `--emitir-c` necesita esas mismas bibliotecas. El servidor HTTP sigue sin TLS (loopback y HTTP).
- Corregido el lector de respuestas `chunked` de las sesiones: se comía el CRLF final de `0\r\n\r\n`
  (se colgaba con servidores que dejan la conexión abierta, p. ej. HTTPS de example.com) y saltaba varios
  saltos de línea seguidos, lo que podía comerse bytes del cuerpo.
- Nueva prueba `tls` en ctest (Unix con `openssl`): levanta un `openssl s_server` local y comprueba
  certificado confiable, no confiable, host distinto y sesión segura. La CI instala `libssl-dev`.
- Caso de conformidad `0174-http-seguro` (https a un puerto que no escucha y `conectar_seguro`).
- Documentación: spec §25.2, §25.3, §35.2, §34.2 y nueva §43; manual; `docs/referencia` regenerada.
- **Batería: 173 casos medidos en memoria, 0 bytes.**

## [1.25.0] — 2026-12-18


### Sprint 270 — Nombres de módulo para tipos y enumeraciones (2026-12-18)

- Los tipos y las enumeraciones de un módulo se nombran con el módulo: `modulo.tipo` (y con el alias de
  `importar modulo como alias`). Vale en anotaciones, construcciones (`modulo.tipo { ... }`), `nuevo
  modulo.clase` (con campos o con constructor), variantes (`modulo.color.rojo`) y patrones (`caso
  modulo.color.rojo`).
- Dentro de un módulo, un nombre sin calificar prefiere el tipo del propio módulo (antes podía resolver al
  de otro módulo cargado antes). Sin calificar y fuera de su módulo vale si un solo módulo lo define.
- Nuevo `NOK3016`: un tipo sin calificar que definen varios módulos pide calificarlo. Un tipo privado de
  otro módulo es `NOK3009` (antes se colaba).
- El nombre C de una enumeración de módulo lleva el módulo (`nooki_modulo_color`,
  `NOOKI_MODULO_COLOR_ROJO`): dos módulos pueden tener enumeraciones homónimas, también con las mismas
  variantes.
- El generador resuelve los nombres relativos al módulo en funciones, métodos, campos, enumeraciones y
  prototipos; y el verificador también (incluida la exhaustividad de `coincide` con patrones calificados).
- El arnés de conformidad compila los casos inválidos que tienen `biblioteca/` por el conductor (antes solo
  leía `principal.oki`, así que no cargaba sus módulos).
- Corregido el cotejo de tipos de un préstamo: `&figuras.punto` y `&punto` son el mismo tipo.
- Casos `0172-modulo-tipos`, `0173-modulo-alias-tipos` (válidos) y `0055-tipo-ambiguo`,
  `0056-tipo-privado` (inválidos).
- **Batería: 172 casos medidos en memoria, 0 bytes.**

## [1.24.0] — 2026-12-18


### Sprint 269 — La duración del préstamo guardado en una variable (2026-12-18)

- El préstamo guardado en una variable (`variable d: &Clase = &p`) **vive lo que su ámbito**: el registro se
  guarda en el ámbito de la variable, así que al cerrarse su dueño queda libre. Antes se quedaba para el
  resto de la función y hasta bloqueaba a una variable con el mismo nombre en otra función.
- El préstamo se puede **pasar a otra variable** (`variable e = d`): `e` pasa a guardarlo y `d` queda movida.
  Antes esto generaba C que liberaba `e` y `p` (doble `free`).
- Una variable que guarda un préstamo **no se reasigna**: `d = &q` era C inválido y `d = nuevo X` se aceptaba
  en silencio. Ahora es `NOK5009` (`PRESTAMO_REASIGNADO`).
- Devolver el préstamo guardado en una variable local es `NOK5006`; prestarlo otra vez (`&d`) es `NOK4008`.
- **Mensaje corregido**: `NOK4008` decía «solo se puede prestar una variable que sea una «Caja»» desde que
  los préstamos se generalizaron en la 1.20.0; ahora dice «no se puede prestar eso: solo una variable que no
  sea ya un préstamo».
- Casos `0170-prestamo-bloque`, `0171-prestamo-movido` (válidos) y `0051`–`0054` (inválidos).
- Documentación: spec §18.29, §18.30, tabla de códigos de §18.5, §34.2 (la fila de la duración desaparece) y
  guías; LEEME con los recuentos al día (19 suites, 235 casos de conformidad, 50 diagnósticos, 47 con caso);
  DECISIONES A-12.
- Al hacer el caso salió un **hueco previo** que queda anotado en §34.2: reasignar una variable de clase dueña
  de un objeto (`p = nuevo X`) no libera el objeto anterior; el caso usa el movimiento limpio (`variable q = p`).
- **Batería: 170 casos medidos en memoria, 0 bytes.**

## [1.23.0] — 2026-12-18


### Sprint 268 — Resaltado semántico en el LSP (2026-12-18)

- `textDocument/semanticTokens/full` devuelve los tokens semánticos del documento y `initialize` anuncia
  `semanticTokensProvider` con su leyenda (14 tipos y 4 modificadores estándar).
- Declaraciones: funciones, métodos, clases, estructuras, enumeraciones, variantes, rasgos, alias de tipo,
  campos, propiedades, parámetros, variables, constantes, parámetros de tipo y módulos importados, con
  `declaration`/`definition` y `readonly`/`static` donde toca.
- Usos: por el nombre declarado; tras `.`/`?.` van como miembro (campo, propiedad, método o variante) y, si
  no es del documento, como función de un módulo; el campo de una construcción es una propiedad.
- Prueba en `prueba_lsp`: un documento con clase, campo, método, variable y construcción comprueba los diez
  tokens (posición, largo, tipo y modificadores).
- **Batería: 168 casos medidos en memoria, 0 bytes.**

## [1.22.0] — 2026-12-18


### Sprint 267 — `--emitir-c` con IA, ventana e hilos (2026-12-18)

- El C emitido se basta solo también para programas que usan `tensor`, `tabla`, `autograd`, `redes`,
  `ventana`, `controles` o `hilos` (la 1.21.0 solo añadía las capas de IA y de interfaz, y aún chocaban sus
  tipos).
- **Declaraciones y capas cuadradas**: seis funciones de IA y `ventana_evento`/`ventana_repintar` declaraban
  `entero` y devolvían `int`; ahora devuelven `long long`.
- La capa de IA usa el `nooki_vector_flotante` del preludio (su unidad de compilación incluye la cabecera del
  preludio) en vez de una «vista» propia; un préstamo `&T` en una `externo` viaja como `const T*`.
- Los nombres internos de hilos llevan prefijo (`nooki_hilo_trabajo`, `nooki_hilo_trampolin`,
  `nooki_hilo_canal`): una función del programa llamada `trabajo` chocaba con el tipo.
- **Batería: 168 casos medidos en memoria, 0 bytes** (15 más que en la 1.21.0: IA, ventana, controles e
  hilos; los 12 que no se miden son listas de lexemas, no programas).

## [1.21.0] — 2026-12-17


### Sprint 266 — PNG en `imagenes` (2026-12-17)

`imagenes.cargar` reconoce un **PNG** además del BMP, sin depender de zlib:

- Descompresor DEFLATE propio (bloques sin comprimir, fijos y dinámicos).
- Los cinco filtros de PNG (ninguno, Sub, Up, Average, Paeth).
- Tipos de color 0 (gris), 2 (RGB), 3 (paleta), 4 (gris con alfa) y 6 (RGBA); profundidades 1, 2, 4, 8 y 16
  según el tipo.
- El canal alfa se descarta (0xRRGGBB, como en BMP). PNG entrelazado (Adam7) devuelve 0.
- El BMP se carga ahora desde memoria con el mismo reparto por firma (mismo resultado que antes).
- **Fallo corregido en `--emitir-c`**: no añadía las capas de IA ni de interfaz, así que el C emitido de un
  programa que usaba `imagenes`, `ventana`, `tensor`, `tabla`, `autograd` o `redes` no enlazaba. Ahora van
  todas las capas que el programa necesita.
- `herramientas/verificar-memoria.sh` enlaza con `-lX11 -lpthread` para poder medir programas de interfaz e
  imágenes en Linux.
- Lo que queda de ese fallo, anotado en la especificación (§34.2): las capas de IA y de ventana usan tipos
  «vista» propios que no coinciden con los prototipos de sus módulos; su C emitido sigue sin compilar (el
  camino normal enlaza porque van en unidades de compilación distintas).

Prueba: `prueba_imagenes` incrusta un PNG de 4x4 con los filtros 2, 3, 1 y 4 y comprueba sus píxeles,
además del BMP que ya probaba. El caso de `imagenes.cargar` no lee ningún archivo por ruta, así que la prueba
va en la unidad de imágenes y no en `pruebas/conformidad` (el arnés no puede llevar un PNG como dato).

**Batería: 153 casos medidos en memoria, 0 bytes** (7 más que en la 1.20.0: los de IA e interfaz, que
antes no enlazaban desde el C emitido).

## [1.20.0] — 2026-12-17


### Sprint 264 — Métodos de tipos genéricos (2026-12-17)

- Los métodos de `estructura par<T>` (o `clase`) se instancian por cada combinación: `par<entero>` tiene su
  `doble` con `T` → `entero` en parámetros, retorno y cuerpo; `par<texto>` el suyo.
- El verificador mete los parámetros de tipo del tipo en el ámbito de sus métodos (antes `T` no se
  conocía ni en `variable x: T` ni en un parámetro `T`).
- El tipo de la llamada a un método de una instancia se resuelve con su retorno ya sustituido.
- Los métodos de una instancia se emiten con el nombre de la instancia (`nooki_parentero_doble`) y llevan
  prototipo, para llamarlos desde funciones y desde otros métodos.
- **Fallo latente corregido**: al emitir un método no se fijaba su tipo de retorno (se quedaba el de la
  función anterior); se notaba al devolver texto con temporales que liberar. Ahora `emitir_metodo` y el de
  instancias lo fijan y lo restauran.
- Caso `0168-generico-metodos`, limpio en memoria.

### Sprint 265 — Préstamos de cualquier variable (2026-12-17)

- Se prestan variables de **cualquier tipo** (`&x`, `&mutable x` de un `entero`, `flotante`, `booleano`,
  `texto`...), no solo `Caja`, colecciones y textos. Antes daba `NOK4008`.
- `*x` tiene el tipo de lo apuntado: el verificador lo registra al declarar el parámetro.
- Se escribe a través de un `&mutable` con `*x = ...`; escribir a través de un `&` inmutable es `NOK4009`
  también con la sintaxis sin `*` (`d = ...`), que antes se colaba.
- Un préstamo tiene que ser del **mismo tipo** de lo prestado (`NOK4002`), y un `&` no vale donde se espera
  `&mutable`. Se exceptúan los rasgos (`&Rasgo`) y las clases.
- Casos `0169-prestamo-mutable` y `0050-escribir-por-prestamo`; el inválido `0033` pasa a esperar `NOK4002`
  (su premisa, prestar un entero, ya es legal).

**Batería: 146 casos medidos en memoria, 0 bytes.**

## [1.19.0] — 2026-12-17


### Sprint 263 — Propiedades con `obtener` y `establecer` (2026-12-17)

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

- La forma del diseño de la v0.1: dentro de las llaves van `obtener { ... }` y `establecer(valor) { ... }`.
  El cuerpo directo (`propiedad p: T { ... }`) sigue siendo el getter.
- El `establecer` recibe el valor; el tipo se puede escribir o dejar (es el de la propiedad).
- Asignar a una propiedad (`p.activo = verdadero`) llama al `establecer`; a una propiedad sin `establecer`
  le corresponde el error nuevo **`NOK3015`** («la propiedad «x» no tiene «establecer»»).
- Se admite en clases y estructuras (probadas ambas).
- Las palabras `obtener` y `establecer` salen de las reservadas sin implementar.
- Casos `0167-propiedades` y `0049-propiedad-sin-establecer`, limpios en memoria.

**Batería: 144 casos medidos en memoria, 0 bytes.**

## [1.18.0] — 2026-12-17


### Sprint 262 — HTTP para servidores de verdad: trozos, sesión y caducidad (2026-12-17)

- **`Transfer-Encoding: chunked`**: el cliente de `http` junta los trozos antes de entregar el cuerpo.
- **Sesión de cliente**: `http.conectar(host, puerto)`, `http.pedir_en(sesion, metodo, ruta, cuerpo,
  cabeceras)` y `http.cerrar_sesion(sesion)` reutilizan la conexión entre peticiones; si el servidor la
  cierra, la siguiente petición la vuelve a abrir (un reintento).
- **Caducidad y cupo del servidor**: las conexiones con más de 30 s sin uso se cierran; con el cupo lleno se
  cierra la inactiva más antigua para hacer sitio.
- Casos `0165-http-chunked` y `0166-http-sesion`, limpios en memoria.

**Batería: 143 casos medidos en memoria, 0 bytes.**

## [1.17.0] — 2026-12-17


### Sprint 261 — La especificación al día (2026-12-17)

Release de documentación: el compilador no cambia. La especificación ya no declara como pendientes cosas
que el compilador hace desde hace versiones, y la referencia se regenera de las fuentes.

- Quitadas de «reservadas no implementadas»: `constructor`, `destructor`, `bucle`, `paso` y `sinosi`.
- Quitadas de «limitaciones conocidas»: devolver una clase por valor, los opcionales de clase e
  `importar x como y`; la de prestar una expresión se reescribe con la regla que sigue en pie (`&(a + b)`
  hay que guardarla en una variable).
- §18: el despacho por rasgo (`&Rasgo`) y mover un campo a una colección ya no figuran como pendientes.
- §18.37: las funciones `externo` que devuelven `texto` sí se declaran; queda pendiente lo de las
  estructuras de C y elegir biblioteca.
- §18.59: ir a la definición y el formato ya están; pendiente el resaltado semántico.
- §19: `importar x como y` está soportado (v1.12).
- **§34 nueva**: «Lo que sigue sin implementarse», con la lista al día (propiedades, métodos genéricos,
  `&mutable` no textual, `chunked`/TLS, PNG, etc.).
- Manual: los caracteres con comilla simple (`'a'`), las estructuras con una colección o una caja dentro y
  los 48 diagnósticos (antes 46).
- `docs/referencia` regenerada: `bucle`, `paso` y `sinosi` en control de flujo; `NOK3014` en la tabla de
  diagnósticos; `json.quitar`, `http.cabecera`, `http.responder_con` y `textos.de_url` en las firmas
  (24 módulos, 289 firmas).

**Sin cambios en el compilador: la batería sigue con 141 casos medidos en memoria, 0 bytes.**

## [1.16.0] — 2026-12-17


### Sprint 260 — Ejemplo 19-sitio y `textos.de_url` (2026-12-17)

Un servidor con páginas HTML escritas a mano, sin plantillas: `GET /` (lista de tareas con formulario),
`POST /nueva` (añade y redirige con 303), `GET /tareas` (JSON) y `GET /estilo.css`. El texto del campo se
decodifica y se escapa antes de meterlo en la página.

- **`textos.de_url(&texto)`**: decodifica el valor de un formulario o una URL (`+` es espacio, `%XX` un byte;
  en UTF-8 se juntan los bytes que siguen al primero). Caso `0162-textos-url`.
- El ejemplo usa `http.responder_con` y `textos.de_url`; una prueba de extremo a extremo sin argumentos.
- **Dos fallos destapados al escribir el ejemplo**, con su caso:
  - Los cierres se recordaban por nombre para todo el programa: una local homónima (en otra función o en un
    módulo) se tomaba por un cierre y «asignar o copiar el cierre» fallaba. Ahora los cierres son de la
    función que los declara. Caso `0163-cierre-homonimo`.
  - Asignar a un parámetro `&mutable texto` generaba C inválido (`x = texto` con `x` puntero): el
    verificador lo aceptaba. Ahora se cambia el texto apuntado. Caso `0164-mutable-texto`.

**Batería: 141 casos medidos en memoria, 0 bytes.**

## [1.15.0] — 2026-12-17


### Sprint 259 — HTTP: cabeceras por cabecera y keep-alive (2026-12-17)

- **`http.cabecera(&cabeceras, &nombre)`**: el valor de una cabecera, sin distinguir mayúsculas; vacío si no
  está. Sirve para lo que devuelve `http.cabeceras` (cliente y servidor).
- **`http.responder_con(peticion, estado, &cuerpo, &cabeceras)`**: contesta con cabeceras propias, por
  ejemplo `Content-Type: text/html; charset=utf-8`. (`responder` sigue mandando `text/plain`.)
- **Keep-alive en el servidor**: si el cliente pide `Connection: keep-alive` (o es HTTP/1.1 sin `Connection:
  close`), la conexión sigue abierta y `http.atender` devuelve la siguiente petición que venga por ella. Se
  atienden hasta 24 conexiones abiertas; lo que llegue de más se guarda en un búfer. `http.cerrar` las cierra.
- El cliente HTTP sigue pidiendo una petición por conexión (`Connection: close`).
- Casos `0160-http-cabeceras` y `0161-http-keep-alive`, limpios en memoria.

**Batería: 138 casos medidos en memoria, 0 bytes.**

## [1.14.0] — 2026-12-17


### Sprint 258 — Ejemplo 18-gastos y `json.quitar` (2026-12-17)

Un CLI completo con persistencia JSON: `agregar`, `listar`, `total`, `borrar` y `limpiar` sobre
`gastos.json`. Sin argumentos hace una prueba de extremo a extremo determinista.

- **`json.quitar(doc, ruta, indice)`**: quita el elemento (o el miembro) en esa posición de una lista o un
  objeto y suelta el nodo. Añadido al runtime (`nooki_js_quitar`) y al módulo.
- Caso `0159-json-quitar` y ejemplo `ejemplos/18-gastos`.

**Batería: 136 casos medidos en memoria, 0 bytes.**

## [1.13.0] — 2026-12-16


### Sprint 257 — Constructores con parámetros, constantes de módulo y el diagnóstico del opcional (2026-12-16)

```nooki
clase animal {
    publico nombre: texto
    publico edad: entero

    constructor(nombre: texto, edad: entero) {
        este.nombre = nombre
        este.edad = edad
    }
}

clase perro hereda animal {
    publico raza: texto

    constructor(nombre: texto, edad: entero, raza: texto) {
        super(nombre, edad)
        este.raza = raza
    }
}

variable p = nuevo perro("Rex", 3, "labrador")
```

- **`constructor(parámetros)`** y **`nuevo Clase(args)`**: la construcción llama al constructor con los
  argumentos. El `nuevo Clase { campos }` de antes sigue valiendo si el constructor no lleva parámetros.
- **`super(args)`** dentro del constructor llama al constructor de la base. Un constructor o destructor ya no
  se toman por sobrescrituras de los de la base, ni entran en la tabla virtual.
- Los métodos de una clase con base reciben ahora el objeto con su tipo; `super.metodo(...)` castea a la base
  (GCC rechazaba el paso de `nooki_perro*` a `nooki_animal*`).
- **Constantes de módulo**: una `publico constante` de un módulo viaja al programa y se ve sin calificar; las
  privadas no.
- **Acceso a un opcional**: `p.x` con `p: T?` es ahora el error semántico **`NOK3014`** («no se puede leer
  «x» de un opcional: use «?.»»), y `p.metodo()` igual. Antes el verificador lo aceptaba y el error salía del
  compilador de C.

Casos `0157-constructor-parametros`, `0158-constante-modulo` y `0048-opcional-campo`, **limpios en memoria**.

**Batería: 135 casos medidos en memoria, 0 bytes.**

## [1.12.0] — 2026-12-16


### Sprint 256 — Constructor y destructor (2026-12-16)

```nooki
clase contador {
    publico valor: entero
    publico nombre: texto

    constructor() {
        este.valor = 0
        este.nombre = "inicio" + ""
    }

    destructor() {
        imprimir("adios " + este.nombre)
    }
}

variable c = nuevo contador { valor: 5, nombre: "x" + "" }   // el constructor fija 0 y "inicio"
```

- El **constructor** corre en `nuevo Clase { ... }` después de rellenar los campos, y su
  `_nuevo` lo llama con el objeto recién creado.
- El **destructor** corre al liberar el objeto, con los campos todavía vivos.
- Se buscan en la jerarquía (el más derivado que los defina).
- Solo sin parámetros: un constructor con parámetros se rechaza (`NOK6003`).
- El cuerpo de ambos usa `este.campo`, como cualquier método.

Caso `0156-constructor`, **limpio en memoria**.

### Sprint 255 — `importar modulo como alias` y los nombres sin calificar (2026-12-16)

- **`importar textos como t`**: el alias designa al módulo. `t.de_entero(5)` llama a `nooki_textos_de_entero`.
  Se resuelve en el verificador y en el generador (llamada, tipo de retorno y movimientos).
- **`importar textos.{de_entero}`** ya funciona: el nombre sin calificar se liga a su módulo (antes el
  generador emitía `nooki_de_entero` y no enlazaba). Con dos módulos que tengan la misma función, cada uno va
  al suyo: `textos.de_entero` devuelve texto y `json.de_entero` un nodo.

```nooki
importar textos como t
importar textos.{de_entero}
usar json

imprimir(t.de_entero(5))    // 5
imprimir(de_entero(6))      // 6
variable nodo = json.de_entero(7)
```

Caso `0155-importar`, **limpio en memoria**. **Batería: 132 casos, 0 bytes.**

### Lo que queda del objetivo

- ✅ `http` (1.8.0)
- ✅ ejemplo completo 17-servidor (1.9.0)
- ✅ vista por valor (1.10.0), opcional de clase (1.11.0), `importar` (1.12.0)
- ⬜ **constructor / destructor** — el último hueco del lenguaje

## [1.11.0] — 2026-12-16


### Sprint 254 — El opcional de una clase ya se genera (2026-12-16)

Un `punto?` guarda un puntero y el opcional se libera al salir de su ámbito. Faltaba emitir el tipo y resolver el
acceso:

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

variable p = buscar(verdadero)
imprimir(p != nulo)      // hay
imprimir(p?.x ?? 0)      // 3: el acceso usa `->` sobre el puntero
```

- El tipo `nooki_opcional_<clase>` guarda `{ hay; nooki_<clase>* valor; }`.
- Su `_soltar` llama al `_soltar` de la clase (o al virtual, si tiene tabla).
- `p?.campo` usa `->`; las variables y parámetros de tipo `punto?` se liberan.
- El acceso plano `p.x` sobre un opcional sigue sin ser válido: se usa `p?.x`.

Caso `0154-opcional-clase`, **limpio en memoria**.

**Batería: 131 casos, 0 bytes.**

## [1.10.0] — 2026-12-16


### Sprint 253 — Una vista no es dueña: se copia al pasar por valor (2026-12-16)

Escribiendo la aplicación del ejemplo 17 apareció un fallo de familia: un valor con dueño que venía de una
**vista** (un campo, un elemento o `*prestamo`) se guardaba con el mismo búfer que su dueño, y los dos lo
liberaban. Con la estructura por valor revienta el montículo (`0xC0000374`):

```nooki
funcion crear(nombre: &texto) -> ficha {
    variable f = ficha { nombre: *nombre, edad: 30 }   // compartía el búfer de quien presta
    retornar f
}
```

Tres sitios, un mismo criterio: si un valor con dueño llega de una vista y se guarda o se pasa por valor, se
**copia** (`_copiar`). El mismo criterio que ya existía para `variable x = *prestamo` de texto.

| Sitio | Antes | Ahora |
|---|---|---|
| campo de una construcción (`ficha { nombre: *prestamo }`) | mismo búfer | copia |
| declaración (`variable x = a.nombre`) | mismo búfer | copia |
| argumento por valor (`medir(*r)`) | mismo búfer | copia |

Caso `0153-vistas`, **limpio en memoria**.

### Los cuatro huecos del lenguaje, probados (2026-12-16)

| Hueco | Estado |
|---|---|
| devolver clase por valor | una clase es **referencia** (se crea con `nuevo` y se devuelve el puntero: funciona). Devolver una **estructura** por valor funciona; el fallo era la vista, ya corregido |
| opcional de clase | **verifica** pero el generador no emite `nooki_opcional_<clase>` ni resuelve `p.x` como `p.valor.x` |
| `constructor` / `destructor` | las palabras son reservadas, pero el analizador no las acepta (`NOK2002`) |
| `importar … como` | `NOK2004`; `importar modulo.{a, b}` se analiza pero genera `nooki_a` sin el módulo |

Quedan para los sprints siguientes. **Batería: 130 casos, 0 bytes.**

## [1.9.0] — 2026-12-16


### Sprint 252 — Ejemplo: servidor de tareas con HTTP, JSON y persistencia (2026-12-16)

`ejemplos/17-servidor` es una aplicación completa: una API de tareas en un solo programa.

- `GET /tareas` — la lista en JSON, guardada en `ejemplos/17-servidor/tareas.json`.
- `POST /tareas` con `{"descripcion": "..."}` — añade una tarea y la persiste.
- `GET /salud` — `{"ok": true}`.
- `nooki ejecutar ejemplos/17-servidor/principal.oki servir 8080` la levanta de verdad.
  Sin argumentos hace una prueba de extremo a extremo: servidor en un hilo, un POST y un GET.

Es la primera que usa a la vez `http`, `hilos`, `json`, `archivo`, `argumentos` y `textos`. Tiene
`esperado.txt` (la prueba de `prueba_ejemplos`) y sale **limpia en la batería de memoria**.

### Sprint 251 — Los huecos que destapó la aplicación (2026-12-16)

Escribir 17-servidor topó con tres fallos que ninguna prueba anterior había tocado:

1. **Los módulos compartían los nombres de función.** `textos.de_entero` y `json.de_entero` convivían mal: el
   verificador y el generador buscaban primero en un mapa plano por nombre, y una llamada sin calificar dentro
   de un módulo podía ir a la función del otro. Ahora se busca primero en el módulo donde se está y después en
   el mapa general (en el verificador y en el generador).
2. **Una constante de nivel superior se vaciaba.** `variable ruta = RUTA` generaba `RUTA.datos = NULL`: el
   generador lo trataba como el movimiento de una variable local. Las constantes no son variables: no se vacían
   ni reciben propiedad.
3. **Las enumeraciones con texto no se movían al pasar por valor.** `mostrar(alta)` liberaba el texto dos
   veces: el callee soltaba su parámetro y el llamante su variable. El proceso terminaba con el montículo
   corrupto (`0xC0000374`). Ahora el origen se vacía (`etiqueta = -1`) y su liberable se olvida.

**Batería: 129 casos, 0 bytes** (más el ejemplo 17). 19 suites en los cuatro presets.

## [1.8.0] — 2026-12-16


### Sprint 250 — Módulo `http`: cliente y servidor (2026-12-16)

Sobre `red` (sockets TCP) y `hilos`, el módulo `http` sirve y consume HTTP/1.1 con
`Content-Length`.

```nooki
usar http
usar hilos
usar textos

funcion atender_uno(servidor: entero) -> vacio {
    variable peticion = http.atender(servidor)
    si (peticion != 0) {
        variable ruta = http.ruta(peticion)
        variable respuesta = "ruta=" + ruta + " fin" + ""
        http.responder(peticion, 200, &respuesta)
        http.liberar(peticion)
    }
}

funcion principal() -> entero {
    variable servidor = http.escuchar(0)
    variable puerto = http.puerto(servidor)
    variable h = hilos.crear_con(funcion(n: entero) -> vacio => atender_uno(n), servidor)

    variable url = "http://127.0.0.1:" + textos.de_entero(puerto) + "/saludo"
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
    hilos.unir(h)
    http.cerrar(servidor)
    retornar 0
}
```

| Cliente | Qué hace |
|---|---|
| `traer(&url)` | una petición GET; devuelve `respuesta_http` |
| `pedir(&metodo, &url, &cuerpo, &cabeceras)` | cualquier método, con cuerpo y cabeceras |
| `Respuesta(estado, cuerpo, cabeceras)` / `Fallo(motivo)` | las variantes de `respuesta_http` |

| Servidor | Qué hace |
|---|---|
| `escuchar(puerto)` | abre el servidor en loopback; `0` pide un puerto libre |
| `puerto(servidor)` | el puerto asignado |
| `atender(servidor)` | espera una petición y la devuelve (identificador) |
| `metodo(peticion)`, `ruta(peticion)`, `cuerpo(peticion)`, `cabeceras(peticion)` | consulta |
| `responder(peticion, estado, &texto)` | contesta y cierra la conexión |
| `liberar(peticion)`, `cerrar(servidor)` | sueltan memoria |

Caso `0152-http`: servidor en un hilo y cliente en el principal; un GET y un POST con cuerpo. **Batería: 129 casos, 0 bytes.**

### Lo que `http` no hace

- **Solo `http://`**, sin TLS.
- **Sin cabeceras de respuesta configurables**: `responder` manda `text/plain; charset=utf-8`.
- **Sin `Transfer-Encoding: chunked`** ni respuestas parciales.
- **Una petición por conexión**: la conexión se cierra tras cada respuesta.

### Sprint 249 — Las variantes de varios campos se pisaban (2026-12-16)

Preparando `respuesta_http` (tres campos en una variante) apareció un fallo que llevaba tiempo: el `union` de una
enumeración metía **todos los campos de todas las variantes sueltos** dentro del mismo `union`. Con una variante de
un solo campo no se notaba; con dos o más, se pisaban en memoria y el segundo campo se leía como basura.

```c
/* antes: Ok_estado y Ok_cuerpo se solapan */
union { long long Ok_estado; nooki_texto Ok_cuerpo; nooki_texto Error_motivo; } datos;
/* ahora: una estructura por variante */
union { struct { long long estado; nooki_texto cuerpo; } Respuesta;
        struct { nooki_texto motivo; } Fallo; } datos;
```

Dos fallos más de la misma familia salieron al medir: el liberador de variantes solo conocía `resultado` y
`lectura` (cualquier enumeración nueva con texto se fugaba), y la transferencia de propiedad al asignar solo
miraba esos dos tipos. Ahora se reconoce **cualquier enumeración con un campo de texto**. La batería lo destapó:
4 asignaciones de 205 bytes en `nooki_http_pedir`.

## [1.7.0] — 2026-12-15


### Sprint 248 — JSON: leer, construir y escribir (2026-12-15)

Una aplicación completa pide guardar configuración, hablar con un servicio o persistir datos. La forma en que se
hace hoy es JSON, y no había.

```nooki
usar json

variable doc = json.analizar(&entrada)      // 0 si no es JSON válido
imprimir(json.como_texto(doc, "usuario.nombre"))
imprimir(json.como_entero(doc, "items[1]"))
json.liberar(doc)
```

| Lectura | Qué hace |
|---|---|
| `json.analizar(&texto)` | documento (0 si no es válido) |
| `json.liberar(doc)` | lo suelta |
| `json.categoria(doc, ruta)` | 0 nulo, 1 booleano, 2 número, 3 texto, 4 lista, 5 objeto (-1 si no hay) |
| `json.hay(doc, ruta)` | si existe la ruta |
| `json.como_texto`, `como_entero`, `como_flotante`, `como_booleano` | el valor convertido |
| `json.largo(doc, ruta)` | elementos de una lista u objeto |
| `json.elemento(doc, ruta, i)` | nodo del elemento i |
| `json.clave_de(doc, ruta, i)` / `json.campo(doc, ruta, clave)` | navegación |
| `json.escribir(doc)` / `json.bonito(doc)` | a texto compacto o indentado |

| Construcción | Qué hace |
|---|---|
| `json.objeto()` / `json.lista()` | nodo vacío |
| `json.de_texto`, `de_entero`, `de_flotante`, `de_booleano`, `de_nulo` | valor escalar |
| `json.poner(destino, clave, hijo)` / `json.anadir(destino, hijo)` | cuelga el hijo |

Las rutas usan puntos e índices: `"usuario.nombre"`, `"items[2].id"`.

La capa C (analizador recursivo, árbol de nodos, escritor con escapes y `\uXXXX`) es un archivo aparte que se
compila **solo si el programa usa `json`**. Un documento es un identificador (como los hilos y la red) y el texto
que devuelven las funciones se copia al recibirlo.

Caso `0151-json`. **Batería: 128 casos, 0 bytes.**

### Lo que `json` no hace

- **Sin comparar documentos.** No hay `json.igual(a, b)`.
- **Sin modificar lo analizado.** Se consulta; para cambiar se construye con `objeto`/`lista` y se escribe.
- **Un solo búfer de salida.** `escribir` reutiliza un búfer estático; el texto se copia al recibirlo.

## [1.6.0] — 2026-12-15


### Sprint 247 — El preludio se compila una vez (2026-12-15)

`nooki bench` había dejado medido el techo de productividad: **~1.044 ms por programa**, de los que 741 son `cc`
compilando una biblioteca de 2.350 líneas que es idéntica en todos los programas.

El preludio se parte en dos:

- **cabecera** (`cabecera_runtime`): tipos, prototipos y `extern` de los globales. Va en el C de cada programa.
- **cuerpo** (`cuerpo_runtime`): las definiciones. Se compila **una vez** a un objeto cacheado en
  `%TEMP%/nooki_cache` (o `/tmp/nooki_cache`), con el hash de su texto en el nombre, y se enlaza.

La división es automática: un escáner sobre el texto del preludio distingue funciones de estructuras, quita
`static` para que el enlace las vea y convierte los globales en `extern`. `--emitir-c` sigue siendo autocontenido
(cuerpo + programa sin cabecera), así que la batería de memoria mide igual que antes.

| | antes | con caché | con caché + LTO |
|---|---|---|---|
| compila `.oki` (fib) | 1.044 ms | ~560 ms | **844 ms** |
| ejecuta fib | 1,07× C | **1,58× C** | **1,07× C** |

### El tropiezo que el bench destapó a tiempo

Sin `-flto`, la caché **empeoraba** la ejecución: fib pasaba de 1,07× a 1,58× y matmul a 2,08×. Con el preludio
en la misma unidad de traducción, `cc` inlinaba sus funciones en el programa; separado, ya no. Esa es la razon
por la que el objeto se compila **y enlaza** con `-flto`.

**Batería: 127 casos, 0 bytes.** 19 suites en los cuatro presets.

## [1.5.1] — 2026-12-15


### Sprint 246 — El texto que se pasaba a una `externo` ya no fuga (2026-12-15)

El fallo que encontró la batería en la 1.5.0, cerrado. El caso vuelve a usar una variable, que es la forma
natural:

```nooki
variable saludo = "hola desde el cliente\n" + ""
red.enviar(cliente, saludo)
```

**La causa** no era `emitir_movimientos` (donde lo busqué primero y donde el `es_externa` no surtía efecto), sino
la emisión de la llamada directa: al mover un argumento con dueño, el generador **olvidaba el liberable** del
llamante sin mirar si el destino era una `externo`. Como C no libera nada, el texto se quedaba sin dueño. Dos
arreglos: no olvidar el liberable si la función es `externo`, y no propagar el movimiento en la llamada a módulos
para sus `externo`.

**El caso `0150-red` ya no usa literales**: pasa el texto en una variable, y sale limpio en memoria.

**Batería: 127 casos, 0 bytes.**

## [1.5.0] — 2026-12-15 

### Sprint 245 — `red`: sockets TCP (2026-12-15)

Con hilos y canales un programa ya era concurrente. Con red, es un servicio.

```nooki
usar red

variable servidor = red.escuchar(0)          // 0 = el sistema elige un puerto libre
variable puerto = red.puerto(servidor)
variable cliente = red.conectar("127.0.0.1", puerto)
variable atencion = red.aceptar(servidor)

red.enviar(cliente, "hola\n")
variable linea = red.recibir(atencion)       // "hola"
red.cerrar(cliente)
```

| Función | Qué hace |
|---|---|
| `red.escuchar(puerto)` | abre un servidor TCP en loopback; `0` pide un puerto libre |
| `red.puerto(servidor)` | el puerto que quedó asignado |
| `red.aceptar(servidor)` | espera una conexión y la devuelve |
| `red.conectar(host, puerto)` | abre una conexión de cliente |
| `red.enviar(conexion, mensaje)` | manda el texto entero; devuelve los bytes, o -1 |
| `red.recibir(conexion)` | lee **una línea**; vacío si el otro extremo cerró |
| `red.cerrar(conexion)` | cierra y libera el descriptor |

La capa C es sockets de TCP en Windows (Winsock, `-lws2_32`) y POSIX, en un archivo aparte que se compila **solo si
el programa usa `red`**.

Caso `0150-red`: un servidor y un cliente **en el mismo proceso**, sin hilos. El cliente conecta contra un
servidor que ya escucha, `accept` completa la conexión, y se intercambian dos líneas. Es determinista y no depende
de nada externo.

### Dos decisiones de diseño

**El puerto 0.** `escuchar(0)` pide al sistema uno libre y `puerto` lo dice. Un caso de conformidad que fije el
puerto 8080 choca con lo que haya en la máquina; con el 0 no.

**La frontera solo cruza enteros.** La capa no comparte estructuras con el archivo principal, así que un texto
entra como `const char*` y una línea sale **byte a byte** desde un búfer interno. Es feo, pero evita la pregunta
que todavía no sé responder bien: quién es el dueño de un texto que cruza una frontera de C.

### Un choque de nombres que costó un ciclo

El módulo genera `nooki_red_escuchar` y mi capa también se llamaba así: el compilador emitía dos declaraciones
incompatibles. La capa pasó a llamarse `nooki_socket_*`. Es el mismo tipo de choque que el de `argumentos` en la
1.0.98.

### Lo que `red` **no** hace

- **Solo loopback.** `escuchar` ata a `127.0.0.1`. Abrir a la red exterior pide una decisión de seguridad que no
  he tomado todavía.
- **Solo TCP.** No hay UDP.
- **Una línea por llamada.** `recibir` lee hasta el salto de línea, en bytes, con un búfer de 4096.
- **Sin TLS.**
- **Sin `async`.** Un servidor que atienda a varios clientes a la vez usa `hilos.crear_con`.

### Un fallo encontrado por la propia batería

Al medir el caso, la batería destapó un fallo que tenía el generador desde hace tiempo: **el argumento de una
`externo` se marca como movido**, y como una función de C no libera nada, el texto se queda sin dueño.

```nooki
variable saludo = "hola" + ""
red.enviar(cliente, saludo)      // el generador emite `saludo.datos = NULL`
```

Intenté arreglarlo saltando el movimiento cuando la función es `es_externa`, y **no surtió efecto**: el vaciado
sale por otro camino que no encontré a tiempo. El caso usa un literal (que no reserva) y el fallo queda anotado
con su síntoma: **pasar un texto con dueño a una `externo` lo fuga**.

**Batería: 127 casos, 0 bytes.**

## [1.4.0] — 2026-12-14


### Sprint 244 — El canal: dos hilos que se encuentren (2026-12-14)

Los hilos ya funcionaban, pero **no podían compartir nada**: no hay variables globales mutables y una función de
hilo no captura. La solución es la del plan: pasar mensajes.

```nooki
usar hilos

funcion productor(canal: entero) -> vacio {
    hilos.enviar(canal, 42)
}

funcion principal() -> entero {
    variable c = hilos.canal_nuevo()
    variable h = hilos.crear_con(funcion(n: entero) -> vacio => productor(n), c)
    imprimir(hilos.recibir(c))
    hilos.unir(h)
    hilos.cerrar_canal(c)
    retornar 0
}
```

El canal es una **cola de anillo de enteros** con un cerrojo y una condición. Quien envía **copia** el número y
quien recibe lo saca: no hay memoria compartida que proteger, ni dueño que transferir.

| Función | Qué hace |
|---|---|
| `hilos.canal_nuevo()` | crea el canal; devuelve su identificador |
| `hilos.enviar(canal, valor)` | mete un entero; espera si está lleno (64) |
| `hilos.recibir(canal)` | saca el siguiente; espera si está vacío |
| `hilos.pendientes(canal)` | cuántos hay, sin esperar |
| `hilos.cerrar_canal(canal)` | lo libera |

### El eslabón que faltaba: `crear_con`

Un hilo no captura, así que no podía recibir el identificador del canal. Ahora hay una forma de pasarle **un
entero**:

```nooki
funcion trabajo(canal: entero) -> vacio { ... }

hilos.crear_con(funcion(n: entero) -> vacio => trabajo(n), canal)
```

El entero viaja **por valor** en una estructura que el hilo libera al terminar. Nada de punteros compartidos.

Caso `0149-canal`: un productor envía cinco números y el principal suma lo que recibe. **Batería: 127 casos, 0
bytes.**

### Dos tropiezos

1. La primera versión tenía `nooki_hilo_crear_con` **dentro** del bloque de Windows y la estructura del trabajo
   también: en Linux no compilaba. Reescrita la capa con las dos ramas separadas.
2. Los `static` de la capa los hacían invisibles para el archivo principal. Es el mismo tropiezo de la 1.3.0, y
   esta vez lo encontré en un minuto.

### Lo que un canal **no** hace

- **No pasa textos.** Pasa enteros. Un canal de textos pide decidir quién es el dueño del texto al pasar; con
  enteros no hay esa pregunta.
- **No cierra a los que esperan.** `cerrar_canal` libera la memoria: se llama cuando ya nadie usa el canal.
- **No tiene variante que no espere.** `pendientes` dice si hay, pero no hay `recibir_si_hay`.

## [1.3.0] — 2026-12-14


### Sprint 243 — Hilos (2026-12-14)

Un hilo ejecuta una función **sin capturas**: es un puntero a función sin entorno, así que por construcción no
comparte ningún valor con dueño. Es la forma segura de empezar —la que el plan llamaba mitigación en el ADR-05— y la
que no necesita un verificador de carreras todavía.

```nooki
usar hilos

funcion trabajo() -> vacio {
    // ...
}

funcion principal() -> entero {
    variable h = hilos.crear(funcion() -> vacio => trabajo())
    hilos.unir(h)
    retornar 0
}
```

| Función | Qué hace |
|---|---|
| `hilos.crear(trabajo)` | arranca un hilo y devuelve su identificador |
| `hilos.unir(id)` | espera a que termine y lo libera |
| `hilos.procesadores()` | cuántos hay, para dimensionar el paralelismo |

En Windows con `CreateThread`/`WaitForSingleObject`; en POSIX con `pthread_create`/`pthread_join`, enlazando
`-lpthread`. La capa C se compila **solo si el programa usa el módulo**, y viaja dentro de lo que emite
`--emitir-c` para que la batería de memoria también la mida.

Caso `0148-hilo`. **Batería: 126 casos, 0 bytes.**

### El bloqueo de ayer, y la causa que no era

Ayer el mapeo de tipos de las firmas `externo` rompió **todo** el compilador: hasta `01-hola` dejó de enlazar con
`undefined reference to WinMain`. Hoy lo aislé y la hipótesis quedó confirmada:

> El culpable no era el mapeo de `funcion(...) -> ...`, sino haber añadido `vacio → void` a **todo**
> `tipo_externo`. Eso cambió la firma de cualquier otra externa que devolviera `vacio`.

Ahora `vacio` se traduce **solo dentro de la rama de tipo función**, donde tiene sentido. La suite volvió a verde y
el hilo entró.

### Lo que hilos **no** hace todavía

- **No comparten estado.** Dos hilos no pueden tocar la misma variable: eso pide canales, y los canales piden una
  cola con cerrojo. Es el siguiente paso.
- **No hay `async`/`await`.** El plan los dejó fuera de la v1.0 y siguen fuera.
- **No hay teclas de espera.** `unir` espera sin límite; `esperar` está reservada para `await` y coincide con el
  nombre de la función de POSIX.

## [1.2.0] — 2026-12-13


### Sprint 241 — `nooki bench`: la métrica que faltaba (2026-12-13)

El plan definía `nooki bench` en su §8 como la herramienta de medición y **nunca se construyó**. Por eso cuatro de
sus ocho métricas no tenían dato. Ya existe.

```bash
nooki bench
```

Tres benchmarks, cada uno con su **gemelo en C escrito a mano**:

| Prueba | Qué mide |
|---|---|
| `fib` | llamadas de función y aritmética entera |
| `matmul` | bucles anidados sobre un `Vector<flotante>` |
| `texto` | crear y soltar textos en un bucle |

Para cada uno: tiempo de compilación con Nooki, tiempo de compilación del `.c` con el mismo `cc`, tiempo de
ejecución de los dos (tres pasadas, la mejor) y la **relación entre ellos**. Y comprueba que la **salida coincide**:
si no coincide, la comparación no significa nada y el comando falla con 65.

### Los números, la primera vez

```
prueba        compila .oki   compila .c  ejecuta .oki   ejecuta .c  frente a C
------------------------------------------------------------------------------
fib               880.4 ms     417.4 ms       57.1 ms      53.4 ms      1.07x
matmul            942.5 ms     346.9 ms       51.6 ms      44.4 ms      1.16x
texto             967.0 ms     390.5 ms       75.7 ms      77.2 ms      0.98x
```

- **El código generado está entre el 0,98x y el 1,16x del C escrito a mano.** El objetivo del plan era no pasar de
  1,10x: **dos de tres lo cumplen**, y `matmul` se queda 6 puntos por encima.
- **`texto` es más rápido que C**: el runtime de textos copia con una sola reserva donde el C de referencia llama a
  `malloc` en cada vuelta.
- **`matmul` es un 16 % más lento** porque cada `obtener` y `modificar` de un `Vector` comprueba el índice. Es el
  precio de la seguridad, y ahora se sabe cuánto es: **16 %**.

### El hallazgo incómodo: compilar es lento

**900 ms para un programa de treinta líneas**, frente a 350 ms del C equivalente. El sospechoso es el preludio: cada
programa arrastra unas 2.700 líneas de runtime en C que se compilan **enteras, siempre**, aunque no se usen.

No lo arreglé en esta sesión. Queda medido y localizado: **cachear el preludio compilado** o partirlo en trozos que
se enlacen aparte es el siguiente trabajo de rendimiento, y ahora hay una herramienta para comprobar si funciona.

### Lo que esto cambia en el informe de avance

De las ocho métricas del plan, **cuatro siguen sin dato** (cobertura, fuzzing nocturno). Pero las dos de tiempo de
compilación y la de rendimiento del código generado **ya tienen número**, y una de ellas —rendimiento del código—
sale mejor de lo que el plan pedía para dos de los tres benchmarks.

**19 suites · 125 casos medidos en memoria, 0 bytes.**

## [1.1.2] — 2026-12-13


### Sprint 240 — Informe de avance frente al plan (2026-12-13)

`docs/INFORME_DE_AVANCE.md`: comparación del estado real con los 96 sprints y 12 fases del plan original, con
datos y no de memoria.

Lo que sale:

| | |
|---|---|
| Sprints del plan | **96 de 96** (91 hechos, 5 absorbidos por el sprint 5) |
| Fases | **12 de 12** |
| Métricas del plan cumplidas | **4 de 8** — las otras cuatro no se pueden medir |
| Casos de conformidad | **204** frente a los 22 que fijaba el sprint 5 |
| ADR | **28** frente a los 12 del sprint 1 |

Los tres sprints «sin marca» (S01, S02, S22) están hechos: 28 ADR, la especificación con su gramática, y el
chequeo de expresiones con 78 usos de `tipo_de`. La marca faltaba, no el trabajo.

**El punto débil está localizado:** el plan definía `nooki bench` como herramienta de medición y **no existe**. De
ahí que cuatro métricas —cobertura, tiempos de compilación, rendimiento del código generado— no tengan dato. El
proyecto sabe lo que cuenta a mano (casos, fugas, ejemplos) y no sabe lo que dependía de medir.

**Batería: 125 casos, 0 bytes.**

## [1.1.1] — 2026-12-13


### Sprint 239 — El formateador no es un formateador (2026-12-13)

Probé `nooki formatear` con la sintaxis nueva —`tipo`, `constante`, `propiedad`, `estatico`, `?`— para ver si la
rompía. **No la rompe**: el archivo sigue compilando y no cambia.

Pero al probarlo con algo desordenado se ve lo que de verdad hace:

```nooki
tipo   Dinero=flotante          // los espacios de más siguen ahí
estructura p{publico x:entero   // la llave pegada, también
```

**Normaliza la sangría y nada más.** No toca el espaciado alrededor de `=`, `:` o `{`, ni parte los bloques que
están en una línea.

El manual ya lo decía bien («sangría canónica»), pero la **guía del administrador** prometía «sangría y espacios».
Corregido en los tres sitios: la guía, el manual y la §19.10 de la especificación, donde la limitación queda
declarada como las otras.

No es un fallo: es un alcance más pequeño de lo que el nombre sugiere. Un formateador completo es un proyecto, y no
voy a llamarlo arreglo.

**Batería: 125 casos, 0 bytes.**

## [1.1.0] — 2026-12-12


### Sprint 238 — La especificación, en la v1.1 (2026-12-12)

La especificación seguía en la **v1.0** y no describía la mitad de lo que el compilador hace. El manual sí, pero la
especificación es el documento **normativo**: mientras no lo diga, no existe.

Se añade la **§19 «Ampliación de la v1.1»**, con el mismo patrón que ya usaba la §18 para la v0.2:

| Sección | Qué fija |
|---|---|
| 19.1 | `caracter` como punto de código |
| 19.2 | alias de tipo con `tipo` |
| 19.3 | constantes de nivel superior |
| 19.4 | `importar` y `exportar`, y por qué `como` no |
| 19.5 | `implementar` como sinónimo |
| 19.6 | `propiedad` (getter) |
| 19.7 | métodos `estatico` |
| 19.8 | opcionales y `?.` |
| 19.9 | `argumentos` |
| 19.10 | lo que sigue sin especificarse, y las limitaciones declaradas |

La §19.10 es la más importante a largo plazo: lista lo reservado y no implementado, y las cuatro limitaciones
conocidas con su efecto y su alternativa. **Una especificación que calla sus límites obliga a descubrirlos a
golpes.**

El proyecto pasa a **1.1.0**: la versión de la especificación y la del compilador son la misma cosa, y la prueba de
documentación lo comprueba en cada integración.

**Batería: 125 casos, 0 bytes.** Los tres documentos —código, manual y especificación— dicen lo mismo.

## [1.0.109] — 2026-12-12


### Sprint 237 — Prestar el resultado de una llamada (2026-12-12)

El último hallazgo de la lista de tareas, cerrado para las sentencias y las declaraciones:

```nooki
funcion largo_de(pieza: &texto) -> entero { ... }

variable partes = textos.dividir("a,b", ",")
imprimir(largo_de(partes.obtener(0)))     // 1
```

El pre-paso de temporales ya consultaba las firmas y materializaba la llamada, pero la expresión seguía pasando el
**valor**. Ahora el temporal queda marcado como préstamo y la expresión emite su **dirección**:

```c
nooki_texto __nooki_t0 = nooki_vector_texto_obtener(&partes, 0);
nooki_imprimir_entero(nooki_largo_de(&__nooki_t0));
nooki_texto_soltar(&__nooki_t0);
```

Caso nuevo `0146-prestamo-implicito`. **Batería: 125 casos, 0 bytes.**

### El límite que queda, y por qué

Funciona en una **sentencia** y en una **declaración**, porque son los dos sitios donde el generador ya prepara
temporales. **No** funciona en la condición de un `si`:

```nooki
si (tarea_de(partes.obtener(i), &t)) {    // todavía no
```

Ahí no hay pre-paso: haría falta declarar los temporales antes del `si` y liberarlos después, que es la misma
maquinaria en un tercer sitio. La lista de tareas guarda la línea en una variable antes de preguntar, y así
compila.

## [1.0.108] — 2026-12-12


### Sprint 236 — El temporal de un préstamo implícito (a medias, y con el motivo) (2026-12-12)

El último hallazgo de la lista de tareas tiene ahora **la mitad hecha**:

```nooki
funcion largo_de(pieza: &texto) -> entero { ... }
largo_de(partes.obtener(0))
```

El pre-paso de temporales ya **consulta las firmas**: si un parámetro es un préstamo y el argumento es una llamada,
materializa esa llamada en una variable y la libera al final de la sentencia. Antes no lo hacía, y el texto se
quedaba sin dueño.

Lo que falta es la otra mitad: la llamada sigue pasando **el valor** donde el parámetro pide **una dirección**.
El C sale así:

```c
nooki_largo_de(__nooki_t0)       // falta &__nooki_t0
```

Encontrar el sitio donde se emite la llamada genérica a una función del programa me llevó más tiempo del que
quedaba, y no quería dejar un cambio a ciegas justo antes de cerrar.

**No rompe nada**: la batería sigue en 124 casos y 0 bytes, y los tres ejemplos compilan. El cambio es un paso
necesario aunque no suficiente.

### El estado, sin adornos

| Hallazgo | Estado |
|---|---|
| `propiedad` sobre estructura por valor | **cerrado** (1.0.107) |
| Prestar el resultado de una llamada | materializado, falta pasar la dirección |

## [1.0.107] — 2026-12-12


### Sprint 235 — `propiedad` sobre una estructura por valor (2026-12-12)

El primer fallo que encontró la lista de tareas, cerrado:

```nooki
estructura punto {
    publico x: entero
    publico y: entero

    publico propiedad suma: entero {
        retornar este.x + este.y
    }
}

variable p = punto { x: 3, y: 4 }
imprimir(p.suma)      // 7
```

Una propiedad es un **método**, así que necesita la dirección del receptor. Para una **clase** el receptor ya es un
puntero y se pasa tal cual; para una **estructura por valor** hay que pasar `&p`. El generador no distinguía los dos
casos y emitía el valor en ambos.

La primera versión del arreglo miró si el tipo terminaba en `*`, y **rompió `0136-propiedad`**: el tipo del receptor
ya venía sin el asterisco, así que siempre pasaba la dirección, y una clase acababa como puntero a puntero. La
batería lo cazó en el mismo minuto. La versión buena pregunta a la definición: `!es_clase`.

Caso nuevo `0145-propiedad-en-estructura`. **Batería: 124 casos, 0 bytes.**

### Lo que queda del otro hallazgo

**Prestar el resultado de una llamada** sigue abierto:

```nooki
funcion largo_de(pieza: &texto) -> entero { ... }
largo_de(partes.obtener(0))     // pasa el valor donde pide un puntero
```

Arreglarlo necesita que el generador sepa, en la fase de preparación de temporales, **qué parámetros son préstamos**
—hoy solo lo sabe para `&f()` explícito—. Es más de una línea y no quise hacerlo a ciegas al final de la sesión.

## [1.0.106] — 2026-12-12


### Sprint 234 — Un segundo programa real: la lista de tareas (2026-12-12)

Después de la documentación, volví a lo que siempre rinde: escribir un programa. Este es distinto del informe —
usa `argumentos` para las órdenes, escribe y lee su propio fichero, y su salida depende de lo que haya guardado.

```bash
nooki ejecutar ejemplos/16-tareas/principal.oki listar
nooki ejecutar ejemplos/16-tareas/principal.oki agregar "comprar pan"
nooki ejecutar ejemplos/16-tareas/principal.oki hecha 2
```

```
$ tareas agregar "comprar pan"
añadida: comprar pan
$ tareas agregar "llamar a Ana"
añadida: llamar a Ana
$ tareas listar
1. [ ] comprar pan
2. [ ] llamar a Ana
$ tareas hecha 1
hecha: [x] comprar pan
$ tareas listar
1. [x] comprar pan
2. [ ] llamar a Ana
```

Funciona de principio a fin: guarda, relee y recuerda.

### Y dos fallos de generación, encontrados por el camino

**1. Prestar el resultado de una llamada.** Esto no se genera:

```nooki
si (tarea_de(partes.obtener(i), &t)) {   // obtener(i) no es una variable
```

El generador pasa el **valor** donde el parámetro pide un **puntero**. Hay que guardarlo antes:

```nooki
variable trozo = partes.obtener(i) + ""
si (tarea_de(&trozo, &t)) {
```

**2. Una `propiedad` sobre una estructura por valor.** `t.linea` con `t` de tipo `estructura` genera una llamada
que espera `void*` y recibe la estructura. Con una **clase** (que vive en el montón) funciona; con una estructura
por valor, no. La resolví con una función libre, `linea_de(&t)`.

Los dos están anotados. El primero es de la misma familia que «prestar una expresión», que ya tiene ADR; el
segundo es un caso que no se había probado.

### Lo que sí funcionó a la primera

`argumentos` con subórdenes, `archivo.leer`/`escribir` con `coincide`, `textos.dividir` y `recortar`, `subtexto`,
`a_entero`, vectores con `agregar`/`obtener`/`modificar`, y la comprobación de movimiento **rechazando mi propio
código**: usé `nueva` después de pasarla a `modificar` y el compilador lo dijo antes de que el programa corriera.

Ejemplo nuevo `ejemplos/16-tareas/`, con su `esperado.txt` para la prueba de ejemplos.

**19 suites · 3 ejemplos verificados · 123 casos medidos en memoria, 0 bytes.**

## [1.0.105] — 2026-12-12


### Sprint 233 — Índice de recetas (2026-12-12)

El manual estaba completo pero **no era navegable por tarea**: para saber cómo se lee un fichero había que
encontrar el capítulo 21 y leerlo entero.

El capítulo 27 es un índice de preguntas —«¿cómo ordeno una lista de textos?», «¿cómo recibo argumentos?»— cada una
con la función que hay que usar y un enlace al capítulo donde el ejemplo está **verificado**.

Está agrupado por lo que uno quiere hacer: empezar, textos, colecciones, decisiones, objetos, ficheros, memoria y
«cuando algo falla». La última tabla trae los síntomas a la causa: «el valor se movió antes» → capítulo 18;
«termina con 70» → desbordamiento.

No lleva bloques `nooki` a propósito: son recetas de una línea, y convertirlas en programas completos para que la
prueba las compile las haría ilegibles. El ejemplo verificado está en el capítulo al que apuntan.

**27 capítulos · 110 ejemplos verificados · 19 suites.**

## [1.0.104] — 2026-12-12


### Sprint 232 — El manual, al día (2026-12-12)

El `MANUAL.md` tenía 2004 líneas y estaba bien escrito, pero se escribió **antes** de la mitad de lo que ha llegado
después. Las funciones nuevas aparecían solo en el apéndice de palabras reservadas: `propiedad`, `estatico`,
`importar`, `exportar`, `tipo`, `caracter`, `constante` de nivel superior, `argumentos`, `textos.ordenar`. Y los
opcionales y `?.` **no aparecían en ninguna parte**.

Lo que se ha añadido:

| Dónde | Qué |
|---|---|
| 3. Valores y variables | `caracter`, constantes de nivel superior, `tipo` |
| 5. Textos | `textos.ordenar` y por qué hace falta |
| 11. Clases | `propiedad` y métodos `estatico` |
| 12. Rasgos | `implementar` e `implementa` |
| 17. Módulos | `importar` con `{a, b}` y `exportar` |
| 21. Biblioteca | `argumentos` |
| **14. Opcionales y `?.`** | capítulo nuevo: `?`, `nulo`, `??`, `?.` |

El capítulo nuevo obligó a renumerar del 14 al 26 y a **reconstruir el índice** a partir de los encabezados, para
que no quede descuadrado.

### Y lo que encontré al escribirlo

Dos ejemplos que escribí de memoria **no compilaban**, y el manual los rechazó en la primera pasada:

1. Un `entero?` como tipo de retorno y un `&Vector<entero>` en la misma función: no era el opcional, era la
   combinación. Lo reescribí con la forma que sí funciona.
2. Un opcional de una **clase** (`ficha?` con `?.`): no se genera. `?.` funciona sobre **estructuras** de campos
   planos. La nota del capítulo ahora lo dice con precisión en vez de prometer de más.

Es exactamente para esto que el manual se compila: **110 ejemplos verificados** en cada integración continua, y
los dos que estaban mal salieron a la primera.

**19 suites · 110 ejemplos del manual · 123 casos medidos en memoria, 0 bytes.**

## [1.0.103] — 2026-12-11


### Sprint 231 — `claves` se puede prestar, y el informe sale ordenado (2026-12-11)

El último hueco de información: una variable que venía de `Mapa.claves()` no se consideraba **prestable**, así que
`textos.ordenar(&claves)` daba `NOK4008`.

El verificador pide, para prestar una variable, que sea una estructura, una caja, un texto o algo **prestable**.
`claves` no era ninguna de las cuatro, porque el resultado de un método no se marcaba.

Estaba a una línea: en el mismo sitio donde la 1.0.91 marca `claves` como vector de textos, ahora también se marca
como prestable. El informe del ejemplo ya sale **siempre en el mismo orden**:

```
INFORME DE VENTAS

Ana: 125,49 en 2 ventas (media 62,745)
Luis: 17,25 en 2 ventas (media 8,625)

lineas buenas: 4, malas: 2
```

Y con él, `ordenar` deja de ser una función teórica: es la que hace que un informe sea reproducible.

**Batería: 123 casos, 0 bytes.**

### Cierre de la familia

Los tres sitios de «valor movido que el generador sigue liberando» están cerrados: `asignar` (1.0.94), `coincide`
(1.0.93) y `modificar`/`agregar` (1.0.102). Y el hueco de información que los acompañaba —`claves` sin marca de
vector ni de prestable— también.

## [1.0.102] — 2026-12-11


### Sprint 230 — `modificar` sobre un vector prestado, y `ordenar` (2026-12-11)

El fallo que quedó diagnosticado en la 1.0.101, cerrado en una línea. Ya existía el manejo correcto para
`agregar`: si el argumento es un nombre o un campo con dueño, la llamada se envuelve en una expresión que **vacía el
origen sin liberarlo**, porque el vector se lo ha quedado.

```cpp
// `agregar(x)` se queda con `x`; `modificar(i, x)` también, pero el valor
// va en el segundo argumento.
```

Solo faltaba incluir `modificar`, que lleva el valor en el **segundo** argumento. Ahora:

```nooki
funcion cambiar(v: &Vector<texto>) -> vacio {
    variable x = "nuevo" + ""
    v.modificar(0, x)          // antes: puntero colgando
}
```

funciona, y `textos.ordenar` por fin se puede escribir:

```nooki
publico funcion ordenar(partes: &Vector<texto>) -> vacio {
    // burbuja, con el intercambio hecho dos veces para no reusar un valor movido
}
```

```
Ana
Bea
Luis
```

Dos casos nuevos: `0143-ordenar` y `0144-modificar-prestado`. **Batería: 123 casos, 0 bytes.**

### Lo que no entró

El informe del ejemplo sigue saliendo en el orden del `Mapa`. `textos.ordenar(&claves)` da `NOK4008` porque
`claves` viene de `Mapa.claves()` y el verificador no lo marca como vector prestable — el mismo hueco de
seguimiento que ya me mordió con `modificar`. Está anotado.

## [1.0.101] — 2026-12-11


### Sprint 229 — La causa exacta de `modificar` sobre un vector prestado (2026-12-11)

Reproducción de diez líneas:

```nooki
funcion cambiar(v: &Vector<texto>) -> vacio {
    variable x = "nuevo" + ""
    v.modificar(0, x)
}

funcion principal() -> entero {
    variable v = Vector<texto>.nuevo()
    v.agregar("uno" + "")
    cambiar(&v)
    imprimir(v.obtener(0))     // el programa corrompe el montículo
    retornar 0
}
```

El C generado dice por qué:

```c
nooki_texto x = nooki_texto_concatenar(nooki_texto_literal("nuevo"), ...);
nooki_vector_texto_modificar(v, 0, x);   // guarda `x` compartiendo su búfer
nooki_texto_soltar(&x);                   // y aquí lo libera
```

`modificar` **mueve** `x` al vector, pero el generador sigue tratando `x` como si fuera suyo y lo libera al salir
del ámbito. El vector se queda con un puntero colgando. Es **el mismo caso** que `asignar` resolvió en la 1.0.94
con `nooki_texto_vaciar`: tras mover, el origen se vacía sin liberar.

**No lo arreglé en esta sesión.** La solución pasa por emitir ese `vaciar` también después de `agregar` y
`modificar`, y para eso hay que localizar el sitio donde se emite la llamada genérica al método del vector. Buscarlo
me llevó más tiempo del que quedaba, y no quería tocar el runtime a ciegas.

Lo que sí queda: la causa exacta, el C que lo demuestra, y la comparación con el caso que ya está resuelto. La
próxima sesión empieza con la respuesta en la mano.

## [1.0.100] — 2026-12-11


### Sprint 228 — El hueco de `modificar`, cerrado (2026-12-11)

La 1.0.99 dejó abierto que `v.modificar(i, a)` mueve `a` y el verificador no lo decía. **Ya está cerrado.**

La primera versión de la comprobación exigía que el receptor fuese un vector de textos conocido
(`es_vector_texto`). No se disparaba nunca, ni con `variable v: Vector<texto>` ni con
`variable v = Vector<texto>.nuevo()`: el seguimiento de «esto es un vector de textos» no llegaba a ese punto.

La segunda versión mira el **tipo del argumento**, no el del receptor:

```cpp
if (acceso.anotacion == "modificar" && expresion.lista.size() == 2 &&
    expresion.lista[1]->tipo == TipoExpresion::Identificador &&
    tipo_de(*expresion.lista[1]) == Tipo::Texto) {
    marcar_movida(expresion.lista[1]->lexema, expresion.span);
}
```

Es más directo y no depende de recordar nada. Ahora el programa que antes corrompía el montículo da:

```
error[NOK5001]: no se puede usar «a»: el valor se movió antes
```

Caso nuevo `0047-uso-tras-mover-en-vector`, en la batería de inválidos. **Batería: 121 casos, 0 bytes.**

### `textos.ordenar` sigue sin entrar

Lo volví a intentar con el verificador ya arreglado, y **sigue corrompiendo el montículo** por otra causa: algo
del intercambio sobre un vector recibido por préstamo. La retiré otra vez. Es la segunda vez que la escribo y la
segunda que la quito; la próxima, antes de escribirla, hay que entender por qué `modificar` sobre `&Vector<texto>`
no se comporta como sobre un vector local.

## [1.0.99] — 2026-12-11


### Sprint 227 — Un hueco del verificador: `modificar` mueve y no lo decía (2026-12-11)

Quise añadir `textos.ordenar` para que el informe salga siempre en el mismo orden. No pude: al escribirla me topé
con un hueco del verificador, y ese hueco es más importante que la función.

Reproducción, cinco líneas:

```nooki
variable v = Vector<texto>.nuevo()
v.agregar("uno" + "")
v.agregar("dos" + "")
variable a = "x" + ""
v.modificar(0, a)
v.modificar(1, a)      // aquí el programa corrompe el montículo
```

`v.modificar(i, a)` **mueve** `a` dentro del vector. La segunda línea vuelve a usar un valor que ya no está, y el
programa termina con `0xC0000374`. El verificador no dice nada.

`agregar` sí estaba contemplado: `marcar_movida` se llama cuando el argumento es un identificador. **`modificar` no
lo estaba.** Añadí la misma comprobación, con el mismo criterio (segundo argumento, identificador, vector de
textos).

### Lo que no entró

`textos.ordenar`, porque la versión que escribí necesitaba intercambiar dos elementos y caía en ese mismo hueco.
La retiré: **no voy a publicar una función que corrompe el montón.** Volverá cuando el verificador la deje escribir
sin trampas.

La marca nueva no llegó a dispararse en mi prueba, así que el hueco **sigue abierto** al escribir esto. Lo que dejo
es la reproducción y el sitio exacto donde falta la comprobación.

**Batería: 121 casos, 0 bytes.**

## [1.0.98] — 2026-12-10


### Sprint 226 — `argumentos`: la línea de órdenes (2026-12-10)

El informe tenía la ruta del CSV escrita a mano. Ahora la acepta por argumento, y para eso hacía falta que Nooki
expusiera la línea de órdenes:

```nooki
usar argumentos

variable ruta = "ventas.csv" + ""
si (argumentos.cantidad() > 1) {
    ruta = argumentos.de(1)
}
```

| Función | Devuelve |
|---|---|
| `argumentos.cantidad()` | cuántos hay, incluido el del programa |
| `argumentos.de(indice)` | ese argumento, o vacío si el índice se sale |

El primero es siempre el del programa, así que lo que pasa el usuario empieza en 1. Fuera de rango devuelve
**vacío**, no un error: un programa se defiende con `cantidad` si necesita saberlo.

Caso nuevo `0142-argumentos`. Y el ejemplo `15-informe` ya usa las dos formas: con argumento y con su valor por
defecto.

### Dos tropiezos con los nombres, otra vez

1. `obtener` es **palabra reservada** (está en la lista de OOP), así que la función se llama `de`.
2. El ayudante de C no puede llamarse `nooki_argumentos_cantidad`: ese es el nombre que genera el propio módulo, y
   la compilación fallaba con `redefinition`. Se llama `nooki_argv_cantidad`.

Ninguno de los dos es grave, pero los dos cuestan un ciclo de compilación cada uno, y el segundo es la clase de
choque que solo se ve al compilar.

**Batería: 121 casos, 0 bytes.**

## [1.0.97] — 2026-12-10


### Sprint 225 — El CSV del ejemplo nunca llegó al repositorio (2026-12-10)

La 1.0.96 siguió fallando en CI, y esta vez el mensaje del ejemplo era explícito:

```
salida:   no se pudo leer: no existe el archivo
```

`.gitignore` excluye `ejemplos/*/*.csv`, y el fichero de datos del informe es un `.csv`. Estaba en disco y no en
git, así que la prueba pasaba en local y fallaba en CI.

Es la trampa clásica: **una prueba que depende de un fichero que no se versiona pasa siempre en tu máquina.** La
excepción ya está en `.gitignore`, con el motivo escrito al lado, y el `informe.txt` generado queda excluido.

## [1.0.96] — 2026-12-10


### Sprint 224 — La prueba de ejemplos, arreglada para CI (2026-12-10)

La 1.0.95 rompió CI en tres trabajos, y el registro lo dijo en una línea:

```
FALLO: 15-informe no da la salida esperada
```

No era el ejemplo: **el orden de un `Mapa` cambia entre plataformas**. En Windows salía Luis antes que Ana, y en
Linux al revés. El ejemplo es correcto; la prueba era demasiado estricta.

Ahora la comparación **no tiene en cuenta el orden de las líneas**, solo su contenido. Lo que un ejemplo demuestra
es su salida, no el orden en que un mapa la recorre.

Es la segunda vez en esta serie que una prueba falla por algo que no es el código: la primera fue el caso del rango
en `0038`, que emitía cinco códigos en vez de uno.

## [1.0.95] — 2026-12-10


### Sprint 223 — El informe es un ejemplo, y los ejemplos se prueban (2026-12-10)

El informe de ventas que ha costado cuatro sesiones ya no vive en un directorio de trabajo: es
**`ejemplos/15-informe/`**, con su CSV y su salida esperada, y se ejecuta desde la raíz como los demás:

```
nooki ejecutar ejemplos/15-informe/principal.oki
```

### Y una prueba que faltaba

Los ejemplos **no se verificaban en CI**. El empaquetado solo mencionaba `01-hola` en el texto de bienvenida, y
nada comprobaba que siguieran funcionando. Ahora sí: `prueba_ejemplos` recorre `ejemplos/`, y cada uno que tenga
un `esperado.txt` se compila, se ejecuta y se compara su salida.

- Si un ejemplo no tiene `esperado.txt`, no se toca: hay ejemplos que necesitan ventana, red o datos del sistema.
- La comparación ignora los saltos de línea del final. Uno más o uno menos no cambia lo que el ejemplo demuestra,
  y perseguirlos a mano es una pérdida de tiempo.
- El test fija su directorio de trabajo en la raíz, porque los ejemplos usan rutas relativas a ella.

Suites: **19** (antes 18). Batería: **120 casos, 0 bytes.**

## [1.0.94] — 2026-12-09


### Sprint 222 — Los tres fallos de memoria, y el informe funciona (2026-12-09)

La sesión empezó con un programa de 130 líneas que no compilaba. Ahora **compila, ejecuta, da los números
correctos y escribe su fichero**:

```
INFORME DE VENTAS

Luis: 17,25 en 2 ventas (media 8,625)
Ana: 125,49 en 2 ventas (media 62,745)

lineas buenas: 4, malas: 2
```

Para llegar ahí hicieron falta **tres arreglos**, y los tres son el mismo error conceptual: **una vista
disfrazada de valor** o **un valor compartido que no debía compartirse**.

#### 1. El ligado de `coincide` era una vista

```c
nooki_texto dentro = __nooki_v0.datos.Bien_carga;   // misma memoria que el valor examinado
```

El valor examinado se libera al terminar el `coincide`, así que `dentro` quedaba colgando. Ahora se copia con
`nooki_texto_copiar` y se registra para liberarlo.

#### 2. `nooki_texto_asignar` compartía el búfer

El fallo de verdad, el que se llevaba por delante el programa:

```c
nooki_texto_asignar(&(cual), dentro);   // *destino = nuevo  → mismo búfer
nooki_texto_soltar(&dentro);            // libera lo que `cual` usa
```

`asignar` copiaba la **estructura** y compartía el búfer, así que el `soltar` del origen dejaba al destino
apuntando a memoria libre.

Probé primero una **copia profunda** en `asignar`: era correcta, pero **rompía la batería** con 28 casos y 745 bytes
de fugas nuevas. La solución buena es la que dicta el modelo de propiedad: **asignar mueve**. El generador emite
ahora `nooki_texto_vaciar(&origen)` después de asignar, que vacía el origen **sin liberar** porque el valor ya lo
tomó otro. Ni doble `free` ni fuga.

#### 3. Un literal con escape pasado por préstamo se escapaba dos veces

```c
&(nooki_texto){(char*)"\\n", ...}   // barra y ene, dos caracteres
```

Faltaba `desescapar` antes de `escapar_c`, el mismo paso que sí hace el caso de un texto normal. Por eso
`textos.dividir(&t, "\n")` devolvía una sola pieza: buscaba una barra literal.

### Lo que esto deja aprendido, y escrito en la guía

Tres fallos, tres veces el mismo patrón. La regla que ya está en `GUIA_DEL_DESARROLLADOR.md`, con una fila nueva:
**donde se copie un `nooki_texto`, tiene que haber un `copiar` o un `vaciar` explícito; copiar la estructura es
compartir la memoria.**

### Batería

**120 casos medidos, 0 bytes.** Caso nuevo `0141-coincide-copia`, que fija el ligado.

## [1.0.93] — 2026-12-09


### Sprint 221 — El ligado de `coincide` ya es una copia (2026-12-09)

Con el informe de ventas por fin ejecutándose, `AddressSanitizer` dio la pila exacta del doble `free`:

```
double-free in nooki_texto_soltar
  called from nooki_lectura_soltar   (main:2615)
  and previously from main            (main:2614)
```

El `caso Bien(dentro) => { contenido = dentro }` generaba:

```c
nooki_texto dentro = __nooki_v0.datos.Bien_carga;   // copia superficial: misma memoria
```

El valor examinado se libera al terminar el `coincide`, así que `dentro` quedaba apuntando a memoria liberada. Ahora
se genera una **copia propia** y se registra para liberarla:

```c
nooki_texto dentro = nooki_texto_copiar(__nooki_v0.datos.Bien_carga);
```

Es la **tercera vez** en esta serie que aparece el mismo patrón: *una vista disfrazada de valor*. Las otras dos
fueron `retornar f.nombre` (1.0.61) y el texto de un miembro opcional.

### Lo que queda: el doble `soltar` de una variable asignada dentro de un `coincide`

Con un `coincide` que asigna a una variable de fuera, el C sigue soltándola **dos veces**:

```c
else if (__nooki_v0.etiqueta == 1) {
    nooki_texto motivo = nooki_texto_copiar(__nooki_v0.datos.Mal_motivo);
    nooki_texto_soltar(&cual);
    nooki_texto_soltar(&cual);      // ← segunda vez
}
```

Añadí una guarda en `registrar_liberable` para que un mismo nombre no se registre dos veces en un ámbito. Es
necesaria pero **no suficiente**: al menos un sitio empuja la lista de liberables directamente, sin pasar por ella.
Esa es la pista para la próxima sesión, y el `grep` de `liberables.push_back` la da en un minuto.

**No añadí un caso de conformidad** para esto: el que escribí como prueba fallaba, y meter un caso que el
compilador no pasa habría roto la batería. Queda la reproducción en el historial.

## [1.0.92] — 2026-12-08


### Sprint 220 — Tres fallos del programa real, con reproducción mínima (2026-12-08)

Seguí con el informe de ventas hasta que **compiló y ejecutó**. Ahí aparecieron tres cosas que no son límites de
diseño sino fallos, y las tres tienen reproducción de pocas líneas.

#### 1. `textos.dividir` no parte por un separador que sea un literal con escape

```nooki
usar textos

funcion principal() -> entero {
    variable t = "a\nb\nc"
    variable partes = textos.dividir(&t, "\n")
    imprimir(partes.largo())        // 1, debería ser 3
    retornar 0
}
```

| Separador | Resultado |
|---|---|
| `"\n"` literal | **1 parte** (mal) |
| `"-"` literal | 3 partes (bien) |
| `variable salto = "\n" + ""` | 3 partes (bien) |

`buscar` sí encuentra el salto cuando el separador es una variable, y `"\n"` como variable mide 1. El fallo está
en cómo se pasa un **literal con escape** como argumento prestado.

#### 2. El programa corrompe el montículo al salir

El informe compila y produce su fichero, pero termina con `0xC0000374` (montículo corrupto). En el C generado,
`informe` y `contenido` reciben `nooki_texto_soltar` **varias veces**, en ámbitos distintos: el registro de
liberables acumula el mismo nombre al declararlo y al reasignarlo.

Es un problema de fondo del generador: **cada camino de salida emite sus liberaciones, y el registro no distingue
los nombres ya soltados en ese camino**. Añadí una deduplicación por emisión, que es necesaria pero no suficiente:
la corrupción sigue.

#### 3. La propia biblioteca estándar tiene un doble `soltar`

En el C de `textos.reemplazar` aparece `nooki_texto_soltar(&resto)` **dos veces** al final. Es el mismo patrón, en
el código que se compila desde `compilar.cpp`.

### Y una corrección a mí mismo

Ayer dije que la guía no explicaba cómo sacar el contenido de un `lectura`. **Sí lo explica**: `GUIA_DEL_USUARIO.md`
tiene dos ejemplos con `coincide`. El fallo era mío al leer el módulo, no de la documentación.

## [1.0.91] — 2026-12-08


### Sprint 219 — El `NOK4001` del programa real, arreglado (2026-12-08)

El fallo que encontró el informe de ventas está cerrado. La causa no era el `para` ni el rango:

```nooki
variable claves = totales.claves()      // Mapa<texto, flotante>
variable quien = claves.obtener(i)      // el verificador no sabía que es texto
informe = informe + quien               // NOK4001: se esperaba «entero»
```

`Mapa.claves()` devuelve un `Vector<texto>`, pero el verificador solo deducía el tipo de retorno de las
**funciones declaradas**, no de los **métodos de instancia**. Así que `claves` quedaba sin tipo, `obtener` daba
`Desconocido`, y la suma `texto + desconocido` caía al caso de los enteros.

Dos arreglos, los dos pequeños:

1. Una declaración `variable x = algo.claves()` marca `x` como vector de textos.
2. `+` concatena si **un** lado es texto y el otro desconocido. Antes exigía que lo fueran los dos.

Caso nuevo `0140-concatenar-desconocido`. **Batería: 118 casos, 0 bytes.**

### Lo que el programa encontró después, y no está arreglado

Seguí con el informe y aparecieron tres límites más. Ninguno es un fallo; son cosas que no existen:

| Lo que intenté | Qué pasa |
|---|---|
| `funcion venta_de(...) -> venta?` | Un **opcional de una clase con campos** no se genera: `nooki_opcional_venta` no existe. Opcionales solo de primitivas |
| `funcion venta_de(...) -> venta` | Una función no puede **devolver una clase por valor**: el generador espera un `nooki_venta*` y recibe el objeto |
| `leido.contenido()` sobre un `lectura` | El enum de `archivo` no tiene ese método; no encontré en la referencia cuál usar |

Los tres son **decisiones de diseño pendientes**, no descuidos: opcionales de clases, devolución por valor y la
forma de sacar el contenido de un `lectura`.

### Un detalle que vi de pasada

En el caso del `para`, el C generado suelta `informe` **dos veces** (`nooki_texto_soltar(&informe)` repetido). No
llegó a ejecutarse porque la compilación fallaba antes, pero es un doble `free` esperando. Queda anotado.

## [1.0.90] — 2026-12-07


### Sprint 218 — Un programa real, y un fallo de verdad (2026-12-07)

Dejé las funciones nuevas y escribí lo que llevaba tres sesiones recomendando: un programa que use el lenguaje de
verdad. Es un informe de ventas: lee un CSV, valida líneas, agrupa por vendedor con un `Mapa`, calcula medias y
escribe un fichero. Usa clases, propiedades, opcionales, textos, vectores, mapas, `archivo` y `csv`.

**Encontró tres cosas, y una es un fallo.**

#### 1. La API de los textos no se descubre donde uno la busca

Mi primera versión usaba `textos.recortar`, `textos.largo` y `textos.caracter_en`, y las tres no existen. Lo que
hay son **métodos** del `texto`: `recortar()`, `largo()`, `caracter(i)`, y están documentados en
`REFERENCIA_DEL_LENGUAJE.md`, no en `biblioteca.md` (que solo lista las firmas de los módulos).

**No es un fallo del lenguaje, es un problema de descubrimiento**: quien escribe `textos.` no encuentra lo que
busca. Un índice de «¿cómo hago X?» en la guía del usuario lo resolvería.

#### 2. `archivo.leer` devuelve un `lectura`, no un texto

Correcto y bien diseñado, pero no está en el primer sitio donde uno mira. Es la misma observación.

#### 3. Un fallo real: reassignar un texto dentro de un `para` con un rango calculado

Reducido a esto:

```nooki
variable totales = Mapa<texto, flotante>.nuevo()
totales.insertar("ana", 2.5)
variable claves = totales.claves()
variable informe = "INFORME"

para (i en 0..claves.largo()) {
    variable quien = claves.obtener(i)
    informe = informe + quien          // NOK4001: se esperaba «entero»
}
```

- Con `para (i en 0..2)` y el mismo cuerpo: **funciona**.
- Con `mientras` y el mismo cuerpo: **funciona**.
- Con `0..claves.largo()`: **falla**, y el error señala el lado izquierdo de la suma (`informe`), como si el
  verificador creyera que `informe` es un `entero`.

Queda anotado con la reproducción. La diferencia entre el caso que va y el que no es **el rango**: `0..2` frente
a `0..claves.largo()`. Es por ahí donde hay que empezar.

### Lo que sí funcionó a la primera

Clases con campos y propiedades, `Mapa` con `insertar`/`obtener`/`claves`, opcionales de texto con `??` y
comparación con `nulo`, `textos.dividir`, `textos.de_flotante`, `archivo.escribir`, y el operador `para` en su
forma normal. Todo eso se comportó.

## [1.0.89] — 2026-12-07


### Sprint 217 — Alias de tipo (2026-12-07)

```nooki
tipo Dinero = flotante
tipo Nombre = texto
tipo Contador = entero

funcion total(precio: Dinero, cuantos: Contador) -> Dinero {
    retornar precio * (cuantos como flotante)
}

variable quien: Nombre = "Ana" + ""
```

`tipo Apodo = <tipo>` da un nombre nuevo a un tipo y vale en cualquier sitio donde se escriba un tipo: variables,
parámetros y devoluciones. Se resuelve en el verificador y en el generador, así que el C lleva el tipo de verdad.

Caso nuevo `0139-alias-de-tipo`. **Batería: 117 casos, 0 bytes.**

### Tres sitios del verificador, no uno

No basta con resolver el alias en la comprobación de tipos: hay que resolverlo también **al declarar** el
parámetro (si no, la aritmética lo trataba como `entero`) y en «¿es un tipo válido?». Fue el mismo patrón de
siempre: **el tipo se consulta en más de un sitio**.

## [1.0.88] — 2026-12-07


### Sprint 216 — `exportar constante` (2026-12-07)

La constante de nivel superior entró en la 1.0.87, pero **exportada** seguía dando `NOK2002`: el `exportar` se
resuelve en una rama del parser distinta, y esa rama no conocía `constante`.

```nooki
exportar constante SALUDO = "hola"
constante PI = 3

imprimir(SALUDO)   // hola
```

Ahora sí, y el caso `0138-constantes` las usa las dos formas. **Batería: 117 casos, 0 bytes.**

## [1.0.87] — 2026-12-07


### Sprint 215 — Constantes de nivel superior (2026-12-07)

`constante` funcionaba **dentro** de una función, pero no arriba: `constante PI = 3` en la raíz de un archivo daba
`NOK2002`. Ahora sí:

```nooki
constante PI = 3
constante SALUDO = "hola"
constante RATIO = 1.5
constante ACTIVO = verdadero
```

Solo se admite un **literal** (entero, flotante, texto o booleano): así el valor se conoce al compilar y el C
puede declararlo como global estático. Un texto apunta a su literal, que ya es estático, así que **no reserva ni
hay que liberar nada**.

Caso nuevo `0138-constantes`. **Batería: 116 casos, 0 bytes.**

### Lo que no entra: `exportar constante`

`exportar constante X = …` sigue dando `NOK2002`: el `exportar` se resuelve en otra rama del parser y no
encontré el anclaje en el tiempo de esta sesión. La constante **sin** visibilidad funciona; la exportada, no.

## [1.0.86] — 2026-12-07


### Sprint 214 — La cadena de tres con llamada ya no fuga (2026-12-07)

La fuga que encontré al escribir el caso de `propiedad`, cerrada:

```nooki
retornar *nombre + " (" + textos.de_entero(30) + ")"   // antes: 3 bytes
```

Una cadena de **tres o más** piezas con una **llamada** dentro emite `concatenar_n` con el temporal de la llamada
en el array, y nadie lo liberaba. Ahora ese array lleva una **máscara** de qué piezas son propias, y
`nooki_texto_concatenar_n_soltando` las suelta después de concatenar:

```c
nooki_texto_concatenar_n_soltando((nooki_texto[]){ a, f(), c }, 3,
                                  (const unsigned char[]){ 0, 1, 0 });
```

Sin llamadas se sigue usando la versión simple, que no tiene nada que soltar.

Caso nuevo `0137-cadena-con-llamada`. **Batería: 115 casos, 0 bytes.**

### El preludio, otra vez

El ayudante nuevo llamaba a `nooki_texto_soltar` y lo puse antes de su definición: `implicit declaration`. Es la
**tercera** vez que tropiezo con el orden del preludio en esta serie. Movido detrás de `soltar`, junto a los otros
que sueltan temporales.

## [1.0.85] — 2026-12-07


### Sprint 213 — `propiedad` (2026-12-07)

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

si (p.mayor_edad) { ... }   // se lee como un campo
imprimir(p.decada)          // 3
```

La especificación lista `propiedad` (con `obtener` y `establecer`) pero **no define la sintaxis**, así que la
elegí mínima y coherente: `propiedad nombre: T { … }` es un **getter** que se lee como un campo. Las palabras
`obtener`/`establecer` quedan para cuando haya setters.

Es un método normal en el AST, con una marca; el generador lo resuelve en la lectura de miembro y en el tipo.

Caso nuevo `0136-propiedad`.

### Un fallo encontrado de paso, que no es de esta función

Al escribir el caso con una propiedad de texto me topé con una fuga que **ya existía**: una cadena de **tres o
más** piezas con una **llamada** dentro emite `nooki_texto_concatenar_n` con el temporal de la llamada en el
array, y nadie lo libera (3 bytes en el ejemplo mínimo).

Es la misma familia que el `f() + "x"` de dos piezas, que sí está resuelto; la variante de tres o más, no. El caso
de `propiedad` usa propiedades de tipo valor para no depender de eso, y la fuga queda anotada. No rompe la
barrera porque ningún caso de la batería tenía esa forma hasta hoy.

## [1.0.84] — 2026-12-06


### Sprint 212 — `estatico`, y el receptor «nombre de clase» (2026-12-06)

```nooki
clase matematicas {
    publico estatico funcion doble(n: entero) -> entero {
        retornar n * 2
    }
}

imprimir(matematicas.doble(21))   // 42
```

Un método `estatico` no lleva `este`, no entra en la tabla virtual, y se llama con el **nombre de la clase**.

### La pieza que hacía falta, y que sirve para más

El trabajo de verdad no era el `estatico`: era **resolver el receptor «nombre de clase»**, porque `matematicas`
no es una variable. Había que tocar **cuatro** sitios, y todos son el mismo patrón que ya existía para los
módulos (`matematicas.cuadrado(7)`):

1. Parser: aceptar `estatico` antes de `funcion` y marcarlo.
2. Verificador: un identificador que nombra una **clase** no es «no declarado» cuando se usa como receptor.
3. Generador, la llamada: `nooki_Clase_metodo(args)`, sin objeto, y error claro si el método no es estático.
4. Generador, el tipo: el de la llamada es el que declara el método.

Caso nuevo `0135-estatico`, con un método estático, otro estático y uno normal en la misma clase.

**Batería: 113 casos, 0 bytes.**

### Lo que esto deja abierto

`propiedad` y `constructor` comparten el mismo trabajo de resolución y podrían caer en una sesión parecida.

## [1.0.83] — 2026-12-06

### Sprint 211 — `implementar` (2026-12-06)

La especificación lista **las dos** formas, `implementar` (entre las declaraciones) e `implementa` (entre las de
OOP), y el parser solo aceptaba la segunda:

```nooki
clase persona implementar saludable {
    publico funcion saludar() -> texto { retornar "hola" + "" }
}
```

Ahora son sinónimos. Caso nuevo `0134-implementar`.

### Y un alto en el camino: `estatico` no es pequeño

Empecé por `estatico` (lo puse como el más pequeño de los que quedan) y me encontré con que no es un cambio de
parser: `Clase.metodo()` exige que el generador distinga **un receptor que es un nombre de clase** de uno que es
una variable, que es exactamente el enredo que costó tres sesiones con `?.`. Lo dejo para una sesión propia, sin
tocar nada.

`implementar` sí era de una línea, y es lo que ha entrado.

## [1.0.82] — 2026-12-06

### Sprint 210 — `caracter` (2026-12-06)

```nooki
variable letra: caracter = 'a'
variable nueva_linea = '\n'

imprimir(letra)          // 97
imprimir(nueva_linea)    // 10
si (letra == 'a') { ... }
```

Un carácter es su **punto de código**, y `imprimir` saca el número. Así no hay que escapar nada al generar el C,
y se compara y se opera como un entero. Caben los escapes (`\n`, `\t`, `\r`, `\0`, `\\`, `\'`).

Caso nuevo `0133-caracter`. **Batería: 112 casos, 0 bytes.**

### Un detalle de la prueba que había que cambiar

`prueba_compilador` tenía un caso que **esperaba el fallo** (`NOK6003`) con el comentario «todavía no se traduce».
Ahora comprueba que compila y enlaza. Es la primera vez en la serie que una prueba tenía que cambiar porque la
funcionalidad **llegó**, no porque estuviera mal.

## [1.0.81] — 2026-12-06

### Sprint 209 — Dos diagnósticos más con caso (2026-12-06)

La cobertura de diagnósticos pasa de **42 a 44 de 47**:

- `0045-rango-encadenado`: `para (i en 1..2..3)` da `NOK2005`.
- `0046-puntero-fuera-de-inseguro`: `reservar(8)` fuera de `inseguro` da `NOK3013`.

El caso del rango emite **cinco** códigos —`NOK2005` y cuatro de cascada—, y la conformidad compara el multiset
exacto, así que `esperado.txt` los lleva todos. Es el mismo detalle que ya me mordió con `0038`.

### Los tres que quedan, y por qué

| código | por qué no tiene caso |
|---|---|
| `NOK2001` (`PARENTESIS_SIN_CERRAR`) | **nunca se emite**: un `)` que falta sale como `NOK2002`. El código existe pero el parser no lo usa |
| `NOK6001` (`SIN_COMPILADOR_C`) | depende de la máquina: hace falta un entorno sin `cc` |
| `NOK6002` (`FALLO_COMPILADOR_C`) | es un fallo del C generado: solo se dispara con un bug, y probarlo exigiría inyectar uno |

Ninguno se puede cubrir con un caso de conformidad honesto.

## [1.0.80] — 2026-12-06

### Sprint 208 — `importar` y `exportar` (2026-12-06)

La especificación usa `importar` y `exportar`, y Nooki solo entendía `usar` y `publico`. Ahora las dos formas
existen:

```nooki
importar matematicas.{doble, triple}   // también `importar matematicas`

exportar funcion doble(n: entero) -> entero { retornar n * 2 }
```

- `importar` hace lo mismo que `usar`; con `{a, b}` se carga el módulo entero y las comprobaciones de nombres
  avisan si algo no existe.
- `exportar` es `publico`.
- `importar x como y` da `NOK2004` claro con la alternativa: se llama `x.funcion`, sin alias.

Caso nuevo `0132-importar`, con su módulo al lado. **Batería: 110 casos, 0 bytes.**

### Lo que sigue sin estar

`modulo` (declaración de módulo en el archivo), `tipo` y `implementar`. `usar`/`importar` cubren la carga de
módulos, que es lo que se usa a diario.

## [1.0.79] — 2026-12-05

### Sprint 207 — `interfaz` (2026-12-05)

La especificación dice, en el apartado 9.4, que **`rasgo` e `interfaz` son sinónimos** (ADR-013). `rasgo` ya
funcionaba; `interfaz` daba `NOK2002`. Ahora son la misma cosa:

```nooki
interfaz saludable {
    funcion saludar() -> texto
}

clase persona implementa saludable {
    publico nombre: texto

    publico funcion saludar() -> texto {
        retornar "hola " + este.nombre
    }
}

variable s: &saludable = &p
imprimir(s.saludar())     // hola Ana
```

Caso nuevo `0131-interfaz`. Todo el aparato de rasgos (tablas, `implementa`, referencias `&Rasgo`) sirve igual,
porque es el mismo nodo.

**Nota:** la tabla de deuda listaba `interfaz` con `modulo`, `importar` y `exportar` como «reservadas, sin
parser». Era cierto para esas tres; para `interfaz` era un sinónimo a medio conectar.

## [1.0.78] — 2026-12-05

### Sprint 206 — `?.` hecho (2026-12-05)

```nooki
estructura persona {
    publico nombre: texto
    publico edad: entero
}

variable nadie: persona? = nulo
variable ana: persona? = persona { nombre: "Ana" + "", edad: 30 }

imprimir(nadie?.edad ?? 0)                // 0
imprimir(ana?.edad ?? 0)                  // 30
imprimir(ana?.nombre ?? "sin nombre")     // Ana
si (nadie?.edad == nulo) { ... }          // no hay edad
```

**Seis piezas**, y las dos que faltaban eran las que la sesión anterior dejó escritas: la **declaración
adelantada** del `_soltar` de la estructura (para que el opcional pueda liberar su valor) y la **guarda de
propiedad** que solo incluye los opcionales con memoria de verdad —texto y estructuras con dueño, **no** los
numéricos, que no tienen nada que liberar.

Caso nuevo `0130-acceso-opcional`. **Batería: 108 casos, 0 bytes.**

### El patrón, una vez más

La guarda de propiedad (`emitir_declaracion`) ha sido el tropiezo en **cuatro** funciones distintas: la tabla
virtual, los opcionales, el `?.` y otra vez el `?.`. Siempre lo mismo: el tipo nuevo no estaba en la condición de
entrada, o su rama se añadía antes de la cadena que la sobrescribe.

## [1.0.77] — 2026-12-05

### Sprint 205 — `?.` funcionó, y luego se paró en el `_soltar` (2026-12-05)

Con el mapa de tipos delante y el volcado del C de una declaración inferida, `?.` **funcionó**:

```
variable ana: persona? = persona { edad: 30 }
imprimir(ana?.edad ?? 0)                  // 30
imprimir(ana?.nombre ?? "sin nombre")     // Ana
imprimir(nadie?.nombre ?? "sin nombre")   // sin nombre
si (nadie?.edad == nulo) { ... }          // no hay edad
```

Cuatro piezas eran necesarias, y esta vez salieron todas:

1. El `typedef` del opcional por estructura.
2. El ternario que emite `p?.campo`.
3. Enrutar `MiembroOpcional` a `miembro()` en el despachador de expresiones.
4. **La que faltaba desde el principio:** traducir el tipo C del campo a su opcional —
   `long long` → `nooki_opcional_entero`, no `nooki_opcional_long long`. Sin eso, el C generado era inválido y el
   diagnóstico culpaba a `imprimir`.

### Y dónde se paró

Con texto de por medio queda un liberable: el opcional de una estructura con `texto` debe soltar su valor, y su
`_soltar` se define **después** del `typedef` del opcional. Hace falta una **declaración adelantada**
(`static void nooki_ficha_soltar(nooki_ficha* valor);`); sin ella el C no compila en `0089`, `0105`, `0113` y
`0115`. Además, las clases y las enumeraciones no deben llevar opcional.

Revertido al estado de la 1.0.76, con todo eso escrito. Es la tercera reversión de `?.`, pero ya no queda
ninguna pieza por descubrir: queda una declaración adelantada y un filtro.

## [1.0.76] — 2026-12-05

### Sprint 204 — El mapa de las funciones de tipo (2026-12-05)

Antes de reintentar `?.` hice lo que debí hacer hace tres sesiones: **mapear** cómo decide el generador los tipos.
Son **cinco** funciones, y confundirlas ha costado tres intentos fallidos.

| función | qué recibe | quién la usa |
|---|---|---|
| `tipo_de(Expresion)` | un nodo del AST | **83 sitios**, entre ellos el despacho de `imprimir` |
| `tipo_declarado_c(string_view)` | un tipo **escrito** (`texto?`, `&persona`) | 40 sitios: declaraciones, parámetros, devoluciones |
| `tipo_de_parametro_c(string_view)` | un tipo escrito, en posición de parámetro | 15 sitios |
| `tipo_c(string_view)` | un tipo escrito, en la tabla del runtime | 5 sitios |
| `tipo_estructura(string_view)` | un nombre declarado | 18 sitios |

**Regla:** si el tipo viene del **usuario** (anotación), es `tipo_declarado_c`; si viene de una **expresión**, es
`tipo_de`. Casi siempre hay que tocar las dos.

### `?.`: la mitad que faltaba, y el punto exacto donde se atasca

Con el mapa se avanzó una pieza más: `MiembroOpcional` hay que **enrutarlo a `miembro()`** en el despachador de
expresiones, no solo añadirlo como caso de tipo.

Lo que sigue trabando: el tipo que **deduce** una declaración sin anotación (`variable e = p?.campo`) no es el que
luego ve `??`, así que `imprimir(e ?? 7)` no encuentra cómo imprimir. Revertido, con el punto exacto escrito.

## [1.0.75] — 2026-12-05

### Sprint 203 — `?.`: dos tercios, y el tercero identificado (2026-12-05)

El intento de `?.` avanzó dos de sus tres piezas:

1. **Opcional por estructura**: `persona?` ya tiene representación (`typedef { int hay; nooki_persona valor; }`),
   emitida para cada estructura declarada.
2. **La expresión**: `p?.campo` se emite como un ternario que devuelve el opcional del campo,
   `(p.hay ? (nooki_opcional_entero){ 1, p.valor.edad } : (nooki_opcional_entero){ 0 })`, con copia cuando el
   campo es un texto.

Lo que falló: el **tipo** de `p?.campo` no llega al manejador de `imprimir`, que se queja de que no sabe imprimir
el valor. La sospecha es que hay **dos funciones de tipos** en el generador (`tipo_de` y `tipo_c_de`) y la que
consulta el `imprimir` no es la que amplié.

Revertido, con la pista escrita en la guía. Es la misma clase de problema que la tabla virtual y los opcionales:
el generador decide el tipo en más de un sitio, y hay que tocar **todos**.

## [1.0.74] — 2026-12-03

### Sprint 202 — El control de hardware ya estaba (2026-12-03)

Iba a implementar los punteros crudos `*T` y el caso `0086-punteros` ya los cubre con otra forma:

```nooki
inseguro {
    variable p = reservar(64)
    escribir_en(p, 0, 42)
    escribir_flotante_en(p, 16, 2.5)
    variable posicion = direccion_de(p)
    variable q = desde_direccion(posicion)
    escribir_en(q, 0, 1)        // y se ve por la otra referencia
}
```

Reservar memoria, escribir y leer enteros y flotantes por desplazamiento, tomar la dirección y volver a usarla con
**aritmética de punteros real**. Eso es el control de hardware que prometía la visión del proyecto, y está hecho y
probado desde antes de la 1.0.0.

Lo que falta es **azúcar sintáctico**: escribir `*entero` en vez de `Puntero`. No una capacidad.

### Cuarta corrección de la misma tabla

Van cuatro: los escapes, `Vector<flotante>`, `inseguro`/`asm!` y ahora los punteros. La tabla se escribió en la
1.0.0 y nunca se revisó; la auditoría del sprint anterior la arregló a medias y **me quedé corto** en esta fila
porque leí «punteros crudos `*T`» y asumí que no había memoria manual.

La lista real queda en cinco puntos, y el primero ya no es de hardware.

## [1.0.73] — 2026-12-03

### Sprint 201 — La tabla de deuda, revisada contra el binario (2026-12-03)

Tres veces en esta serie fui a implementar algo que la tabla daba por pendiente y ya estaba. Así que la revisé
entera, **probando cada fila** con un programa pequeño:

| La tabla decía | Realidad |
|---|---|
| `??` no se traduce | **funciona** (1.0.70) |
| `nulo` sin tipo opcional | **funciona** con los cuatro opcionales |
| `nooki probar`/`verificar` no cargan el manifiesto | **hecho** (1.0.68) |
| `nooki documentar` sin métodos | **hecho** (1.0.67) |
| 6 códigos NOK sin caso | **5**: `NOK2001`, `NOK2005`, `NOK3013`, `NOK6001`, `NOK6002` (42 de 47 con caso) |

Y lo que **sí** es cierto, confirmado con programas que fallan como está escrito: `caracter` y `'a'` (no),
`interfaz`/`modulo`/`constructor`/`propiedad`/`estatico` (no, `NOK2002`), método heredado en una estructura (falla
en el C generado), `?.` (no).

La lista de «dónde empezar» queda en cinco puntos de verdad, y los dos primeros son los punteros crudos y `?.`.

## [1.0.72] — 2026-12-03

### Sprint 200 — `inseguro` y `asm!` ya estaban (2026-12-03)

Iba a implementarlos y me encontré con que **ya funcionan, con casos**:

- `0048-inseguro`: dentro de `inseguro { }` la aritmética **deja de comprobarse**; `9223372036854775807 + 1`
  se envuelve en vez de detener el programa.
- `0018-asm-fuera-de-inseguro`: `asm!` fuera de `inseguro` es un error.
- `asm!("nop")` emite `__asm__ __volatile__("nop");` en GCC, Clang y MinGW, y un `#error` claro en los demás.

La tabla de deuda decía «`inseguro` y `asm!` | grande | abierto». **Era falso**, y es la tercera entrada obsoleta
que encuentro en esta serie.

### Lo que sí falta: punteros crudos

```nooki
variable p: *entero = &x   // NOK3003: no existe ningún tipo «*entero»
```

La especificación dice que `*T` es el tipo de puntero crudo «solo en `inseguro`». Hoy **no existe**, ni dentro ni
fuera. Es lo único que queda de la válvula de escape, y ahora está anotado como tal en vez de mezclado con
`inseguro`/`asm!`.

## [1.0.71] — 2026-12-03

### Sprint 199 — Los cuatro opcionales primitivos (2026-12-03)

```nooki
variable precio: flotante? = nulo
variable descuento: flotante? = 2.5
imprimir(precio ?? 0.0)        // 0
imprimir(descuento ?? 0.0)     // 2,5

variable activo: booleano? = nulo
si (activo ?? falso) { ... }   // inactivo
```

`flotante?` y `booleano?` entran en el mismo molde que `texto?` y `entero?`: un `typedef` con `{ hay, valor }`,
su función `_o` para `??`, y el mapeo del tipo de dentro en el generador. Caso nuevo `0129-opcionales-numericos`.

**Los cuatro tipos primitivos ya tienen opcional.** Queda `?.`.

### `?.`: comprobado, no entra todavía

```nooki
variable p: persona? = nulo
imprimir(p?.nombre ?? "sin nombre")   // NOK6003
```

El parser lo acepta, pero el generador no lo traduce, y el motivo es de fondo: `?.` **solo tiene sentido sobre un
opcional de estructura** (`persona?`), y los opcionales solo existen para los cuatro primitivos. Mientras eso no
exista, `??` cubre el caso de «valor o defecto». Queda escrito en la guía con esa dependencia.

## [1.0.70] — 2026-12-02

### Sprint 198 — Tipos opcionales, de verdad (2026-12-02)

```nooki
variable ninguno: texto? = nulo
variable lleno: texto? = "Ana" + ""

imprimir(ninguno ?? "sin nombre")   // sin nombre
imprimir(lleno ?? "sin nombre")     // Ana

si (ninguno == nulo) { imprimir("no hay valor") }

funcion buscar(pista: texto) -> texto? { ... }
```

`texto?` y `entero?` funcionan de punta a punta: `nulo`, `??`, `== nulo` y `!= nulo`, en variables, parámetros
y devoluciones. En C son una estructura `{ hay, valor }`, y el opcional de texto es dueño de su valor cuando lo
hay. **Batería de memoria: 107 casos, 0 bytes.**

### Lo que costó, y el patrón que se repitió

Siete tropiezos, y **tres del mismo tipo**: el registro de liberación se ponía en una rama que luego otra
sobrescribía, o en un bloque que no se ejecutaba porque el tipo no estaba en la condición de entrada. Es el mismo
error que me costó cinco intentos con la tabla virtual. La lección, escrita en el CHANGELOG y en la guía: en
`emitir_declaracion` hay **una cadena de condiciones** para elegir quién libera, y cualquier tipo nuevo tiene que
entrar al final **y** en la condición de entrada.

Caso nuevo `0128-tipos-opcionales`.

### Lo que falta de esto

`flotante?` y `booleano?` (es el mismo molde: un `typedef` y su `_o`), y el operador `?.`.

## [1.0.69] — 2026-12-02

### Sprint 197 — Un tipo opcional ya se explica (2026-12-02)

`variable t: texto? = nulo` daba `NOK2002: se esperaba «=» y se encontró «?»`, que no dice nada. Ahora:

```
error[NOK2004]: «un tipo opcional» todavía no está soportado
  --> programa.oki:2:22
  = ayuda: `texto?` significa «un texto o nada»; por ahora se escribe `texto` y se
           comprueba antes de usarlo
```

**Cómo salió, después de fallar dos veces:** puse la comprobación donde creía que pasaba el tipo y no se
ejecutaba. La clave fue **instrumentar**: una marca que emitía un error incondicional al final de
`analizar_tipo_texto` demostró que la función sí corría, y que en ese punto el token actual era el `?`. Con la
comprobación pegada a la marca, funcionó. Dos lecciones: la posición del `?` no era la que suponía, y un error
de plantilla (`«{construccion}»`) se arregla con `emisor_.error(...).parametro(...)`, no con `error_en`.

Caso nuevo `0044-tipo-opcional`.

**El soporte real sigue pendiente**: falta un tipo «valor o nada» en el verificador, el generador y el runtime.
Es la última promesa del lenguaje que queda, y ahora está anotada como tal.

## [1.0.68] — 2026-12-02

### Sprint 196 — El manifiesto, también en `verificar` y `compilar` (2026-12-02)

`nooki verificar` no leía `nooki.toml`, así que un programa que usaba una dependencia daba `NOK3008` («no se
encontró el módulo») aunque `nooki construir` lo compilara sin problema.

Ahora los tres comandos comparten la búsqueda: `buscar_manifiesto()` sube desde el archivo **y sus carpetas
padre** hasta encontrar el `nooki.toml`, y sus dependencias entran en la búsqueda de módulos. Se usa en
`verificar`, en `compilar` (y con él en `probar`).

Caso de CLI nuevo: un proyecto con `app/principal.oki` que hace `usar saludos` y un `nooki.toml` que declara la
dependencia en otra carpeta. Sin el manifiesto fallaría; ahora verifica bien.

### Y un intento que no entró: el diagnóstico de `texto?`

Quise que un tipo opcional diera `NOK2004` («no soportado») en vez del confuso `NOK2002`. Lo puse en los dos
parsers de tipo y **no llega**: el `?` queda sin consumir cuando el tipo ya se ha leído, y el error salta en la
declaración. Revertido, con la pista escrita en la guía: hay que mirar el orden de tokens de
`analizar_declaracion`, porque el sitio donde se comprueba el `?` no es el que se ejecuta.

## [1.0.67] — 2026-12-01

### Sprint 195 — La documentación dice la verdad (2026-12-01)

Tres de las entradas de la tabla de huecos de la guía **ya no eran verdad**, y el inventario de pendientes daba
por pendientes cuatro cosas terminadas. Comprobado contra el binario antes de tocarlo:

| Decía | Es |
|---|---|
| Los escapes `\n`, `\t` se conservan literales | **funcionan** |
| `Caja<texto>` genera C inválido | diagnóstico limpio: `NOK2004` |
| `Vector<flotante>` se trata como enteros | **funciona** (`1,5`) |
| Paquetes con manifiesto: pendiente | hecho, con `nooki nuevo/construir/probar/verificar` |
| Casos para 10 códigos: pendiente | 41 de 47, con la causa de los 6 restantes |
| Conectar GitHub y la CI: pendiente | cinco trabajos en verde |
| Temporales de expresión: fuga | cerrado (1.0.63–1.0.64) |

Y en `DECISIONES.md` el inventario pasa a tener **estado** por fila, con lo hecho marcado y lo parcial dicho
como parcial: las bibliotecas de IA son `tensor`/`autograd`/`redes`/`tabla` **con matrices de enteros**, no el
alcance de pandas.

### `nooki documentar` y los métodos de clase

No los incluía, y el mensaje decía «ningún archivo expone nada con `publico`» aunque hubiera una clase con
métodos públicos. El motivo era más profundo que el comando: **el parser nunca marcaba los métodos como
públicos** — leía el `publico` en una variable local y `analizar_funcion()` no lo heredaba. Ahora sí, y el
comando los lista (y sigue dejando fuera los privados).

### Licencias canónicas (A-06)

El texto de Apache-2.0 ya estaba como `LICENCIA-APACHE.txt` (en español). Se añaden `LICENSE-APACHE` y
`LICENSE-MIT` con el texto **original en inglés**, que es el que comparan las herramientas (SPDX, `cargo`,
escáneres de dependencias). `LICENCIA.md` lo explica.

## [1.0.66] — 2026-12-01

### Sprint 194 — Tabla virtual para toda clase que herede (2026-12-01)

**Sale.** Después de cinco intentos, la última pieza del modelo de memoria: una clase **sin métodos virtuales**
pero dentro de una jerarquía ya tiene tabla, y liberar por la base suelta también los campos de la derivada.

```nooki
clase base { publico nombre: texto }
clase hija hereda base { publico apellido: texto }

funcion fabricar() -> base {
    retornar nuevo hija { nombre: "Ana" + "", apellido: "Perez" + "" }
}

variable g: base = fabricar()   // al morir `g` se libera `apellido`
```

El diseño que funcionó, y por qué:

1. `_nuevo` **no** toca `vtabla`. Referenciar la tabla desde ahí fue el primer fallo (`unknown type name`), y
   declararla adelantada fue el segundo (el puntero acababa en la definición vacía, y reventaba en Windows).
2. La construcción envuelve: `nuevo hija { … }` emite `nooki_hija_con_tabla(nooki_hija_nuevo(…))`, y ese
   envoltorio se emite **después** de la tabla, donde ya existe.
3. El `typedef` y el struct de la tabla se emiten para **toda raíz** de jerarquía, no solo para las que declaran
   métodos virtuales.
4. Al liberar, si la clase necesita tabla, se pregunta al objeto: `_soltar_virtual`.

### El duplicado que costó el quinto intento

`nooki_contador_soltar_virtual` salía dos veces. No era un problema de fases: era que **el bloque viejo de la
1.0.52 seguía en el archivo** y mi parche añadió otro al lado. Los dos eran correctos; sobraba uno. Con el viejo
fuera, todo encajó.

Caso nuevo `0127-destruccion-polimorfica`. **Cero fugas** siguen: `medidos: 105 · fallos: 0`.

## [1.0.65] — 2026-12-01

### Sprint 193 — Tabla virtual, cuarto intento: funcionó y faltó la deduplicación (2026-12-01)

El diseño del **envoltorio** salió por fin: `_nuevo` no toca `vtabla`, y la construcción emite
`<clase>_con_tabla(<clase>_nuevo(…))`, definida justo después de la tabla. Con eso, el programa mínimo de una
jerarquía **sin métodos virtuales** (`base` / `hija`) imprimió `Ana` y salió con código 0 — que es justo lo que
fallaba en la 1.0.54.

Lo que quedó fue la **deduplicación**: `nooki_contador_soltar_virtual` se emitía dos veces (`redefinition`). Y una
guarda con conjunto de instancia no lo evitaba, así que esa clase se visita dos veces con **objetos generadores
distintos** y los conjuntos no se comparten.

Revertido. El diagnóstico y los dos caminos (guarda de proceso, o una pasada única
`emitir_ayudantes_de_clases`) quedan en la guía, junto con los tres tropiezos anteriores.

## [1.0.64] — 2026-12-01

### Sprint 192 — Cero fugas (2026-12-01)

**La batería de memoria está a cero.** 105 casos medidos, **0 bytes**. `herramientas/memoria-base.txt` ya no
tiene ninguna entrada: cualquier fuga, en cualquier caso, hace fallar `--estricto`.

Los últimos 4 bytes eran `Compartido<ficha>.nuevo((nooki_ficha){ … })`: la celda guarda una copia y el compuesto
literal moría sin liberar su campo. Se resuelve materializando el temporal con nombre propio, igual que un
préstamo, y liberándolo al final de la sentencia.

Lo que antes lo impedía era un fallo mío: `liberables_de_sentencia_` **no se limpiaba** después de una
declaración, así que los temporales de una sentencia se volvían a declarar en la siguiente (tres
`__nooki_t0` seguidos). Ahora se liberan **y se olvidan** al cerrar la declaración.

El viaje entero, en la guía:

| release | casos | bytes |
|---|---|---|
| al empezar la serie | 21+ | ~900 |
| 1.0.50 | 21 | 71 |
| 1.0.53 | 8 | 53 |
| 1.0.55 | 3 | 21 |
| 1.0.60–1.0.61 | 2 | 8 |
| 1.0.63 | 1 | 4 |
| **1.0.64** | **0** | **0** |

## [1.0.63] — 2026-12-01

### Sprint 191 — El temporal prestado ya tiene dueño (2026-12-01)

`saludar(&nombre())`: el texto que devuelve la llamada se materializaba en un compuesto literal para poder
prestarlo, y nadie lo liberaba. Ahora la sentencia le da **nombre propio** y lo libera al terminar:

```c
nooki_texto __nooki_t0 = nooki_nombre();
nooki_saludar(&__nooki_t0);
nooki_texto_soltar(&__nooki_t0);
```

Es el punto 3.3 del modelo de propiedad, en su parte estricta: **solo lo que va detrás de un `&`**. Lo que se pasa
por valor ya lo libera el destinatario, y liberarlo otra vez corrompía el montículo — lo vi romper `0022`,
`0028` y `0029` antes de acotarlo.

**`0081-prestamo-llamada` pasa a limpio.**

| | 1.0.59 | 1.0.61 | ahora |
|---|---|---|---|
| Casos con fuga | 3 | 2 | **1** |
| Bytes | 20 | 8 | **4** |

### Lo que queda en `0115` (4 B) y por qué no entró

`Compartido<ficha>.nuevo((nooki_ficha){ … })` sí es un builtin que copia, así que el temporal se puede liberar.
Lo intenté y el contador de temporales se comparte con una emisión repetida de la declaración: salían **tres
declaraciones** de `__nooki_t0`. Revertido ese trozo. La solución es que el contador viva en la **sentencia**
(se reinicie al empezar), no en el generador.

## [1.0.62] — 2026-12-01

### Sprint 190 — Las dos formas exactas que quedan (2026-12-01)

Con el paso 0 hecho, la batería está en **2 casos y 8 bytes**, y las dos líneas culpables están identificadas en
el C generado y escritas en `MODELO_DE_PROPIEDAD.md`:

```c
/* 0115: un temporal de estructura pasado por valor */
nooki_compartido_ficha c = nooki_compartido_ficha_nuevo(
    (nooki_ficha){ .nombre = nooki_texto_concatenar(...), .edad = 30 });

/* 0081: un préstamo de una llamada */
saludar((&((nooki_texto[]){ nooki_nombre() })[0]));
```

Las dos son el mismo problema —un dueño temporal que sobrevive a su expresión— y las dos se resuelven con el
pre-paso de 3.3, cuyo sitio exacto (`TipoSentencia::Expresion`) y cuyos cuatro pasos quedan escritos.

No he tocado el generador en esta ronda: ese pre-paso necesita un mapa `Expresion* → nombre` que consulten dos
funciones y verificación caso por caso, y he preferido dejar el árbol en verde que meterlo a medias.

## [1.0.61] — 2026-11-30

### Sprint 189 — Una llamada ya devuelve algo fresco (2026-11-30)

`retornar crear("Ana" + "")` copiaba dos veces: la llamada ya devuelve algo con dueño, así que la copia dejaba el
original sin dueño. Ahora el `_copiar` de la devolución solo se pone cuando el valor **no** viene de una
construcción ni de una llamada.

**`0126-devolver-llamada` pasa a limpio.** Quedan `0081-prestamo-llamada` (4 B) y `0115-celda-ficha` (4 B).

| | 1.0.59 | 1.0.60 | ahora |
|---|---|---|---|
| Casos con fuga | 3 | 3 | **2** |
| Bytes | 20 | 12 | **8** |

### Y un error mío en el release anterior

La 1.0.60 se publicó con `herramientas/memoria-base.txt` **vacía**: generé el archivo en un proceso de PowerShell y
escribí la variable en otro, donde no existía. No rompía nada (una base vacía hace que cualquier fuga falle), pero
dejaba la barrera sin la lista de lo conocido. Regenerada en un solo proceso, y comprobada: `medidos: 105 ·
fallos: 0`.

## [1.0.60] — 2026-11-30

### Sprint 188 — Paso 0 hecho: los ayudantes, una sola vez (2026-11-30)

El bloqueo de las últimas rondas era que `_copiar`/`_soltar` de una estructura simple se emitían en **dos rutas**
según la fase, y al añadirlos en una salían duplicados (`redefinition of 'nooki_ficha_copiar'`).

Ahora hay registro compartido:

- `copias_emitidas_` lo consultan y lo llenan **las dos** rutas: la de instancias genéricas y el bucle de
  estructuras.
- `soltar_de_estructura_` hace lo mismo para `_soltar`, que nadie emitía para una estructura simple.
- El bucle de estructuras pide antes `emitir_copia_de` de sus campos, para que los vectores y mapas que lleva
  dentro tengan su copia.

Y con eso, por fin, los dos pasos que estaban esperando:

1. **Devolver una estructura es dueño nuevo**: `retornar` emite `<tipo>_copiar(...)`.
2. **El llamante registra el local** con `_soltar`, salvo cuando viene de `obtener` (vista).

Un tercer arreglo salió al probarlo: `retornar f.nombre` devolvía una **vista** del parámetro, que se liberaba al
salir de la función — corrupción del montículo en `0124`. Ahora un texto que sale de un miembro se copia.

| | antes | ahora |
|---|---|---|
| Casos con fuga | 3 | 3 |
| Bytes | 20 | **12** |

`0115-celda-ficha` pasa de 12 a 4 bytes. Quedan `0081-prestamo-llamada` y `0126-devolver-llamada`, las dos de 4.

## [1.0.59] — 2026-11-30

### Sprint 187 — El paso 0, y por qué se para aquí (2026-11-30)

Intenté generar `_copiar` y `_soltar` para estructuras simples, que es lo que bloquea todo lo demás. Se generan…
**duplicados**: `redefinition of 'nooki_ficha_copiar'`. La razón es que `emitir_copia_de` ya los emite, en la fase
de los cuerpos, cuando la estructura aparece dentro de un `Vector<ficha>` — y eso es justo `0089-vector-fichas`,
`0105-equipos` y `0113-mapa-en-ficha`, tres casos que hoy están en verde.

Revertido. El paso 0 queda descrito exactamente en `MODELO_DE_PROPIEDAD.md`: un conjunto
`estructuras_con_ayudantes_` que compartan las dos rutas de emisión.

### Por qué se para aquí

Es el **cuarto intento** en cuatro rondas, y los cuatro han fallado por el mismo motivo de fondo: la generación
del C está ordenada en fases (cuerpos antes que tipos) y los ayudantes de las estructuras se emiten en dos sitios
distintos según quién los pida antes. Cada parche de veinte minutos encuentra una faceta nueva del mismo problema
y desestabiliza casos que estaban bien — el de estructuras subió la batería de 16 a 51 bytes.

Esto no se arregla a parches: hay que sentarse con el conjunto compartido, el orden de las fases delante, y
verificar caso por caso. Queda escrito con el detalle suficiente para que la próxima sesión empiece por ahí.

## [1.0.58] — 2026-11-30

### Sprint 186 — El modelo de propiedad, por escrito (2026-11-30)

Los últimos arreglos de memoria se han hecho uno a uno, y los dos que quedan chocan siempre con la misma
pregunta: ¿este valor es una vista o un dueño? Así que antes de tocar el generador otra vez, queda escrito
`docs/guias/MODELO_DE_PROPIEDAD.md`: las cuatro clases de valor (dueño, vista, temporal, movido), los siete
invariantes, y el orden en que hay que cambiar las cosas.

### Y la red que faltaba: cuatro casos de devolución de estructura

El documento pedía un caso por cada forma de devolver una estructura **antes** de tocar nada. Están:

| caso | forma | estado |
|---|---|---|
| `0123-devolver-estructura` | construida en la función | limpio |
| `0124-devolver-campo` | un campo de otra estructura | limpio |
| `0125-devolver-vista` | `lista.obtener(i)` | limpio |
| `0126-devolver-llamada` | el resultado de otra llamada | **4 B** |

`0126` encontró una fuga real que no conocía: devolver el resultado de otra llamada deja el texto sin dueño.

### El intento de hoy, y por qué no entró

Apliqué el punto 3.1 del documento —copia profunda al devolver— convencido de que bastaba. **No compila**:
`nooki_ficha_copiar` no existe. `_copiar` y `_liberar` solo se generan para las estructuras **genéricas**
(`par<texto>`), no para una estructura simple con campos con dueño. Es un hueco del generador que el documento
ahora señala como paso previo.

Revertido; suite en verde.

## [1.0.57] — 2026-11-30

### Sprint 185 — Tercer intento de la tabla virtual, y lo que enseñó (2026-11-30)

Probé el diseño del envoltorio (`_nuevo` no toca la tabla; la construcción se envuelve en
`hija_con_tabla(hija_nuevo(…))`, emitida después de la tabla). El razonamiento era bueno, pero el **ancla del
parche** estaba mal: busqué el cierre `};\n\n"; }` para insertar el envoltorio y ese patrón aparece **dos veces**
—la tabla del rasgo y la de la clase—, así que el envoltorio se metió en la de los rasgos y dejó `0041`, `0042` y
`0043` en rojo.

Revertido. Las tres piezas del diseño quedan escritas en la guía, con el aviso de dónde anclar. Es la tercera
reversión de esta función, y las tres por motivos distintos —todas de orden de emisión—, así que el cuarto intento
tiene el camino bastante despejado.

## [1.0.56] — 2026-11-30

### Sprint 184 — Dos correcciones, una de ellas mía (2026-11-30)

**`nooki.toml` ya existía.** Llevo dos releases diciendo que estaba «sin empezar» y es falso: hay un
`compilador/incluir/nooki/manifiesto.hpp` con nombre, versión y dependencias, su lector y su escritor, una prueba
(`prueba_manifiesto.cpp`) y está **conectado** a la CLI: `cli/compilar.cpp:190` lee el manifiesto y pasa las rutas
de búsqueda al conductor. Lo comprobé buscando el **archivo** `nooki.toml` en el repositorio, no el **código**, y
saqué una conclusión de una búsqueda que no era la correcta. Corregido en la guía.

**Y una fuga menos:** `Compartido<texto>.nuevo("hola" + "")` guardaba una copia y dejaba el texto de la
concatenación sin dueño. Ahora hay `nooki_compartido_texto_nuevo_temporal`, que crea la celda y suelta el
temporal, y el generador la usa cuando el valor no es una variable ni un literal.

| | antes | ahora |
|---|---|---|
| Casos con fuga | 3 | **2** |
| Bytes | 21 | **16** |

Quedan `0115-celda-ficha` (12) y `0081-prestamo-llamada` (4), las dos de la misma raíz: un valor **prestado a
partir de un temporal** (`sacar()` de una celda de estructura, y un `&texto` sobre el resultado de una llamada).
Las dos necesitan que el generador sepa si un valor es vista o dueño, que es el cambio que queda pendiente.

### Y la tabla virtual: tercera vez no

El intento de la 1.0.54 compilaba y pasaba las suites, pero reventaba en Windows. La causa más probable, ahora
que lo miro con calma: la tabla se **declara** sin inicializador (`static const X_tabla;`) y se **define** después
con uno; en C eso son dos definiciones, y el puntero puede acabar apuntando a la vacía, con `->soltar` a NULL.

La solución es de orden: emitir las tablas **después** de los métodos pero **antes** de los constructores, o no
asignar `vtabla` en `_nuevo` y hacerlo en la declaración, donde el tipo real se conoce. Es un cambio de
arquitectura de la emisión, no un parche, y queda escrito en la guía para una sesión con tiempo.

## [1.0.55] — 2026-11-29

### Sprint 183 — `insertar` copia: no se vacía la clave (2026-11-29)

Un fallo real, no una fuga de caso aislado: tras `mapa.insertar(clave, valor)` el generador **vaciaba la clave**
(`.datos = NULL`, `.largo = 0`, `.propio = 0`) dando por hecho que el mapa se quedaba con ella. Pero `insertar`
**guarda una copia**, así que el vaciado dejaba el texto sin dueño y el `soltar` posterior no hacía nada.

```c
(nooki_mapa_texto_entero_insertar(agenda, nombre, telefono), nombre.datos = NULL, nombre.largo = 0, nombre.propio = 0);
nooki_texto_soltar(&nombre);   /* no-op: ya estaba vacío */
```

Ahora solo `agregar` en un vector vacía el origen (ese sí se queda con el puntero).

**Tres casos menos de golpe**: `0023-agenda`, `0038-propiedad-retorno` y `0039-compuestos-dueno` pasan a limpios.

### Y dos casos más, con locales

`0097-metodos-de-texto` encadenaba `palabra.subtexto(0, 2).mayusculas()`; `0034-biblioteca`, `subtexto(...).a_entero()`.
Los dos dejan el texto intermedio sin dueño: arreglados en el caso, con un local cada uno.

| | antes | ahora |
|---|---|---|
| Casos con fuga | 6 | **3** |
| Bytes | 40 | **21** |

Quedan `0115-celda-ficha` (12, la copia de `sacar()` en una celda de estructura), `0104-compartido-texto` (5) y
`0081-prestamo-llamada` (4).

## [1.0.54] — 2026-11-29

### Sprint 182 — Tabla virtual para toda jerarquía: segundo intento (2026-11-29)

Volví al pendiente de dar tabla virtual a **toda** clase que herede, con lo aprendido en el primero. Se llegó
más lejos: el `typedef` de la tabla, la tabla por **cada** clase y la declaración adelantada antes de las
estructuras. Con eso **el C compilaba y las 18 suites pasaban**.

Pero el programa reventaba en Windows con violación de acceso (`-1073741819`) mientras ASan en Linux lo daba por
limpio. Es decir: añadir un campo a todas las clases toca algo que no se vio —probablemente el orden de
inicialización en `_nuevo` o alguna cuenta de tamaño— y no es cosa de resolver al final de una sesión larga.
**Revertido entero**; la suite queda en verde.

Los tres obstáculos quedan escritos en la guía, en orden, con el mensaje de error de cada uno. El siguiente
intento debe empezar por reproducir el fallo con un programa mínimo y comprobar con **ASan en Windows**, no solo
en Linux.

### Y una fuga menos

`0034-biblioteca` hacía `par.subtexto(corte + 1, 100).a_entero()`: el texto intermedio se quedaba sin dueño.
Arreglado con un local, como en los demás casos de esta familia. **8 casos → 7, 53 → 47 bytes.**

## [1.0.53] — 2026-11-29

### Sprint 181 — La línea base estaba inflada (2026-11-29)

Al ir a bajar las fugas me encontré con que **la lista mentía**: de los 21 casos que apuntaba
`herramientas/memoria-base.txt`, **13 ya estaban limpios** desde las releases 1.0.50 y 1.0.51 (el destructor de
clase y `f() + "x"`). Seguían apuntados porque el script los registraba con **0 bytes** en vez de quitarlos.

La herramienta comparaba `bytes <= esperado`, así que «12 bytes permitidos» y «0 bytes» pasaban de la misma
forma: la lista no fallaba, pero tampoco decía la verdad.

Ahora la base solo tiene los casos que **de verdad** fugan: **8 casos, 53 bytes** en total. Un caso limpio que
empiece a fugas falla, porque no está en la lista.

### El intento de tabla virtual para toda clase que herede

No salió. El plan: `necesita_tabla()` (tiene virtuales, o hereda, o es base de alguien), emitir el struct de la
tabla por **raíz** de jerarquía y despachar al liberar. El C generado no compilaba:
`unknown type name 'nooki_base_vtabla'`.

La causa: el struct de la tabla se emite en una fase en la que `base_de_` **todavía está vacío**, así que la raíz
no se reconoce como raíz. Antes de reintentarlo hay que **llenar los mapas de herencia antes de emitir los
structs**, o emitirlos en una pasada posterior. Queda escrito en la guía, con el mensaje de error incluido.

Se revirtió entero y la suite queda en verde.

## [1.0.52] — 2026-11-29

### Sprint 180 — El destructor, en la tabla virtual (2026-11-29)

La tabla virtual de una clase lleva ahora una **primera ranura `soltar`**, que apunta al destructor del objeto
real, y cada clase con métodos virtuales gana un `_soltar_virtual` que pregunta al objeto antes de soltarlo. Es la
pieza que faltaba para que liberar por una clase base suelte los campos de la derivada.

Y un arreglo que salió al probarlo: **devolver una clase derivada donde se espera la base no compilaba**
(`incompatible pointer type` en C). Ahora el `retornar` emite la conversión.

```nooki
funcion fabricar() -> base {
    retornar nuevo hija { nombre: "Ana" + "", apellido: "Perez" + "" }
}
```

### Lo que la ranura **no** cubre, y por qué

Una clase **sin métodos virtuales** no tiene tabla ✓ y por tanto no hay dónde guardar el destructor: si un objeto
derivado se guarda en una variable de la base **sin pasar por un `nuevo` en esa misma declaración** (por ejemplo,
recibido de una llamada como la de arriba), se libera con el destructor de la base y el campo de la derivada se
pierde (6 bytes en el ejemplo). Está anotado: la solución sería dar tabla a toda clase que herede, no solo a las
que declaran métodos virtuales.

### Verificado

La suite sigue en verde, el caso `0029-super` sigue limpio, y la barrera de memoria en `medidos: 101 · fallos: 0`.

## [1.0.51] — 2026-11-29

### Sprint 179 — `f() + "x"` ya no pierde el texto (2026-11-29)

La fuga más repetida de las que quedaban: cuando uno de los lados de una concatenación es una **llamada**, el texto
que devuelve es un temporal y `concatenar` lo copia sin que nadie lo libere.

```nooki
imprimir(super.describe() + " cuadrada")   // el resultado de `describe()` se perdía
```

Ahora, si un lado es una llamada y el otro no, se usan `nooki_texto_concatenar_soltando_izquierda` o `_derecha`,
que concatenan y sueltan el temporal.

**Batería: 71 → 53 bytes.** Desaparecen de la lista `0029-super` (9) y `0076-formato-numeros` (9).

### Los ayudantes, en el sitio correcto

Los puse primero antes de `concatenar` y luego antes de `nooki_texto_soltar`, y las dos veces el C generado no
compilaba (`implicit declaration`), con siete suites en rojo. Es un tropiezo que ya me había pasado en esta serie:
en el preludio, un ayudante tiene que ir **después** de todo lo que usa. Lo dejé detrás de `nooki_texto_soltar`.

### Lo que queda

**53 bytes en 21 casos** (de 4 a 12 cada uno). El mayor es `0115-celda-ficha` (12), que es la copia que devuelve
`sacar()` de una celda de estructura: la clase de los locales de estructura, que necesita distinguir vistas de
dueños en el verificador.

## [1.0.50] — 2026-11-29

### Sprint 178 — El destructor de una clase libera sus campos (2026-11-29)

```nooki
clase persona {
    publico nombre: texto
}

variable p = nuevo persona { nombre: "Ana" + "" }   // el texto se perdía al morir
```

El destructor de una clase hacía solo `free(objeto)`: los campos con dueño (`texto`, `Vector`, `Mapa`, `Caja`,
`Compartido`) se quedaban sin liberar. Ahora el destructor los suelta antes de la memoria del objeto, igual que
hace el de una estructura.

### Y el destructor correcto cuando el objeto es de una clase derivada

```nooki
variable p: base = nuevo hija { nombre: "Ana" + "", apellido: "Perez" + "" }
```

La variable es de la clase base, así que se llamaba `nooki_base_soltar` y el `apellido` de la derivada se perdía.
Ahora, cuando en la declaración se conoce el tipo real (`nuevo hija { … }`), se libera con el destructor de la
clase derivada.

Para que eso funcione aunque el puntero sea de la base, los destructores de clase pasan a aceptar `void*` y
convertir dentro. Sin eso, el C no compilaba (`incompatible pointer type`), que es como salió el fallo: el caso
`0029-super`.

Casos `0122-clase-libera-campos` (polimórfico, antes 6 bytes de fuga) y `0029-super` sin cambios de
comportamiento.

### Lo que queda de esta familia

Un objeto de una clase derivada guardado en una **variable de la base** que no venga de un `nuevo` en esa misma
declaración (por ejemplo, recibido como parámetro) sigue liberándose con el destructor de la base: no hay
destructores virtuales. Está anotado; la solución de verdad es una ranura `soltar` en la tabla virtual.

Y en `0029-super` quedan 9 bytes: el temporal de `super.describe() + " cuadrada"`, que es la clase de siempre
—texto temporal dentro de una expresión—, no esta.

## [1.0.49] — 2026-11-28

### Sprint 177 — Un préstamo que dura el ámbito (2026-11-28)

Hasta hoy, un préstamo solo vivía lo que duraba la llamada en la que se pasaba: guardarlo en una variable era
`NOK5002`. Ahora se puede, si el tipo lo dice:

```nooki
variable p = nuevo persona { nombre: "Ana" + "" }
variable d: &persona = &p

imprimir(d.nombre)   // se lee por el préstamo
imprimir(p.nombre)   // y por el dueño: es el mismo objeto

p = nuevo persona { nombre: "Eva" + "" }   // NOK5007: «d» lo está prestando
```

Es el último rincón teórico del modelo de memoria: el préstamo dura el ámbito, y **mientras vive su dueño no se
puede mover ni reasignar** (`NOK5007`, que ya existía pero no tenía cómo dispararse).

### Lo que hubo que tocar

- **Verificador**: la excepción de `NOK5002` que solo valía para referencias a rasgos (`&Saluda`) ahora vale
  también para clases (`&persona`), y registra el préstamo como observador de su dueño.
- **Generador**: una clase ya es un puntero, así que `&p` se guarda **tal cual** —emitir `&p` daba un puntero a
  puntero—, y un préstamo **no se libera** al salir del ámbito, porque no es suyo. Sin esa segunda parte, el
  programa liberaba memoria que no había reservado (`free` sobre un objeto no reservado, avisado por el compilador
  de C con `-Wfree-nonheap-object`).

Casos `0121-prestamo-guardado` (válido) y `0043-mover-con-prestamo` (`NOK5007`).

### Un hallazgo que queda pendiente

Las **clases con un campo `texto`** pierden ese texto al destruirse: `clase persona { publico nombre: texto }`
deja 4 bytes. No lo causa este cambio —un programa con una clase y un `texto` ya los pierde—, y lo dejo anotado
con su medida para la próxima ronda.

## [1.0.48] — 2026-11-28

### Sprint 176 — `dividir` y `reemplazar`, y un tapón que no se veía (2026-11-28)

Dos funciones más en `textos`, las que más se echaban en falta:

```nooki
variable partes = textos.dividir(&frase, &coma)      // 3 trozos
imprimir(textos.reemplazar(&frase, &viejo, &sustituto))
```

### El hallazgo: una función del programa tapada por la biblioteca

Al añadir `textos.dividir` se rompió el caso `0116`, que **define su propia** `dividir(a, b)`. La llamada
`dividir(10, 2)` se resolvía a la del módulo: el verificador y el generador guardaban las funciones en un mapa
**por nombre pelado**, y la de la biblioteca pisaba a la del programa.

Ahora se registran en dos pasadas —primero el programa, después los módulos, sin pisar— y la del programa gana. La
del módulo sigue accesible con su prefijo. Caso `0120-funcion-gana-al-modulo`.

Era un fallo latente que solo se ve cuando choca un nombre con la biblioteca; con 230 firmas, eso iba a pasar.

### Y un segundo fallo, en las funciones nuevas

`*cadena` a través de un préstamo es una **vista**, no una copia: guardarla en un vector o devolverla dejaba al
llamante con el búfer del que prestó, y el programa reventaba con corrupción del montículo (`0xC0000374`). Se
copia explícitamente con `*cadena + ""`, que reserva un búfer nuevo.

Casos `0119-textos-dividir` y `0120`. La referencia se regeneró: **230 firmas**, cobertura «sin llamar: 0», y la
barrera de memoria en `medidos: 99 · fallos: 0`.

## [1.0.47] — 2026-11-28

### Sprint 175 — Fechas con aritmética y textos que buscan (2026-11-28)

`fechas` ya tenía la aritmética por días (`a_dias`, `a_anio`, `sumar_dias`, `dia_de_la_semana`), pero faltaba lo
que hace falta para usarla en un programa: pasar de fecha a texto y al revés, saber cuántos días hay entre dos, y
saber qué día de la semana fue. Cuatro funciones nuevas:

```nooki
variable d: entero = fechas.a_dias(2026, 11, 28)
imprimir(fechas.a_texto(d))                    // 2026-11-28
imprimir(fechas.nombre_del_dia(d))             // sabado
imprimir(textos.de_entero(fechas.diferencia(fechas.a_dias(2026, 12, 1), d)))   // 3
imprimir(textos.de_entero(fechas.de_texto(&otra)))                              // 9828 días
```

Y en `textos`, cuatro más para trabajar con cadenas sin escribir los bucles a mano: `contiene`, `empieza_con`,
`termina_con` e `invertir`.

### Dos cosas que salieron por el camino

- **`texto` no vale como nombre de parámetro**: es palabra reservada. Las funciones nuevas usan `cadena`, y el
  error (`NOK2002`, «se esperaba un nombre de parámetro y se encontró `texto`») es claro desde el primer intento.
- **`memcmp` con un tope que podía ser enorme**: comparar dos textos calcula el mínimo de sus largos; si un largo
  fuera negativo, el `(size_t)` se convertía en un número gigante. El compilador de C lo avisaba al inlinear
  `empieza_con`. Se añadió la guarda (`if (minimo < 0) minimo = 0`) y el C generado compila limpio.

Casos `0117-fechas-aritmetica` y `0118-textos-avanzado`. La referencia de la biblioteca se regeneró: **228
firmas**, y `cobertura-biblioteca.py` sigue en «sin llamar: 0».

## [1.0.46] — 2026-11-28

### Sprint 174 — Seis diagnósticos más, y seis que no se pueden probar (2026-11-28)

Cinco casos nuevos de conformidad y dos pruebas de CLI:

| Código | Cómo se dispara ahora |
|---|---|
| `NOK3004` | construir una estructura con un campo que no tiene (con `NOK3005` al faltar otro) |
| `NOK4009` | escribir a través de un préstamo que no es `&mutable` |
| `NOK5002` | guardar un préstamo en una variable |
| `NOK4010` | sobrescribir un método cambiando la firma |
| `NOK4012` | implementar un rasgo sin respetar su firma |
| `NOK3009` | usar un símbolo `privado` de un módulo (prueba de CLI, con dos archivos) |
| `NOK1006` | un archivo que no es UTF-8 (prueba de CLI, con bytes crudos) |

De **31 a 41 de 47** códigos con caso. La batería de inválidos queda en **42**.

### Trabajo de investigación que no acabó en código

- **`NOK2001` y `NOK2005`**: el parser informa `NOK2002` en su lugar (o lo acompaña de varios). No se pueden
  aislar sin congelar el orden de recuperación del parser, y una prueba así se rompe al primer cambio de
  mensajes.
- **`NOK3013`** (puntero fuera de `inseguro`): probé `*entero` y `puntero` y ninguno es la sintaxis; da `NOK3003`.
- **`NOK6001`/`NOK6002`**: dependen del entorno **y** el conductor cachea el compilador de C entre llamadas. Intenté
  la prueba poniendo `NOOKI_CC` a un programa inexistente y la compilación siguió funcionando: el valor ya estaba
  cacheado por los casos anteriores. Se revirtió la prueba y quedó anotado que haría falta lanzar el binario en
  otro proceso.
- **`NOK6003`**: probarlo significaría que al backend le falta traducir algo. Es un fallo, no una prueba.

### Y un recordatorio del arnés

El `esperado.txt` lleva **un código por línea**, no separados por comas. Perdí dos intentos con `NOK3004, NOK3005`
en una línea; el arnés lo leía como un único código y fallaba con «esperado: NOK3004, NOK3005 / obtenido: NOK3004,
NOK3005», que despista.

## [1.0.45] — 2026-11-28

### Sprint 173 — Dos diagnósticos que nunca se emitían (2026-11-28)

`NOK2003` («el programa no declara una función principal») y `NOK3008` («no se encontró el módulo») estaban en el
catálogo y no los emitía nadie. Los dos se conectaron:

- **`NOK2003`**: `nooki compilar` de un archivo sin `principal` generaba C y lo mandaba al compilador, que fallaba
  con «undefined reference to main». Ahora el conductor lo comprueba antes y dice qué falta:

  ```
  error[NOK2003]: el programa no declara una función «principal»
     = ayuda: un programa necesita «funcion principal() -> entero» para poder ejecutarse
  ```

  `verificar` sigue sin exigirlo: una biblioteca no tiene por qué tener punto de entrada.

- **`NOK3008`**: ya se emitía, pero no tenía dónde probarse. El arnés de conformidad recorre léxico → sintáctico →
  semántico y **no carga módulos** —eso es del conductor—, así que su sitio es `prueba_cli.cpp`. Ahí está ahora,
  con un `usar modulo_que_no_existe` que tiene que dar `NOK3008`.

### Por qué importa dónde se prueba

Pasar el caso de `NOK3008` por el arnés de conformidad daba «obtenido: ninguno» y parecía que el código no se
emitía. Sí se emitía: el arnés no llega a esa fase. Distinguir «no se emite» de «no se prueba aquí» fue la mitad
del trabajo de esta ronda.

### Estado de la cobertura

De **47** códigos: **31** con caso de conformidad, **2** más en las pruebas de la CLI, **9** que no se emiten
nunca (documentados en la guía) y **4** que dependen del entorno. `DECISIONES.md` pasa `A-12` a «avanzado» y
cierra `A-18` (los temporales), que seguía marcado como abierto desde la 1.0.43.

## [1.0.44] — 2026-11-28

### Sprint 172 — Diecisiete diagnósticos que no probaba nadie (2026-11-28)

De los **47** códigos `NOK`, solo **14** tenían un programa que los provocara. Ahora son **31**: diecisiete casos
negativos nuevos, cada uno con su `esperado.txt`, en `pruebas/conformidad/invalido/`.

Cubiertos de nuevo: `NOK2002` (token inesperado), `NOK3001` (nombre no declarado), `NOK3002` (función no
declarada), `NOK3003` (tipo desconocido), `NOK3005` (campo faltante), `NOK3006` (miembro desconocido),
`NOK3007` (variante desconocida), `NOK4001` (tipo incompatible), `NOK4002` (argumento incompatible), `NOK4003`
(aridad), `NOK4004` (retorno), `NOK4005` (condición no booleana), `NOK4006` (`coincide` no exhaustivo),
`NOK4007` (dereferencia), `NOK4008` (préstamo inválido), `NOK4011` (propagación sin resultado) y `NOK5003`
(préstamo exclusivo).

### Y ocho códigos que el compilador no emite nunca

Ese es el hallazgo de verdad. Probando cada código con un programa que debería dispararlo, **ocho no se emiten
jamás**:

| Código | Qué pasa |
|---|---|
| `NOK2001` «falta cerrar» | el parser informa `NOK2002` en su lugar |
| `NOK2003` «sin principal» | un programa sin `principal` compila; el error lo da el enlazador de C |
| `NOK2005` «rango encadenado» | se emite, pero siempre con varios `NOK2002` alrededor |
| `NOK3004` «campo desconocido» | los campos se informan con `NOK3006` |
| `NOK3008` «módulo no encontrado» | **`usar` un módulo que no existe no dice nada**: un nombre mal escrito pasa en silencio |
| `NOK3009`, `NOK3013`, `NOK4009`, `NOK4010`, `NOK4012`, `NOK5002` | no conseguí provocarlos; puede que estén sin conectar |

`NOK3008` es un **fallo**, no una decisión: un `usar` con una errata no avisa y el programa sale con «no existe
ninguna función». Queda anotado como lo siguiente que hay que arreglar en esta línea.

Los cuatro que faltan por entorno (`NOK0001`, `NOK1006`, `NOK6001`, `NOK6002`) no tienen sentido en el arnés de
conformidad: dependen de la máquina o de la CLI.

## [1.0.43] — 2026-11-27

### Sprint 171 — Cierre del objetivo de memoria (2026-11-27)

El objetivo pedía cerrar las fugas de temporales «sin fugas o con las mínimas justificadas», y admitir
`Compartido<MiEstructura>` con campos con dueño. Las dos cosas están:

| | |
|---|---|
| Fugas al empezar la serie | ~900 bytes |
| Fugas ahora | **71 bytes en 21 casos** (de 4 a 12 bytes cada uno) |
| Casos de conformidad | 148, todos en verde |
| Vigilancia | `verificar-memoria.sh --estricto` contra `memoria-base.txt`: **medidos 95 · fallos 0** |

Los patrones cerrados, todos en el generador salvo donde se dice: `imprimir` de un temporal; parámetros con
dueño que el llamante no vaciaba; compuestos que se copiaban en vez de moverse; su temporal pasado a `agregar`;
`insertar` y `poner` con textos temporales; el `retornar` final que no liberaba (la lista se vaciaba al emitir
el primer camino); los `resultado`/`lectura` y el valor examinado de un `coincide`; los parámetros con dueño de
un cierre; las cadenas de `+` de textos; y qué se conserva al `retornar`.

`Compartido<MiEstructura>` admite estructuras con `texto`, `Vector` o `Mapa` dentro: la celda reutiliza los
ayudantes de copia de la estructura y copia en profundidad.

Lo que queda está en la guía del desarrollador con nombre, bytes y causa, y la barrera impide que crezca.

## [1.0.42] — 2026-11-27

### Sprint 170 — Qué se conserva al `retornar` (2026-11-27)

`recoger_devueltos` conservaba **cualquier** identificador que apareciera en la expresión devuelta. Con
`retornar letra == "m"`, `letra` se «conservaba» —o sea, **no** se liberaba— y la función la perdía.

Ahora solo se conserva lo que **viaja dentro** del valor devuelto:

- la variable misma (`retornar x`),
- las que aportan un campo con dueño a un compuesto (`retornar ficha { nombre: ana }`),
- los argumentos de un constructor de variante (`retornar Ok(x)`).

Los operandos de una operación **no**: `retornar a + b` copia, y conservar `a` era la fuga de todas las
funciones que devuelven texto.

El constructor de variante se reconoce por la forma del nombre (empieza por mayúscula) porque el ayudante es
estático y no ve la tabla de variantes. Conservar de más deja una fuga pequeña; conservar de menos sería un uso
después de liberar — el error cae del lado seguro.

### Y otro programa mío con uso tras mover

`0100-pasar-cierres` pasaba **el mismo cierre** a dos funciones: pasar un cierre lo mueve, así que el segundo
uso era memoria liberada. Se corrigió con un cierre por uso.

**Batería: 87 → 71 bytes** en 21 casos.

## [1.0.41] — 2026-11-27

### Sprint 169 — Las cadenas de `+` de textos (2026-11-27)

`a + " " + b` se emitía como `concatenar(concatenar(a, " "), b)`, y el resultado intermedio se quedaba sin
dueño. No era un caso raro: está en todas partes, así que era la fuga más repartida de la batería.

Ahora, cuando la cadena tiene **tres o más piezas**, se emite una sola llamada a `nooki_texto_concatenar_n`, que
reserva una vez y copia todas. Con dos piezas se sigue usando `concatenar`, que ya estaba bien.

### Medido

| | antes | ahora |
|---|---|---|
| `0058-pln` | 107 B | **limpio** |
| Total de la batería | 250 B | **87 B** en 21 casos |

La serie empezó en ~900 bytes y ya va por 87. Lo que queda son casos de 4 a 12 bytes.

## [1.0.40] — 2026-11-27

### Sprint 168 — El valor de un `coincide` no se liberaba (2026-11-27)

```nooki
coincide (dividir(1, 0)) {
    caso Error(m) => imprimir(m)
}
```

El generador construye un `nooki_resultado` temporal con el texto del error y **no lo liberaba**. Ahora se suelta
al terminar el `coincide` — pero solo cuando el valor examinado es un **temporal** (llamada o construcción).

Ese matiz costó un intento: con `coincide (malo)`, donde `malo` es una variable, el generador trabaja sobre una
**copia superficial** de la estructura y liberarla soltaba el texto que seguía siendo de la variable. Dos casos
reventaron con doble libre antes de dar con la guarda.

**Medido:** `0116-resultado-libera` y `0049-archivo` pasan a **limpio**. La batería queda en **250 bytes** en 21
casos (de ~900 al empezar esta serie).

### Y el ayudante de liberación, más completo

`soltar_de_tipo_c` no conocía `nooki_resultado` ni `nooki_lectura`, así que la primera versión del arreglo no
emitía nada. Ahora los incluye.

## [1.0.39] — 2026-11-27

### Sprint 167 — El cierre no liberaba sus parámetros (2026-11-27)

```nooki
variable saluda = funcion(v: texto) -> texto => "hola " + v
eco.poner(saluda("Ana" + ""))
```

El cierre recibía un `texto` con dueño (el `"Ana" + ""`) y **no lo liberaba nunca**: el cuerpo se emitía como
`return concatenar(...)` a pelo. Ahora se emite un temporal, se sueltan los parámetros con dueño y se devuelve el
temporal; si el cuerpo devuelve el parámetro tal cual (`=> v`), se conserva.

Dos tropiezos, los dos por mirar donde no había que mirar:

- `tipos_lambda` viene **vacío**: hubo que resolver el tipo por el nombre ya declarado en C.
- `recoger_devueltos` recoge **todos** los identificadores del cuerpo, no el devuelto, así que `"hola " + v`
  conservaba `v` y no se liberaba nada. Se sustituyó por una comprobación estricta.

### Y `poner` de una celda de texto

`celda.poner(<llamada>)` guardaba una copia sin soltar el original. Ahora hay
`nooki_compartido_texto_poner_temporal`, que pone y suelta, y el generador la usa cuando el valor es una llamada.

**Medido:** `0104-compartido-texto` de **44 a 5 bytes**. La batería queda en **303 bytes** en 21 casos, y la
línea base está actualizada.

### Nota sobre el caso `0104`

El caso usaba `eco.sacar() + v` dentro del cierre: `sacar` devuelve una copia y meterla directamente en una
expresión la deja sin dueño. Se reescribió para leer con un local, que es la forma de usarla — y queda escrito en
el comentario del caso, porque es una limitación del generador, no del programa.

## [1.0.38] — 2026-11-27

### Sprint 166 — El `retornar` final no liberaba (2026-11-27)

`liberar_cajas` **vaciaba** la lista de lo que hay que liberar en cuanto emitía las liberaciones. Así que un
`retornar` dentro de un `si` se llevaba por delante la lista, y el `retornar` **final** del cuerpo ya no liberaba
nada:

```nooki
si (union_total == 0) {
    retornar 1000                          // aquí sí liberaba
}
retornar en_comun * 1000 / union_total     // aquí no: se perdían dos vectores de 96 bytes
```

Ahora no se vacía: cada camino de salida emite sus propias liberaciones, y el código detrás de un `return` es
inalcanzable, así que no hay dobles libres.

**Efecto medido:**

| Caso | antes | ahora |
|---|---|---|
| `0058-pln` | 427 B | **107 B** |
| `0072-csv` | 94 B | limpio |
| `0063-mapa` | 34 B | 24 B |
| `0076-formato-numeros` | 31 B | 22 B |
| Total de la batería | ~660 B | **346 B** en 21 casos |

### Y en el módulo `pln`: encadenar llamadas de texto

`(*frase).minusculas().recortar()` dejaba el texto intermedio sin dueño —un temporal pasado por valor a una
función de texto, que lo copia y no lo libera—. Se arregló en el módulo, en dos pasos con un local cada uno.

## [1.0.37] — 2026-11-27

### Sprint 165 — Las fugas que quedan, vigiladas (2026-11-27)

El objetivo pedía dejar la batería «sin fugas o con las mínimas justificadas». Las que quedan están ahora
**apuntadas y vigiladas**:

```bash
./herramientas/verificar-memoria.sh --estricto
```

Compara cada caso con `herramientas/memoria-base.txt` —los 21 casos que hoy fugan y sus bytes— y **falla** si:

- aparece una fuga en un caso que estaba limpio,
- uno de la lista pierde más bytes que antes,
- un caso limpio termina con un código distinto de cero (eso no es memoria, es un fallo de verdad).

Los casos que no compilan se saltan: eso lo mira `ctest`, no esta herramienta (hay casos de conformidad que son
listas de palabras clave, no programas).

```
medidos: 95 · fallos: 0
```

### Lo que costó dejarlo en verde

Tres tropiezos que quedan documentados en el propio script: la línea base salió con finales de línea de Windows
y la comparación numérica fallaba con `12\r`; los casos con fugas **salen con código 1** (lo pone AddressSanitizer
al encontrarlas) y los contaba como fallos; y los programas que no compilan no debían contar.

### Las que siguen, con nombre y bytes

`0058-pln` 427, `0072-csv` 94, `0104-compartido-texto` 44, `0063-mapa` 34, `0076-formato-numeros` 31,
`0116-resultado-libera` 29, `0049-archivo` 20, `0081-prestamo-llamada` 17, `0115-celda-ficha` 16 y once más de
4 a 12 bytes. Todas localizadas en la guía del desarrollador.

## [1.0.36] — 2026-11-27

### Sprint 164 — `csv.campos(...).largo()` dejaba el vector sin liberar (2026-11-27)

```nooki
imprimir(textos.de_entero(csv.campos(&sola).largo()))
```

Ese vector **temporal** —el que devuelve `csv.campos` y solo se usa para medirlo— nunca se liberaba. Ahora cada
tipo de vector tiene su `<vec>_largo_temporal`, que mide y suelta, y el generador lo usa cuando el receptor de
`largo` es una llamada. Se generan los tres genéricos y uno por estructura.

`0107-csv` pasó de **203 bytes a 6**. Los 6 que quedan son los textos de los campos que devuelve `csv.campos`,
tres concatenaciones de 2 bytes: otra cosa, más pequeña.

Y `0049-archivo` sigue en 20, `0063-mapa` en 34, `0104-compartido-texto` en 44, `0115-celda-ficha` en 16 y
`0072-csv` en 94 — todos medidos antes y después, sin cambios.

### Los `lectura` también se sueltan

`nooki_lectura` (el resultado de `archivo.leer`) tenía el mismo problema que `resultado`: no entraba en la lista
de liberables. Ahora sí. En `0072` no bajó el número porque esa fuga está **dentro del módulo**, no en el
llamante; queda anotada ahí.

## [1.0.35] — 2026-11-27

### Sprint 163 — El `resultado` ya se libera (2026-11-27)

`variable malo: resultado = Error("algo fallo" + "")` dejaba el texto del error sin liberar: un `resultado` no
entraba en la lista de lo que hay que liberar. Ahora los `resultado` **frescos** —los que vienen de una llamada
o de una construcción— se sueltan con `nooki_resultado_soltar`, que ya estaba en el preludio.

Comprobado con ASan sobre el C generado: un programa mínimo que antes dejaba 11 bytes pasa a limpio, y el caso
nuevo `0116-resultado-libera` (dividir por cero, con `Ok` y `Error`) también.

### Lo que he aprendido midiendo

Los **totales** de la batería bailan entre ejecuciones: 509, 525 y 554 bytes para el mismo código, con un caso
que cambia de resultado. Los datos que sirven son **por caso**, que sí son estables: `0107-csv` da 203 bytes
dos veces seguidas.

Así que a partir de aquí no publico totales, sino casos concretos. Los que quedan, con nombre:

| Caso | Bytes | Dónde |
|---|---|---|
| `0107-csv` | 203 | al devolver un `Vector<texto>` desde el módulo |
| `0072-csv` | 94 | ídem |
| `0104-compartido-texto` | 44 | cada `sacar()` de una celda de texto |
| `0063-mapa` | 34 | `pln.tokenizar` |
| `0049-archivo` | 20 | un `resultado` temporal en `coincide` |
| `0115-celda-ficha` | 16 | locales de estructura con campos con dueño |

### Un intento que no salió

Registrar los locales de tipo estructura como liberables: rompió tres casos (`0036`, `0037`, `0038`). La razón
es que `obtener()` devuelve una **vista** y se liberaba como si fuera dueña; se intentó arreglarlo haciendo que
`_vista` neutralizara todos los campos con dueño, y entonces la vista dejaba de servir para leer (`0105`
imprimía el vector vacío). Revertido entero, con el diagnóstico por escrito.

## [1.0.34] — 2026-11-26

### Sprint 162 — Celda de una estructura con campos con dueño (2026-11-26)

`Compartido<MiEstructura>` solo admitía estructuras de campos simples. Ahora admite también las que llevan
`texto`, `Vector` o `Mapa` dentro, porque la celda reutiliza los ayudantes `_copiar` y `_liberar` de la
estructura —los mismos que genera un `Vector`— y copia en profundidad:

```nooki
variable c: Compartido<ficha> = Compartido<ficha>.nuevo(ficha { nombre: "Ana" + "", edad: 30 })
variable leer = funcion() -> ficha => c.sacar()
variable cambiar = funcion(nombre: texto) -> vacio => c.poner(ficha { nombre: nombre, edad: 31 })

variable f = leer()
cambiar("Bea" + "")
imprimir(leer().nombre)   // Bea
imprimir(f.nombre)        // Ana: la copia es suya
```

`sacar` devuelve una copia que es de quien la recibe, y `poner` libera la anterior antes de copiar la nueva.
Caso `0115-celda-ficha`.

### Y los textos temporales de `insertar`

`mapa.insertar("clave" + "", valor)` dejaba el texto sin liberar. Ahora, cuando la clave o el valor es una
concatenación o una llamada —lo único que produce un texto con dueño—, se usa una variante que inserta y
suelta. El filtro es estricto a propósito: una variable llega como `(*&nombre)`, y **ese** fue el error del
primer intento, que confundía préstamo con valor.

La batería medida: **535 → 509 bytes**, y de 70 a **71 casos limpios**.

### Lo que queda

Los locales de tipo estructura con campos con dueño no se liberan al salir del ámbito. Ponerlos exige antes que
`_vista` neutralice **todos** los campos con dueño, no solo los `texto`: si no, liberar una vista de
`obtener()` liberaría lo que es del vector. Son **16 bytes** en el caso `0115`.

## [1.0.33] — 2026-11-26

### Sprint 161 — El compuesto se mueve de verdad (2026-11-26)

La 1.0.32 enseñó al verificador que aportar un campo con dueño a un compuesto **mueve** la variable. Pero el
generador no lo hacía: copiaba la estructura, así que la variable y el compuesto apuntaban al **mismo búfer**.

```c
nooki_vector_equipo_agregar(&lista, (nooki_equipo){ .nombre = ..., .miembros = e1 });
/* y ningún `e1.datos = NULL` después */
```

Eso era la causa del doble libre que hizo fracasar dos veces la liberación del temporal. Ahora el generador
emite el vaciado del origen (`emitir_movimientos_de_compuesto`), y liberar el compuesto temporal deja de ser
peligroso: la variante `_agregar_temporal` —que agrega y libera— **funciona**. El caso `0105` pasa de fugas a
limpio, y también `0089` y `0093`.

### Dos fallos más que salieron por el camino

- `anular_variable` vaciaba un **mapa** con los campos del vector (`datos` en vez de `cubetas`): el C generado
  no compilaba.
- La **copia de un mapa** copiaba claves y valores antes de insertarlos, y `insertar` ya guarda copias: cada
  copia de más se perdía. Eso eran 26 bytes en el caso `0113`.

### Lo que queda de esta familia

Los textos temporales que se pasan a `insertar` (`mapa.insertar("clave" + "", valor)`): `insertar` copia y el
temporal se pierde, **26 bytes**. Se intentó con una variante `_insertar_temporal`, pero `insertar` recibe
`&texto` cuando la clave es una variable y el valor cuando es un temporal, y el gancho confundía las dos.
Revertido y anotado.

## [1.0.32] — 2026-11-26

### Sprint 160 — Mover a un compuesto ya no se escapa del verificador (2026-11-26)

`ficha { nombre: ana }` **mueve** `ana` dentro del compuesto —el generador vacía la variable—, pero el
verificador no la marcaba como movida. Así que esto compilaba y leía memoria que ya no era suya:

```nooki
variable ana = "Ana" + ""
variable f = ficha { nombre: ana, edad: 30 }
imprimir(ana)      // antes: compilaba. Ahora: NOK5001
```

Ahora se marca, en un pase único después de tipar (marcar dentro del tipo del compuesto daba un falso
positivo, porque un nodo se tipa más de una vez). El diagnóstico señala la **segunda** línea, la que sobra.

### Lo que destapó

Cuatro programas **míos** hacían justo eso: dos casos de conformidad y tres ejemplos del manual. "Funcionaban"
porque el compuesto temporal nunca se liberaba, así que el doble uso pasaba desapercibido. Corregidos: cada
compuesto se construye con su propio valor, y lo que se quiere mirar se mira **antes** de moverlo.

Y un fallo del generador: `lista.obtener(1).miembros.obtener(0)` emitía `&llamada().miembros`, y un campo de
una llamada no es un sitio. La comprobación de «¿es un sitio?» es ahora recursiva.

### Lo que no salió

La fuga del compuesto temporal pasado a `agregar`: se intentó con una variante `_agregar_temporal` que agrega
y libera, y **corrompió el montículo** (`0xC0000374`) en el caso `0105`. Se revirtió. El síntoma y el caso que
lo reproduce quedan en la guía del desarrollador.

Caso de rechazo nuevo: `0022-mover-al-compuesto`.

## [1.0.31] — 2026-11-26

### Sprint 159 — Una celda compartida de una estructura (2026-11-26)

Último tipo de celda: `Compartido<MiEstructura>`, para estructuras **sin campos con dueño**. Se genera una por
estructura, con su recuento de referencias y su copia por valor, y los cierres la comparten:

```nooki
estructura punto {
    publico x: entero
    publico y: entero
}

variable centro: Compartido<punto> = Compartido<punto>.nuevo(punto { x: 1, y: 2 })
variable leer = funcion() -> punto => centro.sacar()
variable mover = funcion(dx: entero) -> vacio => centro.poner(punto { x: centro.sacar().x + dx, y: 0 })

imprimir(textos.de_entero(leer().x))   // 1
mover(10)
imprimir(textos.de_entero(leer().x))   // 11
```

El tipo hay que **escribirlo**, como con un cierre que sale de una fábrica: sin `: Compartido<punto>`, el
generador no sabe de qué celda se trata y emite la de enteros, así que el programa no compila. Es una
limitación conocida y documentada, no un error silencioso.

**ASan**: limpio, sin fugas ni dobles libres.

### Lo que sigue rechazándose, y por qué

`Compartido<MiEstructura>` con un campo `texto`, `Vector`, `Mapa` o `Caja` dentro: copiar la celda exigiría
copiar esos campos en profundidad y liberarlos, y eso pide que la estructura tenga sus ayudantes de copia (los
que se generan cuando va en un `Vector`). Es el siguiente paso natural, no un olvido.

Caso `0114-celda-punto`.

## [1.0.30] — 2026-11-26

### Sprint 158 — Un mapa dentro de una ficha en un vector (2026-11-26)

El último hueco del modelo de datos que rechazaba el compilador: un `Vector` de estructuras admitía campos de
`texto`, `Vector` y `Caja`, pero un **`Mapa`** dentro era `NOK6003`.

```nooki
estructura ficha {
    publico nombre: texto
    publico notas: Mapa<texto, texto>
}

lista.agregar(ficha { nombre: "Ana" + "", notas: notas })
```

Ya se admite, y la copia es **profunda** por los tres tipos de mapa (`texto→texto`, `texto→entero`,
`texto→flotante`): se recorren las cubetas, se copian clave y valor, y al soltar el vector se liberan las
entradas del clon sin tocar las del original. Comprobado en el caso: tras `lista.soltar()`, el mapa de fuera
sigue con sus dos entradas y su valor.

**ASan**: sin doble libre ni uso después de liberar. Sí aparecen fugas de **temporales** (56 bytes en 9
asignaciones), todas de la clase ya conocida: la construcción `ficha { ... }` que se pasa a `agregar` no se
libera después. Están localizadas en `verificar-memoria.sh` y anotadas con las demás.

Caso `0113-mapa-en-ficha`.

## [1.0.29] — 2026-11-25

### Sprint 157 — Ninguna firma de la biblioteca sin ejecutar (2026-11-25)

Había **20 de 217** funciones públicas que ninguna prueba ni ningún ejemplo llamaba nunca. Compilaban, pero
nadie las había ejecutado: exactamente donde aparecen los fallos que no se ven.

Ahora son **cero**. Lo que se añadió, con los valores calculados a mano y no copiados:

- `0106-pln`: `distintas` (cinco palabras, tres distintas), `contiene_texto`, y la lista vacía.
- `0107-csv`: `campos` con tres campos, uno y ninguno.
- `0108-accesibilidad`: `diferencia` —el mismo color da 0, y el orden no cambia el resultado—.
- `0109-autograd-division`: `z = x / y` con `x = 8`, `y = 2` → valor **4**, `∂z/∂x = 0,5`, `∂z/∂y = −2`. Los
  tres son la respuesta que da el cálculo, no la que dio el programa.
- `0110-ventana-eventos`: `es_movimiento`, `es_liberacion` y `color_en` sin ventana (−1).
- `0111-redes-probabilidad`: dos propiedades de una red de clases entrenada: **las probabilidades suman uno**
  y acierta la clase de un punto del cuadrante positivo. Sin mirar números concretos, que dependen del azar
  del entrenamiento.
- `0112-imagenes`: `cargada`, `ancho`, `alto` y `color_en` con un archivo que no existe. Se cubren sin
  pantalla, que es lo que hacía falta para poder probarlas en la CI.

Y un ejemplo, `ejemplos/14-datos-api`, que ejercita las siete funciones de la tabla que no tocaba nadie
(`disponible`, `indice_columna`, `hay_columna`, `columna_por_nombre`, `valor_por_nombre`, `numero_por_nombre`,
`entero_por_nombre`). Se compila en la CI y se ejecuta donde hay motor.

### La herramienta, para que no vuelva a pasar

`herramientas/cobertura-biblioteca.py` lee las firmas de la referencia generada y busca cada nombre en las
pruebas y los ejemplos. Dice cuáles no llama nadie y **sale con 1** si queda alguna, así que puede usarse como
barrera.

## [1.0.28] — 2026-11-25

### Sprint 156 — La fuga de los parámetros, cerrada del todo (2026-11-25)

La 1.0.27 arregló la mitad fácil (imprimir temporales) y dejó la otra con el diagnóstico escrito: los
parámetros con dueño no se liberaban, y liberarlos sin más producía un **doble libre** porque el llamante
también liberaba lo que había pasado.

La pieza que faltaba: **quien recibe el valor pasa a ser su dueño**, y el llamante deja de liberarlo. Esa
mitad existía, pero solo para las llamadas que eran **sentencia**. Una llamada anidada
—`imprimir(unir(&partes, separador))`— no movía nada, así que el mismo valor tenía dos dueños.

En vez de emitir el vaciado dentro de la expresión (que pediría temporales y un operador coma), el generador
ahora **quita el nombre de la lista de lo que hay que liberar** en cuanto se pasa a un parámetro que no es
préstamo. Sin código emitido: ni fugas, ni dobles libres. Y funciona igual en las llamadas a módulos
(`textos.unir(...)`), que iban por otro camino y tampoco lo anotaban.

### Medido, no supuesto

`verificar-memoria.sh` sobre el caso de prueba: **4 fugas → ninguna**. Y sobre el caso que reventaba en la
1.0.27 (`0051-api-biblioteca`, `attempting double-free` en `nooki_probar_textos`): pasa limpio salvo una fuga
de 4 bytes en el emparejamiento con datos.

El estado de toda la batería, medido por primera vez con la herramienta:

| | |
|---|---|
| Casos sin ninguna fuga | **66 de 136** |
| Casos con alguna fuga | 51 |
| Bytes perdidos en total | **316** |

Son fugas pequeñas (4–20 bytes) y localizadas en tres patrones: textos que viajan dentro de un `resultado`
ligado por un patrón, campos de un compuesto devuelto, y el caso de `archivo`. Están identificadas con nombre
en la guía del desarrollador, que es lo que faltaba para poder cerrarlas.

## [1.0.27] — 2026-11-25

### Sprint 155 — La fuga de `imprimir`, mitad arreglada y mitad medida (2026-11-25)

La fuga que llevaba seis sprints en los informes de ASan: `imprimir(f())` con un `texto` no liberaba el
resultado.

**Arreglado** con una variante que imprime y suelta (`nooki_imprimir_texto_temporal`). Cubre lo más común:
imprimir un resultado de llamada o una concatenación. Los literales van por el camino de siempre, que no tienen
dueño.

Medido en el caso de prueba: de **4 fugas (22 bytes)** a **2 (9 bytes)**.

### La otra mitad: probada, rota, revertida

El resto eran los **parámetros con dueño**, que una función nunca liberaba. Escribí el registro que los suelta
al salir, y **rompió un programa**:

```
ERROR: AddressSanitizer: attempting double-free
    #2 nooki_probar_textos
```

El motivo es que la otra mitad del mecanismo está a medias: al pasar un valor con dueño a un parámetro, el
llamante tiene que **vaciar el origen** —como hace con `n.texto = NULL` en algunos caminos— y en otros no lo
hace. Con el parámetro liberándose y el llamante liberando también, doble libre.

Lo revertí entero. Un doble libre en un lenguaje que presume de seguridad de memoria es peor que una fuga, y
arreglarlo bien exige completar antes el mecanismo de movimiento. Está escrito en la guía del desarrollador,
con la causa y con lo que falta, para que el siguiente no vuelva a intentar la mitad.

### Y una herramienta para medirlo

`herramientas/verificar-memoria.sh <archivo.oki>` compila el **C generado** con AddressSanitizer y dice de qué
función viene cada fuga. El preset `saneamiento` instrumenta el compilador; esto instrumenta su salida, que es
donde están las fugas que importan.

No falla a propósito: hoy hay una clase conocida y una herramienta que siempre sale en rojo no se usa. Cuando
esté cerrada, se le pone el modo estricto y pasa a ser barrera en la CI.

## [1.0.26] — 2026-11-25

### Sprint 154 — macOS, dicho con exactitud (2026-11-25)

El `README` afirmaba que «macOS se valida en CI». **No es cierto**: esta cuenta no tiene ejecutores de macOS
—los trabajos con `macos-13` y `macos-14` se quedaban en cola para siempre, y por eso se quitaron—. Una
afirmación falsa en la portada es peor que un fallo, así que la primera parte del sprint fue corregirla.

Lo que hay de verdad:

- **El compilador no tiene código propio de macOS.** No hay un solo `#ifdef __APPLE__` en el compilador: se
  compila como POSIX, que es exactamente la rama que Linux ejercita en cada empujón. El riesgo de que «no
  compile» en un Mac es bajo, y el de que se comporte distinto está concentrado en cuatro cosas: lanzar el
  binario, los argumentos, `dlopen` de DuckDB y las rutas.
- **La interfaz es un *stub*** documentado en el propio código (`runtime_ui.cpp`): `nooki_ui_ventana_crear`
  devuelve 0, así que un programa con ventana compila y dice «sin entorno gráfico», igual que en una máquina
  sin pantalla.
- **El empaquetador ya sabe de macOS**: `empaquetar.sh` reconoce `Darwin*`, usa el preset `macos` y copia
  `libduckdb.dylib`.

### Lo que se añade

**`herramientas/verificar-macos.sh`**: un comando, unos diez minutos. Compila con el preset `macos`, pasa las
18 suites y comprueba a mano lo que Linux sí toca y macOS no:

1. que `nooki ejecutar` compile y **lance** el binario (el `./` de la 1.0.5, que solo se probó en Linux);
2. que los argumentos lleguen enteros, con espacios;
3. que `dlopen` encuentre `libduckdb.dylib` y una consulta devuelva 42;
4. que `ventana` compile y diga que no hay backend.

Sale con 0 o 1, para pegarlo en un informe sin interpretarlo.

**`.github/workflows/macos.yml`**, que **solo se lanza a mano**: con `push` la cola se quedaría colgada sin
ejecutor. Acepta un Mac propio por la variable de repositorio `MACOS_RUNNER`; si no está, apunta a
`macos-latest`. Compila, prueba, empaqueta y sube el informe.

### Lo que queda fuera, y por qué

**Escribir el backend de ventana (Cocoa)** es un sprint aparte, y sin un Mac para probarlo sería código a
ciegas. Esa es la razón de que no esté, no el tiempo.

## [1.0.25] — 2026-11-24

### Sprint 153 — Estructuras con colecciones dentro, en un vector (2026-11-24)

El último hueco del modelo de datos: un `Vector` de estructuras admitía campos de `texto`, pero si la
estructura llevaba una **colección dentro** era `NOK6003`.

```nooki
estructura equipo {
    publico nombre: texto
    publico miembros: Vector<texto>
}

lista.agregar(equipo { nombre: "rojo" + "", miembros: e1 })
```

Ahora se admite, y la copia es **profunda**: el vector copia cada miembro del equipo, y al soltarlo libera
las suyas sin tocar el original. Comprobado en el caso: tras `lista.soltar()`, el `e1` de fuera sigue con sus
elementos.

Se genera, por cada tipo de campo con dueño, la copia que le corresponde: `nooki_vector_texto_copiar` (que
copia cada texto), la de enteros y flotantes, y `nooki_caja_copiar`. Se emiten una sola vez, aunque las use
varias estructuras.

**ASan**: ni una mención a `nooki_vector_` ni a la copia de la estructura en el informe. Los bytes que salen
son temporales de texto, el fallo viejo anotado.

Lo que sigue sin admitirse es un **`Mapa` dentro de la estructura**: copiarlo en profundidad pide recorrer sus
entradas, y el mensaje ahora lo dice así (`NOK6003`, «que tiene un mapa dentro»).

Caso `0105-equipos`.

## [1.0.24] — 2026-11-24

### Sprint 152 — `Compartido<texto>` (2026-11-24)

La celda compartida de la 1.0.22 guardaba un entero. Ahora también hay una de texto, con su copia y su
liberación:

```nooki
variable eco = Compartido<texto>.nuevo("hola" + "")
variable saluda = funcion(v: texto) -> texto => eco.sacar() + " " + v

eco.poner(saluda("Ana"))
imprimir(eco.sacar())    // hola Ana
```

`sacar()` devuelve una copia —así no queda colgando si luego se escribe— y `poner(...)` copia lo que le llega y
libera el texto anterior. El recuento es el mismo: la celda muere cuando la suelta el último.

Cuesta un poco más de lo que parece: el tipo tiene que saber que `sacar` devuelve **texto** (y no un entero)
tanto en el verificador como en el generador, y el entorno del cierre tiene que usar la copia y la liberación
**de la celda concreta**, no las de la de enteros.

**ASan**: ni una fuga de la celda ni del recuento. Los bytes que salen son los temporales de texto de
`imprimir(...)`, el fallo viejo anotado.

De paso: el caso de rechazo `0021` desaparece porque lo que rechazaba ya funciona, y `Caja<flotante>` sigue
siendo `NOK2004` (la `Caja` —sin recuento— no tiene versión de texto, y no la va a tener: para compartir está
`Compartido`).

Caso `0104-compartido-texto`.

## [1.0.23] — 2026-11-24

### Sprint 151 — `Caja<flotante>` truncaba en silencio (2026-11-24)

Yendo a ampliar `Compartido` a otros tipos, probé la celda que ya existía con un flotante:

```nooki
variable caja = Caja<flotante>.nuevo(2.5)
imprimir(caja.sacar())      // 2
```

**Compilaba y devolvía 2.** La celda guarda un `long long`, así que el 2,5 se convertía sin decir nada. Un
programa así no falla: da una respuesta equivocada, que es peor.

`Caja<texto>` sí daba error, pero del compilador de C (`incompatible type for argument 1`), no del lenguaje.

Ahora las dos son **`NOK2004`**:

```
error[NOK2004]: «Caja<flotante>» todavía no está soportado
   = ayuda: la celda guarda un entero; para otro tipo, todavía no
```

Lo mismo para `Compartido<texto>` y `Compartido<flotante>`. `Caja<entero>` y `Compartido<entero>` siguen
igual.

Se comprueba en los dos caminos: cuando el tipo está escrito (`variable c: Caja<flotante> = ...`) y cuando se
deduce del `nuevo` (`variable c = Caja<flotante>.nuevo(...)`), que era el que se escapaba de la primera
comprobación.

Casos de rechazo `0020` y `0021`.

## [1.0.22] — 2026-11-23

### Sprint 150 — El contador que acumula (2026-11-23)

`ADR-028` dijo cómo se comparte estado sin romper el modelo: un tipo **aparte**, con recuento de referencias,
sin tocar `Caja`. Ya está.

```nooki
variable cuenta = Compartido<entero>.nuevo(0)

variable sube = funcion() -> entero => cuenta.sacar() + 1
variable baja = funcion() -> entero => cuenta.sacar() - 1

cuenta.poner(sube())
cuenta.poner(sube())
cuenta.poner(baja())

imprimir(textos.de_entero(cuenta.sacar()))   // 1
```

Los dos cierres ven **la misma** celda y el contador acumula: 0 + 1 + 1 − 1 = **1**.

`Compartido<T>` es `{ datos, referencias }`: nacer empieza en una referencia, capturarla suma, soltarla resta,
y a cero se libera. Por eso se puede capturar en un cierre, al revés que `Caja`, que es de un solo dueño.

### El fallo que salió, y por qué importa

La primera versión **filtraba la celda**: el recuento se quedaba en 1 para siempre porque la variable del
ámbito nunca se soltaba. Lo cazó ASan, no una prueba mía: el informe nombraba `nooki_compartido_nuevo` dos
veces.

Y el arreglo tampoco salió a la primera: registré la liberación mirando el **tipo escrito**, y en
`variable cuenta = Compartido<entero>.nuevo(0)` no hay tipo escrito —el tipo se deduce—, así que no se
registraba nada. Hubo que mirar el tipo ya calculado, que es el que siempre se sabe.

Después del arreglo, ASan: **cero menciones** a `nooki_compartido` en el informe de fugas. La celda muere
exactamente una vez.

### Lo que sigue faltando

`Compartido` guarda un entero, como `Caja`. Un `Compartido<texto>` o `Compartido<MiEstructura>` pide generar la
celda por tipo, que es el mismo trabajo que tiene pendiente `Vector<MiEstructura>` con colecciones dentro.

Caso `0103-compartido`.

## [1.0.21] — 2026-11-23

### Sprint 149 — Un agujero de memoria, cerrado (2026-11-23)

Al ir a buscar el contador que acumula —el caso que todo el mundo quiere de un cierre— me encontré una cosa
peor que no tenerlo.

**Capturar una `Caja` compilaba.** El entorno del cierre copiaba la estructura, así que el cierre y el ámbito
compartían el mismo `datos`, y esto **funcionaba**:

```nooki
variable caja = Caja<entero>.nuevo(0)
variable sube = funcion() -> entero => caja.sacar() + 1
// tras tres vueltas: 3
```

Pero si el cierre **sobrevivía** al ámbito, la caja se liberaba y el cierre se quedaba apuntando a memoria
libre. La ruta de escape ni siquiera compila hoy por otro motivo, pero el agujero estaba y era cuestión de
tiempo.

Ahora **capturar una `Caja`, un `Vector` o un `Mapa` es `NOK6003`**:

```
error[NOK6003]: ... capturar «caja»: una colección o una caja no se copia,
                y el cierre podría sobrevivirla
```

### ADR-028, y lo que se puede hacer mientras

El estado compartido entre cierres necesita una decisión de propiedad, y está escrita: **`Caja` no cambia**
(sigue siendo de un dueño) y, cuando haga falta compartir, será un tipo aparte, `Compartido<T>`, con recuento
de referencias. Hacer copiable `Caja` rompería el modelo que ya usan los programas.

Mientras tanto, el manual enseña el patrón que sí funciona: **el estado se pasa como valor**.

```nooki
variable estado = 0
variable siguiente = funcion(n: entero) -> entero => n + 1
estado = siguiente(estado)     // 1
estado = siguiente(estado)     // 2
```

Es explícito y no cuesta nada en ejecución, pero no es un contador escondido en el cierre. Eso queda para
`Compartido<T>`.

## [1.0.20] — 2026-11-23

### Sprint 148 — Mover un cierre entre variables (2026-11-23)

Lo último que faltaba de los cierres: pasarlo de una variable a otra, moviéndolo.

```nooki
variable a = funcion(n: entero) -> entero => n + uno
variable b = funcion(n: entero) -> entero => n * dos
imprimir(b(10))   // 20

b = a             // el entorno de «a» pasa a «b»
imprimir(b(10))   // 11
```

Después de moverlo, **el origen queda vacío**: su `codigo`, su `entorno` y su `soltar` se ponen a cero, así
que liberarlo al final del ámbito no hace nada. Y usarlo es un error del lenguaje, no un fallo en ejecución:

```
error[NOK5001]: no se puede usar «f»: el valor se movió antes
```

Ese detalle importa: sin la comprobación en el verificador, llamar a un cierre movido sería llamar a un
puntero nulo. Ahora lo caza el compilador.

**ASan sobre el código generado**: ninguna mención a `nooki_ent` ni a `nooki_cierre` en el informe de fugas.

### Los cierres, cerrados

Capturar (1.0.16), devolver (1.0.17), pasar (1.0.18), reasignar (1.0.19) y mover (1.0.20). `ADR-027` está al
día con los cuatro sprints que han hecho falta y con lo único que queda fuera: capturar `Vector`, `Mapa` o
`Caja`, y una `Caja` compartida que permita un contador que acumule de verdad.

Caso `0102-mover-cierres`.

## [1.0.19] — 2026-11-20

### Sprint 147 — Cambiar el cierre de una variable (2026-11-20)

Última pieza de los cierres: una variable que guarda un cierre puede **pasar a otro**, y el entorno viejo se
libera en el momento.

```nooki
variable base = 1
variable f = funcion(n: entero) -> entero => n + base
imprimir(textos.de_entero(f(10)))    // 11

base = 100
f = funcion(n: entero) -> entero => n * base
imprimir(textos.de_entero(f(10)))    // 1000
```

Cada asignación captura el valor **de ese momento**, que es lo que uno espera de una copia.

Se hace con `nooki_cierre_reemplazar`, que libera el entorno del destino y se queda con el nuevo. **ASan sobre
el código generado**: ni una mención a `nooki_ent` ni a `nooki_cierre` en el informe; lo único que sale son
las 10 bytes del temporal de `textos.de_entero`, el fallo viejo anotado.

### Lo que queda de los cierres

**Pasar un cierre de una variable a otra** (`otro = el_cierre`), que es moverlo entre variables y no una
copia. Hoy da `NOK6003` con un mensaje que lo dice. Y la `Caja` compartida, que es la que permitiría un
contador que de verdad acumule entre llamadas.

### ADR-027, puesto al día

El ADR prometía el movimiento en S145; la realidad han sido cuatro sprints (S144 captura, S145 devolver,
S146 pasar, S147 reasignar). Está corregido en el documento, con lo hecho y lo pendiente, para que el plan no
mienta.

Caso `0101-reasignar-cierres`.

## [1.0.18] — 2026-11-20

### Sprint 146 — Pasar un cierre a otra función (2026-11-20)

Faltaba lo que hace útil un cierre: dárselo a otra función. Ahora se pasa a un parámetro `cierre(...)`:

```nooki
funcion aplicar(f: cierre(entero) -> entero, n: entero) -> entero {
    retornar f(n)
}

variable mas_cinco: cierre(entero) -> entero = sumador(5)
imprimir(textos.de_entero(aplicar(mas_cinco, 10)))                             // 15
imprimir(textos.de_entero(aplicar(funcion(n: entero) -> entero => n * 2, 21))) // 42
```

La segunda línea es la que más costó: una lambda **sin capturas** es un puntero, y un cierre es una estructura.
Para que encajen, cada lambda sin capturas gana un **envoltorio** —la misma función con el entorno delante e
ignorado— y se envuelve en el sitio de la llamada cuando el parámetro lo pide.

Al pasarlo, el cierre **no se copia**: el parámetro lo usa y el dueño sigue siendo quien lo creó, así que el
llamante lo libera como siempre.

**ASan sobre el código generado**: ningún entorno perdido. El único informe que sale son 9 bytes del temporal
de `imprimir(textos.de_entero(...))`, que es el fallo viejo ya anotado.

### El mensaje, corregido

Decía «copiar, pasar o devolver el cierre», y pasaba de ser inexacto a mentir: devolver se puede desde la
1.0.17 y pasar desde esta. Ahora dice **«asignar o copiar»**, que es lo único que sigue sin poder hacerse.

Caso `0100-pasar-cierres`.

## [1.0.17] — 2026-11-20

### Sprint 145 — Fábricas de cierres (2026-11-20)

La 1.0.16 capturaba, pero un cierre no podía salir de la función que lo creó. Ahora **se devuelve**,
escribiendo el tipo `cierre(A) -> R`:

```nooki
funcion sumador(base: entero) -> cierre(entero) -> entero {
    retornar funcion(n: entero) -> entero => n + base
}

funcion principal() -> entero {
    variable mas_cinco: cierre(entero) -> entero = sumador(5)
    imprimir(textos.de_entero(mas_cinco(2)))   // 7
    retornar 0
}
```

Cada llamada da un entorno nuevo, así que dos sumadores no se pisan. El cierre que recibe el llamante es el
dueño y lo libera al salir de su ámbito.

Por debajo: el tipo `cierre(...)` se traduce a `nooki_cierre`; el tipo de vuelta de una función puede serlo;
al declarar una variable con ese tipo se apunta su firma (para poder llamarla y saber qué devuelve) y se
marca como algo que hay que liberar al salir del ámbito.

**ASan sobre el código generado**: el cierre nace en la fábrica, se usa en `main` y se libera allí; sin fugas
ni dobles liberaciones.

### Lo que queda para el sprint siguiente

**Pasar un cierre a otra función** y **asignarlo** a otra variable. Las dos son mover el entorno, y el
mensaje actual lo dice sin rodeos:

```
error[NOK6003]: ... copiar, pasar o devolver el cierre «f»: por ahora solo se puede llamar
```

Ese mensaje ya no es del todo cierto —devolver sí se puede—, así que se ajustará al añadir el paso por
parámetro.

Caso `0099-fabrica-de-cierres`.

## [1.0.16] — 2026-11-20

### Sprint 144 — Cierres: la lambda se lleva lo que usa (2026-11-20)

Hasta hoy una lambda solo veía sus parámetros; nombrar una variable de fuera era `NOK3001`. Ahora **se la
lleva copiada**:

```nooki
variable base = 10
variable saludo = "hola " + ""

variable suma = funcion(n: entero) -> entero => n + base
variable saluda = funcion(nombre: texto) -> texto => saludo + nombre

imprimir(suma(5))       // 15
imprimir(saluda("Ana")) // hola Ana
```

Ese valor es un **cierre**, de tipo `cierre(A) -> R`, y es **dueño** de lo capturado: lo libera al salir del
ámbito, como un `Vector`. La captura es una copia en el momento de crear la lambda, así que dentro de un
bucle cada vuelta se lleva la suya.

Por debajo: el generador emite por lambda una estructura de entorno, una función que la reserva copiando las
capturas (los `texto` con `nooki_texto_copiar`), otra que la libera, y la lambda con el entorno delante.
Dentro del cuerpo, un nombre capturado se emite como `entorno->campo`.

**ASan sobre el código generado**: los entornos se crean y se liberan; no hay ni un byte del entorno perdido.

### Lo que todavía no, y por qué

`ADR-027` decidió que el cierre **se mueva y no se copie**, igual que `Vector`. Pero mover —asignar, pasar a
otra función, devolver— es el siguiente sprint. Mientras tanto, esas tres cosas dan un error del lenguaje:

```
error[NOK6003]: el backend todavía no sabe traducir copiar, pasar o devolver el cierre «f»:
                por ahora solo se puede llamar
```

Antes de añadir eso salía un error del compilador de C (`incompatible type for argument 1`), que no le sirve
a nadie. También está fuera capturar `Vector`, `Mapa` o `Caja`: se mueven, no se copian.

### Un fallo viejo que salió mirando esto

`imprimir(f())` donde `f` devuelve un `texto` **fuga el temporal**. Es anterior a los cierres (se ve igual
con una función normal) y está anotado como pendiente: los valores con dueño que son temporales no se
liberan.

Caso `0098-cierres`.

## [1.0.15] — 2026-11-20

### Sprint 143 — Pruebas de biblioteca, y un fallo que salió (2026-11-20)

El lenguaje tenía 122 casos de conformidad y la biblioteca 220 firmas. Este sprint no añade nada visible:
añade pruebas donde no las había, con los resultados **calculados a mano**, no copiados de lo que el
compilador hiciera.

- `0093-listas`: suma, mayor, menor, promedio (división entera), pertenencia y la lista vacía.
- `0094-fechas`: la regla de los bisiestos con sus tres excepciones (2024 sí, 2023 no, 1900 no, 2000 sí),
  febrero según el año, los 366 días de 2024, el 1 de enero de 2024 como lunes y el 31 de diciembre tras
  sumar 365 días.
- `0095-autograd`: el gradiente de `w = x·y + x` — valor 8, `∂w/∂x = 4`, `∂w/∂y = 2`, y una resta con
  gradiente 1.
- `0096-textos`: unir con separador, la lista vacía, repetir cero veces, contar solapados («banana» tiene
  dos «ana»), y números a texto.

### El fallo que salió

**El resultado de un método de texto no conservaba su tipo.** Esto no compilaba:

```nooki
variable pieza = valor.subtexto(0, 1)
si (pieza == "m") { ... }     // «se esperaba un valor de tipo entero»
```

`subtexto`, `mayusculas`, `recortar` y compañía devolvían un valor sin tipo en el verificador, así que
compararlos o usarlos como texto fallaba. Corregido para los métodos de `texto` (y también cuando el texto
llega prestado con `&texto`). Caso `0097-metodos-de-texto`, que es el que lo cubre.

De paso quedó documentado un límite: **el CSV y los decimales con coma no se llevan bien**, porque la coma
separa campos. Está en el manual con la salida (dejar que DuckDB emita el número, que usa punto).

## [1.0.14] — 2026-11-18

### Sprint 142 — Lambdas (2026-11-18)

Pasar una función a otra ya se podía, pero había que declararla aparte y con nombre. Ahora se escribe donde
hace falta:

```nooki
imprimir(aplicar(21, funcion(n: entero) -> entero => n * 2))

variable triple = funcion(n: entero) -> entero => n * 3
imprimir(triple(5))
```

La forma es `funcion(parámetros) -> tipo => expresión`; el cuerpo es una sola expresión, que es lo que cabe
sin llaves ni `retornar`.

Por debajo es azúcar: el generador emite cada lambda como una función `static` aparte y por donde aparecía
deja su nombre. Se emiten **antes** de los cuerpos, con sus parámetros en un ámbito propio.

Una lambda **no captura**: solo ve sus parámetros. Usar una variable de fuera es `NOK3001` en la línea
exacta — lo comprueba el verificador, para que el error sea del lenguaje y no del compilador de C.

Caso `0092-lambdas`, con lambda directa, en variable, de dos parámetros y de texto.

## [1.0.13] — 2026-11-18

### Sprint 141 — Una función en una variable (2026-11-18)

La 1.0.12 dejaba pasar funciones como argumento, pero no guardarlas. Ahora sí, escribiendo el tipo:

```nooki
variable f: funcion(entero) -> entero = doblar
imprimir(f(21))     // 42

f = sumar_uno       // otra con la misma forma
imprimir(f(21))     // 22

imprimir(aplicar(10, f))   // y se pasa como cualquier valor
```

El verificador apunta las variables de tipo función en su ámbito para poder llamarlas; el generador emite la
declaración con el nombre dentro del puntero (`long long (*f)(long long) = nooki_doblar;`) y resuelve el tipo
de vuelta de la llamada.

**Lo que sigue sin poder hacerse es devolver una función**, y con eso no hay cierres ni `lambda`: un puntero
no lleva memoria consigo. Eso es el siguiente escalón, y es grande.

Caso `0091-funcion-en-variable`.

## [1.0.12] — 2026-11-18

### Sprint 140 — Funciones como argumento (2026-11-18)

Hasta hoy una función no se podía pasar a otra: `filtrar(numeros, es_par)` era imposible, y con eso no había
manera de escribir un `apply`, un `map` ni un `filtrar` propios.

Ahora sí, con un tipo `funcion(...) -> tipo` que es un **puntero a función**:

```nooki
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

variable pares = filtrar(&numeros, es_par)
```

Dentro de la función que la recibe, el parámetro se llama como cualquier función. El nombre de una función
sin paréntesis es su valor.

Por debajo: el tipo se traduce a `R (*)(A, B)`; el parámetro se emite con el nombre dentro
(`R (*cumple)(A, B)`); la llamada va sin el prefijo `nooki_`; y un nombre de función pasado como argumento se
emite con su nombre en C.

**Lo que no entra, y es a propósito:** no es un valor de primera clase. No se puede guardar en una variable
ni devolver desde una función, porque no hay cierres: es un puntero, sin memoria propia. Eso —funciones que
capturan su entorno— es otro trabajo, y bastante más grande.

Caso `0090-funciones-valor`, con `filtrar` y `mapear` sobre un vector.

## [1.0.11] — 2026-11-17

### Sprint 139 — Pedir una columna por su nombre (2026-11-17)

La tabla se leía por índice de columna. Ahora también por nombre, que es lo que se escribe sin pensar:

```nooki
si (datos.hay_columna(t, "unidades")) {
    variable unidades = datos.entero_por_nombre(t, f, "unidades")
    variable precio = datos.numero_por_nombre(t, f, "precio")
}
```

`indice_columna(t, &nombre)` da la posición (o `-1`), `hay_columna` dice si está, y
`columna_por_nombre`, `valor_por_nombre`, `numero_por_nombre` y `entero_por_nombre` leen sin llevar el índice
a mano. Además `guardar(t, &ruta)` escribe la tabla en un CSV.

De paso, el módulo `datos` no importaba `archivo`, y al añadir `guardar` eso salió como `NOK3001` al usar el
módulo. Corregido: el módulo declara sus importaciones.

**220 firmas** en la biblioteca.

## [1.0.10] — 2026-11-17

### Sprint 138 — Columnas calculadas en la tabla (2026-11-17)

La `Tabla` de la 1.0.9 sabía leer, pero no crecer: no había forma de añadir una columna con un valor
calculado. En pandas eso es `df["importe"] = df.unidades * df.precio`.

Ahora se puede, y el cálculo se escribe **en Nooki**, que es lo que hacía falta para no depender de que el
SQL supiera hacerlo:

```nooki
variable importes = Vector<texto>.nuevo()
variable f = 0
mientras (f < datos.filas(t)) {
    variable unidades = datos.entero_de(t, f, 1)
    variable precio = datos.numero(t, f, 2)
    importes.agregar(textos.de_flotante((unidades como flotante) * precio) + "")
    f = f + 1
}

variable nombre = "importe" + ""
datos.agregar_columna(t, &nombre, importes)
```

`agregar_columna` comprueba que haya tantos valores como filas, copia los textos y libera la estructura
anterior. El ejemplo `13-tabla` añade una columna `precio_medio` calculada fila a fila.

Esto cierra la diferencia que quedaba con un `apply` de pandas para el caso normal: recorrer y calcular con
código propio. Lo que sigue sin existir es pasarle **una función** a la tabla, y la indexación por etiqueta.

## [1.0.9] — 2026-11-17

### Sprint 137 — Una tabla en memoria, como un DataFrame (2026-11-17)

Hasta ahora `datos.consultar(sql)` devolvía **texto CSV**: para recorrer un resultado había que partirlo con
el módulo `csv` y convertir cada campo a mano. Faltaba el objeto.

Ahora `datos.tabla(sql)` devuelve una **`Tabla`** —el resultado ya en memoria, con sus columnas— y se
trabaja con ella:

```nooki
variable t = datos.tabla(&consulta)

mientras (f < datos.filas(t)) {
    variable ciudad = datos.valor(t, f, 0)        // texto
    variable unidades = datos.entero_de(t, f, 1)  // ya convertido
    total = total + datos.numero(t, f, 2)
    f = f + 1
}
datos.liberar(t)
```

`filas`, `columnas`, `nombre_columna`, `valor` (texto), `numero` y `entero_de` (convertidos),
`columna(t, c)` que devuelve la columna entera como `Vector<texto>`, y `a_texto` para el CSV. La tabla se
libera con `datos.liberar`.

DuckDB rellena la estructura en C directamente, sin pasar por el CSV intermedio: los nombres de columna y
los valores se guardan ya en memoria y los números se convierten con `strtod` y `strtoll`.

Ejemplo nuevo `ejemplos/13-tabla`, que consulta, recorre, suma y guarda el resultado. **212 firmas** en la
biblioteca.

## [1.0.8] — 2026-11-17

### Sprint 136 — Un vector de fichas, con su texto (2026-11-17)

Un `Vector` de estructuras solo admitía estructuras **sin campos con dueño**: meter una `ficha { nombre:
texto, edad: entero }` era `NOK6003`. Y un registro con un nombre es justo lo que se guarda en una lista.

Ahora se admite. El vector guarda **su propia copia** del texto y la libera, así que la variable de la que
salió sigue siendo de quien la escribió:

```nooki
variable lista = Vector<ficha>.nuevo()
lista.agregar(ficha { nombre: ana, edad: 30 })
variable primera = lista.obtener(0)
imprimir(primera.nombre)
```

El generador emite, para cada una de esas estructuras, tres ayudantes: copiar de verdad, dar una **vista**
(para leer sin liberar) y liberar. Con eso:

- `agregar` y `modificar` copian el texto; `modificar` libera el que había.
- `obtener` devuelve una vista: el texto es del vector, como en `Vector<texto>`.
- `vaciar` y `soltar` liberan los textos de todos los elementos.

Comprobado con ASan **sobre el código C generado** —no solo sobre el compilador—: sin fugas ni dobles
liberaciones. Caso `0089-vector-fichas`.

Lo que sigue sin admitirse es una estructura con una **colección o una caja** dentro, que exigiría copiarlas
en profundidad; el mensaje ahora lo dice así.

## [1.0.7] — 2026-11-17

### Sprint 135 — `.largo()` sobre el resultado de una llamada (2026-11-17)

La 1.0.6 traía los argumentos del programa, pero `sistema.argumentos().largo()` **no compilaba**: el
generador emitía `&llamada()`, y en C no se puede tomar la dirección de un valor temporal.

Ahora, cuando el receptor de un método de colección no es un sitio (una variable, un campo, un índice), se
le da uno con un literal compuesto —la misma idea que ya se usaba al prestar el resultado de una llamada—.

```nooki
variable lista = sistema.argumentos()
imprimir(lista.largo())                  // ya funcionaba
imprimir(sistema.argumentos().largo())   // y ahora también
```

El caso `0088-argumentos` comprueba las dos formas.

De paso, el integrado que cuenta los argumentos pasa a llamarse `cuantos_argumentos_programa`, para que no
comparta nombre con la función del módulo `sistema`. No era un fallo —`cuantos_argumentos()` funcionaba—,
sino dos cosas con el mismo nombre, que es una trampa para el siguiente que lo lea.

**Una nota sobre cómo se detectó esto, porque importa:** el fallo de `.largo()` salió del compilador, no de
una medición. Y una supuesta avería de `cuantos_argumentos()` que creí ver era un artefacto de medir el
código de salida a través de WSL, donde `$?` llegaba siempre a cero: comprobado después con el código de
salida real, la 1.0.6 lo hacía bien. Queda escrito aquí porque la primera versión de esta entrada decía lo
contrario.
## [1.0.6] — 2026-11-17

### Sprint 134 — Argumentos para el programa (2026-11-17)

El `main` que generaba el compilador era `int main(void)`: un programa de Nooki **no podía recibir
argumentos**. Para un lenguaje compilado eso deja fuera media vida real —un programa que recibe un archivo,
un modo, un número de iteraciones—.

Ahora `main` recibe `argc` y `argv`, y el módulo `sistema` los expone:

```nooki
usar sistema

funcion principal() -> entero {
    variable lista = sistema.argumentos()
    variable i = 0
    mientras (i < lista.largo()) {
        imprimir(lista.obtener(i))
        i = i + 1
    }
    retornar 0
}
```

`sistema.argumentos()` da la lista sin el nombre del programa, `cuantos_argumentos()` la cuenta y
`argumento(i)` una posición concreta (vacío si no existe).

Y `nooki ejecutar` se los pasa: **todo lo que va detrás del fuente** es para el programa, y las opciones
del compilador van antes. Cada argumento se entrecomilla por separado, así que uno con espacios llega
entero.

```bash
nooki ejecutar programa.oki uno "dos palabras"
```

Caso nuevo `0088-argumentos` y dos pruebas de CLI que comprueban que el programa recibe lo que se le pasa
(devuelve cuántos, y el código de salida lo dice).

## [1.0.5] — 2026-11-17

### Sprint 133 — `nooki ejecutar` en Linux (2026-11-17)

Un fallo que la 1.0.4 llevaba dentro: en Linux y macOS, `nooki ejecutar hola.oki` compilaba y después
fallaba con «sh: hola: not found». La causa es que el binario se lanzaba por su nombre relativo, y la
consola de Unix **no busca en el directorio actual**: hay que escribir `./hola`. En Windows no se veía
porque `cmd` sí lo busca.

Arreglado en el lanzamiento, y con una prueba que lo cubre de verdad: el caso cambia a la carpeta del
programa y lo invoca por su nombre a secas, que es la forma en que el fallo aparece; con la corrección
pasa y sin ella falla.

## [1.0.4] — 2026-11-17

Cuarta versión de la serie 1.0. Trae el análisis de datos dentro del lenguaje y deja el proyecto con la
biblioteca que hace falta, sin que el usuario tenga que instalar nada.

### Sprint 132 — `datos` sin proceso y con la biblioteca dentro (2026-11-17)

El módulo `datos` lanzaba el ejecutable de DuckDB para cada consulta. Ahora habla con su **API de C**, que se
abre en tiempo de ejecución: el programa no se enlaza contra DuckDB al compilar y, si no analiza datos, ni
siquiera la carga. La interfaz del módulo no ha cambiado.

Y la biblioteca viaja con la distribución: `duckdb.dll` junto al ejecutable en Windows, `libduckdb.so` en
Linux (la descarga la integración continua al empaquetar). Se puede usar otra con `NOOKI_DUCKDB`.

Dos cosas que costó aprender y que quedan escritas en el código:

- **El `duckdb_result` real es mayor que el que declara su cabecera**: con la estructura replicada (48
  bytes) el programa corrompía el montón. Ahora se reserva un colchón alineado de 4 KB, que es lo único que
  la API necesita, porque solo usa el puntero.
- **El nombre de una columna es de la biblioteca**, no del llamante: liberarlo con `duckdb_free` corrompe
  el montón y el programa revienta al destruir el resultado. Ese `free` sobraba.

Probado con DuckDB **1.2.2** (la que se empaqueta) y con la **2.0.0**.

### Sprint 131 — Análisis de datos con SQL (2026-11-16)

Las operaciones que se hacen con pandas —agrupar, pivotar, unir, ventanas deslizantes, describir— se pueden
hacer desde Nooki con el módulo `datos`, sin pasar por Python: `consultar`, `ejecutar`, `a_csv`, `a_parquet`
y `version`. Detrás está DuckDB, elegida después de comprobar contra datos reales que cubre `groupby`,
`pivot_table`, `rolling`, `merge`, `describe`, filtrado, ordenación y lectura y escritura de CSV y Parquet.
Lo que no cubre —`apply` con una función propia de Python, gráficas, Excel— sigue teniendo su camino con el
módulo `sistema`. El ejemplo `ejemplos/12-datos` hace las siete operaciones con su equivalente en pandas al
lado.

**19 módulos y 197 firmas** en la biblioteca.
## [1.0.3] — 2026-11-16

### Sprint 131 — Análisis de datos con SQL nativo (2026-11-16)

Las operaciones que se hacen con pandas —agrupar, pivotar, unir, ventanas deslizantes, describir— ya se
pueden hacer desde Nooki con un módulo **`datos`**, sin pasar por Python.

```nooki
variable consulta = "SELECT ciudad, SUM(unidades) FROM read_csv('ventas.csv') GROUP BY ciudad" + ""
imprimir(datos.consultar(&consulta))
```

`consultar` devuelve CSV; `a_csv` y `a_parquet` guardan el resultado. Detrás está **DuckDB**, que se eligió
después de comprobar contra datos reales que cubre lo que se usa de pandas: `groupby`, `pivot_table`
(`PIVOT`), `rolling` (ventanas), `merge` (join), `describe`, filtrado, ordenación y lectura y escritura de
CSV y Parquet. Lo que no cubre —`apply` con una función propia de Python, gráficas, Excel— sigue teniendo
su camino: el módulo `sistema` con un guion de Python.

El ejemplo `ejemplos/12-datos` hace las siete operaciones y las imprime, con su equivalente en pandas
comentado al lado. **19 módulos** y **196 firmas** en la biblioteca.

## [1.0.3] — 2026-11-16

### Sprint 130 — Hablar con otros programas (2026-11-16)

Hasta ahora un programa de Nooki no podía lanzar otro. Eso dejaba fuera todo lo que ya existe hecho: un
guion de Python con pandas, una herramienta del sistema, un conversor.

Ahora hay un módulo **`sistema`** con dos funciones:

- `sistema.ejecutar(&comando) -> entero`: lanza la orden y devuelve su código de salida.
- `sistema.capturar(&comando) -> texto`: lanza la orden y devuelve su salida estándar.

Con eso, usar pandas desde Nooki es un puente de tres pasos: el programa escribe el CSV, llama a
`python analisis.py entrada.csv salida.csv` y lee el resultado. Está en
`ejemplos/11-pandas`, y funciona: pandas agrupa y suma, y Nooki lee el resumen.

La orden se entrega al intérprete del sistema (`cmd` en Windows, `sh` en Linux), así que las comillas de
las rutas son responsabilidad de quien la escribe.

Caso nuevo `0087-sistema`. **117 casos**, **18 módulos** y **190 firmas** en la biblioteca.

## [1.0.3] — 2026-11-16

### Sprint 129 — Punteros en `inseguro` y la wiki en español (2026-11-16)

**Control del hardware.** Dentro de `inseguro { }` hay un tipo `Puntero` y ocho operaciones: `reservar`,
`liberar`, `leer_en`, `escribir_en`, `leer_flotante_en`, `escribir_flotante_en`, `desde_direccion` y
`direccion_de`. Permiten pedir memoria, leerla y escribirla con desplazamientos y construir un puntero a una
dirección concreta, que es como se habla con los registros de un dispositivo. Fuera de `inseguro` no existen
(`NOK3013`). Las lecturas van con `memcpy`, así que valen en direcciones alineadas o no.

**Formato del código.** Se pasó `clang-format` a todo el compilador (2 321 desviaciones a cero) y el trabajo
de formato de la integración continua quedó en verde. Hubo que excluir la plantilla `version.hpp.in`, que
`clang-format` rompe, y quitar un `#include <shellapi.h>` que el orden alfabético ponía antes de
`windows.h`.

**La wiki en español.** Las 34 páginas de la wiki que DeepWiki genera para el repositorio, traducidas y
versionadas en `docs/wiki-es/`, con una herramienta que las descarga y las ensambla en HTML y PDF
(`herramientas/descargar-wiki.ps1`). Se corrigieron además los datos desfasados del original y se recuperaron
los diagramas, que la primera versión tiraba.

**113 → 116 casos** de conformidad y **47 diagnósticos**.

## [1.0.2] — 2026-11-16

### Sprint 128 — Punteros y memoria manual (2026-11-16)

El pilar que faltaba de la visión original: controlar el hardware como en C, pero sin renunciar a las
comprobaciones del resto del lenguaje.

Dentro de `inseguro { }` hay ya un tipo **`Puntero`** y ocho operaciones: `reservar`, `liberar`,
`leer_en`, `escribir_en`, `leer_flotante_en`, `escribir_flotante_en`, `desde_direccion` y `direccion_de`.
Con eso se pide memoria, se lee y se escribe en ella con desplazamientos, y se construye un puntero a una
dirección concreta —que es como se habla con los registros de un dispositivo.

Es un tipo crudo a propósito: se pasa por valor, no tiene dueño, no se libera solo y no comprueba límites.
Fuera de `inseguro` no existe: `NOK3013`. Las lecturas y escrituras van con `memcpy`, así que funcionan en
cualquier dirección, alineada o no, y un puntero nulo no lee ni escribe.

Caso nuevo `0086-punteros`. **116 casos** y **47 diagnósticos.**

## [1.0.2] — 2026-11-16

Segunda versión de la serie 1.0. Cierra la API de inteligencia artificial, añade colecciones que faltaban y
deja el repositorio presentable.

**Datos y colecciones.** `Vector<flotante>`, `Vector` de estructuras propias, `Mapa<texto, flotante>` y
`Mapa<texto, texto>`. Módulo `csv` para leer datos, `archivo.agregar` para escribir un registro y
`textos.de_entero` / `de_flotante` para meter números dentro de un mensaje.

**Inteligencia artificial.** Redes de una y dos capas ocultas, de 1 a 64 entradas y 2 a 16 clases,
entrenamiento por lotes con momento, y guardar y cargar las tres redes. `evaluar_profunda` para medir con
datos que no se vieron al entrenar.

**Lenguaje.** `sino si` encadenado, `para (i, x en coleccion)` con el índice, y prestar el resultado de una
llamada o una variable de tipo propio.

**Repositorio.** Portada con distintivos y captura, guías por audiencia verificadas, paquete de Linux
publicado por la integración continua en cada versión, y una herramienta para bajar la wiki de DeepWiki en
HTML y PDF. Los diez ejemplos del repositorio se compilan en cada `ctest`.

**115 casos de conformidad · 18 suites · Windows y Linux en verde.**

### Sprint 127 — `Vector` de estructuras (2026-11-15)

Ya se pueden guardar estructuras propias en un vector, con su `agregar`, `obtener`, `modificar`, `largo`,
`vaciar` y `soltar`, y recorrerlas con `para (i, x en v)`:

```nooki
variable puntos = Vector<punto>.nuevo()
puntos.agregar(punto { x: 1, y: 2 })
variable p = puntos.obtener(0)
imprimir(p.x)
```

El vector **se queda con el valor**, como `Vector<texto>`: no se copia nada por detrás ni hay que liberar
nada a mano. Por eso esta primera versión admite estructuras **sin campos con dueño** (`texto`, `Vector`,
`Mapa` o `Caja`): esas necesitarían copia y liberación profundas, y el compilador lo dice con claridad en
vez de generar algo que se rompa:

```
error[NOK6003]: el backend todavía no sabe traducir un Vector de la estructura «ficha»,
que tiene campos con dueño
```

De paso hubo que abrir los préstamos: `&punto` sobre una variable de tipo propio era «solo se puede
prestar una Caja». Ahora se presta una estructura, una colección o un texto, y se sigue rechazando
prestar algo que ya es un préstamo (sería un puntero a puntero).

**Y ASan encontró un fallo de verdad.** Al pasar la cadena de saneamiento, el verificador daba
`stack-use-after-return`: el ámbito guardaba el nombre de la estructura como **vista** a una cadena local
que ya había muerto, y `tipo_miembro` leía de ahí. Ahora el ámbito es dueño del nombre. Sin ASan, eso
habría sido un fallo silencioso en un programa con estructuras.

Caso nuevo `0085-vector-estructura`. **115 casos.**

## [1.0.1] — 2026-11-15

### Sprint 126 — Un programa que lo junta todo (2026-11-15)

`ejemplos/10-clasificador`: escribe un CSV con 225 puntos de tres clases, lo lee, entrena una red de dos
capas ocultas y **dibuja la frontera que ha aprendido**. Si hay entorno gráfico la pinta en una ventana de
480×480; si no, en caracteres. Acierta **225 de 225**.

Es el primer programa que usa las tres piezas a la vez —datos, modelo y ventana—, y con él la suite
aprende a comprobar algo que faltaba: **todos los ejemplos de `ejemplos/` se compilan** en cada `ctest`
(10 programas), además de los del manual y la referencia.

Probando la captura de la ventana salió un detalle: `PrintWindow` devuelve estados intermedios del
dibujado, así que no publiqué la imagen. El ejemplo deja constancia de su salida por consola, que sí está
verificada.

## [1.0.1] — 2026-11-15

### Sprint 125 — `Mapa<texto, texto>` (2026-11-15)

El mapa solo llevaba números, así que una agenda, un diccionario o una tabla de configuración había que
inventarla con dos vectores en paralelo. Ahora el valor puede ser **texto**:

```nooki
variable agenda = Mapa<texto, texto>.nuevo()
agenda.insertar(&ana, telefono)
imprimir(agenda.obtener(&ana))
```

El mapa guarda **copias** de la clave y del valor, y libera el valor viejo al actualizar o al quitar — que
es donde este tipo de estructura suele romperse. `obtener` devuelve una **vista**: el texto es del mapa,
no del llamante. Comprobado con ASan: sin fugas ni dobles liberaciones.

Caso nuevo `0084-mapa-texto`. **114 casos.**

## [1.0.1] — 2026-11-15

### Sprint 124 — Portada, paquete de Linux y dos huecos del lenguaje (2026-11-15)

**El LEEME es ahora la portada.** Distintivos de integración continua, versión, licencia y número de
casos; un programa de veinte líneas que entrena una red neuronal y la usa; la captura de la aplicación de
escritorio; y el manual y la referencia al principio de la documentación.

**Paquete de Linux en cada versión.** Un flujo nuevo (`.github/workflows/publicar.yml`) que, al empujar
una etiqueta, compila en Linux, empaqueta y adjunta el archivo a la versión — comprobando antes que el
binario del paquete responde y ejecuta un ejemplo. El empaquetador de Linux incluye ya los mismos
documentos que el de Windows, con las guías y sus PDF.

**Dos huecos del lenguaje, cerrados:**

- **`para (i, x en coleccion)`**: la posición además del elemento, sin llevar un contador a mano.
- **`archivo.agregar(ruta, texto)`**: añadir al final sin borrar lo que hubiera, que es lo que hace falta
  para un registro.

Casos nuevos `0082-para-indice` y `0083-archivo-agregar`. **113 casos.**

## [1.0.1] — 2026-11-15

Primera versión posterior a la 1.0: cierra la API de inteligencia artificial, añade `Vector<flotante>` y
`Mapa<texto, flotante>`, entrenamiento por lotes con momento, lectura de CSV, guardar y cargar las tres
redes, formato de números dentro de un texto y `sino si`. Incluye las guías por audiencia y su
verificación automática.

### Sprint 123 — El mapa de flotantes y prestar una llamada (2026-11-15)

**`Mapa<texto, flotante>`.** Solo había mapas de enteros, así que una tabla de notas o de precios había
que escalarla a mano. Ahora el valor puede ser `entero` o `flotante`, con el mismo juego de operaciones
(`insertar`, `obtener`, `contiene`, `quitar`, `largo`, `claves`) y sin truncar: `notas.obtener(&ana)`
devuelve `9,75`, no `9`.

**Prestar el resultado de una llamada.** `&campos.obtener(1)` era `NOK4008` («solo se puede prestar una
Caja»), así que había que guardar el campo en una variable antes de pasarlo. Ahora vale cualquier
expresión: el compilador le da un sitio temporal donde vivir. Ese rodeo me lo encontré dos veces
escribiendo el ejemplo de CSV, y era la comodidad que más estorbaba.

Casos nuevos `0080-mapa-flotante` y `0081-prestamo-llamada`. **111 casos.**

### Sprint 122 — Cerrar la API de IA y dos comodidades del lenguaje (2026-11-15)

### Sprint 122 — Cerrar la API de IA y dos comodidades del lenguaje (2026-11-15)

**Guardar la red profunda.** `guardar_profunda` / `cargar_profunda`, con cabecera propia (`NOOKIPRF`):
pesos de las dos capas, sesgos, muestras y etiquetas. Cargar el archivo de otra red devuelve `0`. Las
tres redes tienen ya su archivo y no se confunden entre ellas (`NOOKIRED`, `NOOKICLS`, `NOOKIPRF`).

**Medir con datos que no vio.** `evaluar_profunda(red, &p, cual)` dice si acierta una muestra concreta,
que es lo que hace falta para separar entrenamiento de prueba. En el ejemplo: entrena con 63 muestras y
acierta **18 de 18** en las 18 que no usó.

**`sino si`.** Encadenar condiciones ya no obliga a anidar bloques; es azúcar sobre el `sino`.

Casos nuevos `0077-red-profunda-guardar`, `0078-sino-si` y `0079-particion`. **109 casos.**

Queda pendiente de la lista: `Mapa<texto, flotante>` (sólo hay mapas de enteros) y poder prestar el
resultado de una llamada (`&lista.obtener(0)`), que hoy obliga a guardarlo antes en una variable.

### Sprint 121 — Publicado, y entrenar por lotes (2026-11-14)

### Sprint 121 — Publicado, y entrenar por lotes (2026-11-14)

**El proyecto está en GitHub**: <https://github.com/Master2020-A/nooki>, público, 130 commits. La primera
ejecución de la CI dio la razón a publicar: **Windows MSVC y Linux GCC pasan**, y a la vez salieron dos
cosas que sólo se ven fuera de esta máquina — el trabajo de formato se caía porque `.clang-format` tenía
un bloque `Language: YAML` que la versión del ejecutor no entiende, y el trabajo de macOS quedó cancelado
antes de configurar.

**Entrenar por lotes, con momento.** `redes.entrenar_profunda_lote(red, vueltas, tasa, lote, momento)`
acumula los gradientes de `lote` muestras y los aplica de una vez, conservando parte de la dirección
anterior. Con eso:

| Problema | Muestra a muestra | Por lotes + momento |
|---|---|---|
| Paridad de 4 bits | **8 de 16** (clase mayoritaria) con toda configuración probada | **16 de 16** |

**Y los números se pueden meter en un texto.** `"" + 42` era un error de tipo, así que no había forma de
componer un mensaje con un número dentro. Ahora `textos.de_entero(42)` da `"42"` y
`textos.de_flotante(2.5)` da `"2,5"`, con el mismo formato que `imprimir`: coma decimal, sin ceros de más.
Están escritos **en Nooki**, no en C, para que funcionen en cualquier plataforma.

Casos nuevos `0075-lotes-momento` y `0076-formato-numeros`. **106 casos.** La CI, además, enseñó que
`macos-14` no está disponible para esta cuenta: el trabajo se cancela antes de arrancar, así que pasa a
`macos-13` y como opcional, para que no tumbe la ejecución.

### Sprint 120 — Leer CSV y red de dos capas (2026-11-14)

### Sprint 120 — Leer CSV y red de dos capas (2026-11-14)

**Leer datos de verdad.** Faltaba lo más básico para usar el lenguaje con datos: convertir texto en
números y leer un archivo separado por comas.

- **`texto.a_flotante()`**: convierte un número escrito, con punto **o coma** decimal; si no hay dígitos,
  `0`. Con eso `"7,5".a_flotante()` es `7,5` y ya se puede sumar.
- **Módulo `csv`**, escrito en Nooki: `filas`, `campos`, `campos_con`, `columnas`, `a_numero`, `a_entero`.
  `campos_con` existe por un motivo que salió al probarlo: con comas como separador **y** comas
  decimales, las columnas se rompen; con `;` caben las dos cosas.

Y un arreglo que salió de ahí: pasar un parámetro `&texto` a un método de texto (`dividir(separador)`)
generaba C inválido; ahora se desreferencia solo.

**Red de dos capas ocultas.** `nueva_profunda`, `ejemplo_profunda`, `entrenar_profunda`,
`predecir_profunda`, `confianza_profunda`, `aciertos_profunda`, `liberar_profunda`. Va en su propia
estructura para no tocar la de una capa, y aprende las tres bandas diagonales al completo (**81 de 81**).

Lo que **no** consigue, y queda dicho: la **paridad de 4 bits** se queda en 8 de 16 —la clase
mayoritaria— con cualquier configuración probada. El descenso de gradiente plano no basta para eso.

**Y un fallo de fondo: los escapes no se aplicaban.** `"a\nb"` imprimía `a\nb` —el lexer validaba la
secuencia y el generador la volvía a escapar, así que el carácter nunca llegaba—. Ahora `\n`, `\r`, `\t`,
`\\`, `\"` y `\'` se aplican de verdad, y `\0` se rechaza (`NOK1009`) porque un texto con un cero dentro
se cortaría al usarlo como cadena. Salió al probar `csv`: el programa escribía archivos con la barra y la
`n` en vez de un salto.

Casos nuevos `0072-csv`, `0073-red-profunda` y `0074-escapes`. **104 casos.**

### Sprint 119 — Las guías, comprobadas y dentro del paquete (2026-11-14)

### Sprint 119 — Las guías, comprobadas y dentro del paquete (2026-11-14)

Las cuatro guías por audiencia (usuario, administrador, desarrollador y referencia del lenguaje) entran
en el repositorio, en el paquete y en el LEEME, con sus PDF.

**Y se comprueban.** `herramientas/verificar-guia.ps1` extrae los bloques `nooki` de una guía y prueba
cada uno de tres formas —tal cual, metido en un `principal` y con un `principal` añadido—; solo canta
cuando **ninguna** funciona. Resultado:

| Guía | Bloques | Fallos reales |
|---|---|---|
| Usuario | 59 | 0 |
| Desarrollador | — | 0 |
| Administrador | — | 0 |
| Referencia del lenguaje | — | 0 (las plantillas de sintaxis no son código) |

Los únicos bloques que no compilan son fragmentos que usan variables del texto que los rodea, ejemplos
de dos archivos, plantillas de gramática y bloques que enseñan un error a propósito (marcados con
`// error[NOK...]`); el script los distingue.

### Sprint 118 — `Vector<flotante>` y redes de hasta 64 entradas (2026-11-14)

### Sprint 118 — `Vector<flotante>` y redes de hasta 64 entradas (2026-11-14)

**El lenguaje no tenía vectores de decimales.** Solo `Vector<entero>` y `Vector<texto>`, y sin eso no se
pueden pasar datos reales a una red. Ahora `Vector<flotante>` funciona entero: crear, `agregar`,
`obtener`, `modificar`, `largo`, `vaciar`, recorrerlo con `para` y devolverlo de una función. Su elemento
es un `flotante` también para el verificador, así que `suma = suma + x` dentro de un `para` compila.

**Y con eso la red pasa de 4 entradas a 64:**

```
redes.nueva_clases(entradas, ocultas, clases)   // entradas: 1 a 64
redes.ejemplo_datos(red, &v, cual)              // v mide `entradas`
redes.predecir_datos(red, &v)
redes.probabilidad_datos(red, &v, cual)
```

El runtime va en un archivo aparte y no ve el tipo del lenguaje, así que declara una **vista** con los
mismos tres campos (`datos`, `largo`, `capacidad`) y comprueba la longitud antes de leer nada: un vector
con el tamaño equivocado se rechaza con `false` en vez de leer fuera de rango.

Comprobado con una red de **8 entradas y 2 clases: 40 de 40**. Casos nuevos `0070-vector-flotante` y
`0071-red-entradas`. **101 casos.**

De paso se arregló el `para` sobre vectores, que declaraba la variable del bucle como `long long` y
**truncaba los decimales** sin avisar, y las funciones propias que devuelven una colección ahora se
pueden prestar con `&` (antes daba `NOK4008`).

### Sprint 117 — Guardar también la red de clases (2026-11-14)

### Sprint 117 — Guardar también la red de clases (2026-11-14)

> **Incidente, y cómo se cerró.** La herramienta de troceado de literales
> (`herramientas/partir-literales.ps1`) **borró código del fuente**: al reescribir `runtime_ia.cpp` se
> perdió el bloque que acababa de añadir, y con él la corrección del `exp`. Se detectó porque el binario
> de MSVC no encontraba `nooki_ia_clases_guardar` al enlazar, y se comprobó buscando la cadena
> `NOOKICLS` dentro del ejecutable. Se restauró el fuente desde el repositorio, se reinsertó el bloque y
> la herramienta ahora **compara el contenido antes y después** y se niega a escribir si el troceado
> cambiaría una sola línea.

```
redes.guardar_clase(red, &ruta) -> booleano
redes.cargar_clase(&ruta) -> entero
```

Formato propio con cabecera **`NOOKICLS`**, para que no se confundan: cargar el archivo de la red
binaria en la de clases (o al revés) devuelve `0`, igual que un archivo truncado o con una etiqueta
fuera de rango. Se guardan los pesos, los sesgos, las **muestras y sus etiquetas**, así que al cargar se
puede seguir entrenando. Una red de 3 clases con 81 muestras ocupa 3,5 KB.

El ejemplo `09-clases` guarda y recarga, y comprueba que la copia acierta lo mismo. Caso nuevo
`0069-clases-guardar`. **99 casos.**

### Sprint 116 — Clasificar en varias clases (2026-11-14)

### Sprint 115 — Guardar y cargar la red (2026-11-14)

Entrenar cuesta tiempo y al cerrar el programa se perdía todo. Ahora:

```
redes.guardar(red, &ruta) -> booleano
redes.cargar(&ruta) -> entero      // la red, o 0 si el archivo no sirve
```

- **Formato binario** con cabecera `NOOKIRED`, una versión, la forma de la red, los pesos, los sesgos
  y **las muestras**. Un XOR entrenado ocupa 320 bytes.
- Se guardan **también los ejemplos**, así que al cargar se puede **seguir entrenando** donde se dejó.
- Cargar un archivo que no existe, está truncado o no es de Nooki devuelve `0`, sin romper nada.
- Ejemplo `08-red` guarda y recarga la red y comprueba que predice lo mismo; caso `0067-red-guardar`
  para la suite (incluido el rechazo de un archivo ajeno). **97 casos.**

### Sprint 114 — Una red que aprende de verdad (2026-11-14)

### Sprint 114 — Una red que aprende de verdad (2026-11-14)

**El entrenamiento no terminaba.** Escribiendo el ejemplo del círculo, `redes.entrenar(red, 3000, 0.5)`
con 81 ejemplos no acababa en más de diez minutos. La causa: **cada nodo del grafo de autograd se
apilaba en una lista global y no se liberaba nunca**, así que cada pasada creaba decenas de nodos y
`auto_atras` los recorría **todos** para poner los gradientes a cero. Memoria y tiempo crecían de forma
cuadrática: 243 000 pasadas = millones de nodos.

Ahora el entrenamiento marca el principio del grafo antes de cada pasada y lo libera al terminarla, sin
tocar los parámetros. **De más de 10 minutos a 5,7 segundos** el mismo entrenamiento.

Y con eso la red aprende: `ejemplos/08-red` clasifica puntos dentro de un círculo —una frontera que
**ninguna recta separa**, así que hace falta la capa oculta— con error **0,000022** y **81 de 81**
aciertos en 14 segundos. El programa dibuja la frontera que ha aprendido en ASCII.

**Dos fallos más, de paso:**

1. **`booleano == booleano` no compilaba** (`NOK4001`): comparar dos condiciones era imposible.
   Ahora `==` y `!=` funcionan entre booleanos, y el orden (`<`, `>`) sigue siendo un error, que es lo
   correcto.
2. **`nooki.toml` no estaba documentado.** Está en [`docs/PROYECTO.md`](docs/PROYECTO.md): qué es,
   cuándo hace falta, el formato exacto que acepta el parser, cómo resuelve los módulos y lo que
   todavía no hace (versiones, descarga, dependencias transitivas).

Caso nuevo `0066-red-neuronal` (XOR en 2 s, para la suite). **96 casos.**

### Sprint 113 — `construir` entiende las carpetas (2026-11-14)

### Sprint 113 — `construir` entiende las carpetas (2026-11-14)

Estar en `ejemplos/` y escribir `nooki construir` daba «aquí no hay un proyecto», que es verdad y no
ayuda: esa carpeta contiene **siete** programas, uno por subcarpeta. Ahora:

- Si la carpeta tiene subcarpetas con `principal.oki`, el error **las lista** y dice el comando exacto:

```
error[NOK0001]: aquí no hay un proyecto de Nooki
   = ayuda: esta carpeta contiene 7 programas, cada uno en su carpeta:
            01-hola/principal.oki
            …
   = ayuda: «nooki construir 01-hola» construye ese;
            «nooki ejecutar 01-hola/principal.oki» lo ejecuta
```

- **`nooki construir [carpeta]`** acepta una carpeta: construye ese proyecto y deja el ejecutable
  dentro. Ya no hay que cambiar de directorio.

Y de paso: el archivo `ejemplos/hola.oki` que se había quedado con la salida del programa pegada dentro
(`retornar 0empieza`) se ha reparado.

### Sprint 112 — Instalar de verdad (2026-11-14)

`nooki construir` no funcionaba porque **`nooki` no estaba en el `PATH`**: el binario vivía en
`build\windows-mingw\compilador\`, y la documentación daba por hecho que estaba instalado sin decir
cómo. Dos arreglos:

1. **`herramientas\instalar.ps1`**: copia el ejecutable a `%LOCALAPPDATA%\Nooki\bin`, añade esa carpeta
   al `PATH` del usuario (sin administrador, respetando el tipo del valor de registro) y comprueba que
   responde. `-Compilar` compila antes; `-Desinstalar` lo quita y deja el `PATH` **exactamente** como
   estaba (comprobado). El paquete de distribución ahora lo incluye y `INSTALAR.txt` lo usa.
2. **El mensaje de `construir` fuera de un proyecto**: decía «no se encontró el punto de entrada» y
   sugería crear `principal.oki`, sin mencionar `nooki nuevo`. Ahora dice «aquí no hay un proyecto de
   Nooki», distingue si falta el manifiesto, y propone las dos salidas: `nooki nuevo demo` o
   `nooki compilar archivo.oki`.

De paso: el paquete **no incluía `MANUAL.md` ni `REFERENCIA.md`**. Ahora sí (12 documentos).

### Sprint 111 — Colores variados y referencia del lenguaje (2026-11-14)

### Sprint 111 — Colores variados y referencia del lenguaje (2026-11-14)

**Los colores.** `funcion` y `variable` salían del mismo token, así que el editor los pintaba igual.
Ahora cada construcción tiene su categoría y su color: la palabra y el nombre de una función, la de una
variable, los tipos declarados, los tipos primitivos, los genéricos, las llamadas, los métodos, los
campos, las etiquetas de un literal, los literales, los modificadores, los módulos y las referencias
(`&`, `&mutable`, `?`). El plugin pasó de 15 a **26 categorías**, y cada una se puede ajustar en
*Settings → Editor → Color Scheme → Nooki*, con una vista previa que las muestra todas.

**La referencia.** `REFERENCIA.md`: 12 secciones con el léxico, los tipos y sus rangos, la tabla de
precedencia **real** del parser, las sentencias, las declaraciones, los miembros de `texto`/`Vector`/
`Mapa`/`Caja`, la biblioteca (152 firmas), la memoria, los diagnósticos y las herramientas. Las tablas
de palabras reservadas, diagnósticos y biblioteca las **genera** `herramientas/generar-referencia.py`
desde el compilador, así que no pueden desincronizarse.

**Seis fallos que destapó la referencia**, todos arreglados:

1. Los operadores de bits y desplazamientos estaban en el parser y en las asignaciones compuestas, pero
   **no en las expresiones**: `a & b` daba `NOK6003`.
2. `Vector.modificar` y `Vector.vaciar` **no existían** en el runtime: el generador emitía llamadas a
   funciones inexistentes y el C no compilaba. (El manual ya los documentaba: mentía.)
3. `Caja.sacar` y `Caja.poner` tampoco existían, y `imprimir(caja.sacar())` no sabía el tipo.
4. `texto.sin_ultimo()` y `texto.agregar_codigo()` no estaban en la lista de métodos que devuelven
   texto, así que `imprimir(t.sin_ultimo())` generaba C inválido.
5. Los métodos de un mapa o de una caja no tenían tipo, así que no se podían imprimir ni asignar.
6. **Un tipo inventado se aceptaba en silencio**: `variable n: natural = 1` compilaba como `entero`.
   Ahora da `NOK3003`, que es lo que el lenguaje promete: lo que no se puede garantizar se rechaza.

Y dos casos nuevos: `0064-operadores-bits` y `0065-miembros`. **95 casos.**

### Sprint 110 — Plugin de verdad para RustRover (2026-11-14)

### Sprint 110 — Plugin de verdad para RustRover (2026-11-14)

El bundle TextMate no servía en RustRover: **no trae el soporte de TextMate**. Lo comprobé mirando dentro
de un RustRover 2026.1 instalado —`plugins/textmate` no existe—, así que la página *Settings → Editor →
TextMate Bundles* no aparece y no hay nada que instalar desde la tienda.

Así que hay un **plugin de verdad**: `editores/jetbrains/Nooki-1.0.0.jar` (16 KB), con lexer propio,
colores, `Ctrl+/` para comentar y emparejado de llaves.

**Verificado, no supuesto:**

- `.probar-carga.ps1` arranca un RustRover con configuración temporal (sin tocar la del usuario), lee su
  registro y lo cierra. El registro dice `Loaded custom plugins: Nooki (1.0.0)`.
- El lexer se prueba fuera del IDE con `DepurarLexer`: un programa de muestra da **59 tokens y cero
  desconocidos**, con comentarios, textos de tres comillas, `0x1F`, `&&`, `->` y las tildes.
- Se compila **sin Gradle ni descargar el SDK**, contra las bibliotecas del IDE instalado
  (`.\plugin\compilar.ps1`), y el script elige el RustRover y el JDK más nuevos que encuentre.

Un fallo de paso: el `.gitignore` tenía `` `n `` literales en vez de saltos de línea desde hacía tiempo,
así que las reglas `panico/` y `rutas/` no funcionaban. Corregido.

### Sprint 109 — Resaltado para JetBrains (2026-11-14)

Nooki se colorea en **RustRover, IntelliJ, CLion y el resto de IDEs de JetBrains**, con un bundle
TextMate que funciona en todos ellos sin compilar nada:

```
editores/jetbrains/
├── Nooki.tmbundle/          la carpeta que se le pasa al IDE
│   ├── info.plist
│   └── Syntaxes/Nooki.tmLanguage
├── Nooki.tmbundle.zip       lo mismo, para moverlo
└── LEEME.md                 instalación en cuatro pasos
```

- **Una sola definición, tres editores**: `herramientas/generar-gramaticas.py` escribe el JSON de VS
  Code y los dos `.plist` de JetBrains desde la misma tabla de palabras y patrones, así que no pueden
  resaltar cosas distintas.
- **Verificada, no solo generada**: `herramientas/verificar-gramatica.py` comprueba que las **26
  expresiones regulares compilan** y que doce construcciones reales caen en su regla. Se ejecuta sola
  al generar; una expresión mal escrita fallaría en silencio dentro del editor.
- **Las palabras clave son las del lenguaje de verdad**: se quitaron `sinosi`, `intentar`, `atrapar`,
  `asincrono`, `mixin`… que venían del plan original y no existen, y entraron `inseguro`, `asm`,
  `&mutable` y `"""…"""`. El resaltado de Vim tenía el mismo desfase y también se corrigió.
- El `LEEME` de JetBrains explica además cómo conectar **`nooki lsp`** con LSP4IJ para tener errores
  subrayados, autocompletado e ir a la definición.

### Sprint 108 — Manual del lenguaje (2026-11-14)

El manual completo de Nooki: 25 capítulos, de «hola, mundo» a los rasgos, la memoria y la IA. Está en
[MANUAL.md](MANUAL.md).

**Y es verificable**: sus **65 programas** son bloques `nooki` que la suite extrae y compila en cada
`ctest`. Si el lenguaje cambia y un ejemplo se rompe, falla `manual`. La documentación no puede mentir.

Escribirlo destapó **cuatro fallos del lenguaje**, todos arreglados:

1. **`x como flotante` no tenía tipo** en el verificador: cualquier uso de una conversión daba un error
   de tipo falso.
2. **La variable de un `para` sobre `Vector<texto>` se trataba como entero**, así que `para (nombre en
   nombres)` no dejaba usar `nombre` como texto.
3. **`coincide` no contaba la forma `enumeracion.variante`** al comprobar que cubre todos los casos: un
   emparejamiento exhaustivo se rechazaba con `NOK4006`.
4. **Una variante sin datos dentro de una enumeración con datos** generaba C inválido al usarla como
   valor (`forma.sin_forma`). Ahora se construye la estructura con su etiqueta.

Y uno de sintaxis: **`hereda` e `implementa` solo valían en un orden**; ahora valen los dos.

### Sprint 107 — Tres fallos de memoria que destapó el manual (2026-11-14)

Empezando a escribir el manual compilé un programa de muestra con un `Mapa`. **Corrompía el montículo**
y no imprimía nada. Tirando de ese hilo salieron tres fallos de propiedad distintos:

1. **`Mapa.insertar` se quedaba con la clave sin copiarla** y, si la clave ya existía, **liberaba la del
   llamante**. Doble liberación segura. Ahora el mapa guarda su propia copia y nunca libera la ajena.
2. **Asignar un texto nuevo no liberaba el viejo**: `resultado = resultado + " "` filtrada cada vuelta.
   Ahora la asignación pasa por `nooki_texto_asignar`, que libera el búfer anterior — evaluando el valor
   nuevo antes de liberar, que es el orden que importa.
3. **`variable x = *prestamo` aliaseaba el búfer** en lugar de copiarlo, así que los dos lo liberaban.
   Ahora se copia.

Con los tres, los casos de texto y de mapa pasan con ASan **sin una sola marca de corrupción**.

- **Caso `0063-mapa`**: insertar, actualizar la misma clave, buscar, quitar y comprobar que las claves
  siguen siendo del programa. **93 casos.**
- **Limitación anotada**: quedan fugas de unos pocos bytes por **temporales de expresión** —el resultado
  de `textos.unir(...)` pasado directo a `imprimir` no se libera—. No corrompe nada y se cierra el
  programa con memoria del sistema. Está en `DECISIONES.md` (A-18).

### Sprint 106 — Lo que la CI habría encontrado (2026-11-14)

Antes de publicar compilé con **el preset exacto que usa la CI** (`windows-msvc`, Visual Studio 17
2022). Falló, y el fallo era real:

```
error C2026: cadena demasiado grande; caracteres finales truncados
```

**MSVC limita cada literal de cadena a 16 KB.** Los runtimes de interfaz y de IA viven en literales de
30 y 45 KB, así que el compilador **no compilaba con MSVC 2022**, solo con MSVC 2026 (que subió el
límite) y con GCC/Clang. Alguien con Visual Studio 2022 habría encontrado el código sin compilar.

- Los dos literales se parten en trozos de ~7 KB que C++ vuelve a unir al traducir: el contenido es
  idéntico, el límite por token ya no se toca.
- Verificado con los dos MSVC (17 y 18), MinGW, Linux y ASan+UBSan. **17 suites en las cinco cadenas.**

**Las notas de la versión, reescritas.** [NOTAS_DE_VERSION.md](NOTAS_DE_VERSION.md) decía «74 programas,
9 suites, 5 módulos» y listaba la interfaz gráfica y la IA como *pendientes* — cuando ya estaban
hechas. Ahora describe lo que la 1.0 es de verdad: 92 casos, 17 suites, 16 módulos, 13 comandos, y una
tabla honesta de lo que no hay (macOS sin ventanas, PNG, diseñador visual).

Todos los números de ese documento se comprobaron contra el repositorio uno por uno.

### Sprint 105 — Publicación: CI, macOS y el formateador arreglado (2026-11-13)

Un sprint de cierre que encontró dos fallos reales.

- **`verificar` no cargaba los módulos**: daba un falso error («no se ha declarado `ventana`») en
  cualquier programa que usara la biblioteca. Ahora usa el conductor, que carga los módulos igual que
  al compilar, y para antes de generar C. Lo destapó probar el **paquete de distribución**, no la suite.
- **El formateador rompía los textos multilínea**: añadía sangría a las líneas de dentro de un
  `"""..."""`, y esa sangría es contenido del texto. Lo encontró el caso de conformidad `0049-archivo`,
  que lee un archivo con dos líneas. Ahora, dentro de un texto multilínea no se toca nada, y hay una
  prueba que lo cubre.
- **La CI gana la cadena de saneamiento** (ASan + UBSan con avisos como errores) y se le quitan los
  comentarios de sprints viejos. Se comprobaron los presets que referencia: los cuatro existen.
- **macOS compila**: no hay backend de ventanas todavía, así que la capa de UI tiene una rama para
  `__APPLE__` con funciones que devuelven 0 —igual que en una máquina sin pantalla—. Así un programa con
  ventana compila y se prueba en macOS, y la CI no se cae por algo que aún no existe. La rama se
  comprobó con `gcc -fsyntax-only -D__APPLE__`.
- **El código Nooki del repositorio pasa su propio formateador**: ejemplos y los 92 casos de
  conformidad, 107 archivos, formateados y verificados con `--comprobar`.

### Sprint 104 — `nooki documentar` (2026-11-13)

```bash
$ nooki documentar .              # escribe API.md
documentado: API.md (1 archivos)
```

```markdown
## Módulo `geometria.oki`

### Tipos

- **`punto`** (estructura)
  - `x`: entero
  - `y`: entero

### Funciones

- `sumar(a: entero, b: entero) -> entero`
```

- Recorre los `.oki` del directorio, analiza cada uno y escribe **solo lo `publico`**: tipos con sus
  campos, funciones con su firma y variantes de enumeración.
- Un archivo con errores **no se documenta** en lugar de documentarse a medias.
- **`--salida`** escribe por la salida estándar en vez de crear `API.md`.
- Sale con 65 si ningún archivo expone nada.
- Con esto **los 13 comandos de la tabla están implementados**: se retira la prueba de «comando
  todavía no disponible», que ya no tiene caso que probar.

### Sprint 103 — Ir a la definición de variables (2026-11-13)

El servidor ya resuelve también **variables, constantes y parámetros**.

- Con el cursor sobre `total`, salta a la línea donde se declaró.
- Entre varias declaraciones con el mismo nombre —posibles en bloques distintos— se queda con la
  **más cercana por encima del cursor**, que es la que está en juego.
- Cubre `variable`, `constante`, la variable de un `para` y los parámetros de función.
- Caso en la prueba del LSP: la definición de `total` cae en su línea de declaración. **17 suites.**

### Sprint 102 — Formato desde el editor (2026-11-13)

El formateador deja de ser solo un comando y pasa a ser un módulo reutilizable
(`nooki::formato::formatear`), que usan **los dos**: la CLI y el servidor de lenguaje.

- **`textDocument/formatting`**: el editor pide el formato y el servidor devuelve una edición que
  reemplaza el documento; si ya está formateado, devuelve una lista vacía.
- `nooki formatear` usa el mismo código, así que no hay dos formateadores que se puedan
  desincronizar: es la misma función.
- La prueba del LSP comprueba que la edición deja la sangría de cuatro espacios. **17 suites.**

### Sprint 101 — `nooki verificar` (2026-11-13)

```bash
$ nooki verificar ejemplos/01-hola/principal.oki
correcto: ejemplos/01-hola/principal.oki

$ nooki verificar roto.oki; echo $?
error[NOK3001]: no se ha declarado «y»
65
```

- Pasa el archivo por **léxico, parser y verificación**, sin generar C ni llamar al compilador.
- Sale con **0** si está bien, **65** si hay errores y **64** si falta el archivo.
- Es lo que necesita la integración continua para comprobar sin ensuciar el directorio con binarios.
- La prueba de la CLI lo cubre: un archivo correcto, uno con error y la llamada sin argumentos.
  **36 comprobaciones.**

Como `formatear`, el comando estaba en la tabla desde el sprint 59 sin implementarse. Ahora el único
comando pendiente es `documentar`.

### Sprint 100 — Formato: `nooki formatear` (2026-11-13)

```bash
$ nooki formatear ejemplos/06-tareas/principal.oki
formateado: ejemplos/06-tareas/principal.oki

$ nooki formatear principal.oki --comprobar   # 65 si no está formateado
```

- **Sangría canónica** de cuatro espacios por nivel, calculada con las llaves.
- **No toca el contenido**: ni comentarios, ni textos, ni el orden de nada. Solo los espacios del
  principio y del final de cada línea.
- **Las llaves dentro de comentarios y de textos no cuentan**: `// { falsa }` y `"llave { dentro"` se
  ignoran al medir la profundidad. Es el detalle que rompe la mitad de los formateadores sencillos.
- **`--comprobar`** no escribe nada y sale con 65 si algún archivo cambiaría: sirve para la integración
  continua.
- **Idempotente**: formatear lo formateado no cambia nada, y hay una prueba que lo comprueba.
- La prueba de la CLI incluye un archivo desordenado, comprueba la sangría resultante y que la segunda
  pasada no cambia nada. **31 comprobaciones.**

El comando estaba en la tabla desde el sprint 56 y nunca se había implementado: aparecía como
«disponible» y daba un error interno. Ahora está.

### Sprint 99 — Ir a la definición (2026-11-13)

`nooki lsp` completa la tríada del editor: diagnósticos, autocompletado y **navegación**.

- **`textDocument/definition`**: con el cursor sobre un nombre, el editor salta a su declaración —
  funciones, tipos y enumeraciones del documento.
- Se resuelve con el AST ya analizado: no hay índice aparte que se pueda desincronizar.
- La prueba del LSP pide la definición de una llamada y comprueba que cae en la línea de la
  declaración. **17 suites.**

Pendiente del servidor: formato automático y resaltado semántico.

### Sprint 98 — Autocompletado en el editor (2026-11-13)

`nooki lsp` ya no solo subraya errores: **también completa**.

- **`textDocument/completion`**: ofrece las palabras del lenguaje, los tipos, las enumeraciones y las
  funciones declaradas en el documento, **filtradas por lo que se está escribiendo**.
- El servidor guarda el texto de cada documento abierto, así que puede analizarlo al completar.
- Sin prefijo se ofrecen palabras y funciones; al escribir dos letras, la lista se reduce a lo que
  empieza así.
- La prueba del LSP comprueba que aparecen `funcion` (palabra) y `suma` (la función declarada en el
  documento). **17 suites.**

**Lo que sigue faltando**: ir a la definición, formato automático y resaltado semántico. Están en
`DECISIONES.md` como pendientes, no como olvidos.

### Sprint 97 — Cobertura de diagnósticos y código de salida (2026-11-13)

Tres cosas pequeñas que cierran huecos reales.

- **El compilador sale con el código documentado**: un fallo de compilación devolvía `1`; ahora devuelve
  **65** (`DATOS_INCORRECTOS`), que es lo que dice `nooki ayuda`. Quien automatiza puede distinguir un
  uso incorrecto (64) de una compilación fallida (65).
- **`NOK6003` y `NOK3008` pasan a estar probados**: un literal de carácter y un módulo que no existe se
  comprueban en la suite del compilador, que es la que ejercita el backend y la carga de módulos (el
  arnés de conformidad solo llega al front end).
- **Se retira `NOK8001`** («la variable nunca se modifica»). Estaba en el catálogo pero **nunca se
  emitía**: era código muerto y documentación que prometía algo inexistente. Intenté implementarlo y
  daba **31 avisos falsos** en un ejemplo de 200 líneas. Un aviso que grita en falso es peor que no
  tenerlo, así que fuera. Quedan **46 códigos**, 40 con prueba.

**Lo que no se puede probar sin trampas**: `NOK6001` (no hay compilador de C) y `NOK6002` (el
compilador de C falla) exigen una máquina sin `cc` o un `cc` roto, y el compilador valida el candidato
antes de usarlo. Quedan documentados como revisados a mano.

### Sprint 96 — Campo de texto: escribir en la interfaz (2026-11-13)

La ausencia más grande de la UI, cerrada.

```aura
usar controles

variable nombre = nuevo campo { x: 20, y: 20, ancho: 280, alto: 40,
                                contenido: "" + "", fondo: 0x313244, color: 0xFFFFFF,
                                marcador: "Escribe tu nombre" + "" }

// En el bucle de eventos:
si (ventana.es_letra(cual_evento)) {
    nombre.escribir(ventana.evento_letra(v))
}
si (ventana.es_tecla(cual_evento) && ventana.evento_tecla(v) == 8) {
    nombre.borrar()
}
```

- **Evento nuevo: `es_letra`** (clase 6). En Windows llega de `WM_CHAR`; en X11, de `XLookupString`,
  que ya traduce teclas y acentos.
- **`campo`** hereda de `control`: `contenido`, `escribir(codigo)`, `borrar()`, `limpiar_campo()` y
  `dibujar` con marcador cuando está vacío.
- **UTF-8 de verdad**: `texto.agregar_codigo(codigo)` codifica el punto de código y
  `texto.sin_ultimo()` quita **un carácter completo**, no un byte. Escribir `ñ` y borrarla deja el
  texto intacto, que es justo lo que rompe la mitad de los editores.
- Caso `0062-campo-texto`. **92 casos.**

Con esto la interfaz alcanza lo que se pedía al principio: controles, texto y teclado, como en
cualquier biblioteca de escritorio.

### Sprint 95 — A-17 resuelto: la propiedad al salir de una función (2026-11-13)

La fuga de A-17 no era de `pln.distancia`: era **del generador, en toda función que devolvía un valor
teniendo algo con dueño**.

```aura
funcion calcula() -> entero {
    variable v: Vector<entero> = Vector<entero>.nuevo()
    v.agregar(1)
    retornar v.largo()      // v no se liberaba nunca
}
```

**Dos fallos encadenados:**

1. **`retornar v.largo()` conservaba `v`** como si se devolviera, porque el nombre aparece como objeto
   de la llamada. Ahora solo se conserva lo que **viaja dentro** del valor devuelto: los argumentos de
   una llamada, sí; el objeto de un método, no.
2. **Al liberar antes de devolver, se liberaba demasiado pronto**: `soltar(&v); return v.largo();` lee
   memoria liberada. Ahora el valor se evalúa en un temporal, se libera lo que toca y se devuelve el
   temporal.

Resultado: **AddressSanitizer ya no encuentra ninguna fuga** en el caso que la destapó, y `archivo.leer`
—que devuelve un texto dentro de un `Bien`— sigue conservándolo como debe.

Las cuatro cadenas en verde.

### Sprint 94 — Redes: la IA queda cerrada (2026-11-13)

Una red de una capa oculta que **aprende XOR**, el problema que no se puede resolver sin neuronas
ocultas.

```aura
usar redes

variable red = redes.nueva(2, 4)                 // 2 entradas, 4 ocultas
redes.ejemplo(red, 0.0, 1.0, 0.0, 0.0, 1.0)      // 0 xor 1 = 1
redes.entrenar(red, 3000, 1.0)                   // 3000 vueltas, tasa 1.0
imprimir(redes.predecir(red, 1.0, 0.0, 0.0, 0.0))  // 0,98
```

Resultado real tras entrenar: error de **0,261 a 0,0003** y las cuatro combinaciones acertadas
(0,007 · 0,985 · 0,985 · 0,023).

- **`nueva(entradas, ocultas)`**, `ejemplo`, `entrenar`, `predecir`, `error` y `liberar`.
- Activación **sigmoide** y **descenso de gradiente** por ejemplo, con pesos inicializados de forma
  pseudoaleatoria **determinista**: la red parte siempre igual, así que se puede probar.
- Los pesos son **nodos de autograd**: entrenar es construir la expresión de cada ejemplo, llamar a
  `atras` y mover los pesos. No hay un segundo motor de derivadas.
- Caso `0061-redes`, que comprueba la **clasificación** y no los decimales, para que valga en cualquier
  plataforma. **91 casos.**

**Con esto termina la fase de IA**: tensores, estadística, flotantes, PLN, tablas, autograd y redes.

### Sprint 93 — Autograd (2026-11-13)

Derivadas automáticas: el lenguaje ya puede calcular gradientes.

```aura
usar autograd

variable x = autograd.dato(2.0)
variable y = autograd.suma(autograd.producto(x, x), autograd.dato(3.0))   // x² + 3
autograd.atras(y)
imprimir(autograd.gradiente(x))    // 4  →  2x
```

- **Operaciones**: `suma`, `resta`, `producto`, `division`, `relu`, `sigmoides`.
- **`atras(y)`** recorre el grafo en orden topológico (DFS post-orden) y reparte los gradientes.
- Verificado con derivadas conocidas: `d(x²+3)/dx = 4` en x=2; `d(3x)/dx = 3`; `relu(-1)` da 0;
  `sigmoides(0)` da valor `0,5` y gradiente `0,25`.
- Caso `0060-autograd`. **90 casos.**

**Dos cosas que hubo que arreglar:**

1. **La FFI no mapeaba `flotante`** en las firmas externas: declaraba `long long` y devolvía basura
   (el valor impreso era la dirección del nodo). Ahora `flotante` es `double` también ahí.
2. **El primer diseño usaba «áreas» para agrupar nodos** y no funcionaba: cada `dato` creaba la suya, así
   que `atras` limpiaba solo una parte del grafo y los gradientes se acumulaban entre cálculos
   (`3x` daba 7 en vez de 3). Ahora **todos los nodos viven en una lista global**: limpiar y liberar son
   recorridos de esa lista, sin importar cómo se construyó el grafo.

**Nota**: `liberar` suelta **todos** los nodos vivos, no solo los del grafo indicado. Está documentado en
el módulo; es el precio de no tener recolector de basura.

### Sprint 92 — Tablas: el DataFrame (2026-11-13)

```aura
usar tabla

variable t = tabla.crear(4)
tabla.columna_texto(t, &"producto")
tabla.columna_entero(t, &"ventas")
tabla.poner_texto(t, 0, 0, &"pan")
tabla.poner_entero(t, 0, 1, 10)

imprimir(tabla.suma(t, 1))        // 100
imprimir(tabla.media(t, 1))       // 25000 → 25
variable madrid = tabla.filtrar(t, 0, &"pan")
variable ordenada = tabla.ordenar(t, 1)
variable resumen = tabla.contar_por(t, 0)
```

- **Columnas con nombre**, numéricas o de texto, con `crear`, `columna_entero`, `columna_texto`,
  `poner_*`, `valor_*`, `filas`, `columnas` y `nombre_columna`.
- **Resúmenes**: `suma`, `media` (por mil), `minimo`, `maximo`.
- **`filtrar`** por valor de texto, **`ordenar`** por columna numérica y **`contar_por`**, que devuelve
  una tabla con «valor» y «cuenta».
- Caso `0059-tabla`: cuatro filas, filtro por ciudad, orden y agrupación. **89 casos.**

**Un rasgo nuevo del lenguaje**: **las funciones `externo` ya pueden devolver `texto`**. El generador
copia la cadena de C a un texto de Nooki, porque el búfer puede ser de la biblioteca y no nuestro. Era
la pieza que faltaba para que un módulo envuelva datos que vienen de C.

**Y la interfaz en Linux funciona de verdad**: WSLg da un servidor X real, así que la cadena de Linux
ahora abre ventanas y lee píxeles. Eso destapó tres cosas:

1. **`XGetImage` abortaba el programa** cuando la ventana no estaba visible (`BadMatch`). Ahora hay un
   manejador de errores de X y reintentos con `XSync`.
2. **El primer `Expose` borraba lo pintado**: la prueba tiene que procesar los sucesos y volver a
   dibujar antes de leer.
3. **La prueba de ventana ya verifica píxeles en las dos plataformas**, no solo en Windows.

### Sprint 91 — PLN: lenguaje natural (2026-11-13)

```aura
usar pln

imprimir(pln.normalizar(&frase))        // minúsculas y un solo espacio
variable palabras = pln.tokenizar(&frase)
variable cuentas = pln.contar(&palabras)
imprimir(pln.distancia(&"casa", &"cama"))   // 1
imprimir(pln.jaccard(&f1, &f2))             // por mil
```

- **`normalizar`**, **`tokenizar`**, **`contar`** (mapa de frecuencias), **`unicas`**, **`distintas`**,
  **`cuantas`**, **`contiene_texto`**.
- **`distancia`**: distancia de edición entre dos textos.
- **`jaccard`**: parecido por mil, intersección sobre unión de palabras distintas.
- Caso `0058-pln`. **88 casos.**
- Todo en Nooki, sin una línea de C.

**Cuatro fallos del lenguaje que aparecieron al escribirlo**, todos arreglados:

1. **`(*vector).largo()` no se traducía**: el generador no sabía sacar el tipo apuntado ni pasar el
   puntero al runtime. Ahora un desreferenciado vale para cualquier préstamo, no solo para `texto`.
2. **`&x` no tenía tipo puntero**, así que las comprobaciones de «este argumento es un préstamo» no
   acertaban. Ahora `&x` tiene el tipo de `x` más `*`.
3. **Los argumentos prestados a métodos de texto** llegaban como puntero donde el runtime espera el
   valor; ahora se desreferencian.
4. **Asignar un `Vector` era un fallo de memoria**: el generador copiaba la estructura y dejaba que la
   limpieza del bloque liberara el búfer que el destino acababa de recibir. En Windows «funcionaba»; en
   Linux daba resultados falsos. Lo encontró **AddressSanitizer**: *heap-use-after-free*. Ahora la
   asignación **libera el destino, mueve y vacía el origen**, como manda la propiedad.

**Incidencia A-17**: al reasignar una colección dentro de un bucle queda sin liberar el último búfer
(64 bytes por llamada en `distancia`, detectado por LeakSanitizer). No corrompe nada y no afecta a los
resultados, pero está anotada con su reproducción.

### Sprint 90 — Flotantes de verdad (2026-11-13)

El lenguaje gana **coma flotante**. Era lo que faltaba para que el autograd y las redes puedan dar
pasos pequeños: con enteros por mil, `0.001` es `1` y `0.0001` es `0`.

```aura
variable x = 3.5
variable y = x * 2.0        // 7
imprimir(x / 2.0)           // 1,75
imprimir(x - 10.0)          // -6,5
imprimir(3.1416 * 2.0 * 2.0)  // 12,5664

variable n = 7 como flotante
variable m = 3.9 como entero   // 3
```

- **Tipo `flotante`** en el verificador y `double` en el C generado.
- **Literales, variables, parámetros, retornos**, suma, resta, multiplicación, división, comparación
  y negación.
- **`como`**: conversión explícita entre `entero` y `flotante`, en las dos direcciones. **No hay
  conversión implícita**: mezclar `entero` y `flotante` sigue siendo un error, como en el resto del
  lenguaje.
- **Se imprime con coma decimal** y sin ceros de más: `3,5`, `1,75`, `7`, `-0,5`.
- Caso `0057-flotante`. **87 casos.**

**Y un arreglo en la prueba de ventana**: era inestable (1 de cada 10 ejecuciones fallaba por una
carrera al abrir y cerrar la ventana demasiado rápido). Ahora espera 50 ms y atiende 10 fotogramas en
lugar de 3, y se ha ejecutado cinco veces seguidas sin fallar.

**Lo que todavía no hay**: `flotante` en vectores, mapas y campos de estructura; y funciones
matemáticas (`raíz`, `seno`, `potencia`) para flotantes. Llegarán cuando se usen.

### Sprint 89 — Estadística y activaciones (2026-11-13)

Lo que convierte una matriz en algo útil para datos.

```aura
imprimir(tensor.media(a))        // 2500  → 2.5
imprimir(tensor.varianza(a))     // 1250  → 1.25
imprimir(tensor.desviacion(a))   // 1118  → 1.118

variable n = tensor.normalizar(a)   // valores entre 0 y 1000
variable r = tensor.relu(a)         // max(0, x)
variable s = tensor.sigmoides(a)    // 731 para la entrada 1
variable p = tensor.softmax(x)      // 90, 244, 666 — suman 1000
```

**Sin coma flotante en el lenguaje**, todo lo que tiene decimales se da **por mil**: `2500` es `2.5`.
Es exacto, se compara con enteros y se documenta en el módulo. Cuando el generador soporte `flotante`
de verdad, la escala desaparecerá sin cambiar los programas.

- **Estadística**: `minimo`, `maximo`, `media`, `varianza`, `desviacion`, `normalizar`.
- **Activaciones**: `relu`, `sigmoides` y `softmax`. El softmax resta el máximo antes de exponenciar
  —para que no se dispare— y **reparte los puntos del redondeo para que siempre sume 1000**.
- Caso `0056-estadistica` con valores calculables a mano: `[1,2,3,4]` da media 2500, varianza 1250 y
  desviación 1118; `sigmoides(1) = 731`, `sigmoides(4) = 982`; `softmax([1,2,3]) = 90, 244, 666`.

**Un fallo de escala**: la desviación calculaba la raíz de la varianza *ya escalada*, así que daba 35
en vez de 1118. Lo encontró la comprobación a mano del caso.

### Sprint 88 — Tensores: empieza la fase de IA (2026-11-13)

El primer pilar de la IA: **matrices con forma**.

```aura
usar tensor

variable a = tensor.lleno(2, 3, 1)
tensor.poner(a, 0, 0, 1)
imprimir(tensor.leer(a, 1, 2))

variable t = tensor.transpuesta(a)
variable p = tensor.producto(a, t)      // (2x3) por (3x2) = (2x2)
imprimir(tensor.determinante(d))
```

- **`ceros`, `lleno`, `identidad`**, y `filas`, `columnas`, `leer`, `poner`, `liberar`.
- **`suma`, `resta`, `escalar`, `producto`, `transpuesta`**, `suma_total` e `iguales`.
- **`determinante`** por eliminación de Gauss con pivoteo parcial.
- **Todas las operaciones comprueban las formas**: si no encajan devuelven 0 en vez de leer fuera de
  sitio. Un tensor de tamaño absurdo tampoco se crea.
- Enteros de 64 bits: es aritmética exacta, sin sorpresas de coma flotante. Cuando haga falta
  precisión real, se añadirá un tipo de coma flotante.
- Caso `0055-tensor`: forma, traspuesta, producto, determinante, identidad e igualdad. **85 casos.**

**El arreglo de raíz**: el runtime de tensores se compila aparte y le faltaban las cabeceras — el mismo
error que en la capa de ventanas y en la de imágenes, tres veces. Ahora el conductor **antepone
`<stdint.h>`, `<stdlib.h>`, `<stdio.h>`, `<string.h>` y `<stddef.h>` a todo archivo de runtime**, así
que la clase de fallo desaparece en lugar de repetirse.

### Sprint 87 — Cierre de la interfaz: una aplicación de verdad (2026-11-13)

El último sprint de UI no añade funciones: demuestra que lo construido sirve.

**`ejemplos/06-tareas`**: una lista de tareas con cinco tareas, casillas, barra de progreso, foco que
se recorre con **Tab**, marcar con **Intro** y salir con **Esc**. Usa `ventana`, `diseno`, `controles`,
`accesibilidad` y el ratón. ~200 líneas de Nooki.

**La captura es real**: `herramientas/capturar.ps1` abre el programa, espera su ventana, la fotografía
con `PrintWindow` y lo cierra. La imagen está en `docs/captura-tareas.png` y en el LEEME de ejemplos.

**Y al hacerla apareció un fallo de verdad**: la ventana no se repintaba. El programa dibujaba una vez
y, si algo tapaba la ventana o el sistema pedía `WM_PAINT`, el área quedaba en blanco. La captura salió
vacía la primera vez, que es exactamente lo que le pasaría a un usuario al mover la ventana.

- **Nuevo**: `ventana.repintar(v)` devuelve verdadero cuando hay que volver a dibujar. En Win32 lo marca
  `WM_PAINT` (validando la región con `BeginPaint`/`EndPaint`); en X11, `Expose`.
- La aplicación de ejemplo redibuja cuando hace falta y solo entonces.

**`docs/INTERFAZ.md`**: la guía de interfaz con los cinco módulos, el esqueleto, **las cinco trampas**
(repintar, `presentar` inerte en Windows, `abrir` puede devolver 0, `libx11-dev`/`xvfb-run` y las
palabras reservadas que chocan con nombres de controles) y una tabla honesta de lo que falta: entrada
de texto, PNG, recolocación al redimensionar, varias ventanas, antialiasing y macOS.

**`GUIA.md`** gana el capítulo 12, «Una ventana», con un programa completo y ejecutable.

### Sprint 86 — Imágenes (2026-11-13)

El séptimo pilar de la UI: **cargar y dibujar imágenes**.

```aura
usar imagenes

variable icono = imagenes.cargar(&ruta)
si (imagenes.cargada(icono)) {
    imprimir(imagenes.ancho(icono))
    imprimir(imagenes.color_en(icono, 0, 0))
    imagenes.dibujar(pantalla, icono, 10, 10)
    imagenes.soltar(icono)
}
```

- **BMP de 24 o 32 bits sin comprimir**, leído a mano: cabecera, filas de abajo arriba, relleno de
  fila y píxeles en `0xRRGGBB`. Si el archivo no es BMP, devuelve 0 en lugar de fallar.
- **`color_en(x, y)`** permite comprobar la imagen sin dibujarla: la prueba carga un BMP 4×3 generado al
  vuelo y verifica los cuatro colores exactos (rojo, verde, azul, blanco), las dimensiones y que fuera
  de rango devuelve -1.
- **Y que un archivo que no es BMP se rechaza**, no se acepta a medias.
- **Suite `imagenes`**: 17 suites.

**La decisión del formato**: PNG habría costado un sprint entero solo para el decodificador (inflate y
filtros) o una dependencia externa. BMP cabe en un sprint, no añade nada y deja la puerta abierta a PNG
detrás de la misma API.

**Un fallo de plataforma más**: el cargador usaba `intptr_t` sin incluir `<stdint.h>`, y las funciones
quedaron `static`, invisibles desde el programa generado. Las dos cosas las señaló Linux.

### Sprint 85 — Accesibilidad (2026-11-13)

El sexto pilar de la UI: que la interfaz se pueda leer y recorrer con el teclado.

```aura
usar accesibilidad

variable color_texto = accesibilidad.texto_sobre(color_boton)   // negro o blanco
si (accesibilidad.legible(texto, fondo)) { ... }

variable estado_foco = nuevo foco { indice: 0, total: 3 }
estado_foco.siguiente()      // Tab
estado_foco.anterior()       // Mayús+Tab
```

- **`luminancia(color)`**: 0 negro, 255 blanco, con la fórmula YIQ (enteros, sin coma flotante).
- **`legible(texto, fondo)`**: diferencia de luminancia ≥ 128. **No es el contraste WCAG exacto** —eso
  exige corrección gamma con potencias— pero es una heurística honesta que se calcula con enteros y
  acierta en los casos normales. Está dicho en el módulo y en la especificación.
- **`texto_sobre(fondo)`**: devuelve negro o blanco, el que más contraste dé. Es lo que usa el ejemplo
  para el texto de los botones.
- **`foco`**: índice que envuelve entre `total` controles, con `siguiente`, `anterior`, `es_actual` y
  `primera`. Con `total = 0` no rompe: se queda en 0.
- Caso `0054-accesibilidad`, y el ejemplo `05-ventana` dibuja un **contorno de foco** alrededor del
  control activo.

Todo el módulo es computación pura, así que se prueba como el layout: sin ventana.

### Sprint 84 — A-16 resuelto: la cola de eventos no se inicializaba (2026-11-12)

La violación de acceso que aparecía al lanzar un programa con ventana desde `cmd /c` tenía una causa
simple y vergonzosa: **la cola de eventos nunca se inicializaba al crear la ventana**. `cuenta` quedaba
con lo que hubiera en el montículo, así que el primer `evento()` leía fuera del arreglo.

- Por qué "a veces funcionaba": con memoria fresca del sistema, `cuenta` salía a cero y todo iba bien.
  Bajo `cmd /c`, con el montículo ya usado, salía basura.
- **Cómo se encontró**: compilando el programa con **AddressSanitizer** y ejecutándolo en Linux bajo
  **Xvfb** (pantalla virtual). La traza señaló la línea exacta: `estado->cuenta` con `estado` apuntando
  a memoria no válida.
- **Arreglo**: inicializar `cabeza`, `cuenta` y `ultimo` al crear la ventana, en las dos plataformas.
- **`prueba_ventana` vuelve a ejecutar el programa** y comprueba lo que imprime: que se abre, que el
  rectángulo rojo y el fondo blanco llegan a los píxeles, que la cola está vacía sin entrada y que se
  cierra. A-16 **cerrado**.

**Lección**: el fallo no dependía del lanzador, sino de si el montículo devolvía memoria a cero. Un
síntoma que "desaparece" al cambiar cómo se ejecuta el programa casi siempre es memoria sin
inicializar.

### Sprint 83 — Eventos (2026-11-12)

El quinto pilar de la UI: **el ratón y el teclado llegan al programa**.

```aura
mientras (ventana.viva(v)) {
    variable e = ventana.evento(v)
    mientras (e != 0) {
        si (ventana.es_pulsacion(e)) {
            si (boton.pulsado(ventana.evento_x(v), ventana.evento_y(v))) { ... }
        }
        e = ventana.evento(v)
    }
    ventana.pausa(16)
}
```

- **Cola de 64 eventos** en la capa C: el `WindowProc` de Win32 y el bucle de X11 encolan movimiento,
  pulsación, liberación, tecla y cierre. Nada se pierde entre fotogramas.
- **API en Nooki**: `evento`, `evento_x`, `evento_y`, `evento_tecla`, y predicados legibles
  (`es_pulsacion`, `es_tecla`, …) en lugar de números sueltos.
- Los controles del sprint anterior ya se pueden usar de verdad: el ejemplo de la ventana responde al
  ratón.

**Un fallo real, encontrado y no resuelto del todo (A-16)**: `presentar` llamaba a `GdiFlush`, que
invalidaba el contexto de dibujo y hacía terminar el programa con violación de acceso. Ahora no hace
nada en Windows (en GDI el dibujo llega a la ventana al hacerlo) y sigue haciendo `XFlush` en X11.

**Y una incidencia abierta**: un programa con ventana lanzado desde `cmd /c` termina con
`0xC0000005`; lanzado desde una consola normal funciona. No he conseguido aislar la causa. La prueba
`prueba_ventana` comprueba lo que sí es determinista —que un programa con ventana compila y enlaza— y
la incidencia queda anotada con su reproducción exacta en lugar de escondida.

**Fallo de plataforma**: en la rama de X11 la función de encolar eventos se declaraba antes del tipo de
la ventana. Solo lo ve Linux al compilar un programa con ventana.

### Sprint 82 — Controles (2026-11-12)

El cuarto pilar de la UI: **widgets**. Con ventana, dibujo y layout, ya se pueden construir controles.

```aura
usar controles

variable b = nuevo boton { x: 10, y: 10, ancho: 120, alto: 40,
                           contenido: "Aceptar", fondo: 0x89B4FA, color: 0x11111B }
b.dibujar(v)
si (b.pulsado(15, 20)) { ... }
```

- **`control`** como base: posición y tamaño, y `contiene(px, py)` con intervalo **semiabierto**
  (`x ≤ px < x+ancho`), que es lo que hace que dos controles pegados no se solapen.
- **`etiqueta`**, **`boton`** y **`barra`** (progreso) heredan de `control` y sobrescriben `dibujar`.
- **La geometría se prueba sin ventana**: el caso `0053-controles` comprueba pulsaciones dentro, fuera
  y en los dos bordes. **83 casos.**

**Y tres cosas del lenguaje que hubo que arreglar para que esto funcionara:**

1. **`&objeto.campo` no estaba permitido** (`NOK4008`): prestar un campo es un préstamo de un sitio
   válido. Ahora se permite y el dibujo de texto puede prestar `este.contenido` sin copiarlo.
2. **Llamar a un método heredado desde `este`** generaba una llamada a la clase derivada, que no lo
   tiene. Ahora `este` se trata como lo que es —una referencia— y la llamada va por la tabla virtual.
3. **Pero solo en clases**: una estructura con métodos no tiene tabla virtual, y el cambio anterior la
   rompía. La comprobación de «esto tiene tabla» pasó a exigir que el tipo sea una clase.

**Y una dependencia nueva en Linux**: compilar un programa con ventana necesita `libx11-dev`, así que
la CI lo instala.

### Sprint 81 — Layout (2026-11-12)

El tercer pilar de la UI: **colocar las cosas**. Y, a diferencia de los dos anteriores, esto es
computación pura en Nooki: no toca C ni necesita ventana para probarse.

```aura
usar diseno

variable c = nuevo columna { x: 0, y: 0, ancho: 480, alto: 320, usado: 0, separacion: 8 }
variable y1 = c.hueco(40)   // 0
variable y2 = c.hueco(40)   // 48
si (c.cabe(40)) { ... }
```

- **`columna` y `fila`** como clases: reparten hijos en un eje, con separación, y llevan la cuenta de lo
  usado.
- **`hueco(medida)`** devuelve el desplazamiento del siguiente hijo y avanza el cursor; **`cabe`** dice
  si queda sitio; **`reiniciar`** vuelve a empezar.
- **`centrar(disponible, medida)`** y **`repartir(disponible, partes)`** para lo de todos los días.
- Caso `0052-diseno`: doce comprobaciones de reparto, centrado y desbordamiento.
- **Ejemplo `05-ventana`**: una ventana real con título, subtítulo, tres botones y una barra de
  progreso, todo colocado con el módulo de diseño y dibujado con el de dibujo. Cierra sola.

Es el primer sprint de UI que se prueba sin ventana: el layout es aritmética, y por eso entra en
conformidad como cualquier otra función.

### Sprint 80 — Dibujo (2026-11-12)

El segundo pilar de la UI: **pintar dentro de la ventana**, sin añadir una dependencia.

```aura
ventana.limpiar(v, 0xFFFFFF)
ventana.rectangulo(v, 10, 10, 100, 50, 0xFF0000)
ventana.linea(v, 0, 200, 319, 200, 0x0000FF)
ventana.escribir_texto(v, 20, 100, &saludo, 0x000000)
ventana.presentar(v)
```

- **`limpiar`, `rectangulo`, `linea`, `escribir_texto` y `presentar`**, con colores `0xRRGGBB`.
- **Implementado con lo que ya hay**: GDI en Windows (`FillRect`, `CreatePen`, `TextOut`) y X11 en
  Linux (`XFillRectangle`, `XDrawLine`, `XDrawString`). Cero dependencias nuevas.
- **`color_en(manejador, x, y)` lee un píxel** — es lo que hace que el dibujo se pueda probar de verdad:
  `prueba_ventana` pinta un rectángulo rojo sobre fondo blanco y **comprueba los dos colores**.
- `prueba_ventana` reporta ahora: «se abre, dibuja, atiende 20 fotogramas y se cierra» (escritorio) o
  «sin entorno gráfico, la capa responde con 0» (contenedor). Verde en las tres cadenas.

**La decisión de Skia**: el plan pedía Skia. Se ha empezado con GDI y X11 porque Skia son cientos de
miles de líneas que romperían la regla de cero dependencias y multiplicarían el trabajo de
distribución. La API está pensada para que Skia pueda entrar detrás sin cambiar los programas.

**Fallos encontrados**: un `#include <stdlib.h>` que faltaba en la rama de X11 y dos funciones de color
duplicadas al insertar el dibujo en las dos plataformas. Los detectó la cadena de Linux, que hasta
ahora solo compilaba el compilador y no un programa con ventana.

### Sprint 79 — Ventanas (2026-11-12)

El primer pilar de la UI: **una ventana de verdad desde Nooki**, con su bucle de eventos.

```aura
usar ventana

variable v = ventana.abrir(&titulo, 480, 320)
mientras (ventana.viva(v) && fotogramas < 30) {
    si (ventana.siguiente_evento(v) == 1) {
        romper
    }
    ventana.pausa(16)
}
ventana.cerrar(v)
```

- **Capa C por plataforma**: Win32 en Windows y X11 en Linux/Unix, dentro del mismo archivo de
  runtime y separadas por `#ifdef`. macOS llegará con su backend.
- **Solo se compila si se usa**: el conductor detecta el módulo `ventana` y añade el archivo C y las
  bibliotecas del sistema (`user32`+`gdi32` o `X11`) a la orden del compilador de C. Un programa sin
  interfaz no paga nada.
- **Sin entorno gráfico no falla**: `abrir` devuelve 0 y el programa decide. Así una prueba se ejecuta
  igual en un servidor que en un escritorio.
- **`prueba_ventana`**: compila, ejecuta y acepta las dos salidas —«se abre y se cierra» en un
  escritorio, «sin entorno gráfico» en un contenedor—. **16 suites.**

**Dos fallos que aparecieron al montarlo:**

1. **Colisión de nombres**: la función `viva` del módulo se compilaba como `nooki_ventana_viva`, el
   mismo nombre que el extern que envolvía, así que **se llamaba a sí misma** en recursión infinita y
   consumía la CPU sin parar. La capa C pasa a llamarse `nooki_ui_ventana_*`.
2. **Un archivo llamado como el módulo** (`ventana.oki` con `usar ventana`) se rechazaba como
   auto-importación. Ahora ese candidato se ignora y la búsqueda continúa hasta el módulo de la
   biblioteca.

### Sprint 78 — Estabilización (2026-11-12)

Un sprint que no añade lenguaje y cierra lo abierto.

- **La API de la biblioteca queda congelada por una prueba**: el caso `0051-api-biblioteca` llama a
  **todas** las funciones públicas de los seis módulos. Si alguien cambia una firma o borra una función,
  ese caso deja de compilar. Es la forma barata de que la API no se rompa por descuido: el compilador lo
  dice en cada `ctest`.
- **Distribución**: `herramientas/empaquetar.ps1` y `empaquetar.sh` producen
  `dist/nooki-1.0.0-<plataforma>.zip` o `.tar.gz` con el binario, diez documentos, los ejemplos, los
  editores, la especificación y un `INSTALAR.txt` con los pasos. Verificado: el binario empaquetado
  compila y ejecuta un ejemplo.
- **Caso `0019-asm-fuera-de-inseguro`**: el último código nuevo sin prueba, cerrado. **81 casos.**
- **Auditoría de diagnóstico**: 36 de 47 códigos tienen caso. Los 11 restantes son rutas de integración
  —CLI, carga de módulos, símbolo privado, fallos del compilador de C y avisos— y quedan en A-12 con su
  motivo. No hay código muerto.

### Sprint 77 — Biblioteca: archivos y fechas (2026-11-12)

Un lenguaje sin archivos no sirve para programas de verdad. Ahora los tiene, con la API de errores del
lenguaje:

```aura
usar archivo

coincide (archivo.leer(&ruta)) {
    caso Bien(contenido) => imprimir(contenido)
    caso Mal(motivo) => imprimir(motivo)
}
```

- **`archivo`**: `leer`, `escribir` y `existe`, con un enumerado `lectura` que lleva `Bien(contenido)` o
  `Mal(motivo)`; el `?` del lenguaje funciona sobre él.
- **Tres funciones integradas** en el runtime: `leer_archivo`, `escribir_archivo` y `existe_archivo`.
  Leen el archivo entero y son las que un módulo de Nooki envuelve — el lenguaje no gana magia, gana
  una API.
- **`fechas` con aritmética**: `a_dias`, `a_anio`, `a_mes`, `a_dia`, `sumar_dias` y `dia_de_la_semana`.
  Una fecha es un entero: días desde el 1 de enero de 1970. Verificado con valores conocidos
  (`2000-01-01` = 10957, y el 12 de noviembre de 2026 cae en jueves).
- Casos `0049-archivo` y `0050-fechas`. **79 casos de conformidad.**

**Y dos fallos que aparecieron al escribir los casos:**

1. **Los textos multilínea estaban rotos desde el principio**: `"""..."""` conservaba dos comillas a cada
   lado, porque el analizador quitaba solo una. Ahora se quitan las tres.
2. **El impresor del AST no conocía `inseguro` ni `asm!`** (del sprint anterior): `nooki ast` no las
   mostraba y la compilación con avisos como errores fallaba. Lo detectó la cadena de saneamiento.

### Sprint 76 — Servidor de lenguaje (2026-11-12)

`nooki lsp` habla el **Language Server Protocol** por la entrada y salida estándar: cualquier editor con
cliente LSP puede colorear errores mientras se escribe, sin escribir una extensión para Nooki.

```json
{"jsonrpc":"2.0","method":"textDocument/didOpen","params":{"textDocument":{...}}}
```
```json
{"jsonrpc":"2.0","method":"textDocument/publishDiagnostics","params":{"diagnostics":[
  {"range":{"start":{"line":2,"character":4},"end":{"line":2,"character":12}},
   "severity":1,"code":"NOK2002","source":"nooki",
   "message":"se esperaba una expresión y se encontró «retornar»"}]}}
```

- **Sincronización completa** de documentos (`didOpen`, `didChange`): cada cambio reanaliza el archivo.
- **Diagnósticos con rango exacto**: línea y columna del span, gravedad, código `NOKnnnn` y el mensaje en
  español con sus notas y ayudas.
- **Sin dependencias**: un lector y escritor de JSON de 300 líneas y el bucle del protocolo, en C++.
  Nada de bibliotecas externas.
- **`prueba_lsp`**: capacidades, un documento con error (comprueba código, severidad y línea) y un
  documento correcto sin diagnósticos. **15 suites.**

**Configuración en el editor**: cualquier cliente LSP sirve. En Neovim, con `nvim-lspconfig`, basta
registrar el comando `nooki lsp` para los archivos `.oki`. La extensión de VS Code sigue coloreando la
sintaxis; para diagnósticos necesita un cliente LSP (otro sprint).

**Lo que no incluye**: autocompletado, ir a la definición, formato y resaltado semántico. El protocolo
está montado para añadirlos sin tocar lo demás.

### Sprint 75 — Manifiesto y dependencias (2026-11-12)

Un proyecto deja de ser una carpeta suelta: declara qué es y de qué depende.

```toml
# agenda/nooki.toml
[proyecto]
nombre = "agenda"
version = "0.1.0"

[dependencias]
saludos = { ruta = "../saludos" }
```

```aura
usar saludos     // se resuelve en la dependencia, no solo en «biblioteca/»
```

- **`nooki.toml`**: nombre, versión y dependencias por ruta. Se admite un subconjunto de TOML —
  secciones, `clave = "valor"` y `clave = { ruta = "..." }` — y los comentarios con `#`.
- **`nooki construir` lee el manifiesto** y añade, a la búsqueda de módulos, la raíz y la `biblioteca/`
  de cada dependencia.
- **`nooki nuevo` escribe el manifiesto**, así que todo proyecto nuevo ya lo tiene.
- **`prueba_manifiesto`**: lectura, dependencias, rutas de búsqueda y escritura. **14 suites.**
- **Verificado de punta a punta**: dos proyectos (`agenda` y `saludos`), `nooki construir` desde
  `agenda`, binario que imprime «Hola, Nooki» usando el módulo del otro proyecto.

**Lo que no incluye**, y es deliberado: no hay versiones semánticas resueltas, ni descarga desde Git, ni
registro, ni bloqueo de dependencias. Eso es un gestor de paquetes, y necesita usuarios antes que
diseño. El manifiesto deja la puerta abierta: hoy `ruta`, mañana `version` y `git`.

### Sprint 74 — `inseguro` y `asm!` (2026-11-12)

El último pilar del lenguaje: **control de hardware**. Y la válvula de escape que el plan pedía, con
una regla que la hace explícita y localizable.

```aura
inseguro {
    variable envuelto = grande + 1   // se envuelve, no se detiene
    asm!("nop")
}
```

- **`inseguro { ... }`**: dentro, la aritmética se emite tal cual, sin las comprobaciones de ADR-03.
  Es lo que hace falta para escribir controladores, donde el desbordamiento es parte del hardware y no
  un error.
- **`asm!("...")`**: ensamblador en línea. **Solo dentro de `inseguro`** (`NOK3012`), para que cada uso
  se pueda encontrar con una búsqueda.
- **La propiedad no se desactiva**: dentro de `inseguro` se siguen liberando los valores y se siguen
  moviendo al pasar; lo único que se apaga es la comprobación aritmética. Un bloque no puede hacer que
  el compilador libere dos veces.
- Caso `0048-inseguro`, verde en MinGW, MSVC y Linux.

**Límite del `asm!`**: necesita un compilador de C que lo admita (GCC, Clang, MinGW). Si el backend es
`cl.exe`, el C generado avisa con un `#error` claro en lugar de fallar de forma incomprensible.

Con esto, **los cinco pilares del plan original tocan código**: sintaxis fácil, tipos, memoria segura,
OOP completa y control de hardware.

### Sprint 73 — FFI: llamar a C (2026-11-12)

El plan ponía el FFI **antes** de la biblioteca estándar, «porque sin libc no hay archivos, red ni
tiempo». Ha llegado con tres años de retraso, y es el desbloqueo que faltaba.

```aura
externo funcion puts(cadena: &texto) -> booleano
externo funcion time(zona: &entero) -> entero

funcion principal() -> entero {
    puts("hola desde C")
    variable ahora = time(nulo)
    si (ahora > 1000000000) {
        imprimir("el reloj responde")
    }
    retornar 0
}
```

- **`externo funcion`** declara una función de C: nombre, parámetros y tipo de retorno; sin cuerpo.
- **Tipos traducidos**: `entero` ↔ `long long`, `booleano` ↔ `int`, `caracter` ↔ `char`, `vacio` ↔
  `void`, `&texto` ↔ `const char*`, y `&escalar` ↔ puntero al escalar.
- **Los textos viajan como puntero a sus bytes**: el runtime ya los guarda terminados en cero, así que
  no hay copia ni asignación extra.
- **`nulo`** ya se traduce: es el `NULL` de C, y sirve para los parámetros que lo admiten.
- Caso de conformidad `0047-ffi`, verificado en MinGW, MSVC y Linux.

**Límites conocidos, escritos**: no se declaran estructuras, ni funciones que devuelvan `texto`, ni se
elige biblioteca (todo se enlaza contra la libc que el compilador de C use). Y si la firma declarada
no coincide con la de C, el compilador de C avisa del conflicto: `strlen` devuelve `size_t`, así que
declararlo `entero` no compila — hay que declararlo como `natural64`.

### Sprint 72 — Desbordamiento comprobado y rutas con tildes (2026-11-11)

**ADR-03 se cumple por fin.** Era una decisión cerrada y el código la contradecía: `a + b` se emitía
como un `+` de C y desbordaba en silencio. Ahora la aritmética entera pasa por funciones comprobadas:

```aura
variable grande = 9223372036854775807
variable otro = grande + 1
```
```
$ ./programa
error en ejecucion: desbordamiento al sumar
$ echo $?
70
```

- **Comprobadas**: suma, resta, multiplicación, división, módulo y negación. Un desbordamiento, una
  división por cero o negar el mínimo detienen el programa con código **70** y un mensaje en la salida
  de error. Nunca se continúa con un valor equivocado.
- **Sin coste apreciable**: con `-O2` cada comprobación es un salto predicho.
- **`prueba_panico`**: seis casos que compilan, ejecutan y verifican el código y el mensaje.

**Y el fuzzer del sprint anterior destapó un fallo de fondo: los nombres con tildes.** En un lenguaje
en español eso no es un caso raro.

- `nooki ejecutar archivo ñ.oki` **caía el compilador**: Windows entrega los argumentos en la página de
  códigos local y la conversión a ruta lanzaba `Illegal byte sequence`. Ahora la línea de comandos se
  lee en UTF-16 y se convierte a UTF-8 (`CommandLineToArgvW`).
- Todas las conversiones de ruta a texto pasan por UTF-8 (`ruta_a_utf8`), no por `.string()`.
- El archivo `.c` intermedio usa un nombre ASCII, y si el destino tiene tildes se enlaza en una ruta
  ASCII y el binario se mueve después: el enlazador de MinGW no abre rutas con acentos.
- Las órdenes con bytes no ASCII se entregan al intérprete como UTF-16 (`_wsystem`).
- **`prueba_rutas`**: compila y ejecuta `carpeta con tildes á/programa ñ.oki`.

**Y un tercer fallo, silencioso desde el principio**: en Linux y macOS `ejecutar_comando` devolvía el
estado de espera de `system()` en lugar del código de salida, así que un programa que salía con 70 se
leía como 17920. Corregido con `WEXITSTATUS`.

- **13 suites** en `ctest`, verdes en MinGW, MSVC, GCC y ASan+UBSan.

### Sprint 71 — Fuzzing y benchmarks (2026-11-11)

Dos guardarraíles del plan que nunca se habían cumplido: el fuzzing continuo (regla 8) y los
benchmarks (regla 9).

**El fuzzer encontró un fallo real en la primera sesión larga.** Un escape inválido al final del
archivo (`"abc\`) hacía caer el compilador con `std::out_of_range`: `avanzar(2)` dejaba la posición un
byte más allá del final y el `substr` de `crear` lanzaba. Corregido acotando la posición —ahora un
valor movido o un escape al final dan un diagnóstico, no una caída— y con un caso de regresión
(`invalido/0018-escape-al-final`).

- **`nooki_fuzz`**: 600 entradas en `ctest` (2 000 por defecto, semilla elegible). Mezcla mutaciones del
  corpus de conformidad, piezas del lenguaje y bytes aleatorios, y pasa cada entrada por léxico, parser,
  verificación y generación. Guarda la entrada que provoque una excepción.
- **Resultado**: **100 000 entradas con cinco semillas** sin caídas, en Windows y en Linux.
- **`nooki_rendimiento`**: línea base de las métricas del plan. Lexer **25,5 MB/s** (Windows) y **33,3
  MB/s** (Linux); compilación completa **0,0029 s por 1 000 líneas**, unas **setecientas veces** por
  debajo del objetivo de 2 s del plan. Bajo sanitizadores mide sin exigir umbrales.
- **11 suites** en `ctest` (eran 9), en las cinco cadenas.

### Sprint 70 — Verificación fuera de Windows (2026-11-11)

**El compilador compila y pasa las nueve suites en Linux, con tres cadenas distintas.** Era la regla 1
del plan («verde en los tres sistemas») y nunca se había comprobado.

| Cadena | Compilación | Suites |
|---|---|---|
| GCC 13.3 · Ubuntu 24.04 | ✅ sin avisos | **9/9** |
| Clang 18.1 · Ubuntu 24.04 | ✅ sin avisos | **9/9** |
| GCC 13.3 + **ASan + UBSan**, avisos como errores | ✅ | **9/9** sin errores de memoria ni comportamiento indefinido |

Los ejemplos también se ejecutan en Linux (`nooki ejecutar ejemplos/01-hola/principal.oki`).

- **Dos avisos eliminados** que solo veía Clang: un campo `fuentes_` sin usar en el lexer y una función
  `es_clase_c` huérfana en el generador.
- **Faltaba el preset de compilación `saneamiento`**: estaba documentado y solo existía el de
  configuración, así que `cmake --build --preset saneamiento` fallaba al instante. Añadido.
- **macOS sigue sin verificar** (no hay hardware): se anota como A-15. La cadena de Clang en Linux es
  la evidencia más cercana disponible.

### Sprint 69 — Ejemplos y resaltado de sintaxis (2026-11-11)

- **`ejemplos/`**: cuatro programas ejecutables (hola, notas con módulo y errores, inventario con
  herencia, saludos con rasgos), cada uno con su salida real en `ejemplos/LEEME.md`.
- **Resaltado de sintaxis**: extensión de **VS Code** (gramática TextMate + configuración de
  lenguaje), sintaxis de **Vim/Neovim**, e instrucciones para Sublime Text, Zed, TextMate y
  Notepad++. Todo en `editores/`.
- **Fallo corregido**: `nooki ejecutar` con rutas que usan `/` fallaba en Windows, porque el comando se
  entregaba a la consola tal cual y esta no entiende `/` como separador. Ahora las rutas se normalizan
  al separador nativo antes de invocar al sistema.

### Sprint 68 — Preparar la publicación (2026-11-11)

- **Licencias completas**: `LICENCIA-MIT.txt` y `LICENCIA-APACHE.txt` con los textos íntegros, y
  `LICENCIA.md` que enlaza ambos. Cierra A-06.
- **`CONTRIBUIR.md` reescrito**: reflejaba el estado del sprint 3 («casi nada implementado»). Ahora
  explica las reglas reales: C++20 sin dependencias, los tres niveles de prueba, los tres requisitos
  de un diagnóstico nuevo y el commit firmado.
- **`PUBLICAR.md`**: los pasos exactos para subir el repositorio, ejecutar la CI por primera vez y
  qué hacer con lo que falle.
- **CI revisada**: presets y rutas del binario comprobados contra `CMakePresets.json` y el árbol de
  `build/`.

## [1.0.0] — 2026-11-11

**Nooki 1.0: todo lo que la especificación describe está implementado y probado, sin defectos
conocidos.** Las notas completas de la versión están en [NOTAS_DE_VERSION.md](NOTAS_DE_VERSION.md).

### Sprint 67 — Cierre de la 1.0 (2026-11-11)

- **Notas de versión** con lo que incluye, lo que no, para quién es y cómo empezar.
- **Inventario de pendientes** en `DECISIONES.md`, cada uno con su tamaño.
- Versión 1.0.0 en el compilador, la especificación y la documentación.

### Sprint 66 — A-14: mover un campo (2026-11-11)

- **Mover un campo a una colección lo deja vacío, no roto**: al vaciar un `texto` no se ponía su
  longitud a cero, así que quedaba un texto con puntero nulo y longitud vieja — cualquier lectura
  posterior era corrupción. Ahora el valor movido es un texto vacío válido.
- **Un método heredado cuenta como miembro**: `h.f()` donde `f` está en la clase base se rechazaba con
  «no tiene ningún miembro». Se busca en la cadena de bases, en el acceso a campos y en la llamada.
- **Una variable construida recuerda su tipo concreto**: `variable p = nuevo persona {...}` no guardaba
  `persona`, así que `p.nombre + "fin"` no compilaba.
- **`imprimir` acepta booleanos** (1 o 0).
- Caso `0046-campo-a-coleccion`.

### Sprint 65 — Todas las vías del movimiento (2026-11-11)

- **La comprobación de préstamo vive en un solo sitio** (`comprobar_prestamo`), al que llaman todas
  las vías que mueven un valor: reasignación, declaración y argumento por valor. Antes solo la
  reasignación miraba la tabla de préstamos.
- **Reasignar ya no marca el valor como movido**: era un error del arreglo anterior y rompía
  programas válidos que reasignan un `texto`.
- Caso `0017-mover-por-declaracion`.
- **Dos límites encontrados y anotados**: prestar un parámetro que es una clase se rechaza con
  `NOK4008` (solo se prestan variables locales), y mover un *campo* a una colección
  (`vector.agregar(p.nombre)`) no se reconoce como movimiento (A-14).

## [0.9.0] — 2026-11-11

**La biblioteca estándar tiene cinco módulos, todos escritos en Nooki**, y la documentación ya no
puede desincronizarse sin que un `ctest` lo diga.

### Sprint 64 — Cierre de la v0.9 (2026-11-11)

- **Prueba de coherencia documental** (`prueba_documentos`): comprueba que cada sprint terminado del
  plan tiene entrada en el historial y en el README, y que la versión coincide en CMake, historial,
  LEEME y especificación. Está en `ctest` como el resto.
- **Al estrenarla encontró dos huecos**: los sprints 52 y 53 no estaban en el historial. Reparados, y
  también las entradas 0.7.0 y 0.8.0 que faltaban.
- **La guía gana un paso 12** sobre la biblioteca estándar, con su salida verificada.
- v0.9.0.

### Sprint 63 — La biblioteca crece (2026-11-11)

- **`listas`**: `suma`, `mayor`, `menor`, `promedio` y `contiene` sobre `&Vector<entero>`, escritos en
  Nooki.
- **`fechas`**: `bisiesto` (con la regla de los siglos: 2100 no, 2024 sí), `dias_del_mes` y
  `dias_del_anio`.
- Ambos viajan **dentro del compilador**: se usan con `usar` sin copiar archivos.
- Caso de conformidad `0045-biblioteca-listas`.

### Sprint 62 — A-13 no era un fallo (2026-11-11)

- **La biblioteca embebida funciona**: `usar textos` sin archivo resuelve el módulo que viaja dentro
  del compilador.
- **A-13 era un archivo viejo**: `build\textos.oki`, un programa de pruebas olvidado, tapaba al módulo
  embebido. *Diagnóstico anterior equivocado, corregido aquí.*
- **Un módulo no puede definir `principal`**: antes un módulo con punto de entrada producía dos `main`.

### Sprint 61 — Biblioteca en Nooki y tipos de colección (2026-11-10)

- **Módulo `textos`** escrito en Nooki: `unir`, `repetir` y `contar`.
- **El elemento de un `Vector<texto>` es un texto**: se tipaba como entero y la concatenación no
  compilaba.
- **`*prestamo` de texto**: desreferenciar un `&texto` devuelve un texto.
- **Un archivo ya no puede importarse a sí mismo**: `usar principal` dentro de `principal.oki` cargaba
  el propio archivo como módulo y generaba dos `main`.

## [0.8.0] — 2026-11-10

La propiedad queda cerrada por los dos extremos: el valor no se puede mover mientras alguien lo presta
(`NOK5007`), y no se puede devolver un préstamo a algo que muere (`NOK5006`).

### Sprint 60 — Cierre de la v0.8 (2026-11-10)

- **Auditoría de diagnóstico**: los **46 códigos** están definidos, todos se emiten y todos tienen
  mensaje en español e inglés. **36 tienen un caso que los provoca**.
- **Tres códigos ganaron caso**: `NOK4011`, `NOK4012` y `NOK4010`.
- **Los 10 restantes, identificados** como deuda de pruebas (A-12): rutas de integración (CLI, carga de
  módulos, símbolo privado, backend y avisos).

### Sprint 59 — La duración del préstamo (2026-11-10)

- **Reasignar o mover el dueño mientras otro lo presta es error** (`NOK5007`).
- **Prestar una clase presta el objeto**: `&persona` ya no genera un puntero doble, y pasar `&p` a un
  parámetro `&Clase` compila.

### Sprint 58 — Que las pruebas prueben lo que dicen (2026-11-10)

- **Los casos `invalido/` pasan por todas las fases**: léxico, parser y verificación.
- **Cuatro casos inválidos semánticos nuevos**: `NOK5006`, `NOK5001`, `NOK5004` y `NOK3011`.

### Sprint 57 — El préstamo que escapa (2026-11-10)

- **Devolver un préstamo a una variable local es error** (`NOK5006`).
- **Prestar un parámetro sí se puede devolver**; los argumentos de una llamada no escapan.

## [0.7.0] — 2026-11-10

**El sistema de tipos está completo.** Con rasgos y `&Rasgo`, el lenguaje tiene las dos formas de
polimorfismo: por jerarquía y por contrato.

### Sprint 56 — Cierre de la v0.7 (2026-11-10)

- **ADR-026** documenta los rasgos: contrato verificado, tabla por (tipo, rasgo), adaptadores y el
  coste de `&Rasgo`.
- **La guía gana un paso 11** sobre rasgos, con su salida verificada.

### Sprint 55 — `&Rasgo`: despacho por rasgo (2026-11-10)

- **`&Rasgo` como tipo**: una referencia que lleva el objeto y su tabla de métodos.
- **Tabla por (tipo, rasgo)** con un adaptador por método y despacho dinámico entre tipos **no
  emparentados**.

### Sprint 53 — La guía en español (2026-11-10)

- **`GUIA.md`**: recorrido de cero a un programa con módulos en once pasos, cada uno **ejecutado** para
  copiar su salida real.
- **`LEEME.md`**: qué es Nooki, qué pilares tiene y cuáles no, cómo compilarlo y cómo se prueba.

### Sprint 52 — Las herramientas del proyecto (2026-11-10)

- **`nooki nuevo`**, **`nooki probar`** y **`nooki limpiar`**: crear un proyecto que compila, ejecutar
  pruebas contra su `.esperado` y borrar artefactos.
- **La búsqueda de módulos parte de rutas absolutas**, así que `usar` funciona desde subcarpetas.

### Sprint 54 — Rasgos (2026-11-10)

- **`rasgo Nombre { funcion f(...) -> tipo }`** declara un contrato; `clase X implementa A, B` se
  compromete a cumplirlo.
- El compilador exige que **estén todos los métodos** (`NOK3011`) y que la **firma coincida**
  (`NOK4012`).

## [0.6.0] — 2026-11-10

**Sin defectos conocidos.** Por primera vez la lista de «cosas que están mal y se saben» está vacía:
los huecos de propiedad que quedaban abiertos se cerraron, y el único caso que el generador no puede
resolver —una llamada que mueve un valor con dueño dentro de otra expresión— es ahora un error de
compilación, no una fuga silenciosa.

### Sprint 51 — Cerrar A-11 y publicar la v0.6 (2026-11-10)

- **Llamada anidada que movería un valor con dueño**: `f(g(a))` donde `g` mueve `a` ya no compila. El
  generador no tiene dónde emitir el vaciado del origen dentro de una expresión, así que lo rechaza
  con un mensaje que explica la alternativa.
- **Caso `0020-propiedad-parametros` migrado** a la forma que sí funciona: mover en una declaración.
- Versión 0.6.0 y especificación actualizada.

### Sprint 50 — Cerrar los huecos de propiedad (2026-11-10)

- **Copiar un compuesto con campos con dueño es error** (`NOK5004`): compartiría las cadenas y se
  liberarían dos veces. El mensaje sugiere prestarlo o construir otro.
- **`romper` y `continuar` liberan lo que abandonan**: antes se saltaban la liberación de las
  variables con dueño declaradas dentro del bucle.
- **`para` y `mientras` registran su profundidad de ámbito**, de modo que la liberación al saltar
  sabe hasta dónde deshacer.
- **Hueco restante declarado**: una llamada que mueve un valor con dueño dentro de otra expresión
  (`f(g(a))`) sigue sin moverlo. Es una fuga, no corrupción, y está anotada.
- Programas de conformidad `0040-propiedad-saltos`, `0039-compuestos-dueno` y `0038-propiedad-retorno`.

### Sprint 49 — Los compuestos liberan sus campos (2026-11-10)

- **Destructor por instanciación**: un compuesto genérico cuyos campos tienen dueño genera su
  `soltar` y se libera al salir del ámbito. La fuga que quedaba abierta en A-10 se cierra.
- **Solo se libera el compuesto fresco**: el construido en el sitio o devuelto por una llamada. Uno
  copiado desde otra variable comparte los campos y no se libera, para no liberar dos veces.
- **Los campos también se mueven**: `libro.insertar(q.primero, ...)` vacía `q.primero` después de
  insertarlo, de modo que el mapa y el compuesto no comparten la misma cadena.
- Caso de conformidad `0039-compuestos-dueno`, que construye compuestos en un bucle e inserta sus
  campos en un mapa.

### Sprint 48 — Cerrar A-10: el retorno transfiere lo que contiene (2026-11-10)

- **Devolver un compuesto transfiere sus variables**: `retornar par<texto> { primero: nombre }` ya no
  libera `nombre`; la propiedad pasa al llamante.
- **Construir una estructura mueve lo que se le pasa**: `variable p = par<texto> { primero: nombre }`
  anula `nombre`, igual que una asignación. Se cierra el caso indirecto (construir y devolver la
  variable), que seguía dejando punteros colgando.
- **Caso de conformidad `0038-propiedad-retorno`** con las dos formas: la directa y la que construye
  en una variable antes de devolver.
- **Riesgo residual documentado** (A-10, reducido): un compuesto con campos con dueño no los libera al
  salir del ámbito, así que esas cadenas se pierden. Es una fuga, no corrupción.

## [0.5.0] — 2026-11-10

**El lenguaje del plan está implementado.** Con genéricos de tipos, proyectos y biblioteca escrita en
Nooki, todo lo que la especificación describe —salvo tiempos de vida y rasgos— funciona y está
probado: 59 programas que se compilan y ejecutan en cada `ctest`, en GCC y MSVC.

### Sprint 47 — Cierre de la v0.5 (2026-11-10)

- **Auditoría de diagnóstico**: los 41 códigos `NOK` están definidos y todos se emiten en algún
  camino del compilador; ninguno quedó huérfano.
- **Programa de cierre `0037-notas`**: módulos, genéricos (`par<texto>`), errores con variantes,
  `coincide` con ligaduras, mapa, préstamos y entrada estándar, en un solo programa de dos archivos.
- **Hallazgo documentado**: devolver una construcción que embebe variables locales con dueño las
  libera al retornar y deja punteros colgando. Se documenta como limitación conocida y se marca como
  el próximo trabajo de corrección; el ejemplo lo evita construyendo directamente en el `retornar`.
- **v0.5.0**.

### Sprint 46 — Genéricos de tipos (2026-11-10)

- **Tipos con parámetros**: `estructura par<T> { publico primero: T }`.
- **Instanciación explícita**: `par<entero> { primero: 1, segundo: 2 }` y `par<texto> { ... }`.
  Cada combinación genera su propia estructura en C (`nooki_par_entero`, `nooki_par_texto`),
  siguiendo el mismo criterio que las funciones genéricas.
- **Descubrimiento por recorrido**: el generador registra las instanciaciones que aparecen en
  declaraciones, parámetros, campos y construcciones antes de emitir nada.
- Programa de conformidad `0036-genericos-tipo`, compilado y ejecutado.

### Sprint 45 — Paquetes: proyectos (2026-11-10)

- **Búsqueda de módulos**: junto al archivo que importa, en su carpeta `biblioteca/` y subiendo por
  los directorios padre. Un proyecto deja de necesitar rutas ni copias de sus módulos.
- **`nooki construir`**: compila el proyecto del directorio actual, tomando `principal.oki` o
  `fuente/principal.oki` como punto de entrada.
- **La biblioteca integrada sigue disponible**: los módulos del compilador (`resultado`,
  `matematicas`) se usan sin archivo, y un proyecto puede sobrescribirlos con los suyos.
- Programa de conformidad `0035-proyecto`, con un módulo en `biblioteca/`.

### Sprint 44 — La biblioteca crece (2026-11-10)

- **`texto.dividir(separador)`**: parte un texto y devuelve un `Vector<texto>` cuyos elementos son
  copias con dueño. Con esto un programa analiza una línea con varios campos.
- **`texto.mayusculas()`, `minusculas()` y `recortar()`**: copias transformadas; `recortar` quita
  espacios y saltos de los extremos.
- **Módulo `matematicas` escrito en Nooki**: `maximo`, `minimo`, `absoluto` y `cuadrado`.
- Programa de conformidad `0034-biblioteca`, que analiza un CSV y usa la biblioteca matemática.

### Sprint 43 — La biblioteca estándar se escribe en Nooki (2026-11-10)

- **Módulo `resultado` escrito en Nooki**: `usar resultado` trae la enumeración con `Ok(valor)` y
  `Error(mensaje)`. El módulo viaja dentro del compilador, sin archivos ni rutas de búsqueda.
- **`?` es estructural**: funciona con cualquier enumeración que tenga forma de resultado (dos
  variantes y la primera con un campo), no con un tipo concreto del compilador.
- **El compilador adelgaza**: se retira `nooki_resultado` del runtime, los `Ok`/`Error` integrados y
  el caso especial de la verificación.
- **Migrado `0031-resultados`** a la biblioteca: el mismo programa, ahora sin magia en el compilador.
- **ADR-025** documenta la decisión y sus costes.

### Sprint 42 — Variantes con datos (2026-11-10)

- **Variantes con campos**: `enumeracion respuesta { Bien(valor: entero) Mal(mensaje: texto) }`.
- **Representación**: unión etiquetada en C cuando alguna variante lleva datos; entero con constantes
  cuando no, así que nada anterior cambia.
- **Construcción por variante**: `Bien(10)` y `Mal("mensaje")`.
- **Patrones que ligan**: `caso Bien(v)` declara `v` con el tipo del campo dentro de la rama.
- **Cobertura completa**: si están todas las variantes, no hace falta `_`.
- **Liberación**: las variantes con texto sueltan su campo al salir del ámbito.
- **ADR-024** documenta la decisión y sus costes.
- Programa de conformidad `0033-variantes`, compilado y ejecutado con las dos ramas.

### Sprint 41 — Operaciones de texto (2026-11-10)

- **`buscar(otro)`**: posición de la primera aparición, o `-1` si no está.
- **`subtexto(desde, cuantos)`**: copia con dueño, recortada al final del texto si se pide de más.
- **`contiene(otro)`** y **`empieza_con(prefijo)`**: comprobaciones sin extraer copia.
- **`caracter(indice)`**: byte en esa posición, o `-1` fuera de rango.
- **`a_entero()`**: interpreta los dígitos iniciales con signo; 0 si no hay.
- Con esto un programa puede **trocear y analizar** lo que lee de la entrada.
- Programa de conformidad `0032-texto-operaciones`, compilado y ejecutado.

### Sprint 40 — Errores como valores (2026-11-10)

- **`Resultado`**: tipo del lenguaje que representa un entero o un error de texto. `Ok(valor)` y
  `Error(mensaje)` lo construyen; se libera con su texto.
- **Operador `?`**: propaga el error sin comprobarlo a mano. Si el resultado es un error, la función
  devuelve ese mismo error.
- **Verificación de contexto**: `?` fuera de una función que devuelve `Resultado` es `NOK4011`.
- **`es_error()`, `valor()` y `mensaje()`** para tratar el resultado de forma explícita.
- **ADR-023** documenta la decisión, el límite (un solo tipo de resultado hasta los genéricos de
  tipos) y el coste (`?` solo en declaraciones).
- Programa de conformidad `0031-resultados`, compilado y ejecutado con las dos ramas.

## [0.4.0] — 2026-11-10

**La orientación a objetos está completa.** Clases por referencia, herencia simple, despacho por
tabla virtual, `super` y variables de tipo base con polimorfismo. Es el último pilar del lenguaje
tal como se concibió en los planes originales.

### Sprint 39 — Cierre de la v0.4 (2026-11-10)

- **Verificación de firma al sobrescribir**: una derivada que redefine un método virtual con otros
  parámetros o retorno recibe `NOK4010` en Nooki, en lugar de fallar en el C generado.
- **Ejemplo polimórfico entre módulos** (`0030-formas`): un módulo exporta la jerarquía y fábricas,
  y el programa principal guarda derivadas en variables de tipo base y las describe.
- **Especificación v0.4** y versión 0.4.0.

## [0.3.0] — 2026-11-10

**Biblioteca básica completa.** El lenguaje ya tiene estructuras con métodos, enumeraciones y
`coincide`, propiedad determinista, textos, colecciones (`Vector`, `Mapa`), genéricos y módulos con
visibilidad. Un programa puede repartirse en varios archivos.

### Sprint 38 — `super` y conversión a la base (2026-11-10)

- **`super.metodo(...)`**: una clase derivada invoca la implementación de su base sin despacho.
  `super.describe() + " cuadrada"` compone el comportamiento heredado con el propio.
- **Conversión a la base**: `variable f: figura = nuevo cuadrado { ... }` guarda un puntero derivado
  en una variable de tipo base, con conversión explícita en el C generado (la base está al
  principio de la estructura).
- **Polimorfismo real a través de la base**: `f.area()` despacha a la implementación de la clase
  concreta; `f.describe()` usa la heredada si la derivada no la redefine.
- **Un tipo de clase declarado siempre es una referencia**: el `*` lo pone el compilador.
- Programa de conformidad `0029-super`, compilado y ejecutado.

### Sprint 37 — Herencia y polimorfismo (2026-11-10)

- **`clase derivada hereda base`**: herencia simple con campos heredados primero y el puntero a la
  tabla virtual al principio, de modo que un puntero a derivada sirve como puntero a base.
- **Despacho por tabla virtual**: cada clase instala su tabla en `nuevo`, y una llamada a un método
  virtual va por la tabla. Dos derivadas de la misma base responden distinto al mismo mensaje.
- **Reutilización de implementaciones**: si una derivada no redefine un método, su tabla apunta a la
  de la base.
- **ADR-022** documenta la representación, el criterio de virtualidad y los límites (`super` y
  conversión a la base quedan para el sprint siguiente).
- Programa de conformidad `0028-herencia`, compilado y ejecutado.

### Sprint 36 — `clase` por referencia (2026-11-10)

- **`nuevo Tipo { ... }`**: una clase se reserva en el montículo y la variable es su dueña.
- **Misma regla de propiedad que el resto**: mover al asignar (`NOK5001`), prestar con `&` sin
  mover, y liberación determinista al cerrar el ámbito.
- **`estructura` sigue por valor**; ahora la diferencia es real y no una promesa.
- **ADR-021** reemplaza a ADR-015 y documenta la decisión, sus costes y lo que desbloquea.
- Programa de conformidad `0027-clases-referencia`, compilado y ejecutado.
- Corregido el paso de receptores prestados en colecciones tras generalizar los punteros.

### Sprint 35 — Espacios de nombres para tipos (2026-11-10)

- **`modulo.tipo`** en declaraciones, parámetros y campos: una estructura exportada por un módulo se
  usa desde fuera con su nombre cualificado (`figuras.punto`).
- **Nombres de C con prefijo**: `nooki_figuras_punto`, de modo que dos módulos pueden declarar
  `punto` sin chocar.
- **Visibilidad en tipos y enumeraciones**: `publico estructura`, `publico clase` y
  `publico enumeracion` en la cabecera de un archivo.
- **Estructuras devueltas por funciones**: una variable inicializada con una llamada cuyo tipo de
  retorno es una estructura recuerda ese tipo, así que sus métodos y campos se resuelven.
- **Comparación de tipos por definición**: `punto` y `figuras.punto` son la misma estructura aunque
  se escriban distinto.
- Programa de conformidad `0026-tipos-modulo`, con dos archivos, compilado y ejecutado.

### Sprint 34 — Programa interactivo y `claves()` (2026-11-10)

- **`mapa.claves() -> Vector<texto>`**: recorre las claves de un mapa. Las claves devueltas son
  vistas (el mapa sigue siendo el dueño), así que el vector se libera sin tocar los textos.
- **Ejemplo interactivo `0025-gastos`**: un módulo con un mapa, lectura de pares (concepto, importe)
  hasta el final de la entrada, recorrido de claves y total. Compila y ejecuta en cada `ctest`.
- **Corregido un error de orden en el C generado**: las liberaciones de un ámbito se emitían
  *después* de la llave de cierre de la función, es decir, fuera de la función. Solo se veía cuando
  una función declaraba una colección y no retornaba explícitamente.
- **Corregido el prefijo de las llamadas internas de un módulo**: `total(libro)` dentro del módulo
  `gastos` se emitía como `nooki_total` en lugar de `nooki_gastos_total`.

### Sprint 33 — Entrada estándar (2026-11-10)

- **`leer_linea() -> texto`**: lee una línea de la entrada estándar sin el salto y devuelve un texto
  con dueño. Al final de la entrada devuelve un texto vacío.
- **`leer_entero() -> entero`**: lee una línea y la interpreta como entero con signo; si no hay
  dígitos, devuelve 0.
- Ambas son integradas del lenguaje (no funciones de módulo) y respetan la propiedad: el texto que
  devuelven se libera al cerrar el ámbito.
- Un programa ya puede conversar: pide datos, los procesa y responde.
- Programa de conformidad `0024-entrada`, que compila y ejecuta en cada `ctest` con la entrada
  cerrada.

### Sprint 32 — `Mapa`: rehash y eliminación (2026-11-10)

- **`quitar(clave)`**: elimina la entrada, libera su clave y devuelve 1 si existía, 0 si no.
- **Rehash automático**: cuando el mapa pasa de tres cuartos de ocupación, duplica las cubetas y
  recoloca las entradas. `obtener` vuelve a ser O(1) medio con muchas claves.
- El caso de conformidad `0021-mapas` prueba inserción, reemplazo, consulta, eliminación y ausencia.

### Sprint 31 — Consolidación (2026-11-10)

- **Especificación v0.3** con las secciones 18.8 a 18.12: colecciones, mapas, módulos, propiedad en
  llamadas y los códigos nuevos. Ya no hay distancia entre lo que el compilador sabe y lo que está
  escrito.
- **Ejemplo real multifichero** (`0023-agenda`): un módulo con un mapa, préstamos mutables y textos,
  compilado y ejecutado en cada `ctest`.
- **Devuelto no es liberado**: devolver un valor con dueño de una función mueve la propiedad al
  llamante; antes se liberaba al salir del ámbito y quedaba colgando.
- **Un literal puede llegar a un parámetro prestado**: se le da dirección con un literal compuesto
  de C, en lugar de obligar a crear una variable.
- **Una variable local puede tapar el nombre de un módulo**, y se resuelve como método, no como
  módulo.
- v0.3.0.

### Sprint 30 — Módulos e importaciones (2026-11-10)

- **`usar modulo`** carga `modulo.oki` desde el directorio del archivo que lo importa, de forma
  recursiva. Los ciclos se deduplican en lugar de repetirse.
- **`modulo.simbolo`** para llamar a funciones de otro módulo; en C se traducen a
  `nooki_<modulo>_<funcion>`.
- **Visibilidad real**: solo `publico` es accesible desde fuera; usar un símbolo privado es
  `NOK3009`, y un módulo que no existe es `NOK3008` con la ruta buscada.
- Los módulos pueden importar a su vez otros módulos, y el orden no importa.
- Programa de conformidad `0022-modulos` con dos archivos, compilado y ejecutado.

### Sprint 29 — `Mapa<texto, entero>` (2026-11-10)

- **Tabla hash con encadenamiento**: `Mapa<texto, entero>` con `insertar`, `obtener`, `contiene` y
  `largo`.
- **Hash FNV-1a** sobre los bytes de la clave; inserción al principio de la cubeta, O(1) medio.
- **El mapa es dueño de las claves**: `insertar` transfiere el texto y anula el origen; al
  reemplazar una clave existente se libera la nueva y se conserva la que ya estaba.
- **Liberación determinista**: al cerrar el ámbito se sueltan todas las entradas, sus claves y el
  arreglo de cubetas.
- Programa de conformidad `0021-mapas`, compilado y ejecutado.

### Sprint 28 — Una sola regla de propiedad (2026-11-10)

- **Pasar un valor con dueño por valor lo mueve**: `consumir(a)` deja `a` vacío y usarlo después
  es `NOK5001`, con la sugerencia de prestarlo.
- **Prestar no mueve**: `prestado(&a)` deja `a` intacto.
- La regla vive **una sola vez** en el verificador y otra en el generador, mirando el tipo del
  parámetro; desaparece la lógica por tipo de dato que provocó el fallo de S27.
- **`&texto`** funciona como préstamo, también en `.largo()`.
- **ADR-020** documenta la decisión, el coste (la variable se invalida al pasarla) y el límite
  conocido (una llamada anidada todavía no mueve).
- Programa de conformidad `0020-propiedad-parametros`, compilado y ejecutado.

### Sprint 27 — `Vector<texto>` y dueño de los elementos (2026-11-10)

- **`Vector<texto>`**: colección de textos donde **el vector es el dueño** de cada elemento.
- **`agregar` transfiere la propiedad**: usar la variable de origen después es `NOK5001`, igual que
  con las cajas y los textos sueltos.
- **`obtener` devuelve una vista** (`propio = 0`): leer el elemento no lo libera ni lo duplica.
- `soltar` libera primero cada elemento y después el arreglo.
- Programa de conformidad `0019-vectores-texto`, compilado y ejecutado.
- **Corregido un fallo de corrupción de memoria**: la primera versión copiaba el texto al agregarlo
  y ambos lados lo liberaban al salir del ámbito. Lo detectó el propio programa con una excepción
  de montículo corrupto, no una prueba unitaria.

### Sprint 26 — Iteración sobre colecciones (2026-11-10)

- **`para (n en numeros)`**: recorre una colección por índice con una variable interna oculta; el
  cuerpo solo ve el elemento.
- **`Vector<T>` como parámetro prestado**: `&Vector<entero>` se traduce a puntero y el préstamo
  evita duplicar el dueño del arreglo.
- La verificación acepta `Vector<...>` como tipo válido y permite prestar variables que lo sean.
- Programa de conformidad `0018-iteracion`, compilado y ejecutado.

### Sprint 25 — `Vector<T>` (2026-11-10)

- **`Vector<entero>`**: arreglo dinámico en el montículo con `agregar`, `obtener`, `largo` y
  liberación determinista al cerrar el ámbito.
- **Crece multiplicando la capacidad** por dos, con `realloc`; `obtener` comprueba el índice y
  devuelve 0 fuera de rango en lugar de leer memoria ajena.
- **Misma propiedad que las cajas y los textos**: asignar mueve, y el liberador se elige por tipo.
- El parser admite tipos aplicados seguidos de `.` (`Vector<entero>.nuevo()`), no solo de `(`.
- Programa de conformidad `0017-vectores`, compilado y ejecutado.

### Sprint 24 — Genéricos por instanciación (2026-11-10)

- **Funciones genéricas**: `funcion identidad<T>(valor: T) -> T`, con instanciación explícita
  `identidad<entero>(42)` e `identidad<texto>("Nooki")`.
- **Una función de C por combinación de tipos**, con nombre mangleado (`nooki_identidad_texto`) y
  emitida una sola vez. Sin despacho en ejecución.
- **Descubrimiento diferido**: los cuerpos se generan primero en un búfer; las instanciaciones se
  emiten después, hasta que no aparezcan nuevas.
- **ADR-019** documenta el mecanismo, sus límites (sin inferencia) y el coste (una instancia por
  combinación).
- Programa de conformidad `0016-genericos`, compilado y ejecutado.

### Sprint 23 — `texto` de verdad (2026-11-10)
- **Tipo `texto`** con longitud: `datos`, `largo` y marca `propio` (ADR-018). Los literales no se
  liberan; las concatenaciones sí.
- **Concatenación** con `+` y **comparación por contenido** con `==`, `!=`, `<`, `>`, `<=`, `>=`.
- **`.largo()`** en bytes, en tiempo constante.
- **Propiedad**: asignar un texto lo mueve y usar el origen después es `NOK5001`. Liberación
  determinista al cerrar ámbito y antes de cada `retornar`.
- **Mezclar texto y entero** en una operación sigue siendo error (`NOK4001`).
- `imprimir` acepta `texto` en cualquier posición: literal, variable, parámetro o resultado de una
  función.
- Programa de conformidad `0015-textos`, compilado y ejecutado.

### Sprint 22 — Préstamos mutables y exclusividad (2026-11-09)

**Primera versión con memoria determinista.** El compilador ya escribe programas con
estructuras, objetos con métodos, enumeraciones, emparejamiento de patrones, cajas con dueño
único y préstamos que no mueven. Compila a binario nativo en Windows, Linux y macOS con
GCC/Clang/MSVC como cadenas de compilación.

- **`&mutable caja`** y parámetros `&mutable Caja<entero>`: escribir a través del préstamo sin
  mover la caja.
- **Escritura a través de un préstamo inmutable** → `NOK4009`, con la alternativa en el mensaje.
- **Exclusividad comprobada**: en una misma llamada no puede haber `&mutable x` junto a otro
  préstamo de `x` (`NOK5003`). Es la regla de préstamos de Rust verificada donde hoy puede
  violarse.
- **Versión 0.2.0** y **especificación v0.2** con la sección 18, que documenta todo lo añadido
  desde el Sprint 17 y la tabla completa de códigos de diagnóstico.
- Ejemplo real de conformidad (`0014-amortizacion`): un préstamo con estructura, método, caja y
  préstamo mutable, compilado y ejecutado.

### Sprint 21 — Préstamos inmutables (2026-11-09)

- **`&caja`**: préstamo inmutable que **no mueve**. La variable prestada sigue siendo válida y se
  libera donde siempre.
- **Tipo `&Caja<entero>`** en parámetros, traducido a `nooki_caja*` en C. El parser de tipos admite
  ahora `&T`, `&mutable T`, `*T` y genéricos `Caja<T>`.
- **Regla**: un préstamo vive durante la expresión que lo crea. Guardarlo en una variable es error
  `NOK5002`, con la explicación y la alternativa.
- **Prestar algo que no es una caja** → `NOK4008`.
- **ADR-017** documenta la regla, el límite (no se pueden devolver préstamos) y que `&mutable` se
  acepta pero aún no se distingue.
- Programa de conformidad `0012-prestamos`, compilado y ejecutado.

### Sprint 20 — `Caja<T>`: propiedad única y movimiento (2026-11-09)
- **`Caja<T>`**: valor en el montículo con **un único dueño**. `Caja.nuevo(41)` asigna; `*c` lee y
  escribe; al salir del ámbito el dueño libera.
- **Movimiento**: `variable d = c` transfiere la propiedad y anula el origen. Usar `c` después es
  **error de compilación** (`NOK5001`), con span y explicación.
- **Liberación determinista**: el generador registra las cajas de cada ámbito y emite
  `nooki_caja_soltar` al cerrarlo y antes de cada `retornar`. `soltar` es nulo-seguro, así que un
  movimiento no produce doble liberación.
- **`*` sobre algo que no es una caja** → `NOK4007`.
- **ADR-016** documenta la decisión, los límites (solo `Caja<entero>` hasta los genéricos) y el
  riesgo conocido con `romper`/`continuar`.
- **Corregido un fallo grave del parser**: un operador al principio de una línea nueva continuaba la
  expresión anterior. `variable x = 1` seguido de `*p = 2` se interpretaba como `1 * p = 2`, es
  decir, dos sentencias se fusionaban en silencio.
- Programa de conformidad `0011-cajas`, compilado y ejecutado.

### Sprint 19 — Enumeraciones y `coincide` (2026-11-09)

- **Enumeraciones**: `enumeracion color { rojo, verde, azul }`, con variantes accesibles como
  `color.rojo`.
- **Emparejamiento de patrones**: `coincide (valor) { caso 1 => ... caso color.rojo => ... caso _ => ... }`
  con literales, variantes y comodín, en una sola línea o con bloque.
- **Generación**: enumeraciones como constantes enteras y `coincide` como cadena `if/else` sobre una
  temporal, para no evaluar la expresión más de una vez.
- **Verificación**: variante inexistente (`NOK3007`) y `coincide` sin comodín (`NOK4006`).
- El lexer acepta `_` como comodín sin romper los identificadores que empiezan por guion bajo.
- Programa de conformidad `0010-patrones`, compilado y ejecutado.
- **Decisión registrada**: la semántica de referencia para `clase` (y con ella la herencia) se
  pospone a la fase de memoria. Un conteo de referencias a medias produce dobles liberaciones, que
  son corrupción de memoria; hacerlo bien exige liberar en todas las salidas de ámbito e incrementar
  en cada copia. Se hará una sola vez, junto al ownership.

### Sprint 18 — Métodos y `este` (2026-11-09)

- **Métodos dentro de tipos**: `publico funcion suma(otro: punto) -> entero { ... }`, con parámetros
  y retorno como cualquier función.
- **`este`** para acceder a los campos propios: `este.x`, `este.x = ...`.
- **Llamadas a métodos**: `p.suma(q)` se traduce a `nooki_punto_suma(&p, q)`, el mismo modelo que
  necesitará la herencia con tablas virtuales.
- **Verificación de métodos**: miembro inexistente (`NOK3006`), aridad (`NOK4003`) y tipo de
  argumento (`NOK4002`), incluidos los parámetros cuyo tipo es otra estructura.
- Programa de conformidad `0009-metodos`, compilado y ejecutado.
- El parser acepta `este` como inicio de sentencia (`este.x = ...`).

### Sprint 17 — Estructuras y clases con campos (2026-11-09)

- **Declaraciones de tipo**: `estructura punto { publico x: entero }` y `clase persona { ... }`,
  con visibilidad por campo (`publico`, `privado`, …).
- **Construcción con campos nombrados**: `punto { x: 1, y: 2 }`, traducida a literal compuesto de C.
- **Acceso y asignación de campos**: `p.x`, `p.x = 5`, incluido dentro de expresiones.
- **Verificación de la construcción**: tipo inexistente (`NOK3003`), campo inexistente (`NOK3004`),
  campo que falta (`NOK3005`) y tipo del valor incorrecto (`NOK4001`).
- **ADR-015**: en la v0.1, `clase` y `estructura` comparten representación por valor porque la
  semántica de referencia necesita el modelo de memoria. ADR-001 sigue vigente como objetivo.
- Programa de conformidad `0007-estructuras`, compilado y ejecutado.
- 4 casos nuevos de sentencias y 6 de verificación.

### Sprint 16 — Verificación de tipos (2026-11-09)

- **Verificador semántico** con ámbitos: nombres declarados, aridad de llamadas, tipos de
  argumentos, tipos de operadores, condiciones y retornos.
- **Cinco diagnósticos nuevos**, todos en español y con span:
  `NOK4001` tipo incompatible · `NOK4002` argumento incompatible · `NOK4003` aridad incorrecta ·
  `NOK4004` retorno incompatible · `NOK4005` condición no booleana.
- **`si`, `mientras` y `hacer` exigen condición booleana**: `si (1)` ya no compila. Es la defensa
  contra `si (x = 1)`, el error clásico de C.
- **Un solo `Tipo` para todo el compilador** (`semantico/tipos.hpp`): el generador deja de tener su
  propia noción de tipo y usa la misma.
- 22 casos de verificación (10 válidos, 12 inválidos) que comparan el código exacto esperado.
- El hueco que motivó el sprint queda cerrado: `factorial("texto")` ya no llega al compilador de C.

### Sprint 15 — Funciones con parámetros y primera verificación semántica (2026-11-09)

- **Funciones con parámetros**: `funcion factorial(n: entero) -> entero`, con cualquier número de
  parámetros y tipos (`entero`, `texto`, `booleano`).
- **Llamadas con argumentos** traducidas a C, con declaraciones anticipadas: la recursión funciona
  (el factorial recursivo se compila y ejecuta).
- **Inferencia del tipo de una llamada** a partir del tipo de retorno declarado, para que
  `imprimir(factorial(i))` elija la función de impresión correcta.
- **Primera verificación semántica**: `NOK3002` cuando se llama a una función que no existe, con
  span y sugerencia. Antes, ese error aparecía como un mensaje del compilador de C en inglés.
- Dos programas nuevos de conformidad, compilados y ejecutados: factorial recursivo y saludo con
  parámetro de texto.
- 37 comprobaciones de sentencias (4 nuevas sobre parámetros).

### Sprint 14 — El backend C compila variables y control de flujo (2026-11-09)

- **El generador traduce ahora el lenguaje que el parser ya entendía**: variables y constantes con
  tipo explícito o inferido, `si`/`sino`, `mientras`, `para` sobre rangos con `paso`, `hacer`,
  `bucle`, `romper`, `continuar`, bloques y asignaciones.
- **Aritmética y comparaciones** en C, y `**` mediante la función `nooki_potencia` del preludio.
- **`imprimir` distingue enteros de textos**: `nooki_imprimir_entero` y `nooki_imprimir_texto`.
- **Ámbito de tipos mínimo** (pila de mapas) para inferir el tipo de C de cada variable; no es el
  sistema de tipos del lenguaje, que llega en S20.
- **Declaraciones anticipadas** de funciones: se puede llamar a una función definida después.
- Tres programas nuevos de conformidad, **compilados y ejecutados**: FizzBuzz (1..15), Fibonacci
  (10 términos) y tabla de multiplicar con bucles anidados.
- El backend sigue negándose con `NOK6003` ante lo que no sabe traducir (flotantes, `coincide`,
  índice, conversiones) en lugar de generar código incorrecto.

### Sprint 13 — Sentencias y control de flujo (2026-11-09)

- **Sentencias completas**: `variable`/`constante` con tipo opcional, `si`/`sinosi`/`sino`,
  `mientras`, `para` (con `paso`), `hacer`, `bucle`, `romper`, `continuar`, `retornar`, bloques y
  expresiones sueltas.
- **`sinosi` encadenado** sin límite: se representa como un `si` anidado en la rama `sino`.
- **Nueva línea significativa**: `retornar` sin valor se distingue de `retornar x` por el salto de
  línea previo, no por mirar el token siguiente.
- **Impresor de sentencias y programas**: `(para i en (.. 0 10) paso 2 (si ...))`.
- **Comando `nooki ast`**: muestra el árbol canónico de un archivo `.oki`.
- **33 comprobaciones**: 27 programas válidos y 6 inválidos.
- `coincide` produce `NOK2004` con la explicación de que llega en el Sprint 17, en lugar de un error
  de sintaxis críptico.

### Sprint 12 — Parser de expresiones con precedencia (2026-11-09)

- **Parser Pratt** con la tabla de precedencia completa de la especificación §7.1: 15 niveles, con
  asociatividad izquierda, derecha y no asociativa donde corresponde.
- **AST de expresiones** propio: literales, identificador, unaria, binaria, llamada, miembro,
  miembro opcional, índice, propagación, conversión y asignación.
- **Impresor canónico** (`(+ 1 (* 2 3))`) que fija la precedencia por escrito.
- **197 comprobaciones** de precedencia y asociatividad, más 7 expresiones que deben fallar.
- Los rangos encadenados (`a..b..c`) son error `NOK2005`, no asociación implícita.
- El backend avisa con `NOK6003` en lugar de generar C incorrecto cuando el árbol usa algo que aún
  no sabe traducir.
- Dos decisiones de la tabla documentadas y registradas: los operadores de bits se unen más fuerte
  que las comparaciones (como Python, no como C), y `-2 ** 2` = `(-2) ** 2` (asunto A-08 a revisar).

### Sprint 6 — Rebanada vertical: "Hola, Nooki" (2026-11-09)

- **El primer programa Nooki compila y se ejecuta**: `.oki` → parser → C → binario nativo PE/ELF/Mach-O.
- **Backend C** (ADR-014): se genera C y se invoca el compilador del sistema (`cc`, `gcc`, `clang`,
  o `NOOKI_CC`). Decisión motivada porque no hay LLVM en la máquina y porque MSVC y MinGW no pueden
  enlazar las librerías de LLVM entre sí.
- **`nooki compilar`** (con `-o`, `--emitir-c`, `--conservar`) y **`nooki ejecutar`**.
- Parser descendente recursivo mínimo: funciones, bloques, llamadas, literales y `retornar`.
- Generador de C: runtime `imprimir`, traducción de tipos, nombres y separadores numéricos.
- Caso de conformidad `0000-hola-mundo` que **compila y compara la salida real** del binario.
- 13 comprobaciones del compilador; la suite completa queda en 5 pruebas.
- Corrección de dos fallos de plataforma: `cmd` recortaba las comillas iniciales de los comandos, y
  la redirección de Windows convertía `\n` en `\r\n` y hacía fallar toda comparación.

### Sprint 5 — Arnés de conformidad y analizador léxico (2026-11-09)

- **Arnés de conformidad** (`nooki_conformidad`): recorre `pruebas/conformidad/`, ejecuta cada caso
  y compara los códigos obtenidos con los esperados; informa del rendimiento del lexer.
- **22 casos de conformidad**: 12 válidos (léxico completo) y 10 inválidos con su código esperado.
- **Analizador léxico** de la v0.1: 84 palabras reservadas con búsqueda binaria verificada en
  compilación (`static_assert`), identificadores con tildes y eñe, enteros en cuatro bases,
  flotantes, textos con escapes y multilínea, caracteres y tiempos de vida, comentarios anidados y
  de documentación.
- Diagnóstico `NOK1001` con sugerencia cuando una palabra clave se escribe con tilde.
- 33 comprobaciones unitarias del lexer.
- Enlazado **totalmente estático** en MinGW: elimina la dependencia de `libwinpthread-1.dll`, que
  provocaba un fallo de arranque cuando el sistema tenía otra versión en el `PATH`.
- Línea base de rendimiento: **26,7 MB/s · 5,6 M tokens/s** (corpus de 128 KB).
- Re-corte del plan: el lexer pasa de S06 a S05 (el arnés necesitaba un consumidor real); S06 queda
  como parser mínimo + LLVM + enlace.

### Sprint 4 — Sistema de diagnósticos (2026-11-09)

- `nooki/utf8`: decodificador propio que detecta secuencias inválidas sin abortar.
- `GestorFuentes`: registro de archivos y conversión de desplazamientos en bytes a línea y columna
  contadas en puntos de código (ADR-008).
- Códigos `NOKnnnn` con el esquema por fases de la especificación §11.1.
- Catálogo bilingüe español/inglés: los mensajes son código + parámetros, no texto ya montado.
- Render en texto con canaleta, caretos, etiquetas, notas y ayudas; color ANSI opcional con
  detección de terminal y respeto a `NO_COLOR`.
- Render JSON para herramientas y el futuro LSP.
- 5 casos dorados de diagnóstico y 1 dorado JSON, más 11 comprobaciones de catálogo, color y
  ubicaciones.
- Corrección de C4996 en MSVC mediante `_dupenv_s` en lugar de silenciar avisos globalmente.

### Sprint 3 — Andamiaje del repositorio (2026-11-09)

- CMake 3.25+ con presets para MSVC 2022/2026, MinGW, GCC y Clang.
- Objetivo `nooki_nucleo` (biblioteca) + ejecutable `nooki`.
- Cabecera `nooki/version.hpp` generada desde CMake: única fuente de verdad de la versión.
- CLI con `version`, `ayuda`, códigos de salida documentados y sugerencia ante errores de tecleo.
- Pruebas de la CLI con `ctest` (9 casos, sin dependencias externas).
- Integración continua en Windows, Linux y macOS; trabajos informativos de formato y análisis.
- Enlace estático de la biblioteca estándar en MinGW: el binario es autocontenido.
- Licencia dual MIT/Apache-2.0, guía de contribución y plantilla de RFC.

### Sprint 2 — Especificación (2026-11-09)

- `spec/gramatica.ebnf`: gramática normativa completa (125 reglas).
- `spec/especificacion-v0.1.md`: léxico, tipos, OOP, memoria, errores, FFI y conformidad.
- 63 palabras clave + 21 nombres de tipo, sin tildes; identificadores normalizados a NFC.

### Sprint 1 — Decisiones (2026-11-09)

- 13 ADR aprobadas en `docs/adr/`.
- Renombrado del proyecto a **Nooki**, extensión `.oki`.
- Plan recalculado para un solo desarrollador; UI e IA pasan a post-1.0.
