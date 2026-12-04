# Bitácora de Requerimientos y Auditoría IA — Sesión 28
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Optimización: Constant Folding  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Plegado y simplificación de constantes  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> La dificultad consiste en validar el operando completo y comprobar que el resultado cabe antes de ejecutar la operación. Una conversión de `12x` puede consumir el prefijo `12`, así que hay que comprobar dónde termina la conversión. Incluso con dos literales válidos, una división puede quedar fuera de rango, como sucede con `LLONG_MIN / -1` en el entorno probado. La escritura también debe respetar los `cap` bytes del destino, incluido el terminador nulo.

**`artesano_sesion28_c.c` — implementación de referencia asistida por IA.** Usa `strtoll` para convertir cada literal y comprueba los límites de la aritmética con signo antes de operar.

El laboratorio deja abierto el rango numérico. Ambas versiones adoptan literales decimales con signo inicial opcional y al menos un dígito, sin espacios ni caracteres adicionales, dentro del rango de `long long`. La división entera trunca hacia cero. Si el operador no está implementado, si la operación excede ese rango o si ninguna regla aplica, se conserva la expresión con el formato `res = a op b`. Se aplican las identidades en el orden de operandos especificado, con `0` o `1` en el operando derecho. Se supone que `res`, `op`, `a` y `b` son cadenas válidas terminadas en nulo y que no se solapan con el destino. Si `dst` es nulo o `cap <= 0`, se omite la escritura. Con capacidad positiva, `snprintf` deja un prefijo terminado en nulo si la salida completa no cabe.

```c
#include "api_sesion28.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static int entero(const char *s, long long *valor)
{
    const char *p = s + (*s == '+' || *s == '-');
    if (*p < '0' || *p > '9')
        return 0;

    char *fin;
    errno = 0;
    *valor = strtoll(s, &fin, 10);
    return errno != ERANGE && *fin == '\0';
}

static int calcular(char op, long long x, long long y, long long *r)
{
    switch (op) {
    case '+':
        if ((y > 0 && x > LLONG_MAX - y) ||
            (y < 0 && x < LLONG_MIN - y))
            return 0;
        *r = x + y;
        return 1;
    case '-':
        if ((y > 0 && x < LLONG_MIN + y) ||
            (y < 0 && x > LLONG_MAX + y))
            return 0;
        *r = x - y;
        return 1;
    case '*':
        if (x > 0 && (y > LLONG_MAX / x || y < LLONG_MIN / x))
            return 0;
        if (x < 0 && ((y > 0 && x < LLONG_MIN / y) ||
                      (y < 0 && x < LLONG_MAX / y)))
            return 0;
        *r = x * y;
        return 1;
    case '/':
        if (y == 0 || (y == -1 && x < -LLONG_MAX))
            return 0;
        *r = x / y;
        return 1;
    default:
        return 0;
    }
}

void plegar(char *dst, int cap, const char *res, const char *op,
            const char *a, const char *b)
{
    if (!dst || cap <= 0)
        return;

    long long x, y, r;
    int a_entero = entero(a, &x);
    int b_entero = entero(b, &y);
    char signo = op[0] && !op[1] ? op[0] : '\0';

    if (a_entero && b_entero && calcular(signo, x, y, &r))
        snprintf(dst, (size_t)cap, "%s = %lld", res, r);
    else if (b_entero && ((signo == '+' && y == 0) ||
                          (signo == '*' && y == 1)))
        snprintf(dst, (size_t)cap, "%s = %s", res, a);
    else if (b_entero && signo == '*' && y == 0)
        snprintf(dst, (size_t)cap, "%s = 0", res);
    else
        snprintf(dst, (size_t)cap, "%s = %s %s %s", res, a, op, b);
}
```

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | Track C, cabecera `api_sesion28.h` y biblioteca estándar. El laboratorio compila con GCC y `-std=c11 -Wall -Wextra -Werror`. |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores que implementa optimizaciones locales sobre código de tres direcciones (TAC). |
| **Especificación (E)** | Plegar `+`, `-`, `*` y `/` cuando ambos operandos sean enteros completos y la operación sea válida. Aplicar `x + 0 → x`, `x * 1 → x` y `x * 0 → 0`. Conservar la instrucción si el divisor es cero o si no se puede simplificar. Escribir en `dst` dentro de `cap` bytes. |
| **Output (O)** | Código completo de `ia_sesion28_c.c`, con la firma de la cabecera y sin `main()`, seguido del análisis de complejidad temporal y espacial. |

### 2.2 Prompt Estructurado
```text
Contexto
Implementa el plegado local de una instrucción TAC en C. Incluye
"api_sesion28.h" y usa solo la biblioteca estándar. El laboratorio
enlaza tu archivo con harness_sesion28_c.c usando GCC y
-std=c11 -Wall -Wextra -Werror.

Rol
Actúa como ingeniero de software de sistemas y compiladores.

Especificación
Conserva esta firma exacta:

void plegar(char *dst, int cap, const char *res, const char *op, const char *a, const char *b);

Si ambos operandos son literales enteros completos y la operación es
válida, calcula +, -, * o / y escribe "res = valor". Rechaza los
prefijos numéricos con texto sobrante. Si no se obtiene un literal
calculado, aplica las identidades x + 0 → x, x * 1 → x y x * 0 → 0,
con el 0 o el 1 a la derecha. Si el divisor es cero, conserva
"res = a op b" sin efectuar la división. Usa ese formato también
cuando no se pueda simplificar la instrucción.

Para los puntos que deja abiertos el laboratorio, acepta literales
decimales con signo inicial opcional y al menos un dígito, sin espacios
ni texto adicional. Usa el rango de long long. Divide truncando hacia
cero y conserva la operación si el resultado queda fuera de rango.
Supón cadenas de entrada válidas y sin solapamiento con el destino.
Si dst es NULL o cap <= 0, omite la escritura. Si cap es positivo,
respeta esa capacidad y conserva el terminador nulo ante truncamiento.

Output
Entrega ia_sesion28_c.c completo y sin main(). Lee los dígitos de
forma explícita y evalúa las operaciones con magnitudes sin signo y
un signo separado. Incluye el análisis de tiempo y espacio auxiliar.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion28.h"
#include <limits.h>
#include <stdio.h>

static unsigned long long limite(int negativo)
{
    return negativo ? 0ULL - (unsigned long long)LLONG_MIN : LLONG_MAX;
}

static int leer(const char *s, unsigned long long *m, int *negativo)
{
    *negativo = *s == '-';
    if (*s == '+' || *s == '-')
        ++s;
    if (*s == '\0')
        return 0;

    *m = 0;
    unsigned long long tope = limite(*negativo);
    for (; *s; ++s) {
        if (*s < '0' || *s > '9')
            return 0;
        unsigned int digito = (unsigned int)(*s - '0');
        if (*m > (tope - digito) / 10)
            return 0;
        *m = *m * 10 + digito;
    }
    return 1;
}

static int operar(char op, unsigned long long x, int nx,
                  unsigned long long y, int ny,
                  unsigned long long *m, int *negativo)
{
    switch (op) {
    case '+':
    case '-':
        ny ^= op == '-';
        if (nx == ny) {
            unsigned long long tope = limite(nx);
            if (x > tope || y > tope - x)
                return 0;
            *m = x + y;
            *negativo = nx;
        } else if (x >= y) {
            *m = x - y;
            *negativo = nx;
        } else {
            *m = y - x;
            *negativo = ny;
        }
        break;
    case '*':
        *negativo = nx ^ ny;
        if (y && x > limite(*negativo) / y)
            return 0;
        *m = x * y;
        break;
    case '/':
        if (!y)
            return 0;
        *m = x / y;
        *negativo = nx ^ ny;
        break;
    default:
        return 0;
    }
    return *m <= limite(*negativo);
}

void plegar(char *dst, int cap, const char *res, const char *op,
            const char *a, const char *b)
{
    if (!dst || cap <= 0)
        return;

    unsigned long long x, y, m;
    int nx, ny, negativo;
    int a_entero = leer(a, &x, &nx);
    int b_entero = leer(b, &y, &ny);
    char signo = op[0] && !op[1] ? op[0] : '\0';
    const char *simple = NULL;

    if (a_entero && b_entero && operar(signo, x, nx, y, ny, &m, &negativo)) {
        snprintf(dst, (size_t)cap, "%s = %s%llu",
                 res, negativo && m ? "-" : "", m);
        return;
    }
    if (b_entero && signo == '*' && y == 0)
        simple = "0";
    if (b_entero && ((signo == '+' && y == 0) ||
                     (signo == '*' && !ny && y == 1)))
        simple = a;

    if (simple)
        snprintf(dst, (size_t)cap, "%s = %s", res, simple);
    else
        snprintf(dst, (size_t)cap, "%s = %s %s %s", res, a, op, b);
}
```

El modelo acumula los dígitos en una magnitud `unsigned long long` y comprueba el rango correspondiente al signo antes de aceptar el resultado. Artesano convierte con `strtoll` y opera con valores `long long` después de comprobar los límites de cada operación.

En ambas versiones, el tiempo es `O(1 + L)`, donde `L` es la suma de las longitudes de `res`, `op`, `a` y `b`. El costo depende de la lectura de los operandos y del formato de la salida. Las operaciones sobre enteros de ancho fijo tienen costo constante. El espacio auxiliar de cada implementación es `O(1)`, sin contar el búfer de salida aportado por quien llama a la función.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Simplificación de expresiones constantes

Compilé por separado `artesano_sesion28_c.c` e `ia_sesion28_c.c` con el harness original, usando Microsoft Visual C++ (`cl`, herramientas MSVC 14.51.36231) con `/std:c11 /W4 /WX /utf-8`. Las dos ejecuciones superaron los seis casos y terminaron con código `0`.

También ejecuté pruebas complementarias con ambas implementaciones. Las aserciones comprobaron resultados fuera de rango en las cuatro operaciones, literales con sufijo y fuera de rango, `x * 1`, `x * 0`, división por `-00`, división entera negativa, normalización de `-0`, un operador de varios caracteres y capacidades de salida `0` y `3`. Ambos ejecutables complementarios terminaron con código `0`. Queda pendiente la comprobación dinámica con un detector de accesos fuera de límites.

### Salida del harness
La salida de abajo coincide línea por línea con la de las dos celdas del verificador ejecutadas en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror`. Ambas superaron 6/6 pruebas.

El harness produjo la misma salida para ambas implementaciones.

```text
=== AUDITORIA SESION 28 - Plegado de constantes e identidades ===
Caso                               esperado:              obtenido:              resultado
[ 1] 3 + 5                              esperado: _t0 = 8      obtenido: _t0 = 8      OK
[ 2] 2 * 3                              esperado: _t0 = 6      obtenido: _t0 = 6      OK
[ 3] 7 - 10                             esperado: _t0 = -3     obtenido: _t0 = -3     OK
[ 4] x + 0                              esperado: _t0 = x      obtenido: _t0 = x      OK
[ 5] x + y (sin plegar)                 esperado: _t0 = x + y  obtenido: _t0 = x + y  OK
[ 6] 10 / 0 (no plegar)                 esperado: _t0 = 10 / 0 obtenido: _t0 = 10 / 0 OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion28.md
```

* [x] Caso base y límites superados sin *Crash*. **Ejecución.** El harness y las aserciones complementarias terminaron correctamente en ambas versiones.
* [x] No existen accesos fuera de límites ni *Memory Leaks*. **Revisión de código y ejecución de casos límite.** Revisé las lecturas de cadenas y las escrituras limitadas por `cap` bajo las precondiciones descritas. La prueba con `cap = 3` verificó el terminador nulo y conservó el byte testigo inmediatamente posterior al límite. Ambas implementaciones carecen de asignaciones dinámicas propias.
* [x] La complejidad teórica coincide con la implementada. **Revisión de código.** Verifiqué el recorrido lineal de los textos, el costo constante de la aritmética de ancho fijo y el uso de almacenamiento auxiliar de tamaño fijo.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> El código del modelo ya contemplaba `LLONG_MIN / -1`, un caso que el harness original no cubre. Ambos operandos son enteros válidos y el divisor es distinto de cero, pero el cociente positivo excede `LLONG_MAX` en el compilador utilizado. Verifiqué el caso construyendo el operando izquierdo con `LLONG_MIN` de `<limits.h>` y comprobando con `strcmp` que ambas versiones conservaran exactamente `_t0 = -9223372036854775808 / -1`. Artesano evita ejecutar la división con signo cuando detecta ese límite. El modelo divide magnitudes sin signo, comprueba el rango positivo y conserva la instrucción original.

---
**Firma digital:** `j3sus55`
