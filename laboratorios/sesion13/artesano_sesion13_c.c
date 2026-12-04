/* Referencia asistida por IA. */
#include "api_sesion13.h"
#include <string.h>

int declarar(Ambito *ambito, const char *nombre) {
    if (ambito == NULL || nombre == NULL || nombre[0] == '\0') {
        return -1;
    }

    if (ambito->total < 0 || ambito->total > AMBITO_MAX) {
        return -1;
    }

    for (int i = 0; i < ambito->total; ++i) {
        if (strcmp(ambito->nombres[i], nombre) == 0) {
            return 0;
        }
    }

    if (ambito->total == AMBITO_MAX) {
        return -1;
    }

    ambito->nombres[ambito->total] = nombre;
    ++ambito->total;

    return 1;
}

const char *buscar(const Ambito *ambito, const char *nombre) {
    if (nombre == NULL || nombre[0] == '\0') {
        return NULL;
    }

    while (ambito != NULL) {
        if (ambito->total < 0 || ambito->total > AMBITO_MAX) {
            return NULL;
        }

        for (int i = 0; i < ambito->total; ++i) {
            if (strcmp(ambito->nombres[i], nombre) == 0) {
                return ambito->nombre;
            }
        }

        ambito = ambito->padre;
    }

    return NULL;
}
