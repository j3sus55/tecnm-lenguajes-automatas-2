#include "api_sesion05.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static bool emitir(const ASTNode *n, char *buf, size_t cap)
{
    if (n == NULL) return true;
    if (!emitir(n->izq, buf, cap) || !emitir(n->der, buf, cap)) return false;

    char token[32];
    int longitud;
    if (n->tipo == NODO_NUM) {
        longitud = snprintf(token, sizeof token, "%d", n->valor);
    } else {
        token[0] = n->op;
        token[1] = '\0';
        longitud = 1;
    }

    size_t usado = strlen(buf);
    size_t separador = usado != 0;
    if (longitud < 0 || (size_t)longitud >= sizeof token ||
        separador + (size_t)longitud >= cap - usado) return false;

    if (separador) buf[usado++] = ' ';
    memcpy(buf + usado, token, (size_t)longitud);
    buf[usado + (size_t)longitud] = '\0';
    return true;
}

void postorden(ASTNode *n, char *buf, int cap)
{
    if (buf == NULL || cap <= 0) return;
    buf[0] = '\0';
    (void)emitir(n, buf, (size_t)cap);
}
