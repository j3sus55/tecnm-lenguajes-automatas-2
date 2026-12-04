/* Referencia asistida por IA. */
#include "api_sesion25.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

static void emitir(char lineas[][64], int max, int *n, const char *inicio,
                   const char *cond, const char *post, int *etiquetas) {
    int total = 4 + (inicio != NULL) + (post != NULL);
    if (!lineas || !n || !etiquetas || !cond || *n < 0 || max < *n ||
        total > max - *n || *etiquetas < 0 || *etiquetas > INT_MAX - 2) return;
    int entrada = *etiquetas;
    int salida = entrada + 1;
    char filas[6][64] = {{0}};
    int largos[6];
    int i = 0;
    if (inicio) largos[i] = snprintf(filas[i], 64, "%s", inicio), ++i;
    largos[i] = snprintf(filas[i], 64, "L%d:", entrada); ++i;
    largos[i] = snprintf(filas[i], 64, "IFFALSE %s GOTO L%d", cond, salida); ++i;
    if (post) largos[i] = snprintf(filas[i], 64, "%s", post), ++i;
    largos[i] = snprintf(filas[i], 64, "GOTO L%d", entrada); ++i;
    largos[i] = snprintf(filas[i], 64, "L%d:", salida);
    for (i = 0; i < total; ++i) {
        if (largos[i] < 0 || largos[i] >= 64) return;
    }
    memcpy(lineas + *n, filas, (size_t)total * sizeof filas[0]);
    *n += total;
    *etiquetas += 2;
}

void emitir_while(char lineas[][64], int max, int *n, const char *cond, int *etiquetas) {
    emitir(lineas, max, n, NULL, cond, NULL, etiquetas);
}

void emitir_for(char lineas[][64], int max, int *n, const char *inicio,
                const char *cond, const char *post, int *etiquetas) {
    emitir(lineas, max, n, inicio, cond, post, etiquetas);
}
