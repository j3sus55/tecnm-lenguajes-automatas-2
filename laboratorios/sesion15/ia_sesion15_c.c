#include "api_sesion15.h"
#include <stdlib.h>

Ambito *push_ambito(Ambito *actual, const char *nombre) {
    if (actual == NULL || nombre == NULL) {
        return NULL;
    }

    Ambito *nuevo = calloc(1, sizeof *nuevo);

    if (nuevo != NULL) {
        *nuevo = (Ambito){nombre, actual};
    }

    return nuevo;
}

Ambito *pop_ambito(Ambito *actual) {
    Ambito *padre = NULL;

    if (actual != NULL) {
        padre = actual->padre;

        if (padre != NULL) {
            free(actual);
        }
    }

    return padre;
}
