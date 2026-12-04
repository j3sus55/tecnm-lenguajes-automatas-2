/* harness_sesion21_c.c - auditoria automatica de la Sesion 21
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -Werror harness_sesion21_c.c artesano_sesion21_c.c -o test_artesano
 *
 * El harness NO aprueba nada por si solo: cada linea se calcula
 * ejecutando tu implementacion y comparandola contra el valor esperado.
 * Si algun caso falla, el programa termina con codigo de salida 1.
 */
#include <stdio.h>
#include <string.h>
#include "api_sesion21.h"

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

int main(void) {
    printf("=== AUDITORIA SESION 21 - Cuadruplos y temporales unicos ===\n");
    printf("Caso                               esperado:              obtenido:              resultado\n");

    { int c = 0; char b[32] = ""; nuevo_temporal(b, 32, &c); verificar_str("nuevo_temporal(_t0)", "_t0", b); }
    { int c = 7; char b[32] = ""; nuevo_temporal(b, 32, &c); verificar_str("nuevo_temporal(_t7)", "_t7", b); }
    { char b[64] = ""; emitir_cuadruplo(b, 64, "+", "a", "b", "_t0"); verificar_str_largo("cuadruplo de a + b", "(+, a, b, _t0)", b); }
    { char b[64] = ""; emitir_cuadruplo(b, 64, "*", "_t0", "c", "_t1"); verificar_str_largo("cuadruplo de _t0 * c", "(*, _t0, c, _t1)", b); }
    { char b[64] = ""; emitir_cuadruplo(b, 64, "=", "a", NULL, "x"); verificar_str("asignacion simple", "(=, a, _, x)", b); }
    { char b[64] = ""; emitir_cuadruplo(b, 64, "goto", "L1", NULL, NULL); verificar_str_largo("goto sin operandos", "(goto, L1, _, _)", b); }

    printf("\nRESULTADO: %d/%d pruebas superadas\n",
           probadas - fallidas, probadas);
    if (fallidas != 0) {
        printf("Aun hay %d caso(s) sin resolver. Revisa tu implementacion.\n",
               fallidas);
        return 1;
    }
    printf("TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion21.md" "\n");
    return 0;
}
