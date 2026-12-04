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
    int salto = snprintf(NULL, 0, "IFFALSE %s GOTO L%d", cond, salida);
    if (salto < 0 || salto >= 64 || (inicio && strlen(inicio) >= 64) ||
        (post && strlen(post) >= 64)) return;

    int i = *n;
    if (inicio) { strcpy(lineas[i++], inicio); }
    snprintf(lineas[i++], 64, "L%d:", entrada);
    snprintf(lineas[i++], 64, "IFFALSE %s GOTO L%d", cond, salida);
    if (post) { strcpy(lineas[i++], post); }
    snprintf(lineas[i++], 64, "GOTO L%d", entrada);
    snprintf(lineas[i++], 64, "L%d:", salida);
    *n = i;
    *etiquetas += 2;
}

void emitir_while(char lineas[][64], int max, int *n, const char *cond, int *etiquetas) {
    emitir(lineas, max, n, NULL, cond, NULL, etiquetas);
}

void emitir_for(char lineas[][64], int max, int *n, const char *inicio,
                const char *cond, const char *post, int *etiquetas) {
    emitir(lineas, max, n, inicio, cond, post, etiquetas);
}
