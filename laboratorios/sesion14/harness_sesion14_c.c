/* harness_sesion14_c.c - auditoria automatica de la Sesion 14
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -Werror harness_sesion14_c.c artesano_sesion14_c.c -o test_artesano
 *
 * El harness NO aprueba nada por si solo: cada linea se calcula
 * ejecutando tu implementacion y comparandola contra el valor esperado.
 * Si algun caso falla, el programa termina con codigo de salida 1.
 */
#include <stdio.h>
#include <string.h>
#include "api_sesion14.h"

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
    printf("=== AUDITORIA SESION 14 - Declaracion previa y redeclaracion ===\n");
    printf("Caso                               esperado:              obtenido:              resultado\n");

    { Tabla t; memset(&t, 0, sizeof t); int r = usar(&t, "x"); verificar_int("usar sin declarar", (long)(0), (long)(r)); }
    { Tabla t; memset(&t, 0, sizeof t); declarar(&t, "x"); int r = usar(&t, "x"); verificar_int("usar despues de declarar", (long)(1), (long)(r)); }
    { Tabla t; memset(&t, 0, sizeof t); declarar(&t, "x"); int r = declarar(&t, "x"); verificar_int("redeclarar el mismo nombre", (long)(0), (long)(r)); }
    { Tabla t; memset(&t, 0, sizeof t); declarar(&t, "x"); declarar(&t, "x"); int r = t.total; verificar_int("total tras redeclarar", (long)(1), (long)(r)); }
    { Tabla t; memset(&t, 0, sizeof t); declarar(&t, "x"); int r = usar(&t, "xy"); verificar_int("prefijo no es el mismo nombre", (long)(0), (long)(r)); }
    { Tabla t; memset(&t, 0, sizeof t); int r = declarar(&t, ""); verificar_int("declarar nombre vacio", (long)(-1), (long)(r)); }

    printf("\nRESULTADO: %d/%d pruebas superadas\n",
           probadas - fallidas, probadas);
    if (fallidas != 0) {
        printf("Aun hay %d caso(s) sin resolver. Revisa tu implementacion.\n",
               fallidas);
        return 1;
    }
    printf("TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion14.md" "\n");
    return 0;
}
