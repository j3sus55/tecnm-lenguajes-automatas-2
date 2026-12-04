/* harness_sesion23_c.c - auditoria automatica de la Sesion 23
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -Werror harness_sesion23_c.c artesano_sesion23_c.c -o test_artesano
 *
 * El harness NO aprueba nada por si solo: cada linea se calcula
 * ejecutando tu implementacion y comparandola contra el valor esperado.
 * Si algun caso falla, el programa termina con codigo de salida 1.
 */
#include <stdio.h>
#include <string.h>
#include "api_sesion23.h"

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

int main(void) {
    printf("=== AUDITORIA SESION 23 - Etiquetas y saltos incondicionales ===\n");
    printf("Caso                               esperado:              obtenido:              resultado\n");

    { int c = 0; char b[32] = ""; nueva_etiqueta(b, 32, &c); verificar_str("nueva_etiqueta(L0)", "L0", b); }
    { int c = 5; char b[32] = ""; nueva_etiqueta(b, 32, &c); verificar_str("nueva_etiqueta(L5)", "L5", b); }
    { char b[32] = ""; emitir_flujo(b, 32, "L2", 1); verificar_str("emitir_flujo(GOTO L2)", "GOTO L2", b); }
    { char b[32] = ""; emitir_flujo(b, 32, "L2", 0); verificar_str("emitir_flujo(marca L2)", "L2:", b); }
    { char b[32] = ""; emitir_flujo(b, 32, NULL, 1); verificar_str("emitir_flujo(NULL)", "", b); }
    { int c = 10; char b[32] = ""; nueva_etiqueta(b, 32, &c); verificar_str("nueva_etiqueta(L10)", "L10", b); }

    printf("\nRESULTADO: %d/%d pruebas superadas\n",
           probadas - fallidas, probadas);
    if (fallidas != 0) {
        printf("Aun hay %d caso(s) sin resolver. Revisa tu implementacion.\n",
               fallidas);
        return 1;
    }
    printf("TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion23.md" "\n");
    return 0;
}
