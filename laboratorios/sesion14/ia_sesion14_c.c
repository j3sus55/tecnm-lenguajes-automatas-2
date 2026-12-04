#include "api_sesion14.h"
#include <string.h>

int usar(const Tabla *tabla, const char *nombre) {
    if (tabla == NULL || nombre == NULL || nombre[0] == '\0') {
        return 0;
    }

    if (tabla->total < 0 || tabla->total > TABLA_MAX) {
        return 0;
    }

    int pendientes = tabla->total;

    while (pendientes > 0) {
        --pendientes;

        if (strcmp(tabla->nombres[pendientes], nombre) == 0) {
            return 1;
        }
    }

    return 0;
}

int declarar(Tabla *tabla, const char *nombre) {
    if (tabla == NULL || nombre == NULL || nombre[0] == '\0') {
        return -1;
    }

    if (tabla->total < 0 || tabla->total > TABLA_MAX) {
        return -1;
    }

    if (usar(tabla, nombre)) {
        return 0;
    }

    if (tabla->total == TABLA_MAX) {
        return -1;
    }

    tabla->nombres[tabla->total] = nombre;
    ++tabla->total;

    return 1;
}
