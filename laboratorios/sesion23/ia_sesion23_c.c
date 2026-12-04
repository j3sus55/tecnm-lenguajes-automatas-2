#include "api_sesion23.h"
#include <limits.h>
#include <stddef.h>

static void agregar(char *dst, int cap, int *usados, const char *texto) {
    while (*texto != '\0' && *usados < cap - 1) {
        dst[*usados] = *texto;
        ++*usados;
        ++texto;
    }

    dst[*usados] = '\0';
}

void nueva_etiqueta(char *dst, int cap, int *contador) {
    if (dst == NULL || cap <= 0) return;

    dst[0] = '\0';

    if (contador == NULL || *contador < 0 || *contador == INT_MAX) {
        return;
    }

    char digitos[sizeof(int) * CHAR_BIT + 1];
    unsigned int valor = (unsigned int)*contador;
    int cantidad = 0;

    do {
        digitos[cantidad++] = (char)('0' + valor % 10);
        valor /= 10;
    } while (valor != 0);

    int usados = 0;

    agregar(dst, cap, &usados, "L");

    while (cantidad > 0) {
        char caracter[2] = {digitos[--cantidad], '\0'};
        agregar(dst, cap, &usados, caracter);
    }

    ++*contador;
}

void emitir_flujo(char *dst, int cap, const char *etiqueta, int es_salto) {
    if (dst == NULL || cap <= 0) return;

    dst[0] = '\0';

    if (etiqueta == NULL) return;

    int usados = 0;

    if (es_salto != 0) {
        agregar(dst, cap, &usados, "GOTO ");
    }

    agregar(dst, cap, &usados, etiqueta);

    if (es_salto == 0) {
        agregar(dst, cap, &usados, ":");
    }
}
