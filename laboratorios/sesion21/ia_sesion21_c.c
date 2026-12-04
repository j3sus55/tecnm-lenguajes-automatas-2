#include "api_sesion21.h"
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

void nuevo_temporal(char *dst, int cap, int *contador) {
    if (dst == NULL || cap <= 0) return;

    dst[0] = '\0';

    if (contador == NULL || *contador < 0 || *contador == INT_MAX) {
        return;
    }

    char digitos[sizeof(int) * CHAR_BIT + 1];
    int cantidad = 0;
    unsigned int valor = (unsigned int)*contador;

    do {
        digitos[cantidad++] = (char)('0' + valor % 10);
        valor /= 10;
    } while (valor != 0);

    int usados = 0;

    agregar(dst, cap, &usados, "_t");

    while (cantidad > 0) {
        char caracter[2] = {digitos[--cantidad], '\0'};
        agregar(dst, cap, &usados, caracter);
    }

    ++*contador;
}

void emitir_cuadruplo(char *dst, int cap, const char *op,
                     const char *a1, const char *a2, const char *res) {
    if (dst == NULL || cap <= 0) return;

    const char *campos[] = {op, a1, a2, res};
    int usados = 0;

    dst[0] = '\0';

    agregar(dst, cap, &usados, "(");

    for (int i = 0; i < 4; ++i) {
        if (i > 0) {
            agregar(dst, cap, &usados, ", ");
        }

        const char *texto = campos[i];

        if (texto == NULL) {
            texto = "_";
        }

        agregar(dst, cap, &usados, texto);
    }

    agregar(dst, cap, &usados, ")");
}
