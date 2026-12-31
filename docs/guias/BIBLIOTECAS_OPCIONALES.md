# Bibliotecas externas opcionales

Decisión de Nooki 1.68.0: **Nooki no empaqueta ni enlaza CBLAS, oneDNN ni
CUDA/cuBLAS**. Son aceleradores opcionales que se cargan en ejecución si están
instalados; si faltan, la operación sigue por el camino SIMD/hilos/genérico.

## Por qué

- El binario portátil no arrastra bibliotecas grandes ni dependencias de
  licencias distintas.
- Cada plataforma decide qué instala: OpenBLAS/CBLAS, oneDNN o CUDA.
- Las funciones de activación comprueban la disponibilidad y devuelven un estado;
  nunca fallan por ausencia de la biblioteca.

## Backends

| Backend | Interruptor | Biblioteca | Precisión | Plataforma |
|---|---|---|---|---|
| BLAS | `tensorf.blas(activo)`, `tensorf.blas_disponible()` | CBLAS con `cblas_dgemm` | f64 | Windows y Linux |
| oneDNN | `tensorf.onednn(activo)`, `tensorf.onednn_disponible()` | `dnnl_sgemm` | f32 | Windows y Linux |
| GPU | `tensorf.gpu(activo)`, `tensorf.gpu_disponible()` | cuBLAS/cuDART | f64 | Windows; Linux/macOS devuelve falso |

La ruta puede fijarse con `NOOKI_BLAS`, `NOOKI_ONEDNN`, `NOOKI_CUDART` y
`NOOKI_CUBLAS`. Los interruptores están desactivados por defecto.

## Verificación

- BLAS se validó con un shim local de `cblas_dgemm`.
- oneDNN se validó con un shim local de `dnnl_sgemm`.
- GPU se validó en Windows con una RTX 3070 y CUDA 12.3.
- La CI prueba los caminos de reserva; las bibliotecas reales no forman parte
  del paquete ni de la CI.
- Linux GPU no está validado; macOS sigue aparcado.

## Decisión

Estas bibliotecas **no son un pendiente de código**: son una elección de
distribución. Nooki no las incluye y no debe fallar si no están. Si en el futuro
se decide distribuirlas, deberá hacerse como paquetes separados con su licencia y
su propia verificación de plataforma.
