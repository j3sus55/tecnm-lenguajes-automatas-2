/* Referencia asistida por IA. */
#include "api_sesion19.h"
#include <limits.h>
#include <string.h>

static int ancho_tipo(const char *tipo) {
    if (tipo == NULL) return -1;
    if (strcmp(tipo, "char") == 0) return 1;
    if (strcmp(tipo, "short") == 0) return 2;

    if (strcmp(tipo, "int") == 0 || strcmp(tipo, "float") == 0) {
        return 4;
    }

    if (strcmp(tipo, "double") == 0 || strcmp(tipo, "puntero") == 0) {
        return 8;
    }

    return -1;
}

static int alinear(int cursor, int ancho) {
    while (cursor % ancho != 0) {
        if (cursor == INT_MAX) return -1;
        ++cursor;
    }

    return cursor;
}

int tamano_struct(const Campo *campos, int total) {
    if (campos == NULL || total < 0) return -1;

    int cursor = 0;
    int mayor = 1;

    for (int i = 0; i < total; ++i) {
        int ancho = ancho_tipo(campos[i].tipo);

        if (ancho < 0 || campos[i].nombre == NULL) return -1;

        cursor = alinear(cursor, ancho);

        if (cursor < 0 || cursor > INT_MAX - ancho) return -1;

        cursor += ancho;

        if (ancho > mayor) mayor = ancho;
    }

    return alinear(cursor, mayor);
}

int offset_campo(const Campo *campos, int total, const char *nombre) {
    if (nombre == NULL || tamano_struct(campos, total) < 0) {
        return -1;
    }

    int cursor = 0;

    for (int i = 0; i < total; ++i) {
        int ancho = ancho_tipo(campos[i].tipo);
        cursor = alinear(cursor, ancho);

        if (strcmp(campos[i].nombre, nombre) == 0) {
            return cursor;
        }

        cursor += ancho;
    }

    return -1;
}
