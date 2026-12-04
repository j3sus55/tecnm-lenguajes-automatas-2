/* Referencia asistida por IA. */
#include "api_sesion23.h"
#include <limits.h>
#include <stdio.h>

void nueva_etiqueta(char *dst, int cap, int *contador) {
    if (dst == NULL || cap <= 0) return;

    dst[0] = '\0';

    if (contador == NULL || *contador < 0 || *contador == INT_MAX) {
        return;
    }

    snprintf(dst, (size_t)cap, "L%d", *contador);

    ++*contador;
}

void emitir_flujo(char *dst, int cap, const char *etiqueta, int es_salto) {
    if (dst == NULL || cap <= 0) return;

    dst[0] = '\0';

    if (etiqueta == NULL) return;

    if (es_salto != 0) {
        snprintf(dst, (size_t)cap, "GOTO %s", etiqueta);
    } else {
        snprintf(dst, (size_t)cap, "%s:", etiqueta);
    }
}
