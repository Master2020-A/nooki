#include "nooki/ui/runtime_ui.hpp"

namespace nooki::ui {

std::string_view fuente_runtime_ui() {
    return R"nooki(

/* --- Imágenes: BMP de 24 o 32 bits sin comprimir (el PNG va más abajo) ---
 * Se lee el archivo entero y se guardan los píxeles como 0xRRGGBB. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int ancho;
    int alto;
    unsigned int* pixeles;
} nooki_imagen;

static long long nooki_ui_imagen_cargar_png(const unsigned char* datos, size_t largo);

/* BMP de 24 o 32 bits sin comprimir, leído de memoria. */
static long long nooki_ui_imagen_cargar_bmp(const unsigned char* datos, size_t largo) {
    if (largo < 54) {
        return 0;
    }
    const int inicio_datos = (int)(datos[10] | (datos[11] << 8) | (datos[12] << 16) |
                                  ((unsigned int)datos[13] << 24));
    const int ancho = (int)(datos[18] | (datos[19] << 8) | ((unsigned int)datos[20] << 16) |
                            ((unsigned int)datos[21] << 24));
    const int alto = (int)(datos[22] | (datos[23] << 8) | ((unsigned int)datos[24] << 16) |
                           ((unsigned int)datos[25] << 24));
    const int bits = datos[28] | (datos[29] << 8);
    const int compresion = datos[30];
    if (inicio_datos < 0 || ancho <= 0 || alto <= 0 || compresion != 0 ||
        (bits != 24 && bits != 32)) {
        return 0;
    }
    const int bytes_por_pixel = bits / 8;
    const int relleno = (4 - (ancho * bytes_por_pixel) % 4) % 4;
    const size_t linea = (size_t)ancho * (size_t)bytes_por_pixel + (size_t)relleno;
    if ((size_t)inicio_datos > largo ||
        (size_t)alto * linea > largo - (size_t)inicio_datos) {
        return 0;
    }

    nooki_imagen* imagen = (nooki_imagen*)malloc(sizeof(nooki_imagen));
    if (imagen == NULL) {
        return 0;
    }
    imagen->ancho = ancho;
    imagen->alto = alto;
    imagen->pixeles =
        (unsigned int*)malloc((size_t)ancho * (size_t)alto * sizeof(unsigned int));
    if (imagen->pixeles == NULL) {
        free(imagen);
        return 0;
    }
    /* El BMP guarda las filas de abajo arriba. */
    for (int y = 0; y < alto; ++y) {
        const unsigned char* fila = datos + (size_t)inicio_datos + (size_t)y * linea;
        const int destino = alto - 1 - y;
        for (int x = 0; x < ancho; ++x) {
            const unsigned char* p = fila + (size_t)x * (size_t)bytes_por_pixel;
            imagen->pixeles[(size_t)destino * (size_t)ancho + (size_t)x] =
                ((unsigned int)p[2] << 16) | ((unsigned int)p[1] << 8) | (unsigned int)p[0];
        }
    }
    return (long long)(intptr_t)imagen;
}

long long nooki_ui_imagen_cargar(const char* ruta) {
    if (ruta == NULL) {
        return 0;
    }
    FILE* archivo = fopen(ruta, "rb");
    if (archivo == NULL) {
        return 0;
    }
    if (fseek(archivo, 0, SEEK_END) != 0) {
        fclose(archivo);
        return 0;
    }
    const long largo = ftell(archivo);
    if (largo <= 0 || fseek(archivo, 0, SEEK_SET) != 0) {
        fclose(archivo);
        return 0;
    }
    unsigned char* datos = (unsigned char*)malloc((size_t)largo);
    if (datos == NULL) {
        fclose(archivo);
        return 0;
    }
    if (fread(datos, 1, (size_t)largo, archivo) != (size_t)largo) {
        free(datos);
        fclose(archivo);
        return 0;
    }
    fclose(archivo);
    long long imagen = 0;
    if (largo >= 8 && datos[0] == 0x89 && datos[1] == 'P' && datos[2] == 'N' && datos[3] == 'G' &&
        datos[4] == 0x0D && datos[5] == 0x0A && datos[6] == 0x1A && datos[7] == 0x0A) {
        imagen = nooki_ui_imagen_cargar_png(datos, (size_t)largo);
    } else if (largo >= 54 && datos[0] == 'B' && datos[1] == 'M') {
        imagen = nooki_ui_imagen_cargar_bmp(datos, (size_t)largo);
    }
    free(datos);
    return imagen;
}

long long nooki_ui_imagen_ancho(long long manejador) {
    nooki_imagen* imagen = (nooki_imagen*)(intptr_t)manejador;
    return imagen == NULL ? 0 : imagen->ancho;
}

long long nooki_ui_imagen_alto(long long manejador) {
    nooki_imagen* imagen = (nooki_imagen*)(intptr_t)manejador;
    return imagen == NULL ? 0 : imagen->alto;
}

long long nooki_ui_imagen_color_en(long long manejador, long long x, long long y) {
    nooki_imagen* imagen = (nooki_imagen*)(intptr_t)manejador;
    if (imagen == NULL || x < 0 || y < 0 || x >= imagen->ancho || y >= imagen->alto) {
        return -1;
    }
    return (long long)imagen->pixeles[(size_t)y * imagen->ancho + x];
}

void nooki_ui_imagen_soltar(long long manejador) {
    nooki_imagen* imagen = (nooki_imagen*)(intptr_t)manejador;
    if (imagen == NULL) {
        return;
    }
    free(imagen->pixeles);
    free(imagen);
}

)nooki"
           R"nooki(
/* --- PNG: sin entrelazar, con el descompresor y los filtros dentro ---
 *
 * Cada línea va comprimida con DEFLATE (zlib) y filtrada; aquí van un
 * descompresor mínimo (bloques sin comprimir, fijos y dinámicos) y los cinco
 * filtros. Tipos de color 0 (gris), 2 (RGB), 3 (paleta), 4 (gris con alfa) y
 * 6 (RGBA); el alfa se descarta, como en el BMP. Adam7 no se admite. */

typedef struct {
    const unsigned char* datos;
    size_t largo;
    size_t pos;
    unsigned int bits;
    int cuenta;
} nooki_png_bits;

static int nooki_png_leer_bits(nooki_png_bits* l, int n, unsigned int* salida) {
    while (l->cuenta < n) {
        if (l->pos >= l->largo) {
            return 0;
        }
        l->bits |= (unsigned int)l->datos[l->pos] << l->cuenta;
        l->pos = l->pos + 1;
        l->cuenta = l->cuenta + 8;
    }
    *salida = l->bits & ((1u << n) - 1u);
    l->bits >>= n;
    l->cuenta -= n;
    return 1;
}

typedef struct {
    short cuenta[16];
    short simbolo[288];
} nooki_png_arbol;

static int nooki_png_construir(nooki_png_arbol* a, const short* longitudes, int n) {
    for (int i = 0; i <= 15; ++i) {
        a->cuenta[i] = 0;
    }
    for (int s = 0; s < n; ++s) {
        a->cuenta[longitudes[s]] = (short)(a->cuenta[longitudes[s]] + 1);
    }
    if (a->cuenta[0] == n) {
        return 0;
    }
    int restante = 0;
    for (int len = 1; len <= 15; ++len) {
        restante <<= 1;
        restante += a->cuenta[len];
        if (restante > (1 << len)) {
            return -1;
        }
    }
    short desplazamiento[16];
    desplazamiento[1] = 0;
    for (int len = 1; len < 15; ++len) {
        desplazamiento[len + 1] = (short)(desplazamiento[len] + a->cuenta[len]);
    }
    for (int s = 0; s < n; ++s) {
        if (longitudes[s] != 0) {
            a->simbolo[desplazamiento[longitudes[s]]++] = (short)s;
        }
    }
    return restante;
}

static int nooki_png_simbolo(nooki_png_bits* l, const nooki_png_arbol* a) {
    int codigo = 0;
    int primero = 0;
    int indice = 0;
    for (int len = 1; len <= 15; ++len) {
        unsigned int bit = 0;
        if (!nooki_png_leer_bits(l, 1, &bit)) {
            return -1;
        }
        codigo |= (int)bit;
        const int cuenta = a->cuenta[len];
        if (codigo - primero < cuenta) {
            return a->simbolo[indice + (codigo - primero)];
        }
        indice += cuenta;
        primero = (primero + cuenta) << 1;
        codigo <<= 1;
    }
    return -1;
}

static int nooki_png_inflar(const unsigned char* datos, size_t largo, unsigned char* salida,
                            size_t capacidad, size_t* escrita) {
    nooki_png_bits lector;
    lector.datos = datos;
    lector.largo = largo;
    lector.pos = 0;
    lector.bits = 0;
    lector.cuenta = 0;
    size_t out = 0;
    unsigned int ultimo = 0;
    do {
        unsigned int tipo = 0;
        if (!nooki_png_leer_bits(&lector, 1, &ultimo) ||
            !nooki_png_leer_bits(&lector, 2, &tipo)) {
            return 0;
        }
        if (tipo == 0) {
            lector.bits = 0;
            lector.cuenta = 0;
            if (lector.pos + 4 > lector.largo) {
                return 0;
            }
            const unsigned int longitud =
                (unsigned int)lector.datos[lector.pos] |
                ((unsigned int)lector.datos[lector.pos + 1] << 8);
            const unsigned int complemento =
                (unsigned int)lector.datos[lector.pos + 2] |
                ((unsigned int)lector.datos[lector.pos + 3] << 8);
            lector.pos += 4;
            if ((longitud ^ 0xFFFFu) != complemento || lector.pos + longitud > lector.largo ||
                out + longitud > capacidad) {
                return 0;
            }
            memcpy(salida + out, lector.datos + lector.pos, longitud);
            lector.pos += longitud;
            out += longitud;
        } else if (tipo == 1 || tipo == 2) {
            short longitudes[320];
            nooki_png_arbol arbol_largo;
            nooki_png_arbol arbol_distancia;
            if (tipo == 1) {
                for (int s = 0; s < 144; ++s) {
                    longitudes[s] = 8;
                }
                for (int s = 144; s < 256; ++s) {
                    longitudes[s] = 9;
                }
                for (int s = 256; s < 280; ++s) {
                    longitudes[s] = 7;
                }
                for (int s = 280; s < 288; ++s) {
                    longitudes[s] = 8;
                }
                if (nooki_png_construir(&arbol_largo, longitudes, 288) < 0) {
                    return 0;
                }
                for (int s = 0; s < 30; ++s) {
                    longitudes[s] = 5;
                }
                if (nooki_png_construir(&arbol_distancia, longitudes, 30) < 0) {
                    return 0;
                }
            } else {
                unsigned int hlit = 0;
                unsigned int hdist = 0;
                unsigned int hclen = 0;
                if (!nooki_png_leer_bits(&lector, 5, &hlit) ||
                    !nooki_png_leer_bits(&lector, 5, &hdist) ||
                    !nooki_png_leer_bits(&lector, 4, &hclen)) {
                    return 0;
                }
                const int n_largo = (int)hlit + 257;
                const int n_dist = (int)hdist + 1;
                const int n_codigos = (int)hclen + 4;
                if (n_largo > 286 || n_dist > 30) {
                    return 0;
                }
                static const short orden[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10,
                                                5,  11, 4,  12, 3, 13, 2, 14, 1, 15};
                short codigos[19];
                for (int i = 0; i < 19; ++i) {
                    codigos[i] = 0;
                }
                for (int i = 0; i < n_codigos; ++i) {
                    unsigned int valor = 0;
                    if (!nooki_png_leer_bits(&lector, 3, &valor)) {
                        return 0;
                    }
                    codigos[orden[i]] = (short)valor;
                }
                nooki_png_arbol arbol_codigos;
                if (nooki_png_construir(&arbol_codigos, codigos, 19) < 0) {
                    return 0;
                }
                int i = 0;
                while (i < n_largo + n_dist) {
                    const int s = nooki_png_simbolo(&lector, &arbol_codigos);
                    if (s < 0) {
                        return 0;
                    }
                    if (s < 16) {
                        longitudes[i++] = (short)s;
                        continue;
                    }
                    unsigned int repeticiones = 0;
                    short valor = 0;
                    if (s == 16) {
                        if (i == 0 || !nooki_png_leer_bits(&lector, 2, &repeticiones)) {
                            return 0;
                        }
                        repeticiones += 3;
                        valor = longitudes[i - 1];
                    } else if (s == 17) {
                        if (!nooki_png_leer_bits(&lector, 3, &repeticiones)) {
                            return 0;
                        }
                        repeticiones += 3;
                    } else {
                        if (!nooki_png_leer_bits(&lector, 7, &repeticiones)) {
                            return 0;
                        }
                        repeticiones += 11;
                    }
                    if (i + (int)repeticiones > n_largo + n_dist) {
                        return 0;
                    }
                    for (unsigned int k = 0; k < repeticiones; ++k) {
                        longitudes[i++] = valor;
                    }
                }
                if (longitudes[256] == 0) {
                    return 0;
                }
                if (nooki_png_construir(&arbol_largo, longitudes, n_largo) < 0 ||
                    nooki_png_construir(&arbol_distancia, longitudes + n_largo, n_dist) < 0) {
                    return 0;
                }
            }
            static const short base_largo[29] = {3,  4,  5,  6,   7,   8,   9,   10,  11,  13,
                                                 15, 17, 19, 23,  27,  31,  35,  43,  51,  59,
                                                 67, 83, 99, 115, 131, 163, 195, 227, 258};
            static const short extra_largo[29] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2,
                                                  2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
            static const short base_distancia[30] = {1,    2,    3,    4,    5,     7,     9,
                                                     13,   17,   25,   33,   49,    65,    97,
                                                     129,  193,  257,  385,  513,   769,   1025,
                                                     1537, 2049, 3073, 4097, 6145,  8193,  12289,
                                                     16385, 24577};
            static const short extra_distancia[30] = {0,  0,  0,  0,  1,  1,  2,  2,  3,  3,
                                                      4,  4,  5,  5,  6,  6,  7,  7,  8,  8,
                                                      9,  9,  10, 10, 11, 11, 12, 12, 13, 13};
            for (;;) {
                const int s = nooki_png_simbolo(&lector, &arbol_largo);
                if (s < 0) {
                    return 0;
                }
                if (s < 256) {
                    if (out >= capacidad) {
                        return 0;
                    }
                    salida[out++] = (unsigned char)s;
                    continue;
                }
                if (s == 256) {
                    break;
                }
                const int lc = s - 257;
                if (lc >= 29) {
                    return 0;
                }
                int longitud = base_largo[lc];
                if (extra_largo[lc] > 0) {
                    unsigned int extra = 0;
                    if (!nooki_png_leer_bits(&lector, extra_largo[lc], &extra)) {
                        return 0;
                    }
                    longitud += (int)extra;
                }
                const int dc = nooki_png_simbolo(&lector, &arbol_distancia);
                if (dc < 0 || dc >= 30) {
                    return 0;
                }
                int distancia = base_distancia[dc];
                if (extra_distancia[dc] > 0) {
                    unsigned int extra = 0;
                    if (!nooki_png_leer_bits(&lector, extra_distancia[dc], &extra)) {
                        return 0;
                    }
                    distancia += (int)extra;
                }
                if (distancia <= 0 || (size_t)distancia > out ||
                    out + (size_t)longitud > capacidad) {
                    return 0;
                }
                for (int k = 0; k < longitud; ++k) {
                    salida[out] = salida[out - (size_t)distancia];
                    out = out + 1;
                }
            }
        } else {
            return 0;
        }
    } while (!ultimo);
    *escrita = out;
    return 1;
}

)nooki"
           R"nooki(
static unsigned int nooki_png_entero(const unsigned char* p) {
    return ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) | ((unsigned int)p[2] << 8) |
           (unsigned int)p[3];
}

static unsigned char nooki_png_paeth(int a, int b, int c) {
    const int p = a + b - c;
    const int pa = p > a ? p - a : a - p;
    const int pb = p > b ? p - b : b - p;
    const int pc = p > c ? p - c : c - p;
    if (pa <= pb && pa <= pc) {
        return (unsigned char)a;
    }
    if (pb <= pc) {
        return (unsigned char)b;
    }
    return (unsigned char)c;
}

static int nooki_png_canales(int color) {
    switch (color) {
        case 0:
            return 1;
        case 2:
            return 3;
        case 3:
            return 1;
        case 4:
            return 2;
        case 6:
            return 4;
        default:
            return 0;
    }
}

static int nooki_png_profundidad_valida(int color, int profundidad) {
    switch (color) {
        case 0:
            return profundidad == 1 || profundidad == 2 || profundidad == 4 ||
                   profundidad == 8 || profundidad == 16;
        case 2:
            return profundidad == 8 || profundidad == 16;
        case 3:
            return profundidad == 1 || profundidad == 2 || profundidad == 4 ||
                   profundidad == 8;
        case 4:
            return profundidad == 8 || profundidad == 16;
        case 6:
            return profundidad == 8 || profundidad == 16;
        default:
            return 0;
    }
}

/* Si es un PNG que se entiende, devuelve la imagen; 0 si no. */
static long long nooki_ui_imagen_cargar_png(const unsigned char* datos, size_t largo) {
    if (largo < 8) {
        return 0;
    }
    int ancho = 0;
    int alto = 0;
    int profundidad = 0;
    int color = 0;
    int entrelazado = 0;
    int hay_ihdr = 0;
    unsigned char paleta[768];
    int paleta_largo = 0;
    unsigned char* idat = NULL;
    size_t idat_largo = 0;
    size_t idat_capacidad = 0;
    size_t pos = 8;
    while (pos + 8 <= largo) {
        const unsigned int n = nooki_png_entero(datos + pos);
        const unsigned char* tipo = datos + pos + 4;
        const unsigned char* cuerpo = datos + pos + 8;
        if ((size_t)n > largo - pos - 12) {
            break;
        }
        if (memcmp(tipo, "IHDR", 4) == 0) {
            if (n < 13) {
                break;
            }
            ancho = (int)nooki_png_entero(cuerpo);
            alto = (int)nooki_png_entero(cuerpo + 4);
            profundidad = cuerpo[8];
            color = cuerpo[9];
            if (cuerpo[10] != 0 || cuerpo[11] != 0) {
                break;
            }
            entrelazado = cuerpo[12];
            hay_ihdr = 1;
        } else if (memcmp(tipo, "PLTE", 4) == 0) {
            if (n <= 768) {
                memcpy(paleta, cuerpo, n);
                paleta_largo = (int)(n / 3);
            }
        } else if (memcmp(tipo, "IDAT", 4) == 0) {
            if (idat_largo + n > idat_capacidad) {
                size_t nueva = idat_capacidad == 0 ? 4096 : idat_capacidad * 2;
                while (nueva < idat_largo + n) {
                    nueva *= 2;
                }
                unsigned char* mas = (unsigned char*)realloc(idat, nueva);
                if (mas == NULL) {
                    free(idat);
                    return 0;
                }
                idat = mas;
                idat_capacidad = nueva;
            }
            memcpy(idat + idat_largo, cuerpo, n);
            idat_largo += n;
        } else if (memcmp(tipo, "IEND", 4) == 0) {
            break;
        }
        pos += 12 + (size_t)n;
    }
    if (!hay_ihdr || idat == NULL || idat_largo < 2 || entrelazado != 0 ||
        !nooki_png_profundidad_valida(color, profundidad)) {
        free(idat);
        return 0;
    }
    const int canales = nooki_png_canales(color);
    if (canales == 0 || ancho <= 0 || alto <= 0 || ancho > 16384 || alto > 16384) {
        free(idat);
        return 0;
    }
    const size_t bits_pixel = (size_t)canales * (size_t)profundidad;
    const size_t linea = ((size_t)ancho * bits_pixel + 7) / 8;
    const size_t total = (size_t)alto * (linea + 1);
    unsigned char* crudo = (unsigned char*)malloc(total == 0 ? 1 : total);
    if (crudo == NULL) {
        free(idat);
        return 0;
    }
    size_t escrito = 0;
    if (!nooki_png_inflar(idat + 2, idat_largo - 2, crudo, total, &escrito) ||
        escrito < total) {
        free(crudo);
        free(idat);
        return 0;
    }
    free(idat);

    /* Deshacer los filtros, fila a fila. */
    const size_t bpp = (bits_pixel + 7) / 8;
    for (int y = 0; y < alto; ++y) {
        unsigned char* fila = crudo + (size_t)y * (linea + 1);
        const int filtro = fila[0];
        unsigned char* destino = fila + 1;
        const unsigned char* anterior =
            y > 0 ? (crudo + (size_t)(y - 1) * (linea + 1) + 1) : NULL;
        for (size_t x = 0; x < linea; ++x) {
            const int a = x >= bpp ? (int)destino[x - bpp] : 0;
            const int b = anterior != NULL ? (int)anterior[x] : 0;
            const int c = (anterior != NULL && x >= bpp) ? (int)anterior[x - bpp] : 0;
            int pred = 0;
            switch (filtro) {
                case 0:
                    pred = 0;
                    break;
                case 1:
                    pred = a;
                    break;
                case 2:
                    pred = b;
                    break;
                case 3:
                    pred = (a + b) / 2;
                    break;
                case 4:
                    pred = nooki_png_paeth(a, b, c);
                    break;
                default:
                    free(crudo);
                    return 0;
            }
            destino[x] = (unsigned char)((destino[x] + pred) & 0xFF);
        }
    }

    nooki_imagen* imagen = (nooki_imagen*)malloc(sizeof(nooki_imagen));
    if (imagen == NULL) {
        free(crudo);
        return 0;
    }
    imagen->ancho = ancho;
    imagen->alto = alto;
    imagen->pixeles =
        (unsigned int*)malloc((size_t)ancho * (size_t)alto * sizeof(unsigned int));
    if (imagen->pixeles == NULL) {
        free(imagen);
        free(crudo);
        return 0;
    }
    for (int y = 0; y < alto; ++y) {
        const unsigned char* fila = crudo + (size_t)y * (linea + 1) + 1;
        for (int x = 0; x < ancho; ++x) {
            int r = 0;
            int g = 0;
            int b = 0;
            if (color == 0) {
                int valor;
                if (profundidad < 8) {
                    const size_t bit = (size_t)x * (size_t)profundidad;
                    valor = (fila[bit / 8] >> (8 - profundidad - (int)(bit % 8))) &
                            ((1 << profundidad) - 1);
                    valor = valor * 255 / ((1 << profundidad) - 1);
                } else if (profundidad == 8) {
                    valor = fila[x];
                } else {
                    valor = fila[(size_t)x * 2];
                }
                r = valor;
                g = valor;
                b = valor;
            } else if (color == 2) {
                const size_t paso = profundidad == 16 ? 6 : 3;
                const size_t base = (size_t)x * paso;
                const size_t alta = profundidad == 16 ? 2 : 1;
                r = fila[base];
                g = fila[base + alta];
                b = fila[base + alta * 2];
            } else if (color == 3) {
                int indice;
                if (profundidad < 8) {
                    const size_t bit = (size_t)x * (size_t)profundidad;
                    indice = (fila[bit / 8] >> (8 - profundidad - (int)(bit % 8))) &
                             ((1 << profundidad) - 1);
                } else {
                    indice = fila[x];
                }
                if (indice < paleta_largo) {
                    r = paleta[indice * 3];
                    g = paleta[indice * 3 + 1];
                    b = paleta[indice * 3 + 2];
                }
            } else if (color == 4) {
                const size_t paso = profundidad == 16 ? 4 : 2;
                const size_t base = (size_t)x * paso;
                r = fila[base];
                g = r;
                b = r;
            } else {
                const size_t paso = profundidad == 16 ? 8 : 4;
                const size_t base = (size_t)x * paso;
                const size_t alta = profundidad == 16 ? 2 : 1;
                r = fila[base];
                g = fila[base + alta];
                b = fila[base + alta * 2];
            }
            imagen->pixeles[(size_t)y * (size_t)ancho + (size_t)x] =
                ((unsigned int)r << 16) | ((unsigned int)g << 8) | (unsigned int)b;
        }
    }
    free(crudo);
    return (long long)(intptr_t)imagen;
}

/* --- Ventanas de Nooki (generado por el compilador) ---
 * Un manejador es un entero: el puntero a la estructura de la ventana. Las
 * funciones devuelven 0 cuando no hay pantalla disponible, así que un programa
 * puede compilarse y probarse sin entorno gráfico. */
#if defined(_WIN32)

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

/* Clases de evento. */
#define NOOKI_EVENTO_NADA 0
#define NOOKI_EVENTO_CERRAR 1
#define NOOKI_EVENTO_MOVIMIENTO 2
#define NOOKI_EVENTO_PULSACION 3
#define NOOKI_EVENTO_LIBERACION 4
#define NOOKI_EVENTO_TECLA 5
#define NOOKI_EVENTO_LETRA 6

typedef struct {
    int clase;
    int x;
    int y;
    int tecla;
} nooki_evento;

#define NOOKI_COLA_EVENTOS 64

typedef struct {
    HWND ventana;
    HDC lienzo;
    int viva;
    int cerrada;
    nooki_evento cola[NOOKI_COLA_EVENTOS];
    int cabeza;
    int cuenta;
    nooki_evento ultimo;
    /* El sistema pide repintar (la ventana quedó al descubierto o la redibujó). */
    int sucio;
} nooki_ventana_estado;

static void nooki_encolar(nooki_ventana_estado* estado, int clase, int x, int y, int tecla) {

    if (estado == NULL || estado->cuenta >= NOOKI_COLA_EVENTOS) {
        return;
    }
    const int posicion = (estado->cabeza + estado->cuenta) % NOOKI_COLA_EVENTOS;
    estado->cola[posicion].clase = clase;
    estado->cola[posicion].x = x;
    estado->cola[posicion].y = y;
    estado->cola[posicion].tecla = tecla;
    ++estado->cuenta;
}

static LRESULT CALLBACK nooki_ventana_proc(HWND ventana, UINT mensaje, WPARAM wparam,
                                           LPARAM lparam) {
    nooki_ventana_estado* estado =
        (nooki_ventana_estado*)GetWindowLongPtrA(ventana, GWLP_USERDATA);
    if (mensaje == WM_CLOSE) {
        if (estado != NULL) {
            estado->cerrada = 1;
        }
        DestroyWindow(ventana);
        return 0;
    }
    switch (mensaje) {
        case WM_PAINT: {
            /* Se valida la región para que no se repita el mensaje y se avisa al
             * programa de que tiene que volver a dibujar. */
            PAINTSTRUCT pintura;
            BeginPaint(ventana, &pintura);
            EndPaint(ventana, &pintura);
            if (estado != NULL) {
                estado->sucio = 1;
            }
            return 0;
        }
        case WM_MOUSEMOVE:
            nooki_encolar(estado, NOOKI_EVENTO_MOVIMIENTO, (int)LOWORD(lparam),
                          (int)HIWORD(lparam), 0);
            return 0;
        case WM_LBUTTONDOWN:
            nooki_encolar(estado, NOOKI_EVENTO_PULSACION, (int)LOWORD(lparam),
                          (int)HIWORD(lparam), 0);
            return 0;
        case WM_LBUTTONUP:
            nooki_encolar(estado, NOOKI_EVENTO_LIBERACION, (int)LOWORD(lparam),
                          (int)HIWORD(lparam), 0);
            return 0;
        case WM_KEYDOWN:
            nooki_encolar(estado, NOOKI_EVENTO_TECLA, 0, 0, (int)wparam);
            return 0;
        case WM_CHAR:
            /* El carácter ya viene traducido por el sistema. */
            nooki_encolar(estado, NOOKI_EVENTO_LETRA, 0, 0, (int)wparam);
            return 0;
        default:
            break;
    }
    if (mensaje == WM_DESTROY) {
        if (estado != NULL) {
            estado->viva = 0;
        }
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(ventana, mensaje, wparam, lparam);
}

long long nooki_ui_ventana_crear(const char* titulo, long long ancho, long long alto) {
)nooki"
           R"nooki(
    static int registrada = 0;
    HINSTANCE instancia = GetModuleHandleA(NULL);
    if (!registrada) {
        WNDCLASSA clase;
        memset(&clase, 0, sizeof(clase));
        clase.lpfnWndProc = nooki_ventana_proc;
        clase.hInstance = instancia;
        clase.hCursor = LoadCursor(NULL, IDC_ARROW);
        clase.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        clase.lpszClassName = "NookiVentana";
        if (RegisterClassA(&clase) == 0) {
            return 0;
        }
        registrada = 1;
    }

    nooki_ventana_estado* estado = (nooki_ventana_estado*)malloc(sizeof(nooki_ventana_estado));
    if (estado == NULL) {
        return 0;
    }
    estado->viva = 1;
    estado->cerrada = 0;
    // La cola de eventos empieza vacía: sin esto, `cuenta` queda con basura.
    estado->cabeza = 0;
    estado->cuenta = 0;
    estado->sucio = 0;
    estado->ultimo.clase = 0;
    estado->ultimo.x = 0;
    estado->ultimo.y = 0;
    estado->ultimo.tecla = 0;
    estado->ventana = CreateWindowExA(0, "NookiVentana", titulo, WS_OVERLAPPEDWINDOW,
                                      CW_USEDEFAULT, CW_USEDEFAULT, (int)ancho, (int)alto,
                                      NULL, NULL, instancia, NULL);
    if (estado->ventana == NULL) {
        free(estado);
        return 0;
    }
    SetWindowLongPtrA(estado->ventana, GWLP_USERDATA, (LONG_PTR)estado);
    ShowWindow(estado->ventana, SW_SHOW);
    UpdateWindow(estado->ventana);
    estado->lienzo = GetDC(estado->ventana);
    return (long long)(intptr_t)estado;
}

int nooki_ui_ventana_viva(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL || !estado->viva) {
        return 0;
    }
    MSG mensaje;
    while (PeekMessageA(&mensaje, NULL, 0, 0, PM_REMOVE)) {
        if (mensaje.message == WM_QUIT) {
            estado->viva = 0;
            return 0;
        }
        TranslateMessage(&mensaje);
        DispatchMessageA(&mensaje);
    }
    return estado->viva;
}

/* 0 = nada, 1 = cerrar, 2 = tecla. */
long long nooki_ui_ventana_evento(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL) {
        return 0;
    }
    if (estado->cerrada) {
        return 1;
    }
    return 0;
}

void nooki_ui_ventana_cerrar(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL) {
        return;
    }
    if (estado->ventana != NULL) {
        DestroyWindow(estado->ventana);
    }
    free(estado);
}

void nooki_ui_ventana_esperar(long long milisegundos) {
    Sleep((DWORD)milisegundos);
}

/* Devuelve 1 si el sistema pide repintar, y limpia la marca. */
long long nooki_ui_ventana_repintar(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL) {
        return 0;
    }
    const int sucio = estado->sucio;
    estado->sucio = 0;
    return sucio;
}

/* --- Dibujo (GDI) --- */
static COLORREF nooki_color_win(long long color) {
    return RGB((BYTE)((color >> 16) & 0xFF), (BYTE)((color >> 8) & 0xFF),
               (BYTE)(color & 0xFF));
}

void nooki_ui_dibujo_limpiar(long long manejador, long long color) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL || estado->lienzo == NULL) {
        return;
    }
    RECT area;
    GetClientRect(estado->ventana, &area);
    HBRUSH pincel = CreateSolidBrush(nooki_color_win(color));
    FillRect(estado->lienzo, &area, pincel);
    DeleteObject(pincel);
}

void nooki_ui_dibujo_rectangulo(long long manejador, long long x, long long y,
                                long long ancho, long long alto, long long color) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL || estado->lienzo == NULL) {
        return;
    }
    RECT area;
    area.left = (LONG)x;
    area.top = (LONG)y;
    area.right = (LONG)(x + ancho);
    area.bottom = (LONG)(y + alto);
    HBRUSH pincel = CreateSolidBrush(nooki_color_win(color));
    FillRect(estado->lienzo, &area, pincel);
    DeleteObject(pincel);
}

void nooki_ui_dibujo_linea(long long manejador, long long x1, long long y1, long long x2,
                           long long y2, long long color) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL || estado->lienzo == NULL) {
        return;
    }
    HPEN lapiz = CreatePen(PS_SOLID, 1, nooki_color_win(color));
    HGDIOBJ anterior = SelectObject(estado->lienzo, lapiz);
    MoveToEx(estado->lienzo, (int)x1, (int)y1, NULL);
    LineTo(estado->lienzo, (int)x2, (int)y2);
    SelectObject(estado->lienzo, anterior);
    DeleteObject(lapiz);
}

void nooki_ui_dibujo_texto(long long manejador, long long x, long long y, const char* contenido,
                           long long color) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL || estado->lienzo == NULL) {
        return;
    }
    SetTextColor(estado->lienzo, nooki_color_win(color));
    SetBkMode(estado->lienzo, TRANSPARENT);
    TextOutA(estado->lienzo, (int)x, (int)y, contenido, (int)strlen(contenido));
}

void nooki_ui_dibujo_presentar(long long manejador) {
    /* En GDI el dibujo llega a la ventana al hacerlo: no hay nada que presentar.
     * Llamar a GdiFlush aquí invalidaba el contexto y hacía caer el programa al
     * seguir con el bucle de mensajes. */
    (void)manejador;
}

/* --- Eventos --- */
/* Devuelve la clase del siguiente evento y lo deja como «último». */
long long nooki_ui_evento_siguiente(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL) {
        return NOOKI_EVENTO_NADA;
    }
    if (estado->cuenta == 0) {
        return NOOKI_EVENTO_NADA;
    }
    estado->ultimo = estado->cola[estado->cabeza];
    estado->cabeza = (estado->cabeza + 1) % NOOKI_COLA_EVENTOS;
    --estado->cuenta;
    return estado->ultimo.clase;
}

long long nooki_ui_evento_x(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    return estado == NULL ? 0 : estado->ultimo.x;
}

long long nooki_ui_evento_y(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    return estado == NULL ? 0 : estado->ultimo.y;
}

long long nooki_ui_evento_tecla(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    return estado == NULL ? 0 : estado->ultimo.tecla;
}

void nooki_ui_dibujo_imagen(long long manejador, long long imagen_manejador, long long x,
                            long long y) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    nooki_imagen* imagen = (nooki_imagen*)(intptr_t)imagen_manejador;
    if (estado == NULL || estado->lienzo == NULL || imagen == NULL) {
)nooki"
           R"nooki(
        return;
    }
    for (int fila = 0; fila < imagen->alto; ++fila) {
        for (int columna = 0; columna < imagen->ancho; ++columna) {
            const unsigned int color = imagen->pixeles[(size_t)fila * imagen->ancho + columna];
            SetPixelV(estado->lienzo, (int)x + columna, (int)y + fila,
                      RGB((BYTE)((color >> 16) & 0xFF), (BYTE)((color >> 8) & 0xFF),
                          (BYTE)(color & 0xFF)));
        }
    }
}

/* Color del píxel como 0xRRGGBB; -1 si no se puede leer. */
long long nooki_ui_dibujo_color_en(long long manejador, long long x, long long y) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL || estado->lienzo == NULL) {
        return -1;
    }
    COLORREF color = GetPixel(estado->lienzo, (int)x, (int)y);
    if (color == CLR_INVALID) {
        return -1;
    }
    return (long long)((GetRValue(color) << 16) | (GetGValue(color) << 8) | GetBValue(color));
}

#elif defined(__APPLE__)

/* macOS todavía no tiene backend. Las funciones existen para que un programa con
 * ventana compile y pueda probarse: `nooki_ui_ventana_crear` devuelve 0, que es
 * lo mismo que en una máquina sin pantalla. */

static long long nooki_ui_ventana_crear(const char* titulo, long long ancho, long long alto) {
    (void)titulo;
    (void)ancho;
    (void)alto;
    return 0;
}

static int nooki_ui_ventana_viva(long long manejador) {
    (void)manejador;
    return 0;
}

static long long nooki_ui_ventana_evento(long long manejador) {
    (void)manejador;
    return 0;
}

static void nooki_ui_ventana_cerrar(long long manejador) {
    (void)manejador;
}

static void nooki_ui_ventana_esperar(long long milisegundos) {
    (void)milisegundos;
}

static long long nooki_ui_ventana_repintar(long long manejador) {
    (void)manejador;
    return 0;
}

static long long nooki_ui_evento_siguiente(long long manejador) {
    (void)manejador;
    return 0;
}

static long long nooki_ui_evento_x(long long manejador) {
    (void)manejador;
    return 0;
}

static long long nooki_ui_evento_y(long long manejador) {
    (void)manejador;
    return 0;
}

static long long nooki_ui_evento_tecla(long long manejador) {
    (void)manejador;
    return 0;
}

static void nooki_ui_dibujo_limpiar(long long manejador, long long color) {
    (void)manejador;
    (void)color;
}

static void nooki_ui_dibujo_rectangulo(long long manejador, long long x, long long y,
                                       long long ancho, long long alto, long long color) {
    (void)manejador;
    (void)x;
    (void)y;
    (void)ancho;
    (void)alto;
    (void)color;
}

static void nooki_ui_dibujo_linea(long long manejador, long long x1, long long y1, long long x2,
                                  long long y2, long long color) {
    (void)manejador;
    (void)x1;
    (void)y1;
    (void)x2;
    (void)y2;
    (void)color;
}

static void nooki_ui_dibujo_texto(long long manejador, long long x, long long y,
                                  const char* contenido, long long color) {
    (void)manejador;
    (void)x;
    (void)y;
    (void)contenido;
    (void)color;
}

static void nooki_ui_dibujo_presentar(long long manejador) {
    (void)manejador;
}

static long long nooki_ui_dibujo_color_en(long long manejador, long long x, long long y) {
    (void)manejador;
    (void)x;
    (void)y;
    return -1;
}

static void nooki_ui_dibujo_imagen(long long manejador, long long imagen, long long x,
                                   long long y) {
    (void)manejador;
    (void)imagen;
    (void)x;
    (void)y;
}

#else

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>

/* Clases de evento (las mismas que en la otra plataforma). */
#define NOOKI_EVENTO_NADA 0
#define NOOKI_EVENTO_CERRAR 1
#define NOOKI_EVENTO_MOVIMIENTO 2
#define NOOKI_EVENTO_PULSACION 3
#define NOOKI_EVENTO_LIBERACION 4
#define NOOKI_EVENTO_TECLA 5
#define NOOKI_EVENTO_LETRA 6
#define NOOKI_COLA_EVENTOS 64

typedef struct {
    int clase;
    int x;
    int y;
    int tecla;
} nooki_evento;

#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    Display* pantalla;
    Window ventana;
    GC lienzo;
    int viva;
    int cerrada;
    nooki_evento cola[NOOKI_COLA_EVENTOS];
    int cabeza;
    int cuenta;
    nooki_evento ultimo;
    /* El sistema pide repintar (la ventana quedó al descubierto o la redibujó). */
    int sucio;
} nooki_ventana_estado;

static void nooki_encolar(nooki_ventana_estado* estado, int clase, int x, int y, int tecla) {

    if (estado == NULL || estado->cuenta >= NOOKI_COLA_EVENTOS) {
        return;
    }
    const int posicion = (estado->cabeza + estado->cuenta) % NOOKI_COLA_EVENTOS;
    estado->cola[posicion].clase = clase;
    estado->cola[posicion].x = x;
    estado->cola[posicion].y = y;
    estado->cola[posicion].tecla = tecla;
    ++estado->cuenta;
}

/* Un error de X no debe terminar el programa: se anota y se sigue. */
static int nooki_x11_error(Display* pantalla, XErrorEvent* evento) {
    (void)pantalla;
    (void)evento;
    return 0;
}

long long nooki_ui_ventana_crear(const char* titulo, long long ancho, long long alto) {
    Display* pantalla = XOpenDisplay(NULL);
    if (pantalla == NULL) {
        return 0;  /* sin entorno gráfico */
    }
    XSetErrorHandler(nooki_x11_error);
    nooki_ventana_estado* estado = (nooki_ventana_estado*)malloc(sizeof(nooki_ventana_estado));
    if (estado == NULL) {
        XCloseDisplay(pantalla);
        return 0;
    }
    estado->pantalla = pantalla;
    estado->viva = 1;
    estado->cerrada = 0;
    estado->cabeza = 0;
    estado->cuenta = 0;
    estado->sucio = 0;
    estado->ultimo.clase = 0;
    estado->ultimo.x = 0;
    estado->ultimo.y = 0;
    estado->ultimo.tecla = 0;
    estado->ventana = XCreateSimpleWindow(pantalla, RootWindow(pantalla, 0), 0, 0,
                                          (unsigned)ancho, (unsigned)alto, 0,
                                          BlackPixel(pantalla, 0), WhitePixel(pantalla, 0));
    XStoreName(pantalla, estado->ventana, titulo);
    XSelectInput(pantalla, estado->ventana,
                 ExposureMask | KeyPressMask | StructureNotifyMask |
                     PointerMotionMask | ButtonPressMask | ButtonReleaseMask);
    estado->lienzo = XCreateGC(pantalla, estado->ventana, 0, NULL);
    XMapWindow(pantalla, estado->ventana);
    XFlush(pantalla);
    return (long long)(intptr_t)estado;
}

int nooki_ui_ventana_viva(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL || !estado->viva) {
        return 0;
    }
    while (XPending(estado->pantalla) > 0) {
        XEvent evento;
        XNextEvent(estado->pantalla, &evento);
        switch (evento.type) {
            case DestroyNotify:
                estado->viva = 0;
                break;
            case ClientMessage:
                estado->cerrada = 1;
                break;
            case Expose:
)nooki"
           R"nooki(
                estado->sucio = 1;
                break;
            case MotionNotify:
                nooki_encolar(estado, NOOKI_EVENTO_MOVIMIENTO, evento.xmotion.x,
                              evento.xmotion.y, 0);
                break;
            case ButtonPress:
                nooki_encolar(estado, NOOKI_EVENTO_PULSACION, evento.xbutton.x,
                              evento.xbutton.y, 0);
                break;
            case ButtonRelease:
                nooki_encolar(estado, NOOKI_EVENTO_LIBERACION, evento.xbutton.x,
                              evento.xbutton.y, 0);
                break;
            case KeyPress: {
                const KeySym simbolo = XLookupKeysym(&evento.xkey, 0);
                char tecleado[8];
                KeySym sin_usar = 0;
                const int cuantos = XLookupString(&evento.xkey, tecleado, sizeof(tecleado),
                                                  &sin_usar, NULL);
                if (cuantos > 0) {
                    /* Se decodifica el primer carácter UTF-8 tecleado. */
                    const unsigned char primero = (unsigned char)tecleado[0];
                    long codigo = primero;
                    if ((primero & 0xE0) == 0xC0 && cuantos >= 2) {
                        codigo = ((long)(primero & 0x1F) << 6) |
                                 ((long)((unsigned char)tecleado[1]) & 0x3F);
                    } else if ((primero & 0xF0) == 0xE0 && cuantos >= 3) {
                        codigo = ((long)(primero & 0x0F) << 12) |
                                 ((long)((unsigned char)tecleado[1] & 0x3F) << 6) |
                                 ((long)((unsigned char)tecleado[2]) & 0x3F);
                    }
                    nooki_encolar(estado, NOOKI_EVENTO_LETRA, 0, 0, (int)codigo);
                } else {
                    nooki_encolar(estado, NOOKI_EVENTO_TECLA, 0, 0, (int)simbolo);
                }
                break;
            }
            default:
                break;
        }
    }
    return estado->viva;
}

long long nooki_ui_ventana_evento(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL) {
        return 0;
    }
    return estado->cerrada ? 1 : 0;
}

void nooki_ui_ventana_cerrar(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL) {
        return;
    }
    if (estado->pantalla != NULL) {
        if (estado->lienzo != NULL) {
            XFreeGC(estado->pantalla, estado->lienzo);
        }
        XDestroyWindow(estado->pantalla, estado->ventana);
        XCloseDisplay(estado->pantalla);
    }
    free(estado);
}

void nooki_ui_ventana_esperar(long long milisegundos) {
    usleep((useconds_t)(milisegundos * 1000));
}

/* --- Eventos (X11) --- */
long long nooki_ui_evento_siguiente(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL || estado->cuenta == 0) {
        return NOOKI_EVENTO_NADA;
    }
    estado->ultimo = estado->cola[estado->cabeza];
    estado->cabeza = (estado->cabeza + 1) % NOOKI_COLA_EVENTOS;
    --estado->cuenta;
    return estado->ultimo.clase;
}

long long nooki_ui_evento_x(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    return estado == NULL ? 0 : estado->ultimo.x;
}

long long nooki_ui_evento_y(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    return estado == NULL ? 0 : estado->ultimo.y;
}

long long nooki_ui_evento_tecla(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    return estado == NULL ? 0 : estado->ultimo.tecla;
}

/* Devuelve 1 si el sistema pide repintar, y limpia la marca. */
long long nooki_ui_ventana_repintar(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL) {
        return 0;
    }
    const int sucio = estado->sucio;
    estado->sucio = 0;
    return sucio;
}

/* --- Dibujo (X11) --- */
static unsigned long nooki_color_x11(long long color) {
    return (unsigned long)(color & 0xFFFFFF);
}

void nooki_ui_dibujo_limpiar(long long manejador, long long color) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL || estado->pantalla == NULL) {
        return;
    }
    XSetForeground(estado->pantalla, estado->lienzo, nooki_color_x11(color));
    XFillRectangle(estado->pantalla, estado->ventana, estado->lienzo, 0, 0, 4096, 4096);
}

void nooki_ui_dibujo_rectangulo(long long manejador, long long x, long long y,
                                long long ancho, long long alto, long long color) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL || estado->pantalla == NULL) {
        return;
    }
    XSetForeground(estado->pantalla, estado->lienzo, nooki_color_x11(color));
    XFillRectangle(estado->pantalla, estado->ventana, estado->lienzo, (int)x, (int)y,
                   (unsigned)ancho, (unsigned)alto);
}

void nooki_ui_dibujo_linea(long long manejador, long long x1, long long y1, long long x2,
                           long long y2, long long color) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL || estado->pantalla == NULL) {
        return;
    }
    XSetForeground(estado->pantalla, estado->lienzo, nooki_color_x11(color));
    XDrawLine(estado->pantalla, estado->ventana, estado->lienzo, (int)x1, (int)y1, (int)x2,
              (int)y2);
}

void nooki_ui_dibujo_texto(long long manejador, long long x, long long y, const char* contenido,
                           long long color) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL || estado->pantalla == NULL) {
        return;
    }
    XSetForeground(estado->pantalla, estado->lienzo, nooki_color_x11(color));
    XDrawString(estado->pantalla, estado->ventana, estado->lienzo, (int)x, (int)y, contenido,
                (int)strlen(contenido));
}

void nooki_ui_dibujo_presentar(long long manejador) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL || estado->pantalla == NULL) {
        return;
    }
    XFlush(estado->pantalla);
}

void nooki_ui_dibujo_imagen(long long manejador, long long imagen_manejador, long long x,
                            long long y) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    nooki_imagen* imagen = (nooki_imagen*)(intptr_t)imagen_manejador;
    if (estado == NULL || estado->pantalla == NULL || imagen == NULL) {
        return;
    }
    for (int fila = 0; fila < imagen->alto; ++fila) {
        for (int columna = 0; columna < imagen->ancho; ++columna) {
            const unsigned int color = imagen->pixeles[(size_t)fila * imagen->ancho + columna];
)nooki"
           R"nooki(
            XSetForeground(estado->pantalla, estado->lienzo, (unsigned long)color);
            XDrawPoint(estado->pantalla, estado->ventana, estado->lienzo,
                       (int)(x + columna), (int)(y + fila));
        }
    }
}

long long nooki_ui_dibujo_color_en(long long manejador, long long x, long long y) {
    nooki_ventana_estado* estado = (nooki_ventana_estado*)(intptr_t)manejador;
    if (estado == NULL || estado->pantalla == NULL) {
        return -1;
    }
    /* La ventana puede tardar en estar visible: se reintenta unas cuantas veces
     * antes de darse por vencido. */
    XImage* imagen = NULL;
    for (int intento = 0; intento < 20 && imagen == NULL; ++intento) {
        XSync(estado->pantalla, 0);
        imagen =
            XGetImage(estado->pantalla, estado->ventana, (int)x, (int)y, 1, 1, AllPlanes, ZPixmap);
        if (imagen == NULL) {
            usleep(20000);
        }
    }
    if (imagen == NULL) {
        return -1;
    }
    unsigned long pixel = XGetPixel(imagen, 0, 0);
    XDestroyImage(imagen);
    return (long long)(pixel & 0xFFFFFF);
}

#endif


)nooki";
}

}  // namespace nooki::ui
