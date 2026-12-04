/* Referencia asistida por IA. */
#include "api_sesion24.h"
#include <stdio.h>
#include <string.h>

int emitir_condicion(char lineas[][64], int max, const char *a,
                     const char *b, char op, const char *etiqueta) {
    if (lineas == NULL || a == NULL || etiqueta == NULL) {
        return -1;
    }

    int cantidad = 1;

    if (b != NULL) {
        cantidad = 2;
    }

    if (max < cantidad) {
        return -1;
    }

    const char *salto;

    if (op == '&') {
        salto = "IFFALSE";
    } else if (op == '|') {
        salto = "IFTRUE";
    } else {
        return -1;
    }

    char borrador[2][64];

    int n = snprintf(borrador[0], 64, "%s %s GOTO %s",
                     salto, a, etiqueta);

    if (n < 0 || n >= 64) {
        return -1;
    }

    if (b != NULL) {
        n = snprintf(borrador[1], 64, "%s %s GOTO %s",
                     salto, b, etiqueta);

        if (n < 0 || n >= 64) {
            return -1;
        }
    }

    for (int i = 0; i < cantidad; ++i) {
        memcpy(lineas[i], borrador[i], strlen(borrador[i]) + 1);
    }

    return cantidad;
}
