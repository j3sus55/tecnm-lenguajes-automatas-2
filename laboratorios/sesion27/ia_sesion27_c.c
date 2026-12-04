#include "api_sesion27.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

int emitir_acceso(char lineas[][64], int max, const char *base,
                  const char *indice, int ancho, int *temporales) {
    if (lineas == NULL || base == NULL || indice == NULL ||
        temporales == NULL || max < 2 || ancho <= 0) {
        return 0;
    }

    int t = *temporales;

    if (t < 0 || t > INT_MAX - 2) return 0;

    int a = snprintf(NULL, 0,
                     "_t%d = %s * %d", t, indice, ancho);

    int b = snprintf(NULL, 0,
                     "_t%d = %s[_t%d]", t + 1, base, t);

    if (a < 0 || a >= 64 || b < 0 || b >= 64) return 0;

    snprintf(lineas[0], 64,
             "_t%d = %s * %d", t, indice, ancho);

    snprintf(lineas[1], 64,
             "_t%d = %s[_t%d]", t + 1, base, t);

    *temporales += 2;

    return 2;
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

    int a = snprintf(borrador[0], 64,
                     "_t%d = %s * %d", t, i, filas);

    int b = snprintf(borrador[1], 64,
                     "_t%d = _t%d + %s", t + 1, t, j);

    if (a < 0 || a >= 64 || b < 0 || b >= 64) return 0;

    char indice_lineal[32];

    snprintf(indice_lineal, sizeof indice_lineal, "_t%d", t + 1);

    int siguiente = t + 2;

    if (emitir_acceso(borrador + 2, 2, base, indice_lineal,
                      ancho, &siguiente) != 2) {
        return 0;
    }

    for (int k = 0; k < 4; ++k) {
        memcpy(lineas[k], borrador[k], strlen(borrador[k]) + 1);
    }

    *temporales = siguiente;

    return 4;
}
