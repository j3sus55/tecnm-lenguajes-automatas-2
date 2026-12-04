/* Referencia asistida por IA. */
#include "api_sesion17.h"
#include <string.h>

static int rango_tipo(const char *tipo) {
    if (strcmp(tipo, "void") == 0) return 0;
    if (strcmp(tipo, "char") == 0) return 1;
    if (strcmp(tipo, "short") == 0) return 2;
    if (strcmp(tipo, "int") == 0) return 3;
    if (strcmp(tipo, "float") == 0) return 4;
    if (strcmp(tipo, "double") == 0) return 5;

    return -1;
}

int diagnosticar_retorno(const char *tipo_funcion,
                        const char *tipo_expresion,
                        int rutas_totales, int rutas_con_return) {
    if (tipo_funcion == NULL || tipo_expresion == NULL ||
        rutas_totales <= 0 || rutas_con_return < 0 ||
        rutas_con_return > rutas_totales) {
        return -1;
    }

    int destino = rango_tipo(tipo_funcion);
    int origen = rango_tipo(tipo_expresion);

    if (destino < 0 || origen < 0) {
        return -1;
    }

    if (destino == 0) {
        if (origen == 0) return 0;
        return 1;
    }

    if (origen == 0 || origen > destino) {
        return 1;
    }

    if (rutas_con_return < rutas_totales) {
        return 2;
    }

    return 0;
}
