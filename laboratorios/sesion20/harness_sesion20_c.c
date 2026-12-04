/* harness_sesion20_c.c - auditoria automatica de la Sesion 20
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -Werror harness_sesion20_c.c artesano_sesion20_c.c -o test_artesano
 *
 * El harness NO aprueba nada por si solo: cada linea se calcula
 * ejecutando tu implementacion y comparandola contra el valor esperado.
 * Si algun caso falla, el programa termina con codigo de salida 1.
 */
#include <stdio.h>
#include <string.h>
#include "api_sesion20.h"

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
    printf("=== AUDITORIA SESION 20 - Resolucion de nombres y visibilidad ===\n");
    printf("Caso                               esperado:              obtenido:              resultado\n");

    { Ambito g; memset(&g, 0, sizeof g); g.nombre = "global"; g.simbolos[g.total++] = "x"; Ambito l; memset(&l, 0, sizeof l); l.nombre = "bloque"; l.padre = &g; l.simbolos[l.total++] = "y"; int r = profundidad_de(&l, "y"); verificar_int("nombre en el ambito actual", (long)(0), (long)(r)); }
    { Ambito raiz; memset(&raiz, 0, sizeof raiz); raiz.nombre = "raiz"; raiz.simbolos[raiz.total++] = "x"; Ambito medio; memset(&medio, 0, sizeof medio); medio.nombre = "medio"; medio.padre = &raiz; Ambito hoja; memset(&hoja, 0, sizeof hoja); hoja.nombre = "hoja"; hoja.padre = &medio; int r = profundidad_de(&hoja, "x"); verificar_int("nombre dos niveles arriba", (long)(2), (long)(r)); }
    { Ambito g; memset(&g, 0, sizeof g); g.nombre = "global"; g.simbolos[g.total++] = "x"; Ambito l; memset(&l, 0, sizeof l); l.nombre = "bloque"; l.padre = &g; l.simbolos[l.total++] = "x"; int r = profundidad_de(&l, "x"); verificar_int("shadowing gana el interno", (long)(0), (long)(r)); }
    { Ambito g; memset(&g, 0, sizeof g); g.nombre = "global"; g.simbolos[g.total++] = "x"; Ambito l; memset(&l, 0, sizeof l); l.nombre = "bloque"; l.padre = &g; int r = profundidad_de(&l, "z"); verificar_int("nombre no visible", (long)(-1), (long)(r)); }
    { Ambito g; memset(&g, 0, sizeof g); g.nombre = "global"; g.simbolos[g.total++] = "x"; g.simbolos[g.total++] = "y"; Ambito l; memset(&l, 0, sizeof l); l.nombre = "bloque"; l.padre = &g; l.simbolos[l.total++] = "y"; l.simbolos[l.total++] = "z"; int r = contar_visibles(&l); verificar_int("visibles sin repetir", (long)(3), (long)(r)); }
    { int r = profundidad_de(NULL, "x"); verificar_int("ambito NULL", (long)(-2), (long)(r)); }

    printf("\nRESULTADO: %d/%d pruebas superadas\n",
           probadas - fallidas, probadas);
    if (fallidas != 0) {
        printf("Aun hay %d caso(s) sin resolver. Revisa tu implementacion.\n",
               fallidas);
        return 1;
    }
    printf("TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion20.md" "\n");
    return 0;
}
