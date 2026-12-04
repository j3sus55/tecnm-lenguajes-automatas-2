/* harness_sesion09_c.c - auditoria automatica de la Sesion 09
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -Werror harness_sesion09_c.c artesano_sesion09_c.c -o test_artesano
 *
 * El harness NO aprueba nada por si solo: cada linea se calcula
 * ejecutando tu implementacion y comparandola contra el valor esperado.
 * Si algun caso falla, el programa termina con codigo de salida 1.
 */
#include <stdio.h>
#include <string.h>
#include "api_sesion09.h"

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
    printf("=== AUDITORIA SESION 09 - Diagnostico con linea y columna ===\n");
    printf("Caso                               esperado:              obtenido:              resultado\n");

    { char b[128]; reportar("main.c", 14, 5, "tipo incompatible", b, 128); verificar_str_largo("main.c:14:5", "main.c:14:5: error: tipo incompatible", b); }
    { char b[64]; reportar("a.c", 1, 1, "x", b, 64); verificar_str_largo("a.c:1:1", "a.c:1:1: error: x", b); }
    { char b[64]; reportar("x.c", 0, 0, "y", b, 64); verificar_str_largo("linea 0", "x.c:0:0: error: y", b); }
    { char b[10]; reportar("main.c", 14, 5, "tipo incompatible", b, 10); verificar_str("cap=10 trunca", "main.c:14", b); }

    printf("\nRESULTADO: %d/%d pruebas superadas\n",
           probadas - fallidas, probadas);
    if (fallidas != 0) {
        printf("Aun hay %d caso(s) sin resolver. Revisa tu implementacion.\n",
               fallidas);
        return 1;
    }
    printf("TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion09.md" "\n");
    return 0;
}
