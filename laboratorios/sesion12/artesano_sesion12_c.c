/* Referencia asistida por IA. */
#include "api_sesion12.h"
#include <limits.h>
#include <string.h>

int ancho_de_tipo(const char *tipo) {
    if (tipo == NULL) {
        return -1;
    }

    if (strcmp(tipo, "char") == 0) {
        return 1;
    }
    if (strcmp(tipo, "short") == 0) {
        return 2;
    }
    if (strcmp(tipo, "int") == 0) {
        return 4;
    }
    if (strcmp(tipo, "float") == 0) {
        return 4;
    }
    if (strcmp(tipo, "double") == 0) {
        return 8;
    }
    if (strcmp(tipo, "puntero") == 0) {
        return 8;
    }

    return -1;
}

int asignar_offset(Simbolo *simbolo, int cursor) {
    if (simbolo == NULL || cursor < 0) {
        return -1;
    }

    int ancho = ancho_de_tipo(simbolo->tipo);

    if (ancho < 0) {
        return -1;
    }

    int offset = cursor;

    while (offset % ancho != 0) {
        if (offset == INT_MAX) {
            return -1;
        }

        ++offset;
    }

    if (offset > INT_MAX - ancho) {
        return -1;
    }

    simbolo->offset = offset;

    return offset + ancho;
}
