/* Referencia asistida por IA. */
#include "api_sesion14.h"
#include <string.h>

int declarar(Tabla *tabla, const char *nombre) {
    if (tabla == NULL || nombre == NULL || nombre[0] == '\0') {
        return -1;
    }

    if (tabla->total < 0 || tabla->total > TABLA_MAX) {
        return -1;
    }

    for (int i = 0; i < tabla->total; ++i) {
        if (strcmp(tabla->nombres[i], nombre) == 0) {
            return 0;
        }
    }

    if (tabla->total == TABLA_MAX) {
        return -1;
    }

    tabla->nombres[tabla->total] = nombre;
    ++tabla->total;

    return 1;
}

int usar(const Tabla *tabla, const char *nombre) {
    if (tabla == NULL || nombre == NULL || nombre[0] == '\0') {
        return 0;
    }

    if (tabla->total < 0 || tabla->total > TABLA_MAX) {
        return 0;
    }

    for (int i = 0; i < tabla->total; ++i) {
        if (strcmp(tabla->nombres[i], nombre) == 0) {
            return 1;
        }
    }

    return 0;
}
