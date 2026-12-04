/* Referencia asistida por IA. */
#include "api_sesion16.h"
#include <string.h>

int verificar_llamada(const Funcion *catalogo, int total, const char *nombre, int nargs) {
    if (catalogo == NULL || nombre == NULL || nargs < 0) return -1;
    for (int i = 0; i < total; ++i) {
        if (catalogo[i].nombre != NULL && strcmp(catalogo[i].nombre, nombre) == 0) {
            return catalogo[i].aridad == nargs;
        }
    }
    return -1;
}
