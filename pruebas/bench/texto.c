/* Concatenación en un bucle: el equivalente en C del benchmark `texto.oki`. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    char* acumulado = strdup("");
    long long i = 0;
    while (i < 60000) {
        char digito[2];
        digito[0] = (char)('0' + (i % 10));
        digito[1] = '\0';

        size_t viejo = strlen(acumulado);
        char* nuevo = malloc(viejo + 2);
        memcpy(nuevo, acumulado, viejo);
        nuevo[viejo] = digito[0];
        nuevo[viejo + 1] = '\0';
        free(acumulado);
        acumulado = nuevo;

        if (strlen(acumulado) > 4096) {
            acumulado[16] = '\0';
        }
        i = i + 1;
    }
    printf("%lld\n", (long long)strlen(acumulado));
    free(acumulado);
    return 0;
}
