/* Referencia asistida por IA. */
#include "api_sesion27.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

static int confirmar(char lineas[][64], char borrador[][64],
                     const int largos[], int cantidad, int *temporales) {
    for (int k = 0; k < cantidad; ++k) {
        if (largos[k] < 0 || largos[k] >= 64) return 0;
    }

    for (int k = 0; k < cantidad; ++k) {
        memcpy(lineas[k], borrador[k], (size_t)largos[k] + 1);
    }

    *temporales += cantidad;

    return cantidad;
}

int emitir_acceso(char lineas[][64], int max, const char *base,
                  const char *indice, int ancho, int *temporales) {
    if (lineas == NULL || base == NULL || indice == NULL ||
        temporales == NULL || max < 2 || ancho <= 0) {
        return 0;
    }

    int t = *temporales;

    if (t < 0 || t > INT_MAX - 2) return 0;

    char borrador[2][64];
    int largos[2];

    largos[0] = snprintf(borrador[0], 64,
                         "_t%d = %s * %d", t, indice, ancho);

    largos[1] = snprintf(borrador[1], 64,
                         "_t%d = %s[_t%d]", t + 1, base, t);

    return confirmar(lineas, borrador, largos, 2, temporales);
}

int emitir_acceso_2d(char lineas[][64], int max, const char *base,
                     const char *i, const char *j, int filas,
                     int ancho, int *temporales) {
    if (lineas == NULL || base == NULL || i == NULL || j == NULL ||
        temporales == NULL || max < 4 || filas <= 0 || ancho <= 0) {
        return 0;
    }

    int t = *temporales;

    if (t < 0 || t > INT_MAX - 4) return 0;

    char borrador[4][64];
    int largos[4];

    largos[0] = snprintf(borrador[0], 64,
                         "_t%d = %s * %d", t, i, filas);

    largos[1] = snprintf(borrador[1], 64,
                         "_t%d = _t%d + %s", t + 1, t, j);

    largos[2] = snprintf(borrador[2], 64,
                         "_t%d = _t%d * %d", t + 2, t + 1, ancho);

    largos[3] = snprintf(borrador[3], 64,
                         "_t%d = %s[_t%d]", t + 3, base, t + 2);

    return confirmar(lineas, borrador, largos, 4, temporales);
}
