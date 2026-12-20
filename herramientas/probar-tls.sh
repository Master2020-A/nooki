#!/usr/bin/env bash
# Prueba de HTTPS de la capa `http`: levanta un servidor TLS local con
# `openssl s_server` y comprueba que el cliente valida el certificado, que
# rechaza uno no confiable y uno de otro host, y que la sesión segura funciona.
#
# Uso: herramientas/probar-tls.sh /ruta/al/nooki
set -u

nooki="${1:-build/linux/compilador/nooki}"
if [ ! -x "$nooki" ]; then
    echo "tls: no está el compilador en $nooki"
    exit 1
fi
if ! command -v openssl >/dev/null 2>&1; then
    echo "tls: sin openssl en el sistema, se omite"
    exit 0
fi

trabajo="$(mktemp -d)"
servidor=""
nooki_servidor=""
limpiar() {
    if [ -n "$servidor" ]; then
        kill "$servidor" 2>/dev/null
    fi
    if [ -n "$nooki_servidor" ]; then
        kill "$nooki_servidor" 2>/dev/null
    fi
    rm -rf "$trabajo"
}
trap limpiar EXIT INT TERM

puerto=$((20000 + (RANDOM % 20000)))
if ! openssl req -x509 -newkey rsa:2048 -nodes -keyout "$trabajo/clave.pem" \
    -out "$trabajo/cert.pem" -days 2 -subj "/CN=localhost" \
    -addext "subjectAltName=DNS:localhost" >/dev/null 2>&1; then
    echo "tls: no se pudo crear el certificado de prueba"
    exit 1
fi
openssl s_server -accept "$puerto" -cert "$trabajo/cert.pem" -key "$trabajo/clave.pem" \
    -www -quiet >"$trabajo/servidor.log" 2>&1 &
servidor=$!

listo=0
for _ in $(seq 1 60); do
    if (echo | openssl s_client -connect "127.0.0.1:$puerto" -servername localhost \
        >/dev/null 2>&1); then
        listo=1
        break
    fi
    sleep 0.1
done
if [ "$listo" -ne 1 ]; then
    echo "tls: el servidor de prueba no arrancó"
    exit 1
fi

# --- Trae la página por https ---
cat > "$trabajo/cliente.oki" <<'OKI'
usar http
usar textos

funcion principal() -> entero {
    variable url = "https://localhost:PUERTO/" + ""
    variable r = http.traer(&url)
    coincide (r) {
        caso Respuesta(estado, contenido, encabezados) => {
            imprimir("estado " + textos.de_entero(estado))
            variable marca = "<HTML>" + ""
            variable hay = "0"
            si (textos.contiene(&contenido, &marca)) {
                hay = "1"
            }
            imprimir("marca " + hay)
        }
        caso Fallo(motivo) => {
            imprimir("fallo")
        }
    }
    retornar 0
}
OKI

# --- Sesión segura ---
cat > "$trabajo/sesion.oki" <<'OKI'
usar http
usar textos

funcion principal() -> entero {
    variable host = "localhost" + ""
    variable sesion = http.conectar_seguro(&host, PUERTO)
    si (sesion == 0) {
        imprimir("sin sesion")
        retornar 0
    }
    variable metodo = "GET" + ""
    variable ruta = "/" + ""
    variable nada = "" + ""
    variable r = http.pedir_en(sesion, &metodo, &ruta, &nada, &nada)
    coincide (r) {
        caso Respuesta(estado, contenido, encabezados) => {
            imprimir("sesion " + textos.de_entero(estado))
        }
        caso Fallo(motivo) => {
            imprimir("fallo")
        }
    }
    http.cerrar_sesion(sesion)
    retornar 0
}
OKI

# --- Host que no es el del certificado ---
cat > "$trabajo/otro.oki" <<'OKI'
usar http

funcion principal() -> entero {
    variable url = "https://127.0.0.1:PUERTO/" + ""
    variable r = http.traer(&url)
    coincide (r) {
        caso Respuesta(estado, contenido, encabezados) => {
            imprimir("conecto")
        }
        caso Fallo(motivo) => {
            imprimir("fallo")
        }
    }
    retornar 0
}
OKI

sed "s/PUERTO/$puerto/g" -i "$trabajo/cliente.oki" "$trabajo/sesion.oki" "$trabajo/otro.oki"

fallos=0
comprobar() {
    que="$1"
    esperado="$2"
    salida="$3"
    if printf '%s\n' "$salida" | grep -q "$esperado"; then
        echo "tls: $que ok"
    else
        echo "tls: $que FALLO (esperaba «$esperado», salida: $salida)"
        fallos=$((fallos + 1))
    fi
}

salida="$(SSL_CERT_FILE="$trabajo/cert.pem" "$nooki" ejecutar "$trabajo/cliente.oki" 2>&1)"
comprobar "certificado confiable" "estado 200" "$salida"
comprobar "cuerpo recibido" "marca 1" "$salida"

salida="$(env -u SSL_CERT_FILE -u SSL_CERT_DIR "$nooki" ejecutar "$trabajo/cliente.oki" 2>&1)"
comprobar "certificado no confiable" "fallo" "$salida"

salida="$(SSL_CERT_FILE="$trabajo/cert.pem" "$nooki" ejecutar "$trabajo/otro.oki" 2>&1)"
comprobar "host distinto" "fallo" "$salida"

salida="$(SSL_CERT_FILE="$trabajo/cert.pem" "$nooki" ejecutar "$trabajo/sesion.oki" 2>&1)"
comprobar "sesión segura" "sesion 200" "$salida"

# --- Servidor TLS propio: `escuchar_seguro` ---
puerto2=$((20000 + (RANDOM % 20000)))
cat > "$trabajo/servidor.oki" <<'OKI'
usar http
usar textos

funcion principal() -> entero {
    variable certificado = "CERT" + ""
    variable clave = "CLAVE" + ""
    variable servidor = http.escuchar_seguro(PUERTO, &certificado, &clave)
    si (servidor == 0) {
        imprimir("sin servidor")
        retornar 0
    }
    variable peticion = http.atender(servidor)
    si (peticion != 0) {
        variable cuerpo = "hola seguro" + ""
        http.responder(peticion, 200, &cuerpo)
        http.liberar(peticion)
    }
    http.cerrar(servidor)
    retornar 0
}
OKI
sed -e "s|PUERTO|$puerto2|g" -e "s|CERT|$trabajo/cert.pem|g" \
    -e "s|CLAVE|$trabajo/clave.pem|g" -i "$trabajo/servidor.oki"
"$nooki" ejecutar "$trabajo/servidor.oki" >"$trabajo/nooki-servidor.log" 2>&1 &
nooki_servidor=$!
listo=0
for _ in $(seq 1 400); do
    if (echo | openssl s_client -connect "127.0.0.1:$puerto2" -servername localhost \
        >/dev/null 2>&1); then
        listo=1
        break
    fi
    sleep 0.1
done
if [ "$listo" -ne 1 ]; then
    echo "tls: el servidor TLS de Nooki no arrancó"
    fallos=$((fallos + 1))
else
    cat > "$trabajo/cliente-servidor.oki" <<'OKI'
usar http
usar textos

funcion principal() -> entero {
    variable url = "https://localhost:PUERTO/" + ""
    variable r = http.traer(&url)
    coincide (r) {
        caso Respuesta(estado, contenido, encabezados) => {
            imprimir("servidor " + textos.de_entero(estado))
            imprimir(contenido)
        }
        caso Fallo(motivo) => {
            imprimir("fallo")
        }
    }
    retornar 0
}
OKI
    sed -i "s/PUERTO/$puerto2/g" "$trabajo/cliente-servidor.oki"
    salida="$(SSL_CERT_FILE="$trabajo/cert.pem" "$nooki" ejecutar "$trabajo/cliente-servidor.oki" 2>&1)"
    comprobar "servidor TLS propio" "servidor 200" "$salida"
    comprobar "cuerpo del servidor" "hola seguro" "$salida"
    sleep 0.3
    if kill -0 "$nooki_servidor" 2>/dev/null; then
        kill "$nooki_servidor" 2>/dev/null
    fi
    wait "$nooki_servidor" 2>/dev/null
    nooki_servidor=""
fi

if [ "$fallos" -ne 0 ]; then
    echo "tls: $fallos comprobaciones fallaron"
    exit 1
fi
echo "tls: certificado confiable, no confiable, host distinto, sesión segura y servidor TLS propio"
