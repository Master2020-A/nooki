<!-- GENERADO por herramientas/generar-referencia.py: no editar a mano -->

**31 módulos**, todos escritos en Nooki. Estas son sus declaraciones públicas,
copiadas de la fuente que va dentro del compilador.

### `accesibilidad`

```text
publico funcion luminancia(color: entero) -> entero {
```
```text
publico funcion diferencia(a: entero, b: entero) -> entero {
```
```text
publico funcion legible(texto_color: entero, fondo: entero) -> booleano {
```
```text
publico funcion texto_sobre(fondo: entero) -> entero {
```
```text
publico funcion siguiente() -> vacio {
```
```text
publico funcion anterior() -> vacio {
```
```text
publico funcion es_actual(cual: entero) -> booleano {
```
```text
publico funcion primera() -> vacio {
```

### `aleatorio`

```text
publico funcion semilla(n: entero) -> vacio {
```
```text
publico funcion numero(desde: entero, hasta: entero) -> entero {
```
```text
publico funcion decimal() -> flotante {
```
```text
publico funcion normal(media: flotante, desviacion: flotante) -> flotante {
```
```text
publico funcion barajar(v: &Vector<flotante>) -> vacio {
```
```text
publico funcion barajar_enteros(v: &Vector<entero>) -> vacio {
```
```text
publico funcion barajar_textos(v: &Vector<texto>) -> vacio {
```

### `archivo`

```text
publico enumeracion lectura {
```
```text
publico funcion existe(ruta: &texto) -> booleano {
```
```text
publico funcion leer(ruta: &texto) -> lectura {
```
```text
publico funcion escribir(ruta: &texto, contenido: &texto) -> lectura {
```
```text
publico funcion agregar(ruta: &texto, contenido: &texto) -> lectura {
```

### `argumentos`

```text
publico funcion cantidad() -> entero {
```
```text
publico funcion de(indice: entero) -> texto {
```

### `autograd`

```text
publico funcion dato(valor: flotante) -> entero {
```
```text
publico funcion valor(nodo: entero) -> flotante {
```
```text
publico funcion gradiente(nodo: entero) -> flotante {
```
```text
publico funcion suma(a: entero, b: entero) -> entero {
```
```text
publico funcion resta(a: entero, b: entero) -> entero {
```
```text
publico funcion producto(a: entero, b: entero) -> entero {
```
```text
publico funcion division(a: entero, b: entero) -> entero {
```
```text
publico funcion relu(a: entero) -> entero {
```
```text
publico funcion sigmoides(a: entero) -> entero {
```
```text
publico funcion atras(nodo: entero) -> vacio {
```
```text
publico funcion liberar(nodo: entero) -> vacio {
```

### `autogradf`

```text
publico funcion hoja(t: entero) -> entero {
```
```text
publico funcion fijar(nodo: entero, t: entero) -> booleano {
```
```text
publico funcion valor(nodo: entero) -> entero {
```
```text
publico funcion gradiente(nodo: entero) -> entero {
```
```text
publico funcion valor_escalar(nodo: entero) -> flotante {
```
```text
publico funcion es_hoja(nodo: entero) -> booleano {
```
```text
publico funcion marca() -> entero {
```
```text
publico funcion soltar_hasta(marca: entero) -> vacio {
```
```text
publico funcion liberar(nodo: entero) -> vacio {
```
```text
publico funcion suma(a: entero, b: entero) -> entero {
```
```text
publico funcion resta(a: entero, b: entero) -> entero {
```
```text
publico funcion multiplicacion(a: entero, b: entero) -> entero {
```
```text
publico funcion division(a: entero, b: entero) -> entero {
```
```text
publico funcion producto(a: entero, b: entero) -> entero {
```
```text
publico funcion relu(a: entero) -> entero {
```
```text
publico funcion sigmoide(a: entero) -> entero {
```
```text
publico funcion tanh(a: entero) -> entero {
```
```text
publico funcion softmax(a: entero) -> entero {
```
```text
publico funcion log(a: entero) -> entero {
```
```text
publico funcion transpuesta(a: entero) -> entero {
```
```text
publico funcion transpuesta_ultimos(a: entero) -> entero {
```
```text
publico funcion rebanar(a: entero, eje: entero, inicio: entero, fin: entero) -> entero {
```
```text
publico funcion tomar(a: entero, eje: entero, indice: entero) -> entero {
```
```text
publico funcion concatenar(a: entero, b: entero, eje: entero) -> entero {
```
```text
publico funcion reunir(tabla: entero, indices: entero) -> entero {
```
```text
publico funcion im2col(a: entero, kh: entero, kw: entero, paso_h: entero, paso_w: entero,
```
```text
publico funcion escalar(a: entero, factor: flotante) -> entero {
```
```text
publico funcion sumar_escalar(a: entero, factor: flotante) -> entero {
```
```text
publico funcion suma_total(a: entero) -> entero {
```
```text
publico funcion media(a: entero) -> entero {
```
```text
publico funcion maximo(a: entero) -> entero {
```
```text
publico funcion minimo(a: entero) -> entero {
```
```text
publico funcion suma_eje(a: entero, eje: entero) -> entero {
```
```text
publico funcion media_eje(a: entero, eje: entero) -> entero {
```
```text
publico funcion maximo_eje(a: entero, eje: entero) -> entero {
```
```text
publico funcion minimo_eje(a: entero, eje: entero) -> entero {
```
```text
publico funcion reformar(a: entero, forma: &Vector<entero>) -> entero {
```
```text
publico funcion a_precision(a: entero, precision: entero) -> entero {
```
```text
publico funcion atras(nodo: entero) -> vacio {
```

### `capas`

```text
publico funcion densa(entradas: entero, salidas: entero, semilla: entero) -> entero {
```
```text
publico funcion densa_precision(entradas: entero, salidas: entero, semilla: entero, precision: entero) -> entero {
```
```text
publico funcion relu() -> entero {
```
```text
publico funcion sigmoide() -> entero {
```
```text
publico funcion tanh() -> entero {
```
```text
publico funcion softmax() -> entero {
```
```text
publico funcion embedding(vocabulario: entero, dimension: entero, semilla: entero) -> entero {
```
```text
publico funcion convolucion2d(entradas: entero, salidas: entero, kh: entero, kw: entero, salto: entero, relleno: entero, semilla: entero) -> entero {
```
```text
publico funcion rnn(entradas: entero, ocultas: entero, semilla: entero) -> entero {
```
```text
publico funcion lstm(entradas: entero, ocultas: entero, semilla: entero) -> entero {
```
```text
publico funcion gru(entradas: entero, ocultas: entero, semilla: entero) -> entero {
```
```text
publico funcion atencion(dimension: entero, cabezas: entero, semilla: entero) -> entero {
```
```text
publico funcion transformer(dimension: entero, cabezas: entero, ocultas: entero, semilla: entero) -> entero {
```
```text
publico funcion residual(objeto: entero, x: entero) -> entero {
```
```text
publico funcion dropout(tasa: flotante, semilla: entero) -> entero {
```
```text
publico funcion secuencial() -> entero {
```
```text
publico funcion agregar(modelo: entero, capa: entero) -> booleano {
```
```text
publico funcion adelante(objeto: entero, x: entero) -> entero {
```
```text
publico funcion salidas_modelo(objeto: entero) -> entero {
```
```text
publico funcion adelante_varias(objeto: entero, entradas: &Vector<entero>) -> Vector<entero> {
```
```text
publico funcion parametros(objeto: entero) -> Vector<entero> {
```
```text
publico funcion descenso(objeto: entero, tasa: flotante) -> entero {
```
```text
publico funcion modo(objeto: entero, entrenar: booleano) -> vacio {
```
```text
publico funcion liberar(objeto: entero) -> vacio {
```
```text
publico funcion exportar_onnx(objeto: entero, ruta: &texto) -> booleano {
```
```text
publico funcion cuantizar(objeto: entero, bits: entero) -> booleano {
```
```text
publico funcion cargar_onnx(ruta: &texto) -> entero {
```

### `confianza`

```text
publico funcion confianza_media(red: entero, grupo: entero) -> flotante {
```
```text
publico funcion temperatura(red: entero, grupo: entero) -> flotante {
```
```text
publico funcion probabilidad_calibrada(red: entero, x: &Vector<flotante>, temperatura: flotante,
```
```text
publico funcion ece(red: entero, grupo: entero, cubos: entero) -> flotante {
```
```text
publico funcion cobertura(red: entero, grupo: entero, umbral: flotante) -> flotante {
```
```text
publico funcion precision_cobertura(red: entero, grupo: entero, umbral: flotante) -> flotante {
```
```text
publico funcion exactitud_por_grupo(red: entero, grupo: entero, etiquetas: &Vector<entero>,
```
```text
publico funcion brecha_grupos(red: entero, grupo: entero, etiquetas: &Vector<entero>,
```
```text
publico funcion importancias(red: entero, grupo: entero, repeticiones: entero,
```

### `controles`

```text
publico funcion contiene(px: entero, py: entero) -> booleano {
```
```text
publico funcion dibujar(pantalla: entero) -> vacio {
```
```text
publico funcion dibujar(pantalla: entero) -> vacio {
```
```text
publico funcion dibujar(pantalla: entero) -> vacio {
```
```text
publico funcion pulsado(px: entero, py: entero) -> booleano {
```
```text
publico funcion dibujar(pantalla: entero) -> vacio {
```
```text
publico funcion escribir(codigo: entero) -> vacio {
```
```text
publico funcion borrar() -> vacio {
```
```text
publico funcion limpiar_campo() -> vacio {
```
```text
publico funcion dibujar(pantalla: entero) -> vacio {
```

### `csv`

```text
publico funcion filas(ruta: &texto) -> Vector<texto> {
```
```text
publico funcion campos(linea: &texto) -> Vector<texto> {
```
```text
publico funcion campos_con(linea: &texto, separador: &texto) -> Vector<texto> {
```
```text
publico funcion a_numero(campo: &texto) -> flotante {
```
```text
publico funcion a_entero(campo: &texto) -> entero {
```
```text
publico funcion columnas(ruta: &texto) -> entero {
```
```text
publico funcion a_linea(campos: &Vector<texto>, separador: &texto) -> texto {
```
```text
publico funcion escribir(ruta: &texto, filas: &Vector<texto>) -> booleano {
```

### `datos`

```text
publico estructura Tabla {
```
```text
publico funcion disponible() -> booleano {
```
```text
publico funcion error() -> texto {
```
```text
publico funcion tabla(consulta: &texto) -> Tabla {
```
```text
publico funcion hay(t: Tabla) -> booleano {
```
```text
publico funcion filas(t: Tabla) -> entero {
```
```text
publico funcion columnas(t: Tabla) -> entero {
```
```text
publico funcion nombre_columna(t: Tabla, columna: entero) -> texto {
```
```text
publico funcion valor(t: Tabla, fila: entero, columna: entero) -> texto {
```
```text
publico funcion numero(t: Tabla, fila: entero, columna: entero) -> flotante {
```
```text
publico funcion entero_de(t: Tabla, fila: entero, columna: entero) -> entero {
```
```text
publico funcion columna(t: Tabla, indice: entero) -> Vector<texto> {
```
```text
publico funcion a_texto(t: Tabla) -> texto {
```
```text
publico funcion agregar_columna(t: Tabla, nombre: &texto, valores: Vector<texto>) -> booleano {
```
```text
publico funcion indice_columna(t: Tabla, nombre: &texto) -> entero {
```
```text
publico funcion hay_columna(t: Tabla, nombre: &texto) -> booleano {
```
```text
publico funcion columna_por_nombre(t: Tabla, nombre: &texto) -> Vector<texto> {
```
```text
publico funcion valor_por_nombre(t: Tabla, fila: entero, nombre: &texto) -> texto {
```
```text
publico funcion numero_por_nombre(t: Tabla, fila: entero, nombre: &texto) -> flotante {
```
```text
publico funcion entero_por_nombre(t: Tabla, fila: entero, nombre: &texto) -> entero {
```
```text
publico funcion guardar(t: Tabla, ruta: &texto) -> booleano {
```
```text
publico funcion liberar(t: Tabla) -> vacio {
```
```text
publico funcion version() -> texto {
```
```text
publico funcion consultar(consulta: &texto) -> texto {
```
```text
publico funcion ejecutar(consulta: &texto) -> booleano {
```
```text
publico funcion a_csv(consulta: &texto, destino: &texto) -> booleano {
```
```text
publico funcion a_parquet(consulta: &texto, destino: &texto) -> booleano {
```

### `diseno`

```text
publico funcion centrar(disponible: entero, medida: entero) -> entero {
```
```text
publico funcion repartir(disponible: entero, partes: entero) -> entero {
```
```text
publico funcion hueco(alto_hijo: entero) -> entero {
```
```text
publico funcion cabe(alto_hijo: entero) -> booleano {
```
```text
publico funcion reiniciar() -> vacio {
```
```text
publico funcion hueco(ancho_hijo: entero) -> entero {
```
```text
publico funcion cabe(ancho_hijo: entero) -> booleano {
```
```text
publico funcion reiniciar() -> vacio {
```

### `fechas`

```text
publico funcion bisiesto(anio: entero) -> booleano {
```
```text
publico funcion dias_del_mes(mes: entero, anio: entero) -> entero {
```
```text
publico funcion dias_del_anio(anio: entero) -> entero {
```
```text
publico funcion a_dias(anio: entero, mes: entero, dia: entero) -> entero {
```
```text
publico funcion a_anio(dias: entero) -> entero {
```
```text
publico funcion a_mes(dias: entero) -> entero {
```
```text
publico funcion a_dia(dias: entero) -> entero {
```
```text
publico funcion sumar_dias(dias: entero, cantidad: entero) -> entero {
```
```text
publico funcion dia_de_la_semana(dias: entero) -> entero {
```
```text
publico funcion nombre_del_dia(dias: entero) -> texto {
```
```text
publico funcion diferencia(despues: entero, antes: entero) -> entero {
```
```text
publico funcion a_texto(dias: entero) -> texto {
```
```text
publico funcion de_texto(fecha: &texto) -> entero {
```

### `hilos`

```text
publico funcion crear(trabajo: funcion() -> vacio) -> entero {
```
```text
publico funcion crear_con(trabajo: funcion(entero) -> vacio, argumento: entero) -> entero {
```
```text
publico funcion canal_nuevo() -> entero {
```
```text
publico funcion enviar(canal: entero, valor: entero) -> vacio {
```
```text
publico funcion recibir(canal: entero) -> entero {
```
```text
publico funcion pendientes(canal: entero) -> entero {
```
```text
publico funcion cerrar_canal(canal: entero) -> vacio {
```
```text
publico funcion unir(hilo: entero) -> vacio {
```
```text
publico funcion procesadores() -> entero {
```

### `http`

```text
publico enumeracion respuesta_http {
```
```text
publico funcion pedir(metodo: &texto, url: &texto, cuerpo: &texto, cabeceras: &texto) -> respuesta_http {
```
```text
publico funcion traer(url: &texto) -> respuesta_http {
```
```text
publico funcion escuchar(puerto: entero) -> entero {
```
```text
publico funcion escuchar_seguro(puerto: entero, certificado: &texto, clave: &texto) -> entero {
```
```text
publico funcion puerto(servidor: entero) -> entero {
```
```text
publico funcion atender(servidor: entero) -> entero {
```
```text
publico funcion metodo(peticion: entero) -> texto {
```
```text
publico funcion ruta(peticion: entero) -> texto {
```
```text
publico funcion cuerpo(peticion: entero) -> texto {
```
```text
publico funcion cabeceras(peticion: entero) -> texto {
```
```text
publico funcion responder(peticion: entero, estado: entero, contenido: &texto) -> vacio {
```
```text
publico funcion liberar(peticion: entero) -> vacio {
```
```text
publico funcion cerrar(servidor: entero) -> vacio {
```
```text
publico funcion cabecera(cabeceras: &texto, nombre: &texto) -> texto {
```
```text
publico funcion responder_con(peticion: entero, estado: entero, contenido: &texto, cabeceras: &texto) -> vacio {
```
```text
publico funcion conectar(host: &texto, puerto: entero) -> entero {
```
```text
publico funcion conectar_seguro(host: &texto, puerto: entero) -> entero {
```
```text
publico funcion pedir_en(sesion: entero, metodo: &texto, ruta: &texto, cuerpo: &texto, cabeceras: &texto) -> respuesta_http {
```
```text
publico funcion cerrar_sesion(sesion: entero) -> vacio {
```

### `imagenes`

```text
publico funcion cargar(ruta: &texto) -> entero {
```
```text
publico funcion cargada(imagen: entero) -> booleano {
```
```text
publico funcion ancho(imagen: entero) -> entero {
```
```text
publico funcion alto(imagen: entero) -> entero {
```
```text
publico funcion color_en(imagen: entero, x: entero, y: entero) -> entero {
```
```text
publico funcion soltar(imagen: entero) -> vacio {
```
```text
publico funcion dibujar(pantalla: entero, imagen: entero, x: entero, y: entero) -> vacio {
```

### `json`

```text
publico funcion analizar(datos: &texto) -> entero {
```
```text
publico funcion liberar(doc: entero) -> vacio {
```
```text
publico funcion categoria(doc: entero, ruta: &texto) -> entero {
```
```text
publico funcion hay(doc: entero, ruta: &texto) -> booleano {
```
```text
publico funcion como_texto(doc: entero, ruta: &texto) -> texto {
```
```text
publico funcion como_entero(doc: entero, ruta: &texto) -> entero {
```
```text
publico funcion como_flotante(doc: entero, ruta: &texto) -> flotante {
```
```text
publico funcion como_booleano(doc: entero, ruta: &texto) -> booleano {
```
```text
publico funcion largo(doc: entero, ruta: &texto) -> entero {
```
```text
publico funcion elemento(doc: entero, ruta: &texto, indice: entero) -> entero {
```
```text
publico funcion clave_de(doc: entero, ruta: &texto, indice: entero) -> texto {
```
```text
publico funcion campo(doc: entero, ruta: &texto, clave: &texto) -> entero {
```
```text
publico funcion escribir(doc: entero) -> texto {
```
```text
publico funcion bonito(doc: entero) -> texto {
```
```text
publico funcion objeto() -> entero {
```
```text
publico funcion lista() -> entero {
```
```text
publico funcion de_texto(valor: &texto) -> entero {
```
```text
publico funcion de_entero(valor: entero) -> entero {
```
```text
publico funcion de_flotante(valor: flotante) -> entero {
```
```text
publico funcion de_booleano(valor: booleano) -> entero {
```
```text
publico funcion de_nulo() -> entero {
```
```text
publico funcion poner(destino: entero, clave: &texto, hijo: entero) -> vacio {
```
```text
publico funcion anadir(destino: entero, hijo: entero) -> vacio {
```
```text
publico funcion quitar(doc: entero, ruta: &texto, indice: entero) -> booleano {
```

### `listas`

```text
publico funcion suma(numeros: &Vector<entero>) -> entero {
```
```text
publico funcion mayor(numeros: &Vector<entero>) -> entero {
```
```text
publico funcion menor(numeros: &Vector<entero>) -> entero {
```
```text
publico funcion contiene(numeros: &Vector<entero>, buscado: entero) -> booleano {
```
```text
publico funcion promedio(numeros: &Vector<entero>) -> entero {
```

### `matematicas`

```text
publico funcion maximo(a: entero, b: entero) -> entero {
```
```text
publico funcion minimo(a: entero, b: entero) -> entero {
```
```text
publico funcion absoluto(n: entero) -> entero {
```
```text
publico funcion cuadrado(n: entero) -> entero {
```

### `ml`

```text
publico estructura particion {
```
```text
publico funcion faltante() -> flotante {
```
```text
publico funcion es_faltante(v: flotante) -> booleano {
```
```text
publico funcion uno_caliente(cual: entero, clases: entero) -> Vector<flotante> {
```
```text
publico funcion clase_de(x: &Vector<flotante>) -> entero {
```
```text
publico funcion partir(grupo: entero, proporcion: flotante, semilla: entero) -> particion {
```
```text
publico funcion estratificar(grupo: entero, proporcion: flotante, semilla: entero) -> particion {
```
```text
publico funcion validacion_cruzada(red: entero, grupo: entero, pliegues: entero,
```
```text
publico funcion aplicar(norm: normalizador, x: &Vector<flotante>) -> Vector<flotante> {
```
```text
publico funcion aplicar_conjunto(norm: normalizador, grupo: entero) -> entero {
```
```text
publico funcion ajustar_minmax(grupo: entero) -> normalizador {
```
```text
publico funcion ajustar_z(grupo: entero) -> normalizador {
```
```text
publico funcion imputar_medias(grupo: entero) -> entero {
```
```text
publico funcion pesos_balanceados(grupo: entero) -> Vector<flotante> {
```
```text
publico funcion exactitud(red: entero, grupo: entero) -> flotante {
```
```text
publico funcion matriz_confusion(red: entero, grupo: entero) -> Vector<entero> {
```
```text
publico funcion sensibilidad(red: entero, grupo: entero, cual: entero) -> flotante {
```
```text
publico funcion especificidad(red: entero, grupo: entero, cual: entero) -> flotante {
```
```text
publico funcion precision(red: entero, grupo: entero, cual: entero) -> flotante {
```
```text
publico funcion f1(red: entero, grupo: entero, cual: entero) -> flotante {
```
```text
publico funcion exactitud_balanceada(red: entero, grupo: entero) -> flotante {
```
```text
publico funcion auc(red: entero, grupo: entero, cual: entero) -> flotante {
```
```text
publico funcion brier(red: entero, grupo: entero, cual: entero) -> flotante {
```
```text
publico funcion mae(red: entero, grupo: entero) -> flotante {
```
```text
publico funcion rmse(red: entero, grupo: entero) -> flotante {
```
```text
publico funcion r2(red: entero, grupo: entero) -> flotante {
```
```text
publico funcion conjunto_de_tabla(t: datos.Tabla, entradas: &Vector<entero>,
```
```text
publico funcion conjunto_clase_de_tabla(t: datos.Tabla, entradas: &Vector<entero>,
```

### `pln`

```text
publico funcion normalizar(frase: &texto) -> texto {
```
```text
publico funcion tokenizar(frase: &texto) -> Vector<texto> {
```
```text
publico funcion contar(palabras: &Vector<texto>) -> Mapa<texto, entero> {
```
```text
publico funcion unicas(palabras: &Vector<texto>) -> Vector<texto> {
```
```text
publico funcion distancia(a: &texto, b: &texto) -> entero {
```
```text
publico funcion contiene_texto(palabras: &Vector<texto>, buscada: &texto) -> booleano {
```
```text
publico funcion distintas(palabras: &Vector<texto>) -> entero {
```
```text
publico funcion jaccard(a: &texto, b: &texto) -> entero {
```
```text
publico funcion cuantas(palabras: &Vector<texto>) -> entero {
```

### `privacidad`

```text
publico funcion laplace(valor: flotante, sensibilidad: flotante, epsilon: flotante) -> flotante {
```
```text
publico funcion gaussiana(valor: flotante, sensibilidad: flotante, epsilon: flotante,
```
```text
publico funcion media_privada(valores: &Vector<flotante>, minimo: flotante, maximo: flotante,
```
```text
publico funcion epsilon_dp(ruido: flotante, pasos: entero, delta: flotante) -> flotante {
```
```text
publico funcion ruido_dp(epsilon: flotante, pasos: entero, delta: flotante) -> flotante {
```
```text
publico funcion epsilon_dp_muestreo(ruido: flotante, pasos: entero, delta: flotante,
```
```text
publico funcion ruido_dp_muestreo(epsilon: flotante, pasos: entero, delta: flotante,
```

### `red`

```text
publico funcion escuchar(puerto: entero) -> entero {
```
```text
publico funcion puerto(servidor: entero) -> entero {
```
```text
publico funcion aceptar(servidor: entero) -> entero {
```
```text
publico funcion conectar(host: texto, puerto: entero) -> entero {
```
```text
publico funcion cerrar(conexion: entero) -> vacio {
```
```text
publico funcion enviar(conexion: entero, mensaje: texto) -> entero {
```
```text
publico funcion recibir(conexion: entero) -> texto {
```

### `redes`

```text
publico funcion nueva(entradas: entero, ocultas: entero) -> entero {
```
```text
publico funcion ejemplo(red: entero, x1: flotante, x2: flotante, x3: flotante, x4: flotante,
```
```text
publico funcion ejemplos(red: entero) -> entero {
```
```text
publico funcion guardar(red: entero, ruta: &texto) -> booleano {
```
```text
publico funcion cargar(ruta: &texto) -> entero {
```
```text
publico funcion nueva_clases(entradas: entero, ocultas: entero, clases: entero) -> entero {
```
```text
publico funcion ejemplo_clase(red: entero, x1: flotante, x2: flotante, x3: flotante,
```
```text
publico funcion entrenar_clases(red: entero, vueltas: entero, tasa: flotante) -> vacio {
```
```text
publico funcion predecir_clase(red: entero, x1: flotante, x2: flotante, x3: flotante,
```
```text
publico funcion probabilidad(red: entero, x1: flotante, x2: flotante, x3: flotante,
```
```text
publico funcion aciertos_clase(red: entero) -> entero {
```
```text
publico funcion total_clase(red: entero) -> entero {
```
```text
publico funcion liberar_clase(red: entero) -> vacio {
```
```text
publico funcion guardar_clase(red: entero, ruta: &texto) -> booleano {
```
```text
publico funcion cargar_clase(ruta: &texto) -> entero {
```
```text
publico funcion ejemplo_datos(red: entero, x: &Vector<flotante>, cual: entero) -> booleano {
```
```text
publico funcion predecir_datos(red: entero, x: &Vector<flotante>) -> entero {
```
```text
publico funcion probabilidad_datos(red: entero, x: &Vector<flotante>, cual: entero) -> flotante {
```
```text
publico funcion nueva_profunda(entradas: entero, ocultas: entero, clases: entero) -> entero {
```
```text
publico funcion ejemplo_profunda(red: entero, x: &Vector<flotante>, cual: entero) -> booleano {
```
```text
publico funcion entrenar_profunda(red: entero, vueltas: entero, tasa: flotante) -> vacio {
```
```text
publico funcion predecir_profunda(red: entero, x: &Vector<flotante>) -> entero {
```
```text
publico funcion confianza_profunda(red: entero, x: &Vector<flotante>) -> flotante {
```
```text
publico funcion aciertos_profunda(red: entero) -> entero {
```
```text
publico funcion total_profunda(red: entero) -> entero {
```
```text
publico funcion liberar_profunda(red: entero) -> vacio {
```
```text
publico funcion entrenar_profunda_lote(red: entero, vueltas: entero, tasa: flotante,
```
```text
publico funcion evaluar_profunda(red: entero, x: &Vector<flotante>, cual: entero) -> booleano {
```
```text
publico funcion guardar_profunda(red: entero, ruta: &texto) -> booleano {
```
```text
publico funcion cargar_profunda(ruta: &texto) -> entero {
```
```text
publico funcion entrenar(red: entero, vueltas: entero, tasa: flotante) -> vacio {
```
```text
publico funcion predecir(red: entero, x1: flotante, x2: flotante, x3: flotante,
```
```text
publico funcion error(red: entero) -> flotante {
```
```text
publico funcion liberar(red: entero) -> vacio {
```
```text
publico funcion conjunto_entradas(grupo: entero) -> entero {
```
```text
publico funcion conjunto_salidas(grupo: entero) -> entero {
```
```text
publico funcion conjunto_entrada(grupo: entero, fila: entero, indice: entero) -> flotante {
```
```text
publico funcion conjunto_salida(grupo: entero, fila: entero, indice: entero) -> flotante {
```
```text
publico funcion conjunto_clase_de(grupo: entero, fila: entero) -> entero {
```
```text
publico funcion subconjunto(grupo: entero, indices: &Vector<entero>) -> entero {
```
```text
publico funcion clasificar_fila(red: entero, grupo: entero, fila: entero) -> entero {
```
```text
publico funcion probabilidad_fila(red: entero, grupo: entero, fila: entero, cual: entero) -> flotante {
```
```text
publico funcion prediccion_fila(red: entero, grupo: entero, fila: entero, cual: entero) -> flotante {
```
```text
publico funcion clonar(red: entero) -> entero {
```
```text
publico funcion tipo_perdida(red: entero) -> entero {
```
```text
publico funcion clasificador(entradas: entero, clases: entero, semilla: entero) -> entero {
```
```text
publico funcion regresor(entradas: entero, salidas: entero, semilla: entero) -> entero {
```
```text
publico funcion agregar_capa(red: entero, neuronas: entero, activacion: &texto) -> booleano {
```
```text
publico funcion salida(red: entero, activacion: &texto) -> booleano {
```
```text
publico funcion perdida(red: entero, nombre: &texto) -> booleano {
```
```text
publico funcion optimizador(red: entero, nombre: &texto, tasa: flotante) -> booleano {
```
```text
publico funcion lotes(red: entero, lote: entero) -> booleano {
```
```text
publico funcion regularizacion(red: entero, l2: flotante, dropout: flotante) -> booleano {
```
```text
publico funcion parada(red: entero, paciencia: entero, mejora: flotante) -> booleano {
```
```text
publico funcion pesos_clase(red: entero, pesos: &Vector<flotante>) -> booleano {
```
```text
publico funcion capas(red: entero) -> entero {
```
```text
publico funcion parametros(red: entero) -> entero {
```
```text
publico funcion salidas(red: entero) -> entero {
```
```text
publico funcion conjunto(entradas: entero, salidas: entero) -> entero {
```
```text
publico funcion conjunto_clase(grupo: entero, x: &Vector<flotante>, cual: entero) -> booleano {
```
```text
publico funcion conjunto_fila(grupo: entero, x: &Vector<flotante>, y: &Vector<flotante>) -> booleano {
```
```text
publico funcion conjunto_filas(grupo: entero) -> entero {
```
```text
publico funcion liberar_conjunto(grupo: entero) -> vacio {
```
```text
publico funcion entrenar_conjunto(red: entero, grupo: entero, vueltas: entero) -> entero {
```
```text
publico funcion entrenar_validando(red: entero, grupo: entero, validacion: entero,
```
```text
publico funcion error_conjunto(red: entero, grupo: entero) -> flotante {
```
```text
publico funcion exactitud(red: entero, grupo: entero) -> flotante {
```
```text
publico funcion comprobar_gradiente(red: entero, grupo: entero) -> flotante {
```
```text
publico funcion clasificar(red: entero, x: &Vector<flotante>) -> entero {
```
```text
publico funcion valores(red: entero, x: &Vector<flotante>) -> Vector<flotante> {
```
```text
publico funcion probabilidades(red: entero, x: &Vector<flotante>) -> Vector<flotante> {
```
```text
publico funcion guardar_modelo(red: entero, ruta: &texto) -> booleano {
```
```text
publico funcion guardar_modelo_con_datos(red: entero, grupo: entero, ruta: &texto) -> booleano {
```
```text
publico funcion cargar_modelo(ruta: &texto) -> entero {
```
```text
publico funcion conjunto_de_modelo(red: entero) -> entero {
```
```text
publico funcion liberar_red(red: entero) -> vacio {
```
```text
publico funcion a_capas(red: entero) -> entero {
```
```text
publico funcion a_capas_simple(red: entero) -> entero {
```
```text
publico funcion a_capas_clase(red: entero) -> entero {
```
```text
publico funcion a_capas_profunda(red: entero) -> entero {
```
```text
publico funcion exportar_onnx(red: entero, ruta: &texto) -> booleano {
```
```text
publico funcion cuantizar(red: entero, bits: entero) -> booleano {
```
```text
publico funcion entrenar_privado(red: entero, grupo: entero, vueltas: entero,
```
```text
publico funcion entrenar_privado_muestreo(red: entero, grupo: entero, pasos: entero,
```
```text
publico funcion cuantizar_int8(red: entero) -> entero {
```
```text
publico funcion salidas_cuantizada(modelo: entero) -> entero {
```
```text
publico funcion probabilidades_cuantizada(modelo: entero, x: &Vector<flotante>) -> Vector<flotante> {
```
```text
publico funcion clasificar_cuantizada(modelo: entero, x: &Vector<flotante>) -> entero {
```
```text
publico funcion liberar_cuantizada(modelo: entero) -> vacio {
```
```text
publico funcion guardar_cuantizada(modelo: entero, ruta: &texto) -> booleano {
```
```text
publico funcion cargar_cuantizada(ruta: &texto) -> entero {
```
```text
publico funcion entrenar_cuantizada(modelo: entero, grupo: entero, vueltas: entero,
```

### `resultado`

```text
publico enumeracion resultado {
```

### `sistema`

```text
publico funcion ejecutar(comando: &texto) -> entero {
```
```text
publico funcion capturar(comando: &texto) -> texto {
```
```text
publico funcion argumentos() -> Vector<texto> {
```
```text
publico funcion cuantos_argumentos() -> entero {
```
```text
publico funcion argumento(indice: entero) -> texto {
```

### `tabla`

```text
publico funcion crear(filas: entero) -> entero {
```
```text
publico funcion columna_entero(t: entero, nombre: &texto) -> entero {
```
```text
publico funcion columna_texto(t: entero, nombre: &texto) -> entero {
```
```text
publico funcion filas(t: entero) -> entero {
```
```text
publico funcion columnas(t: entero) -> entero {
```
```text
publico funcion nombre_columna(t: entero, columna: entero) -> texto {
```
```text
publico funcion poner_entero(t: entero, fila: entero, columna: entero, valor: entero) -> vacio {
```
```text
publico funcion poner_texto(t: entero, fila: entero, columna: entero, valor: &texto) -> vacio {
```
```text
publico funcion valor_entero(t: entero, fila: entero, columna: entero) -> entero {
```
```text
publico funcion valor_texto(t: entero, fila: entero, columna: entero) -> texto {
```
```text
publico funcion suma(t: entero, columna: entero) -> entero {
```
```text
publico funcion media(t: entero, columna: entero) -> entero {
```
```text
publico funcion minimo(t: entero, columna: entero) -> entero {
```
```text
publico funcion maximo(t: entero, columna: entero) -> entero {
```
```text
publico funcion filtrar(t: entero, columna: entero, valor: &texto) -> entero {
```
```text
publico funcion ordenar(t: entero, columna: entero) -> entero {
```
```text
publico funcion contar_por(t: entero, columna: entero) -> entero {
```
```text
publico funcion liberar(t: entero) -> vacio {
```

### `tensor`

```text
publico funcion ceros(filas: entero, columnas: entero) -> entero {
```
```text
publico funcion lleno(filas: entero, columnas: entero, valor: entero) -> entero {
```
```text
publico funcion identidad(lado: entero) -> entero {
```
```text
publico funcion filas(t: entero) -> entero {
```
```text
publico funcion columnas(t: entero) -> entero {
```
```text
publico funcion leer(t: entero, fila: entero, columna: entero) -> entero {
```
```text
publico funcion poner(t: entero, fila: entero, columna: entero, valor: entero) -> vacio {
```
```text
publico funcion suma(a: entero, b: entero) -> entero {
```
```text
publico funcion resta(a: entero, b: entero) -> entero {
```
```text
publico funcion escalar(a: entero, factor: entero) -> entero {
```
```text
publico funcion producto(a: entero, b: entero) -> entero {
```
```text
publico funcion transpuesta(a: entero) -> entero {
```
```text
publico funcion determinante(a: entero) -> entero {
```
```text
publico funcion suma_total(a: entero) -> entero {
```
```text
publico funcion iguales(a: entero, b: entero) -> booleano {
```
```text
publico funcion liberar(a: entero) -> vacio {
```
```text
publico funcion minimo(t: entero) -> entero {
```
```text
publico funcion maximo(t: entero) -> entero {
```
```text
publico funcion media(t: entero) -> entero {
```
```text
publico funcion varianza(t: entero) -> entero {
```
```text
publico funcion desviacion(t: entero) -> entero {
```
```text
publico funcion normalizar(t: entero) -> entero {
```
```text
publico funcion relu(t: entero) -> entero {
```
```text
publico funcion sigmoides(t: entero) -> entero {
```
```text
publico funcion softmax(t: entero) -> entero {
```

### `tensorf`

```text
publico funcion ceros(forma: &Vector<entero>, precision: entero) -> entero {
```
```text
publico funcion lleno(forma: &Vector<entero>, valor: flotante, precision: entero) -> entero {
```
```text
publico funcion identidad(lado: entero, precision: entero) -> entero {
```
```text
publico funcion desde(datos: &Vector<flotante>, forma: &Vector<entero>,
```
```text
publico funcion liberar(t: entero) -> vacio {
```
```text
publico funcion rango(t: entero) -> entero {
```
```text
publico funcion total(t: entero) -> entero {
```
```text
publico funcion precision(t: entero) -> entero {
```
```text
publico funcion dim(t: entero, indice: entero) -> entero {
```
```text
publico funcion forma(t: entero) -> Vector<entero> {
```
```text
publico funcion leer_plano(t: entero, indice: entero) -> flotante {
```
```text
publico funcion poner_plano(t: entero, indice: entero, valor: flotante) -> vacio {
```
```text
publico funcion leer(t: entero, indices: &Vector<entero>) -> flotante {
```
```text
publico funcion poner(t: entero, indices: &Vector<entero>, valor: flotante) -> vacio {
```
```text
publico funcion a_escalar(t: entero) -> flotante {
```
```text
publico funcion a_vector(t: entero) -> Vector<flotante> {
```
```text
publico funcion reformar(t: entero, forma: &Vector<entero>) -> entero {
```
```text
publico funcion transpuesta(t: entero) -> entero {
```
```text
publico funcion transpuesta_ultimos(t: entero) -> entero {
```
```text
publico funcion rebanar(t: entero, eje: entero, inicio: entero, fin: entero) -> entero {
```
```text
publico funcion tomar(t: entero, eje: entero, indice: entero) -> entero {
```
```text
publico funcion concatenar(a: entero, b: entero, eje: entero) -> entero {
```
```text
publico funcion reunir(tabla: entero, indices: entero) -> entero {
```
```text
publico funcion im2col(t: entero, kh: entero, kw: entero, paso_h: entero, paso_w: entero,
```
```text
publico funcion producto(a: entero, b: entero) -> entero {
```
```text
publico funcion suma(a: entero, b: entero) -> entero {
```
```text
publico funcion resta(a: entero, b: entero) -> entero {
```
```text
publico funcion multiplicacion(a: entero, b: entero) -> entero {
```
```text
publico funcion division(a: entero, b: entero) -> entero {
```
```text
publico funcion escalar(a: entero, factor: flotante) -> entero {
```
```text
publico funcion sumar_escalar(a: entero, valor: flotante) -> entero {
```
```text
publico funcion relu(t: entero) -> entero {
```
```text
publico funcion sigmoide(t: entero) -> entero {
```
```text
publico funcion tanh(t: entero) -> entero {
```
```text
publico funcion softmax(t: entero) -> entero {
```
```text
publico funcion suma_total(t: entero) -> flotante {
```
```text
publico funcion media(t: entero) -> flotante {
```
```text
publico funcion minimo(t: entero) -> flotante {
```
```text
publico funcion maximo(t: entero) -> flotante {
```
```text
publico funcion varianza(t: entero) -> flotante {
```
```text
publico funcion desviacion(t: entero) -> flotante {
```
```text
publico funcion suma_eje(t: entero, eje: entero) -> entero {
```
```text
publico funcion media_eje(t: entero, eje: entero) -> entero {
```
```text
publico funcion maximo_eje(t: entero, eje: entero) -> entero {
```
```text
publico funcion minimo_eje(t: entero, eje: entero) -> entero {
```
```text
publico funcion a_precision(t: entero, precision: entero) -> entero {
```
```text
publico funcion paralelo(activo: booleano) -> booleano {
```
```text
publico funcion simd(activo: booleano) -> booleano {
```
```text
publico funcion blas(activo: booleano) -> booleano {
```
```text
publico funcion blas_disponible() -> booleano {
```
```text
publico funcion gpu(activo: booleano) -> booleano {
```
```text
publico funcion gpu_disponible() -> booleano {
```
```text
publico funcion onednn(activo: booleano) -> booleano {
```
```text
publico funcion onednn_disponible() -> booleano {
```

### `textos`

```text
publico funcion de_entero(valor: entero) -> texto {
```
```text
publico funcion de_flotante(valor: flotante) -> texto {
```
```text
publico funcion unir(partes: &Vector<texto>, separador: texto) -> texto {
```
```text
publico funcion repetir(pieza: &texto, veces: entero) -> texto {
```
```text
publico funcion contar(pieza: &texto, aguja: &texto) -> entero {
```
```text
publico funcion contiene(cadena: &texto, aguja: &texto) -> booleano {
```
```text
publico funcion empieza_con(cadena: &texto, prefijo: &texto) -> booleano {
```
```text
publico funcion termina_con(cadena: &texto, sufijo: &texto) -> booleano {
```
```text
publico funcion invertir(cadena: &texto) -> texto {
```
```text
publico funcion dividir(cadena: &texto, separador: &texto) -> Vector<texto> {
```
```text
publico funcion reemplazar(cadena: &texto, viejo: &texto, sustituto: &texto) -> texto {
```
```text
publico funcion ordenar(partes: &Vector<texto>) -> vacio {
```
```text
publico funcion de_url(entrada: &texto) -> texto {
```

### `ventana`

```text
publico funcion abrir(titulo: &texto, ancho: entero, alto: entero) -> entero {
```
```text
publico funcion viva(manejador: entero) -> booleano {
```
```text
publico funcion siguiente_evento(manejador: entero) -> entero {
```
```text
publico funcion cerrar(manejador: entero) -> vacio {
```
```text
publico funcion pausa(milisegundos: entero) -> vacio {
```
```text
publico funcion repintar(manejador: entero) -> booleano {
```
```text
publico funcion evento(manejador: entero) -> entero {
```
```text
publico funcion evento_x(manejador: entero) -> entero {
```
```text
publico funcion evento_y(manejador: entero) -> entero {
```
```text
publico funcion evento_tecla(manejador: entero) -> entero {
```
```text
publico funcion es_cerrar(cual: entero) -> booleano { retornar cual == 1 }
```
```text
publico funcion es_movimiento(cual: entero) -> booleano { retornar cual == 2 }
```
```text
publico funcion es_pulsacion(cual: entero) -> booleano { retornar cual == 3 }
```
```text
publico funcion es_liberacion(cual: entero) -> booleano { retornar cual == 4 }
```
```text
publico funcion es_tecla(cual: entero) -> booleano { retornar cual == 5 }
```
```text
publico funcion es_letra(cual: entero) -> booleano { retornar cual == 6 }
```
```text
publico funcion evento_letra(manejador: entero) -> entero {
```
```text
publico funcion limpiar(manejador: entero, color: entero) -> vacio {
```
```text
publico funcion rectangulo(manejador: entero, x: entero, y: entero, ancho: entero,
```
```text
publico funcion linea(manejador: entero, x1: entero, y1: entero, x2: entero, y2: entero,
```
```text
publico funcion escribir_texto(manejador: entero, x: entero, y: entero, contenido: &texto,
```
```text
publico funcion presentar(manejador: entero) -> vacio {
```
```text
publico funcion color_en(manejador: entero, x: entero, y: entero) -> entero {
```

