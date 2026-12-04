/* harness_sesion15_c.c - auditoria automatica de la Sesion 15
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -Werror harness_sesion15_c.c artesano_sesion15_c.c -o test_artesano
 *
 * El harness NO aprueba nada por si solo: cada linea se calcula
 * ejecutando tu implementacion y comparandola contra el valor esperado.
 * Si algun caso falla, el programa termina con codigo de salida 1.
 */
#include <stdio.h>
#include <string.h>
#include "api_sesion15.h"

static int probadas = 0;
static int fallidas = 0;

static void verificar_str(const char *caso, const char *esperado,
                          const char *obtenido) {
    int ok = (obtenido != NULL) && (strcmp(esperado, obtenido) == 0);
    probadas++;
    if (!ok) fallidas++;
    printf("[%2d] %-34s esperado: %-12s obtenido: %-12s %s\n",
           probadas, caso, esperado, obtenido ? obtenido : "(NULL)",
           ok ? "OK" : "FALLA");
}

static void verificar_int(const char *caso, long esperado, long obtenido) {
    int ok = (esperado == obtenido);
    probadas++;
    if (!ok) fallidas++;
    printf("[%2d] %-34s esperado: %-12ld obtenido: %-12ld %s\n",
           probadas, caso, esperado, obtenido, ok ? "OK" : "FALLA");
}

int main(void) {
    printf("=== AUDITORIA SESION 15 - Push y pop de ambitos ===\n");
    printf("Caso                               esperado:              obtenido:              resultado\n");

    { Ambito raiz = {"global", NULL}; Ambito *a = push_ambito(&raiz, "if"); const char *r = a ? a->nombre : "(nulo)"; pop_ambito(a); verificar_str("nombre del ambito nuevo", "if", r); }
    { Ambito raiz = {"global", NULL}; Ambito *a = push_ambito(&raiz, "if"); Ambito *b = push_ambito(a, "while"); int r = 0; for (Ambito *p = b; p != NULL; p = p->padre) r++; pop_ambito(b); pop_ambito(a); verificar_int("profundidad con dos push", (long)(3), (long)(r)); }
    { Ambito raiz = {"global", NULL}; Ambito *a = push_ambito(&raiz, "if"); int r = (pop_ambito(a) == &raiz); verificar_int("pop devuelve el padre", (long)(1), (long)(r)); }
    { Ambito raiz = {"global", NULL}; int r = (pop_ambito(&raiz) == NULL); verificar_int("pop sobre la raiz", (long)(1), (long)(r)); }
    { int r = (push_ambito(NULL, "x") == NULL); verificar_int("push con padre NULL", (long)(1), (long)(r)); }
    { Ambito raiz = {"global", NULL}; Ambito *a = push_ambito(&raiz, "if"); Ambito *b = push_ambito(a, "while"); Ambito *c = pop_ambito(b); int r = 0; for (Ambito *p = c; p != NULL; p = p->padre) r++; pop_ambito(c); verificar_int("profundidad tras pop", (long)(2), (long)(r)); }

    printf("\nRESULTADO: %d/%d pruebas superadas\n",
           probadas - fallidas, probadas);
    if (fallidas != 0) {
        printf("Aun hay %d caso(s) sin resolver. Revisa tu implementacion.\n",
               fallidas);
        return 1;
    }
    printf("TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion15.md" "\n");
    return 0;
}
