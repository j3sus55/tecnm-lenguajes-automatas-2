/* harness_sesion19_c.c - auditoria automatica de la Sesion 19
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -Werror harness_sesion19_c.c artesano_sesion19_c.c -o test_artesano
 *
 * El harness NO aprueba nada por si solo: cada linea se calcula
 * ejecutando tu implementacion y comparandola contra el valor esperado.
 * Si algun caso falla, el programa termina con codigo de salida 1.
 */
#include <stdio.h>
#include <string.h>
#include "api_sesion19.h"

static int probadas = 0;
static int fallidas = 0;

static void verificar_int(const char *caso, long esperado, long obtenido) {
    int ok = (esperado == obtenido);
    probadas++;
    if (!ok) fallidas++;
    printf("[%2d] %-34s esperado: %-12ld obtenido: %-12ld %s\n",
           probadas, caso, esperado, obtenido, ok ? "OK" : "FALLA");
}

int main(void) {
    printf("=== AUDITORIA SESION 19 - Offsets de miembros y tamano de struct ===\n");
    printf("Caso                               esperado:              obtenido:              resultado\n");

    { Campo a[] = {{"a", "char"}, {"b", "int"}}; int r = offset_campo(a, 2, "b"); verificar_int("struct char e int: b", (long)(4), (long)(r)); }
    { Campo b[] = {{"a", "char"}, {"b", "int"}, {"c", "short"}}; int r = offset_campo(b, 3, "c"); verificar_int("struct de tres campos: c", (long)(8), (long)(r)); }
    { Campo b[] = {{"a", "char"}, {"b", "int"}, {"c", "short"}}; int r = tamano_struct(b, 3); verificar_int("tamano total con padding", (long)(12), (long)(r)); }
    { Campo d[] = {{"a", "double"}, {"b", "char"}}; int r = tamano_struct(d, 2); verificar_int("double seguido de char", (long)(16), (long)(r)); }
    { Campo b[] = {{"a", "char"}, {"b", "int"}, {"c", "short"}}; int r = offset_campo(b, 3, "z"); verificar_int("miembro inexistente", (long)(-1), (long)(r)); }
    { Campo b[] = {{"a", "char"}}; int r = tamano_struct(b, 0); verificar_int("struct sin campos", (long)(0), (long)(r)); }

    printf("\nRESULTADO: %d/%d pruebas superadas\n",
           probadas - fallidas, probadas);
    if (fallidas != 0) {
        printf("Aun hay %d caso(s) sin resolver. Revisa tu implementacion.\n",
               fallidas);
        return 1;
    }
    printf("TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion19.md" "\n");
    return 0;
}
