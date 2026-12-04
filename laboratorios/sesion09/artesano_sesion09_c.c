/* Referencia asistida por IA. */
#include "api_sesion09.h"
#include <stdio.h>

void reportar(const char *archivo, int linea, int columna,
              const char *mensaje, char *salida, int cap) {
    if (salida == NULL || cap <= 0) {
        return;
    }

    snprintf(salida, (size_t)cap, "%s:%d:%d: error: %s",
             archivo, linea, columna, mensaje);
}
