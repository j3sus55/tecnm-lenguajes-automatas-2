#include "api_sesion09.h"
#include <limits.h>
#include <stdio.h>

static void agregar(char **cursor, size_t *restantes, const char *texto) {
    while (*restantes > 0 && *texto != '\0') {
        **cursor = *texto;
        ++*cursor;
        ++texto;
        --*restantes;
    }
}

void reportar(const char *archivo, int linea, int columna,
              const char *mensaje, char *salida, int cap) {
    if (salida == NULL || cap <= 0) {
        return;
    }

    char ubicacion[2 * sizeof(int) * CHAR_BIT + 4];
    int escritos = snprintf(ubicacion, sizeof ubicacion, ":%d:%d:",
                            linea, columna);
    if (escritos < 0) {
        salida[0] = '\0';
        return;
    }

    char *cursor = salida;
    size_t restantes = (size_t)cap - 1;
    agregar(&cursor, &restantes, archivo);
    agregar(&cursor, &restantes, ubicacion);
    agregar(&cursor, &restantes, " error: ");
    agregar(&cursor, &restantes, mensaje);
    *cursor = '\0';
}
