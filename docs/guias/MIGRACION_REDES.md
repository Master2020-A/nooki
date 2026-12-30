# Evaluación de la migración de `redes`

## Resumen

`redes` mantiene cuatro familias con backends distintos: la red simple (`nueva`), la de clases
(`nueva_clases`), la profunda (`nueva_profunda`) y la configurable (`clasificador`/`regresor`). La
v1.43.0 **evalúa** esa deuda y entrega un **puente de migración**: `redes.a_capas*` copia una red
existente a un modelo `capas` equivalente. La API y los formatos binarios antiguos no cambian.

Las redes simple, de clases y profunda ya usan `capas`/`autogradf` internamente (v1.54, v1.55 y v1.56); la familia configurable usa `capas`/`autogradf` para entrenamiento, validacion, inferencia, comprobacion de gradientes, entrenamiento privado, ONNX, cuantizacion e int8 (v1.60-v1.64). Hacerlo sin etapa intermedia obligaría a reproducir
optimizadores (Adam, RMSProp, momento), pérdidas estables de entropía/binaria, parada temprana,
pesos de clase, serialización y los resultados fijados por los casos y por el ejemplo 20. El puente
permite migrar modelos y construir ya con `capas`/`autogradf` sin romper programas existentes.

## Inventario

| Familia | Creación | Activaciones | Entrenamiento | Formato |
|---|---|---|---|---|
| Simple | `redes.nueva` | sigmoide | `capas`/`autogradf`, MSE, descenso por ejemplo (v1.54) | `NOOKIRED` |
| Clases | `redes.nueva_clases` | sigmoide + softmax | `capas`/`autogradf`, entropía (v1.55) | `NOOKICLS` |
| Profunda | `redes.nueva_profunda` | dos sigmoides + softmax | `capas`/`autogradf`, entropía y lotes con momento (v1.56) | `NOOKIPRF` |
| Configurable | `redes.clasificador` / `regresor` | capas dinámicas, activaciones y salida elegibles | retropropagación manual, SGD/momento/RMSProp/Adam, lotes, L2, dropout, parada, pesos de clase | binario con configuración y estado |

## Hecho en 1.43.0

- `redes.a_capas_simple`, `redes.a_capas_clase`, `redes.a_capas_profunda` y `redes.a_capas`
  construyen un modelo `capas.secuencial` con los mismos pesos y activaciones.
- La red antigua y el modelo nuevo son independientes: liberar uno no libera el otro.
- El dropout configurable se conserva, pero el modelo exportado queda en modo evaluación.
- La conversión no copia pérdida, optimizador, lotes, parada ni pesos de clase; para seguir
  entrenando se usan las herramientas de `capas`/`autogradf`.
- Verificación: caso `0219-migrar-redes`, que compara salidas y confianza de las cuatro familias
  antes y después de convertir.

## Hecho en 1.54.0

- `redes.nueva` y toda su familia (ejemplos, entrenamiento, prediccion, error, guardar/cargar y
  liberar) corren sobre `capas`/`autogradf`; la inicializacion, la API y el formato `NOOKIRED` se
  conservan.
- `a_capas_simple` devuelve una copia independiente del modelo ya construido sobre `capas`.
- Verificacion: los casos historicos 0061/0066/0067 y el nuevo 0233-red-simple-capas.

## Hecho en 1.55.0

- `redes.nueva_clases` y toda su familia usan `capas`/`autogradf`; se conservan inicializacion,
  API, formato `NOOKICLS` y el puente `a_capas_clase`.
- `autogradf.log` aporta el logaritmo natural diferenciable para entropia cruzada.
- Verificacion: casos 0068, 0069, 0071, 0111, 0219 y los nuevos 0234-autograd-log y
  0235-clases-capas.

## Hecho en 1.56.0

- `redes.nueva_profunda` y toda su familia usan `capas`/`autogradf`; conservan inicializacion, API,
  formato `NOOKIPRF`, entrenamiento por lotes con momento y el puente `a_capas_profunda`.
- Verificacion: casos 0073, 0075, 0077, 0079, 0219 y el nuevo 0236-profunda-capas.

## Hecho en 1.60.0

- El entrenamiento de la red configurable usa `capas`/`autogradf` para el avance, las perdidas y los
  gradientes; conserva los optimizadores (SGD, momento, RMSProp, Adam), lotes, L2, dropout,
  parada temprana, pesos de clase, API y formato `NOOKIGEN`.
- La inferencia publica, ONNX, cuantizacion, int8 y entrenamiento privado siguen usando el backend
  historico.
- Verificacion: casos 0185, 0186, 0187, 0188, 0189, 0190, 0192, 0194, 0220, 0221, 0223, 0225,
  0227, 0229, 0232 y el nuevo 0240-configurable-capas.

## Hecho en 1.61.0

- La inferencia y evaluacion de la red configurable (clasificar, probabilidades, valores, error y
  exactitud, incluidas las variantes por fila) usan una cache de modelo `capas` por red, invalidada
  al entrenar, cuantizar, entrenar con privacidad o liberar.
- ONNX, cuantizacion simulada, int8 y entrenamiento privado siguen usando los datos historicos
  sincronizados.
- Verificacion: casos 0185, 0187-0190, 0192, 0194, 0220, 0221, 0223, 0225, 0227, 0229, 0232 y el
  nuevo 0241-configurable-inferencia.

## Hecho en 1.62.0

- `redes.entrenar_privado` calcula gradientes por ejemplo con `capas`/`autogradf`, los recorta por
  L2, suma ruido y aplica los optimizadores, lotes, L2 y pesos de clase existentes.
- La validacion temprana, la comprobacion de gradientes, ONNX, cuantizacion e int8 siguen usando la
  representacion historica sincronizada.
- Verificacion: caso 0229-entrenar-privado y los casos configurables de entrenamiento,
  inferencia, optimizadores y memoria.

## Hecho en 1.63.0

- Exportacion ONNX configurable desde el modelo `capas`; cuantizacion simulada sobre sus hojas con
  sincronizacion de los datos historicos; modelo int8 construido desde esas hojas.
- Se conservan formatos, API y resultados. La validacion temprana y la comprobacion de gradientes
  mantienen el camino historico por compatibilidad.
- Verificacion: casos 0223-onnx-redes, 0227-cuantizacion, 0232-int8-real y el resto de la bateria.

## Hecho en 1.64.0

- `entrenar_validando` calcula la perdida de validacion en `capas`; `comprobar_gradiente` usa
  gradientes de `autogradf` y diferencias finitas sobre el mismo modelo.
- Se corrige la acumulacion MSE, que dividia el total acumulado por salidas en cada muestra.
- Verificacion: casos 0186-red-gradiente y 0189-red-regresion, y el resto de la bateria.

## Hecho en 1.65.0

- El modelo int8 real se guarda y carga con `guardar_cuantizada`/`cargar_cuantizada` y el formato
  `NOOKIINT`; la inferencia del modelo cargado coincide con la del original. Todavia no entrena.

## Hecho en 1.66.0

- `entrenar_cuantizada` ajusta el modelo int8 con QAT: pesos maestros en doble, cuantizacion
  simulada en el avance, STE y SGD por ejemplo; al terminar actualiza pesos, escalas y sesgos.
- Verificacion: caso 0243-int8-entrenar.

## Riesgos y decisiones

- Los formatos de archivo antiguos son parte de la compatibilidad; no se cambian en esta etapa.
- Los casos y el ejemplo 20 fijan resultados numéricos concretos; un cambio de inicialización u
  optimizador puede alterarlos aunque la matemática sea equivalente.
- Las redes actuales dependen de RNG propios; reemplazar el backend exige replicar semillas, orden
  de barajado y estado de optimizador para no romper la reproducibilidad.
- El puente es de una sola dirección: de `redes` a `capas`. Volver a los formatos antiguos requiere
  implementar el mapeo inverso.

## Siguiente etapa propuesta

1. Añadir a `tensorf`/`autogradf` la pérdida de entropía/binaria estable (logaritmo y reducciones) y
   los optimizadores con estado reutilizables.
2. Migrar internamente la red simple y conservar `NOOKIRED` como formato de lectura/escritura.
3. Migrar las redes de clases y profunda con pruebas de paridad.
4. Migrar la red configurable por partes: entrenamiento, validación/parada temprana, pesos de clase,
   guardado/carga y clonado. Después cambiar el backend por defecto con pruebas de no regresión.
