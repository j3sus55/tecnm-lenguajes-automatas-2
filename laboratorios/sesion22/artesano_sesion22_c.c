/* Referencia asistida por IA. */
#include "api_sesion22.h"
#include <stdio.h>
#include <string.h>

typedef struct {
    char nombre[64][16];
    int usados;
} Pool;

const char *nuevo_temporal(Pool *p, int *contador) {
    if (p->usados >= 64) return "_t?";

    snprintf(p->nombre[p->usados], sizeof p->nombre[0],
             "_t%d", (*contador)++);

    return p->nombre[p->usados++];
}

static const char *traducir(const Nodo *n, char lineas[][64], int max,
                            Pool *pool, int *contador, int *usadas,
                            int profundidad) {
    if (n == NULL || profundidad > 64) return NULL;

    if (n->tipo == 'H') {
        if (memchr(n->valor, '\0', sizeof n->valor) == NULL) {
            return NULL;
        }

        return n->valor;
    }

    if (n->tipo != 'B' || n->op == '\0') return NULL;

    const char *izq = traducir(n->izq, lineas, max, pool, contador,
                               usadas, profundidad + 1);

    if (izq == NULL) return NULL;

    const char *der = traducir(n->der, lineas, max, pool, contador,
                               usadas, profundidad + 1);

    if (der == NULL || *usadas >= max || pool->usados >= 64) {
        return NULL;
    }

    const char *temporal = nuevo_temporal(pool, contador);

    snprintf(lineas[*usadas], 64, "%s = %s %c %s",
             temporal, izq, n->op, der);

    ++*usadas;

    return temporal;
}

int generar_tac(const Nodo *raiz, char lineas[][64], int max) {
    if (raiz == NULL || lineas == NULL || max < 0) return -1;

    Pool pool = {{{0}}, 0};
    int contador = 0;
    int usadas = 0;

    if (traducir(raiz, lineas, max, &pool, &contador,
                 &usadas, 0) == NULL) {
        return -1;
    }

    return usadas;
}
