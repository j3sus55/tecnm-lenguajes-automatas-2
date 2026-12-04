/* harness_sesion24_c.c - auditoria automatica de la Sesion 24
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -Werror harness_sesion24_c.c artesano_sesion24_c.c -o test_artesano
 *
 * El harness NO aprueba nada por si solo: cada linea se calcula
 * ejecutando tu implementacion y comparandola contra el valor esperado.
 * Si algun caso falla, el programa termina con codigo de salida 1.
 */
#include <stdio.h>
#include <string.h>
#include "api_sesion24.h"

static int probadas = 0;
static int fallidas = 0;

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
    printf("=== AUDITORIA SESION 24 - Saltos condicionales con cortocircuito ===\n");
    printf("Caso                               esperado:              obtenido:              resultado\n");

    { char l[8][64] = {{0}}; emitir_condicion(l, 8, "a", "b", '&', "L9"); verificar_str_largo("a && b (primer salto)", "IFFALSE a GOTO L9", l[0]); }
    { char l[8][64] = {{0}}; emitir_condicion(l, 8, "a", "b", '&', "L9"); verificar_str_largo("a && b (segundo salto)", "IFFALSE b GOTO L9", l[1]); }
    { char l[8][64] = {{0}}; int n = emitir_condicion(l, 8, "a", "b", '&', "L9"); verificar_int("a && b (dos saltos)", (long)(2), (long)(n)); }
    { char l[8][64] = {{0}}; emitir_condicion(l, 8, "a", "b", '|', "L9"); verificar_str_largo("a || b (primer salto)", "IFTRUE a GOTO L9", l[0]); }
    { char l[8][64] = {{0}}; emitir_condicion(l, 8, "a", "b", '|', "L9"); verificar_str_largo("a || b (segundo salto)", "IFTRUE b GOTO L9", l[1]); }
    { char l[4][64] = {{0}}; emitir_condicion(l, 4, "a", NULL, '&', "L0"); verificar_str_largo("condicion simple (b NULL)", "IFFALSE a GOTO L0", l[0]); }

    printf("\nRESULTADO: %d/%d pruebas superadas\n",
           probadas - fallidas, probadas);
    if (fallidas != 0) {
        printf("Aun hay %d caso(s) sin resolver. Revisa tu implementacion.\n",
               fallidas);
        return 1;
    }
    printf("TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion24.md" "\n");
    return 0;
}
