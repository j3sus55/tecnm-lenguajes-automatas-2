#include "api_sesion17.h"
#include <string.h>

static int indice_tipo(const char *tipo) {
    static const char *const nombres[] = {
        "void", "char", "short", "int", "float", "double"
    };

    for (int i = 0; i < 6; ++i) {
        if (strcmp(tipo, nombres[i]) == 0) {
            return i;
        }
    }

    return -1;
}

int diagnosticar_retorno(const char *tipo_funcion,
                        const char *tipo_expresion,
                        int rutas_totales, int rutas_con_return) {
    static const unsigned char compatibles[6][6] = {
        {1, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 0},
        {0, 1, 1, 0, 0, 0},
        {0, 1, 1, 1, 0, 0},
        {0, 1, 1, 1, 1, 0},
        {0, 1, 1, 1, 1, 1}
    };

    if (tipo_funcion == NULL || tipo_expresion == NULL ||
        rutas_totales <= 0 || rutas_con_return < 0 ||
        rutas_con_return > rutas_totales) {
        return -1;
    }

    int destino = indice_tipo(tipo_funcion);
    int origen = indice_tipo(tipo_expresion);

    if (destino < 0 || origen < 0) {
        return -1;
    }

    if (!compatibles[destino][origen]) {
        return 1;
    }

    if (destino != 0 && rutas_con_return < rutas_totales) {
        return 2;
    }

    return 0;
}
