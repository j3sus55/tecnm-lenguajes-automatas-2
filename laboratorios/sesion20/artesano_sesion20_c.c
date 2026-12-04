/* Referencia asistida por IA. */
#include "api_sesion20.h"
#include <string.h>

int profundidad_de(const Ambito *actual, const char *nombre) {
    if (actual == NULL || nombre == NULL) {
        return -2;
    }

    int nivel = 0;

    for (const Ambito *p = actual; p != NULL; p = p->padre) {
        for (int i = 0; i < p->total; ++i) {
            if (strcmp(p->simbolos[i], nombre) == 0) {
                return nivel;
            }
        }

        ++nivel;
    }

    return -1;
}

static int visto_antes(const Ambito *inicio, const Ambito *limite,
                       int posicion) {
    const char *nombre = limite->simbolos[posicion];

    for (const Ambito *p = inicio; p != NULL; p = p->padre) {
        int fin = p->total;

        if (p == limite) {
            fin = posicion;
        }

        for (int i = 0; i < fin; ++i) {
            if (strcmp(p->simbolos[i], nombre) == 0) {
                return 1;
            }
        }

        if (p == limite) {
            break;
        }
    }

    return 0;
}

int contar_visibles(const Ambito *actual) {
    if (actual == NULL) {
        return -2;
    }

    int visibles = 0;

    for (const Ambito *p = actual; p != NULL; p = p->padre) {
        for (int i = 0; i < p->total; ++i) {
            if (!visto_antes(actual, p, i)) {
                ++visibles;
            }
        }
    }

    return visibles;
}
