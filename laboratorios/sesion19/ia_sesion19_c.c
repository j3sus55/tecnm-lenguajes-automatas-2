#include "api_sesion19.h"
#include <limits.h>
#include <string.h>

static int ancho_tipo(const char *tipo) {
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

    if (tipo == NULL) return -1;

    for (unsigned int i = 0; i < sizeof tipos / sizeof tipos[0]; ++i) {
        if (strcmp(tipo, tipos[i].nombre) == 0) {
            return tipos[i].ancho;
        }
    }

    return -1;
}

static int calcular(const Campo *campos, int total, const char *nombre) {
    if (campos == NULL || total < 0) return -1;

    int cursor = 0;
    int mayor = 1;
    int encontrado = -1;

    for (int i = 0; i < total; ++i) {
        int ancho = ancho_tipo(campos[i].tipo);

        if (ancho < 0 || campos[i].nombre == NULL) return -1;

        int relleno = (ancho - cursor % ancho) % ancho;

        if (cursor > INT_MAX - relleno) return -1;

        cursor += relleno;

        if (nombre != NULL && encontrado < 0 &&
            strcmp(campos[i].nombre, nombre) == 0) {
            encontrado = cursor;
        }

        if (cursor > INT_MAX - ancho) return -1;

        cursor += ancho;

        if (ancho > mayor) mayor = ancho;
    }

    int final = (mayor - cursor % mayor) % mayor;

    if (cursor > INT_MAX - final) return -1;

    if (nombre != NULL) return encontrado;

    return cursor + final;
}

int offset_campo(const Campo *campos, int total, const char *nombre) {
    if (nombre == NULL) return -1;

    return calcular(campos, total, nombre);
}

int tamano_struct(const Campo *campos, int total) {
    return calcular(campos, total, NULL);
}
