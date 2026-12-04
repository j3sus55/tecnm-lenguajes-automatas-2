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

typedef struct {
    const Nodo *nodo;
    int etapa;
    const char *izquierdo;
} Marco;

int generar_tac(const Nodo *raiz, char lineas[][64], int max) {
    if (raiz == NULL || lineas == NULL || max < 0) return -1;

    Marco pila[65];
    int cima = 0;

    pila[0] = (Marco){raiz, 0, NULL};

    Pool pool = {{{0}}, 0};
    int contador = 0;
    int usadas = 0;
    const char *resultado = NULL;

    while (cima >= 0) {
        Marco *m = &pila[cima];
        const Nodo *n = m->nodo;

        if (n == NULL) return -1;

        if (n->tipo == 'H') {
            if (memchr(n->valor, '\0', sizeof n->valor) == NULL) {
                return -1;
            }

            resultado = n->valor;
            --cima;
        } else if (n->tipo != 'B' || n->op == '\0') {
            return -1;
        } else if (m->etapa < 2) {
            const Nodo *hijo;

            if (m->etapa == 0) {
                hijo = n->izq;
                m->etapa = 1;
            } else {
                m->izquierdo = resultado;
                hijo = n->der;
                m->etapa = 2;
            }

            if (cima == 64) return -1;

            ++cima;
            pila[cima] = (Marco){hijo, 0, NULL};
        } else {
            if (usadas >= max || pool.usados >= 64) return -1;

            const char *temporal = nuevo_temporal(&pool, &contador);

            snprintf(lineas[usadas], 64, "%s = %s %c %s",
                     temporal, m->izquierdo, n->op, resultado);

            ++usadas;
            resultado = temporal;
            --cima;
        }
    }

    return usadas;
}
