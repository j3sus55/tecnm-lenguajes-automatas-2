#include "api_sesion16.h"
#include <stddef.h>

static int coincide(const char *a, const char *b) {
    if (a == NULL) return 0;
    while (*a != '\0' && *a == *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

int verificar_llamada(const Funcion *catalogo, int total, const char *nombre, int nargs) {
    if (catalogo == NULL || nombre == NULL || nargs < 0) return -1;
    for (int i = 0; i < total; ++i) {
        if (coincide(catalogo[i].nombre, nombre)) return nargs == catalogo[i].aridad;
    }
    return -1;
}
