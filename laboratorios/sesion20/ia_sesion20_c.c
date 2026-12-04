#include "api_sesion20.h"
#include <string.h>

int profundidad_de(const Ambito *actual, const char *nombre) {
    if (actual == NULL || nombre == NULL) {
        return -2;
    }

    for (int i = 0; i < actual->total; ++i) {
        if (strcmp(actual->simbolos[i], nombre) == 0) {
            return 0;
        }
    }

    if (actual->padre == NULL) {
        return -1;
    }

    int nivel = profundidad_de(actual->padre, nombre);

    if (nivel < 0) {
        return nivel;
    }

    return nivel + 1;
}

int contar_visibles(const Ambito *actual) {
    if (actual == NULL) {
        return -2;
    }

    int visibles = 0;

    if (actual->padre != NULL) {
        visibles = contar_visibles(actual->padre);
    }

    for (int i = 0; i < actual->total; ++i) {
        int repetido = 0;

        for (int j = 0; j < i; ++j) {
            if (strcmp(actual->simbolos[j], actual->simbolos[i]) == 0) {
                repetido = 1;
                break;
            }
        }

        if (!repetido &&
            (actual->padre == NULL ||
             profundidad_de(actual->padre, actual->simbolos[i]) == -1)) {
            ++visibles;
        }
    }

    return visibles;
}
