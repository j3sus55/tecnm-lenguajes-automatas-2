#include "api_sesion13.h"
#include <string.h>

static int indice_local(const Ambito *ambito, const char *nombre) {
    for (int i = ambito->total; i > 0; --i) {
        if (strcmp(ambito->nombres[i - 1], nombre) == 0) {
            return i - 1;
        }
    }

    return -1;
}

int declarar(Ambito *ambito, const char *nombre) {
    if (ambito == NULL || nombre == NULL || nombre[0] == '\0') {
        return -1;
    }

    if (ambito->total < 0 || ambito->total > AMBITO_MAX) {
        return -1;
    }

    if (indice_local(ambito, nombre) >= 0) {
        return 0;
    }

    if (ambito->total == AMBITO_MAX) {
        return -1;
    }

    ambito->nombres[ambito->total] = nombre;
    ++ambito->total;

    return 1;
}

const char *buscar(const Ambito *ambito, const char *nombre) {
    if (ambito == NULL || nombre == NULL || nombre[0] == '\0') {
        return NULL;
    }

    if (ambito->total < 0 || ambito->total > AMBITO_MAX) {
        return NULL;
    }

    if (indice_local(ambito, nombre) >= 0) {
        return ambito->nombre;
    }

    return buscar(ambito->padre, nombre);
}
