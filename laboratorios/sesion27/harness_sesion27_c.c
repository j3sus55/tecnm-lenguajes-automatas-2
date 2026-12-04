/* harness_sesion27_c.c - auditoria automatica de la Sesion 27
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -Werror harness_sesion27_c.c artesano_sesion27_c.c -o test_artesano
 *
 * El harness NO aprueba nada por si solo: cada linea se calcula
 * ejecutando tu implementacion y comparandola contra el valor esperado.
 * Si algun caso falla, el programa termina con codigo de salida 1.
 */
#include <stdio.h>
#include <string.h>
#include "api_sesion27.h"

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
    printf("=== AUDITORIA SESION 27 - Desplazamientos para arreglos 1D y 2D ===\n");
    printf("Caso                               esperado:              obtenido:              resultado\n");

    { char l[8][64] = {{0}}; int t = 0; emitir_acceso(l, 8, "A", "i", 4, &t); verificar_str("1D: i * 4", "_t0 = i * 4", l[0]); }
    { char l[8][64] = {{0}}; int t = 0; emitir_acceso(l, 8, "A", "i", 4, &t); verificar_str("1D: A[_t0]", "_t1 = A[_t0]", l[1]); }
    { char l[16][64] = {{0}}; int t = 0; emitir_acceso_2d(l, 16, "M", "i", "j", 3, 4, &t); verificar_str("2D: i * 3", "_t0 = i * 3", l[0]); }
    { char l[16][64] = {{0}}; int t = 0; emitir_acceso_2d(l, 16, "M", "i", "j", 3, 4, &t); verificar_str_largo("2D: offset por ancho", "_t2 = _t1 * 4", l[2]); }
    { char l[16][64] = {{0}}; int t = 0; emitir_acceso_2d(l, 16, "M", "i", "j", 3, 4, &t); verificar_str("2D: M[_t2]", "_t3 = M[_t2]", l[3]); }
    { char l[8][64] = {{0}}; int t = 0; int k = emitir_acceso(l, 8, NULL, "i", 4, &t); verificar_int("base NULL (sin acceso)", (long)(0), (long)(k)); }

    printf("\nRESULTADO: %d/%d pruebas superadas\n",
           probadas - fallidas, probadas);
    if (fallidas != 0) {
        printf("Aun hay %d caso(s) sin resolver. Revisa tu implementacion.\n",
               fallidas);
        return 1;
    }
    printf("TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion27.md" "\n");
    return 0;
}
