/* Referencia asistida por IA. */
#include "api_sesion21.h"
#include <limits.h>
#include <stdio.h>

void nuevo_temporal(char *dst, int cap, int *contador) {
    if (dst == NULL || cap <= 0) return;

    dst[0] = '\0';

    if (contador == NULL || *contador < 0 || *contador == INT_MAX) {
        return;
    }

    snprintf(dst, (size_t)cap, "_t%d", *contador);

    ++*contador;
}

void emitir_cuadruplo(char *dst, int cap, const char *op,
                     const char *a1, const char *a2, const char *res) {
    if (dst == NULL || cap <= 0) return;

    if (op == NULL) op = "_";
    if (a1 == NULL) a1 = "_";
    if (a2 == NULL) a2 = "_";
    if (res == NULL) res = "_";

    snprintf(dst, (size_t)cap, "(%s, %s, %s, %s)", op, a1, a2, res);
}
