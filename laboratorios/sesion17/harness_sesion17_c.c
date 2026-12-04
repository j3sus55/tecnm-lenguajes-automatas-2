/* harness_sesion17_c.c - auditoria automatica de la Sesion 17
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -Werror harness_sesion17_c.c artesano_sesion17_c.c -o test_artesano
 *
 * El harness NO aprueba nada por si solo: cada linea se calcula
 * ejecutando tu implementacion y comparandola contra el valor esperado.
 * Si algun caso falla, el programa termina con codigo de salida 1.
 */
#include <stdio.h>
#include <string.h>
#include "api_sesion17.h"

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
    printf("=== AUDITORIA SESION 17 - Validacion de retornos y rutas ===\n");
    printf("Caso                               esperado:              obtenido:              resultado\n");

    { int r = diagnosticar_retorno("int", "int", 2, 2); verificar_int("int con int y dos rutas", (long)(0), (long)(r)); }
    { int r = diagnosticar_retorno("void", "int", 1, 1); verificar_int("void devuelve valor", (long)(1), (long)(r)); }
    { int r = diagnosticar_retorno("int", "int", 2, 1); verificar_int("ruta sin retorno", (long)(2), (long)(r)); }
    { int r = diagnosticar_retorno("double", "int", 1, 1); verificar_int("double acepta int", (long)(0), (long)(r)); }
    { int r = diagnosticar_retorno("int", "double", 1, 1); verificar_int("int no acepta double", (long)(1), (long)(r)); }
    { int r = diagnosticar_retorno("int", "int", 0, 0); verificar_int("cero rutas de ejecucion", (long)(-1), (long)(r)); }

    printf("\nRESULTADO: %d/%d pruebas superadas\n",
           probadas - fallidas, probadas);
    if (fallidas != 0) {
        printf("Aun hay %d caso(s) sin resolver. Revisa tu implementacion.\n",
               fallidas);
        return 1;
    }
    printf("TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion17.md" "\n");
    return 0;
}
