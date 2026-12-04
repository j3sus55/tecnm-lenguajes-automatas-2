/* harness_sesion12_c.c - auditoria automatica de la Sesion 12
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -Werror harness_sesion12_c.c artesano_sesion12_c.c -o test_artesano
 *
 * El harness NO aprueba nada por si solo: cada linea se calcula
 * ejecutando tu implementacion y comparandola contra el valor esperado.
 * Si algun caso falla, el programa termina con codigo de salida 1.
 */
#include <stdio.h>
#include <string.h>
#include "api_sesion12.h"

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
    printf("=== AUDITORIA SESION 12 - Registro de simbolo y offsets alineados ===\n");
    printf("Caso                               esperado:              obtenido:              resultado\n");

    { int r = ancho_de_tipo("int"); verificar_int("ancho_de_tipo(\"int\")", (long)(4), (long)(r)); }
    { int r = ancho_de_tipo("double"); verificar_int("ancho_de_tipo(\"double\")", (long)(8), (long)(r)); }
    { Simbolo s = {"x", "int", -1}; int r = asignar_offset(&s, 0); verificar_int("int en cursor 0", (long)(4), (long)(r)); }
    { Simbolo a = {"a", "char", -1}; Simbolo b = {"b", "int", -1}; int cursor = asignar_offset(&a, 0); asignar_offset(&b, cursor); int r = b.offset; verificar_int("char e int: offset de b", (long)(4), (long)(r)); }
    { Simbolo d = {"d", "double", -1}; asignar_offset(&d, 4); int r = d.offset; verificar_int("double desde cursor 4", (long)(8), (long)(r)); }
    { int r = asignar_offset(NULL, 0); verificar_int("registro NULL", (long)(-1), (long)(r)); }

    printf("\nRESULTADO: %d/%d pruebas superadas\n",
           probadas - fallidas, probadas);
    if (fallidas != 0) {
        printf("Aun hay %d caso(s) sin resolver. Revisa tu implementacion.\n",
               fallidas);
        return 1;
    }
    printf("TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion12.md" "\n");
    return 0;
}
