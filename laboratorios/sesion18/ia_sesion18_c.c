#include "api_sesion18.h"
#include <limits.h>
#include <string.h>

static long ancho_tipo(const char *tipo) {
    if (strcmp(tipo, "char") == 0) return 1;
    if (strcmp(tipo, "short") == 0) return 2;
    if (strcmp(tipo, "int") == 0 || strcmp(tipo, "float") == 0) return 4;
    if (strcmp(tipo, "double") == 0 || strcmp(tipo, "puntero") == 0) return 8;
    return -1;
}

long bytes_arreglo(const char *tipo, int elementos) {
    if (tipo == NULL || elementos < 0) return -1;
    long ancho = ancho_tipo(tipo);
    if (ancho < 0 || (elementos != 0 && ancho > LONG_MAX / elementos)) return -1;
    return elementos * ancho;
}

int indice_en_rango(int indice, int elementos) {
    return elementos > 0 && indice >= 0 && indice <= elementos - 1;
}
