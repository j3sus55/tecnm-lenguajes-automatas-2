/* harness_sesion13_c.c - auditoria automatica de la Sesion 13
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -Werror harness_sesion13_c.c artesano_sesion13_c.c -o test_artesano
 *
 * El harness NO aprueba nada por si solo: cada linea se calcula
 * ejecutando tu implementacion y comparandola contra el valor esperado.
 * Si algun caso falla, el programa termina con codigo de salida 1.
 */
#include <stdio.h>
#include <string.h>
#include "api_sesion13.h"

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

static void verificar_int(const char *caso, long esperado, long obtenido) {
    int ok = (esperado == obtenido);
    probadas++;
    if (!ok) fallidas++;
    printf("[%2d] %-34s esperado: %-12ld obtenido: %-12ld %s\n",
           probadas, caso, esperado, obtenido, ok ? "OK" : "FALLA");
}

int main(void) {
    printf("=== AUDITORIA SESION 13 - Pila de ambitos y busqueda jerarquica ===\n");
    printf("Caso                               esperado:              obtenido:              resultado\n");

    { Ambito g; memset(&g, 0, sizeof g); g.nombre = "global"; int r = declarar(&g, "x"); verificar_int("declarar(&g, \"x\")", (long)(1), (long)(r)); }
    { Ambito g; memset(&g, 0, sizeof g); g.nombre = "global"; declarar(&g, "x"); const char *r = buscar(&g, "x"); verificar_str("buscar en el mismo ambito", "global", r); }
    { Ambito g; memset(&g, 0, sizeof g); g.nombre = "global"; declarar(&g, "x"); Ambito l; memset(&l, 0, sizeof l); l.nombre = "bloque"; l.padre = &g; const char *r = buscar(&l, "x"); verificar_str("buscar subiendo al padre", "global", r); }
    { Ambito g; memset(&g, 0, sizeof g); g.nombre = "global"; declarar(&g, "x"); Ambito l; memset(&l, 0, sizeof l); l.nombre = "bloque"; l.padre = &g; declarar(&l, "x"); const char *r = buscar(&l, "x"); verificar_str("shadowing en el hijo", "bloque", r); }
    { Ambito raiz; memset(&raiz, 0, sizeof raiz); raiz.nombre = "raiz"; Ambito medio; memset(&medio, 0, sizeof medio); medio.nombre = "medio"; medio.padre = &raiz; Ambito hoja; memset(&hoja, 0, sizeof hoja); hoja.nombre = "hoja"; hoja.padre = &medio; declarar(&raiz, "x"); const char *r = buscar(&hoja, "x"); verificar_str("tres niveles hasta la raiz", "raiz", r); }
    { Ambito g; memset(&g, 0, sizeof g); g.nombre = "global"; const char *p = buscar(&g, "z"); const char *r = p ? p : "(nulo)"; verificar_str("nombre no declarado", "(nulo)", r); }

    printf("\nRESULTADO: %d/%d pruebas superadas\n",
           probadas - fallidas, probadas);
    if (fallidas != 0) {
        printf("Aun hay %d caso(s) sin resolver. Revisa tu implementacion.\n",
               fallidas);
        return 1;
    }
    printf("TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion13.md" "\n");
    return 0;
}
