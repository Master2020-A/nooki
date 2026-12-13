/* Multiplicación de matrices: el equivalente en C del benchmark `matmul.oki`. */
#include <stdio.h>

#define N 160
#define TAM (N * N)

static double a[TAM];
static double b[TAM];
static double c[TAM];

int main(void) {
    long long i = 0;
    while (i < TAM) {
        a[i] = (double)(i % 7);
        b[i] = (double)(i % 5);
        c[i] = 0.0;
        i = i + 1;
    }

    long long f = 0;
    while (f < N) {
        long long j = 0;
        while (j < N) {
            double suma = 0.0;
            long long k = 0;
            while (k < N) {
                suma = suma + a[f * N + k] * b[k * N + j];
                k = k + 1;
            }
            c[f * N + j] = suma;
            j = j + 1;
        }
        f = f + 1;
    }

    double total = 0.0;
    long long t = 0;
    while (t < TAM) {
        total = total + c[t];
        t = t + 1;
    }
    printf("%lld\n", (long long)total);
    return 0;
}
