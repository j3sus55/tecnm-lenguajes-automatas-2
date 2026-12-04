#include "api_sesion12.h"
#include <limits.h>
#include <string.h>

int ancho_de_tipo(const char *tipo) {
    static const struct {
        const char *nombre;
        int ancho;
    } tipos[] = {
        {"char", 1},
        {"short", 2},
        {"int", 4},
        {"float", 4},
        {"double", 8},
        {"puntero", 8}
    };

    if (tipo == NULL) {
        return -1;
    }

    for (unsigned int i = 0; i < sizeof tipos / sizeof tipos[0]; ++i) {
        if (strcmp(tipo, tipos[i].nombre) == 0) {
            return tipos[i].ancho;
        }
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

    int relleno = (ancho - cursor % ancho) % ancho;

    if (cursor > INT_MAX - relleno) {
        return -1;
    }

    int offset = cursor + relleno;

    if (offset > INT_MAX - ancho) {
        return -1;
    }

    simbolo->offset = offset;

    return offset + ancho;
}
