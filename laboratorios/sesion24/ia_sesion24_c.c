#include "api_sesion24.h"
#include <stdio.h>

int emitir_condicion(char lineas[][64], int max, const char *a,
                     const char *b, char op, const char *etiqueta) {
    static const struct {
        char operador;
        const char *salto;
    } reglas[] = {
        {'&', "IFFALSE"},
        {'|', "IFTRUE"}
    };

    if (lineas == NULL || a == NULL || etiqueta == NULL) {
        return -1;
    }

    const char *salto = NULL;

    for (unsigned int i = 0; i < sizeof reglas / sizeof reglas[0]; ++i) {
        if (op == reglas[i].operador) {
            salto = reglas[i].salto;
        }
    }

    if (salto == NULL) {
        return -1;
    }

    int cantidad = 1;

    if (b != NULL) {
        cantidad = 2;
    }

    if (max < cantidad) {
        return -1;
    }

    const char *operandos[] = {a, b};

    for (int i = 0; i < cantidad; ++i) {
        int n = snprintf(NULL, 0, "%s %s GOTO %s",
                         salto, operandos[i], etiqueta);

        if (n < 0 || n >= 64) {
            return -1;
        }
    }

    for (int i = 0; i < cantidad; ++i) {
        snprintf(lineas[i], 64, "%s %s GOTO %s",
                 salto, operandos[i], etiqueta);
    }

    return cantidad;
}
