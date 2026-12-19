# compilador/pruebas/CMakeLists.txt

add_executable(prueba_cli prueba_cli.cpp)
target_link_libraries(prueba_cli PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_cli)
add_test(NAME cli COMMAND prueba_cli)

add_executable(prueba_diagnosticos prueba_diagnosticos.cpp)
target_link_libraries(prueba_diagnosticos PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_diagnosticos)
target_compile_definitions(prueba_diagnosticos
    PRIVATE NOOKI_DIR_CASOS="${CMAKE_CURRENT_SOURCE_DIR}/diagnostico")
add_test(NAME diagnosticos COMMAND prueba_diagnosticos)

add_executable(prueba_lexico prueba_lexico.cpp)
target_link_libraries(prueba_lexico PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_lexico)
add_test(NAME lexico COMMAND prueba_lexico)

add_executable(prueba_compilador prueba_compilador.cpp)
target_link_libraries(prueba_compilador PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_compilador)
add_test(NAME compilador COMMAND prueba_compilador)

add_executable(prueba_expresiones prueba_expresiones.cpp)
target_link_libraries(prueba_expresiones PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_expresiones)
add_test(NAME expresiones COMMAND prueba_expresiones)

add_executable(prueba_sentencias prueba_sentencias.cpp)
target_link_libraries(prueba_sentencias PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_sentencias)
add_test(NAME sentencias COMMAND prueba_sentencias)

add_executable(prueba_semantico prueba_semantico.cpp)
target_link_libraries(prueba_semantico PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_semantico)
add_test(NAME semantico COMMAND prueba_semantico)

# Coherencia de la documentación: sprints en el historial y versiones iguales.
add_executable(prueba_documentos prueba_documentos.cpp)
nooki_aplicar_opciones(prueba_documentos)
target_compile_definitions(prueba_documentos PRIVATE _CRT_SECURE_NO_WARNINGS)
add_test(NAME documentos COMMAND prueba_documentos)
set_tests_properties(documentos PROPERTIES
    ENVIRONMENT "NOOKI_DIR_RAIZ=${CMAKE_SOURCE_DIR}")

# Fuzzing: entradas aleatorias y mutadas contra todas las fases.
add_executable(nooki_fuzz fuzz.cpp)
target_link_libraries(nooki_fuzz PRIVATE nooki_nucleo)
nooki_aplicar_opciones(nooki_fuzz)
target_compile_definitions(nooki_fuzz
    PRIVATE NOOKI_DIR_CONFORMIDAD="${CMAKE_SOURCE_DIR}/pruebas/conformidad")
add_test(NAME fuzz COMMAND nooki_fuzz 600)
set_tests_properties(fuzz PROPERTIES TIMEOUT 120)

# Aritmética comprobada: desbordamiento y división por cero terminan con 70.
add_executable(prueba_panico panico.cpp)
target_link_libraries(prueba_panico PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_panico)
add_test(NAME panico COMMAND prueba_panico)

# Ejemplos ejecutables: los que declaran su salida en `esperado.txt`.
add_executable(prueba_ejemplos ejemplos.cpp)
target_link_libraries(prueba_ejemplos PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_ejemplos)
add_test(NAME ejemplos COMMAND prueba_ejemplos)
# Los ejemplos usan rutas relativas a la raíz del repositorio.
set_tests_properties(ejemplos PROPERTIES WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
set_tests_properties(panico PROPERTIES TIMEOUT 120)

# Rutas con tildes: compilar y ejecutar un archivo «programa ñ.oki».
add_executable(prueba_rutas rutas.cpp)
target_link_libraries(prueba_rutas PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_rutas)
add_test(NAME rutas COMMAND prueba_rutas)
set_tests_properties(rutas PROPERTIES TIMEOUT 120)

# Servidor de lenguaje: mensajes LSP y diagnósticos del documento.
add_executable(prueba_lsp lsp.cpp)
target_link_libraries(prueba_lsp PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_lsp)
add_test(NAME lsp COMMAND prueba_lsp)

# Ventanas: la capa de UI se enlaza y responde (con o sin pantalla).
add_executable(prueba_ventana ventana.cpp)
target_link_libraries(prueba_ventana PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_ventana)
add_test(NAME ventana COMMAND prueba_ventana)
set_tests_properties(ventana PROPERTIES TIMEOUT 120
    WORKING_DIRECTORY "$<TARGET_FILE_DIR:nooki>")

# Documentación verificada: cada ejemplo del manual compila.
add_executable(prueba_manual manual.cpp)
target_link_libraries(prueba_manual PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_manual)
add_test(NAME manual COMMAND prueba_manual)
set_tests_properties(manual PROPERTIES TIMEOUT 180
    WORKING_DIRECTORY "$<TARGET_FILE_DIR:nooki>")

# Imágenes: carga de BMP y lectura de píxeles.
add_executable(prueba_imagenes imagenes.cpp)
target_link_libraries(prueba_imagenes PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_imagenes)
add_test(NAME imagenes COMMAND prueba_imagenes)
set_tests_properties(imagenes PROPERTIES TIMEOUT 120
    WORKING_DIRECTORY "$<TARGET_FILE_DIR:nooki>")

# Manifiesto del proyecto: nooki.toml y dependencias.
add_executable(prueba_manifiesto manifiesto.cpp)
target_link_libraries(prueba_manifiesto PRIVATE nooki_nucleo)
nooki_aplicar_opciones(prueba_manifiesto)
add_test(NAME manifiesto COMMAND prueba_manifiesto)

# Rendimiento: línea base de las métricas del plan.
add_executable(nooki_rendimiento rendimiento.cpp)
target_link_libraries(nooki_rendimiento PRIVATE nooki_nucleo)
nooki_aplicar_opciones(nooki_rendimiento)
add_test(NAME rendimiento COMMAND nooki_rendimiento)
set_tests_properties(rendimiento PROPERTIES TIMEOUT 300)

# Arnés de conformidad: ejecuta los programas .oki de pruebas/conformidad.
add_executable(nooki_conformidad arnes_conformidad.cpp)
target_link_libraries(nooki_conformidad PRIVATE nooki_nucleo)
nooki_aplicar_opciones(nooki_conformidad)
target_compile_definitions(nooki_conformidad
    PRIVATE NOOKI_DIR_CONFORMIDAD="${CMAKE_SOURCE_DIR}/pruebas/conformidad")
add_test(NAME conformidad COMMAND nooki_conformidad)

# HTTPS: servidor TLS local con openssl (solo donde hay bash y openssl).
if(UNIX)
    find_program(NOOKI_BASH bash)
    find_program(NOOKI_OPENSSL openssl)
    if(NOOKI_BASH AND NOOKI_OPENSSL)
        add_test(NAME tls
            COMMAND "${NOOKI_BASH}" "${CMAKE_SOURCE_DIR}/herramientas/probar-tls.sh" "$<TARGET_FILE:nooki>")
        set_tests_properties(tls PROPERTIES TIMEOUT 300)
    endif()
endif()
