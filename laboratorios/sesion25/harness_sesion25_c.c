/* harness_sesion25_c.c - auditoria automatica de la Sesion 25
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -Werror harness_sesion25_c.c artesano_sesion25_c.c -o test_artesano
 *
 * El harness NO aprueba nada por si solo: cada linea se calcula
 * ejecutando tu implementacion y comparandola contra el valor esperado.
 * Si algun caso falla, el programa termina con codigo de salida 1.
 */
#include <stdio.h>
#include <string.h>
#include "api_sesion25.h"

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
    printf("=== AUDITORIA SESION 25 - Esqueleto TAC de while y for ===\n");
    printf("Caso                               esperado:              obtenido:              resultado\n");

    { char l[16][64] = {{0}}; int n = 0, e = 0; emitir_while(l, 16, &n, "a < b", &e); verificar_str("while: marca de inicio", "L0:", l[0]); }
    { char l[16][64] = {{0}}; int n = 0, e = 0; emitir_while(l, 16, &n, "a < b", &e); verificar_str_largo("while: condicion", "IFFALSE a < b GOTO L1", l[1]); }
    { char l[16][64] = {{0}}; int n = 0, e = 0; emitir_while(l, 16, &n, "a < b", &e); emitir_while(l, 16, &n, "c < d", &e); verificar_str("dos ciclos sin colision", "L2:", l[4]); }
    { char l[16][64] = {{0}}; int n = 0, e = 0; emitir_for(l, 16, &n, "i = 0", "i < 10", "i = i + 1", &e); verificar_str("for: inicializacion", "i = 0", l[0]); }
    { char l[16][64] = {{0}}; int n = 0, e = 0; emitir_for(l, 16, &n, "i = 0", "i < 10", "i = i + 1", &e); verificar_str("for: actualizacion", "i = i + 1", l[3]); }
    { char l[16][64] = {{0}}; int n = 0, e = 0; emitir_for(l, 16, &n, "j = 0", "j < 3", NULL, &e); verificar_int("for sin post (NULL)", (long)(5), (long)(n)); }

    printf("\nRESULTADO: %d/%d pruebas superadas\n",
           probadas - fallidas, probadas);
    if (fallidas != 0) {
        printf("Aun hay %d caso(s) sin resolver. Revisa tu implementacion.\n",
               fallidas);
        return 1;
    }
    printf("TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion25.md" "\n");
    return 0;
}
