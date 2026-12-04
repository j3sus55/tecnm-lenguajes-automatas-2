#include "api_sesion04.h"
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

ASTNode *crear_numero(int v)
{
    ASTNode *n = malloc(sizeof(ASTNode));

    if (n == NULL) {
        return NULL;
    }

    n->tipo = NODO_NUM;
    n->valor = v;
    n->op = '\0';
    n->izq = NULL;
    n->der = NULL;

    return n;
}

ASTNode *crear_binario(char op, ASTNode *izq, ASTNode *der)
{
    ASTNode *n;

    if (op != '+' && op != '-' && op != '*') {
        return NULL;
    }

    if (izq == NULL || der == NULL) {
        return NULL;
    }

    n = malloc(sizeof(ASTNode));

    if (n == NULL) {
        return NULL;
    }

    n->tipo = NODO_BINOP;
    n->valor = 0;
    n->op = op;
    n->izq = izq;
    n->der = der;

    return n;
}

/* Separa el estado de la evaluación de valores válidos como -1. */
static bool evaluar_nodo(const ASTNode *n, int *valor)
{
    if (n == NULL) return false;
    if (n->tipo == NODO_NUM) {
        *valor = n->valor;
        return true;
    }
    if (n->tipo != NODO_BINOP) return false;

    int izq, der;
    if (!evaluar_nodo(n->izq, &izq) || !evaluar_nodo(n->der, &der)) {
        return false;
    }

    int64_t resultado;
    switch (n->op) {
        case '+': resultado = (int64_t)izq + der; break;
        case '-': resultado = (int64_t)izq - der; break;
        case '*': resultado = (int64_t)izq * der; break;
        default: return false;
    }
    if (resultado < INT_MIN || resultado > INT_MAX) return false;
    *valor = (int)resultado;
    return true;
}

int evaluar(ASTNode *n)
{
    int valor;
    return evaluar_nodo(n, &valor) ? valor : -1;
}
