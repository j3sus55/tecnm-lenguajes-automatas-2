/* harness_sesion22_c.c - auditoria automatica de la Sesion 22
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -Werror harness_sesion22_c.c artesano_sesion22_c.c -o test_artesano
 *
 * El harness NO aprueba nada por si solo: cada linea se calcula
 * ejecutando tu implementacion y comparandola contra el valor esperado.
 * Si algun caso falla, el programa termina con codigo de salida 1.
 */
#include <stdio.h>
#include <string.h>
#include "api_sesion22.h"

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

static void verificar_str_largo(const char *caso, const char *esperado,
                                const char *obtenido) {
    int ok = (obtenido != NULL) && (strcmp(esperado, obtenido) == 0);
    probadas++;
    if (!ok) fallidas++;
    printf("[%2d] %s\n", probadas, caso);
    printf("     esperado: %s\n", esperado);
    printf("     obtenido: %s\n", obtenido ? obtenido : "(NULL)");
    printf("     -> %s\n", ok ? "OK" : "FALLA");
}

static void verificar_int(const char *caso, long esperado, long obtenido) {
    int ok = (esperado == obtenido);
    probadas++;
    if (!ok) fallidas++;
    printf("[%2d] %-34s esperado: %-12ld obtenido: %-12ld %s\n",
           probadas, caso, esperado, obtenido, ok ? "OK" : "FALLA");
}

int main(void) {
    printf("=== AUDITORIA SESION 22 - Traductor de AST a TAC con precedencia ===\n");
    printf("Caso                               esperado:              obtenido:              resultado\n");

    { Nodo a = {.tipo='H', .valor="a"}; Nodo b = {.tipo='H', .valor="b"}; Nodo c = {.tipo='H', .valor="c"}; Nodo m = {.tipo='B', .op='*', .izq=&b, .der=&c}; Nodo s = {.tipo='B', .op='+', .izq=&a, .der=&m}; char l[8][64] = {{0}}; generar_tac(&s, l, 8); verificar_str("a + b * c", "_t0 = b * c", l[0]); }
    { Nodo a = {.tipo='H', .valor="a"}; Nodo b = {.tipo='H', .valor="b"}; Nodo c = {.tipo='H', .valor="c"}; Nodo m = {.tipo='B', .op='*', .izq=&b, .der=&c}; Nodo s = {.tipo='B', .op='+', .izq=&a, .der=&m}; char l[8][64] = {{0}}; generar_tac(&s, l, 8); verificar_str_largo("a + b * c (2a linea)", "_t1 = a + _t0", l[1]); }
    { Nodo a = {.tipo='H', .valor="a"}; Nodo b = {.tipo='H', .valor="b"}; Nodo c = {.tipo='H', .valor="c"}; Nodo s = {.tipo='B', .op='+', .izq=&a, .der=&b}; Nodo m = {.tipo='B', .op='*', .izq=&s, .der=&c}; char l[8][64] = {{0}}; generar_tac(&m, l, 8); verificar_str_largo("(a + b) * c", "_t1 = _t0 * c", l[1]); }
    { Nodo x = {.tipo='H', .valor="x"}; Nodo y = {.tipo='H', .valor="y"}; Nodo z = {.tipo='H', .valor="z"}; Nodo w = {.tipo='H', .valor="w"}; Nodo r = {.tipo='B', .op='-', .izq=&y, .der=&z}; Nodo m = {.tipo='B', .op='*', .izq=&x, .der=&r}; Nodo s = {.tipo='B', .op='+', .izq=&m, .der=&w}; char l[8][64] = {{0}}; generar_tac(&s, l, 8); verificar_str_largo("x * (y - z) + w", "_t2 = _t1 + w", l[2]); }
    { Nodo a = {.tipo='H', .valor="x"}; char l[4][64] = {{0}}; int n = generar_tac(&a, l, 4); verificar_int("hoja sin operaciones", (long)(0), (long)(n)); }
    { Nodo a = {.tipo='H', .valor="a"}; Nodo b = {.tipo='H', .valor="b"}; Nodo c = {.tipo='H', .valor="c"}; Nodo d = {.tipo='H', .valor="d"}; Nodo s1 = {.tipo='B', .op='+', .izq=&a, .der=&b}; Nodo s2 = {.tipo='B', .op='-', .izq=&c, .der=&d}; Nodo m = {.tipo='B', .op='*', .izq=&s1, .der=&s2}; char l[8][64] = {{0}}; generar_tac(&m, l, 8); verificar_str_largo("(a + b) * (c - d)", "_t2 = _t0 * _t1", l[2]); }

    printf("\nRESULTADO: %d/%d pruebas superadas\n",
           probadas - fallidas, probadas);
    if (fallidas != 0) {
        printf("Aun hay %d caso(s) sin resolver. Revisa tu implementacion.\n",
               fallidas);
        return 1;
    }
    printf("TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion22.md" "\n");
    return 0;
}
