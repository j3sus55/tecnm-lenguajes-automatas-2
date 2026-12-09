# Bitácora de Requerimientos y Auditoría IA — Sesión 31

**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Introducción a Ensamblador x86-64  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)

---

## 1. Fase 1: El Artesano (Dificultad Manual)

*Reto:* Mapeo de TAC a instrucciones mov/add/sub  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*

> La dificultad técnica consiste en reconocer la instrucción completa antes de ejecutarla. Debe comprobarse el destino con forma `tN`, el signo igual, los dos operandos decimales y el operador. Una cadena como `"t0 = 1 + 2 texto"` debe rechazarse porque contiene información sobrante.
>
> También hay que distinguir la aritmética de C de la aritmética de registros de 64 bits. Las operaciones con enteros con signo pueden desbordarse en C. Para representar los bits bajos de las instrucciones addq, subq e imulq, las operaciones se realizan mediante enteros sin signo de 64 bits.

Implementación de referencia asistida por IA para `artesano_sesion31_c.c`. Selecciona los mnemónicos mediante switch y convierte los operandos con strtoll.

El contrato deja sin precisar el tratamiento del desbordamiento. Ambas versiones adoptan aritmética modular de 64 bits, conservando los bits bajos del resultado e interpretándolos con signo. Los operandos deben pertenecer al rango de int64_t.

La interfaz devuelve long. En el entorno probado con MSVC, long tiene 32 bits. Como decisión adicional, un resultado de 64 bits que exceda LONG_MIN o LONG_MAX devuelve cero. La comprobación de todos los resultados x86-64 requiere un entorno con long de 64 bits, como el entorno GCC habitual del laboratorio.

Se permiten espacios entre los componentes y al final. El destino debe comenzar con t y contener al menos un dígito. Las cadenas recibidas deben terminar en nulo.

```c
#include "api_sesion31.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>

static void espacios(const char **p) {
    while (isspace((unsigned char)**p)) {
        ++*p;
    }
}

const char *mnemonico(char op) {
    switch (op) {
        case '+': return "addq";
        case '-': return "subq";
        case '*': return "imulq";
        default:  return "nop";
    }
}

static int leer_entero(const char **p, int64_t *valor) {
    espacios(p);

    const char *inicio = *p;

    if (*inicio == '+' || *inicio == '-') {
        ++inicio;
    }

    if (*inicio < '0' || *inicio > '9') {
        return 0;
    }

    errno = 0;

    char *fin;
    long long numero = strtoll(*p, &fin, 10);

    if (errno == ERANGE ||
        numero < INT64_MIN || numero > INT64_MAX) {
        return 0;
    }

    *valor = (int64_t)numero;
    *p = fin;

    return 1;
}

static long operar(int64_t a, char op, int64_t b) {
    uint64_t x = (uint64_t)a;
    uint64_t y = (uint64_t)b;
    uint64_t bits;

    switch (op) {
        case '+': bits = x + y; break;
        case '-': bits = x - y; break;
        case '*': bits = x * y; break;
        default: return 0;
    }

    int64_t valor;

    if (bits <= INT64_MAX) {
        valor = (int64_t)bits;
    } else {
        valor = -1 - (int64_t)(UINT64_MAX - bits);
    }

    if (valor < LONG_MIN || valor > LONG_MAX) {
        return 0;
    }

    return (long)valor;
}

long ejecutar_tac(const char *tac) {
    if (tac == NULL) return 0;

    const char *p = tac;

    espacios(&p);

    if (*p != 't') return 0;

    ++p;

    if (*p < '0' || *p > '9') return 0;

    while (*p >= '0' && *p <= '9') {
        ++p;
    }

    espacios(&p);

    if (*p != '=') return 0;

    ++p;

    int64_t a;
    int64_t b;

    if (!leer_entero(&p, &a)) return 0;

    espacios(&p);

    char op = *p;

    if (op != '+' && op != '-' && op != '*') {
        return 0;
    }

    ++p;

    if (!leer_entero(&p, &b)) return 0;

    espacios(&p);

    if (*p != '\0') return 0;

    return operar(a, op, b);
}
```

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal

| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 y bibliotecas estándar. El harness utiliza GCC con `-std=c11 -Wall -Wextra -Werror`. |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores. |
| **Especificación (E)** | Sintaxis estándar de ensamblador GNU. Asociar operadores con mnemónicos AT&T y evaluar TAC completo mediante conversión decimal manual y aritmética modular de 64 bits. |
| **Output (O)** | Solo código modular y análisis de complejidad. |

### 2.2 Prompt Estructurado

```text
Contexto:
Implementa un módulo C que incluya api_sesion31.h.
El harness utiliza -std=c11 -Wall -Wextra -Werror.
Las cadenas recibidas terminan en nulo.

Rol:
Actúa como ingeniero de software de sistemas y compiladores.

Especificación:
Conserva las firmas:
const char *mnemonico(char op);
long ejecutar_tac(const char *tac);

Implementa mnemonico mediante una tabla:
+ devuelve addq.
- devuelve subq.
* devuelve imulq.
Cualquier otro operador devuelve nop.

Analiza la forma tN = A op B.
Exige al menos un dígito después de t.
Acepta espacios entre componentes y al final.
Rechaza texto sobrante, operandos inválidos y operadores desconocidos.
Devuelve cero para TAC NULL o mal formado.

Convierte los operandos decimales manualmente mediante un acumulador
sin signo y comprobaciones previas de rango.
Acepta signo opcional y el rango completo de int64_t.

Ejecuta suma, resta y multiplicación en uint64_t para conservar
los bits bajos de la operación de 64 bits.
Interpreta el resultado como entero con signo.
Si el resultado no cabe en long, devuelve cero como decisión
de adaptación a la interfaz.

Output:
Entrega ia_sesion31_c.c sin main() y explica su complejidad.
```

---

## 3. Código Devuelto por el Modelo

```c
#include "api_sesion31.h"
#include <ctype.h>
#include <limits.h>
#include <stdint.h>

static void espacios(const char **p) {
    while (isspace((unsigned char)**p)) {
        ++*p;
    }
}

const char *mnemonico(char op) {
    static const char operadores[] = {'+', '-', '*'};

    static const char *const instrucciones[] = {
        "addq", "subq", "imulq"
    };

    for (int i = 0; i < 3; ++i) {
        if (operadores[i] == op) {
            return instrucciones[i];
        }
    }

    return "nop";
}

static int leer_entero(const char **p, int64_t *valor) {
    espacios(p);

    int negativo = 0;

    if (**p == '+' || **p == '-') {
        negativo = (**p == '-');
        ++*p;
    }

    if (**p < '0' || **p > '9') {
        return 0;
    }

    uint64_t limite = (uint64_t)INT64_MAX;

    if (negativo) {
        ++limite;
    }

    uint64_t magnitud = 0;

    while (**p >= '0' && **p <= '9') {
        unsigned int digito = (unsigned int)(**p - '0');

        if (magnitud > (limite - digito) / 10) {
            return 0;
        }

        magnitud = magnitud * 10 + digito;
        ++*p;
    }

    if (!negativo) {
        *valor = (int64_t)magnitud;
    } else if (magnitud == (uint64_t)INT64_MAX + 1) {
        *valor = INT64_MIN;
    } else {
        *valor = -(int64_t)magnitud;
    }

    return 1;
}

static long operar(int64_t a, char op, int64_t b) {
    uint64_t x = (uint64_t)a;
    uint64_t y = (uint64_t)b;
    uint64_t bits;

    switch (op) {
        case '+': bits = x + y; break;
        case '-': bits = x - y; break;
        case '*': bits = x * y; break;
        default: return 0;
    }

    int64_t valor;

    if (bits <= INT64_MAX) {
        valor = (int64_t)bits;
    } else {
        valor = -1 - (int64_t)(UINT64_MAX - bits);
    }

    if (valor < LONG_MIN || valor > LONG_MAX) {
        return 0;
    }

    return (long)valor;
}

long ejecutar_tac(const char *tac) {
    if (tac == NULL) return 0;

    const char *p = tac;

    espacios(&p);

    if (*p != 't') return 0;

    ++p;

    if (*p < '0' || *p > '9') return 0;

    while (*p >= '0' && *p <= '9') {
        ++p;
    }

    espacios(&p);

    if (*p != '=') return 0;

    ++p;

    int64_t a;
    int64_t b;

    if (!leer_entero(&p, &a)) return 0;

    espacios(&p);

    char op = *p;

    if (op != '+' && op != '-' && op != '*') {
        return 0;
    }

    ++p;

    if (!leer_entero(&p, &b)) return 0;

    espacios(&p);

    if (*p != '\0') return 0;

    return operar(a, op, b);
}
```

`mnemonico` tiene tiempo `O(1)` y espacio auxiliar `O(1)`, porque revisa un conjunto fijo de tres operadores.

Sea `L` la longitud del TAC. `ejecutar_tac` tiene tiempo `O(L)` y espacio auxiliar `O(1)` en ambas implementaciones. El análisis recorre la cadena y la operación aritmética utiliza un número constante de pasos.

Artesano delega la conversión decimal en strtoll. La versión de IA acumula los dígitos y comprueba el rango manualmente.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)

*Pruebas ejecutadas:* Ejecución de operaciones aritméticas en CPU

Ambas implementaciones se compilaron con MSVC en modo C11 y las opciones `/W4 /WX`. Las dos superaron los seis casos del harness original y terminaron con código de salida cero.

También se ejecutaron pruebas complementarias del mnemónico de resta, TAC NULL, destino inválido, ausencia del signo igual, texto sobrante, operandos con sufijos y operadores desconocidos.

Se comprobaron además operandos negativos, signo positivo explícito, espacios, destino con varios dígitos, números fuera del rango de 64 bits y operaciones con desbordamiento modular. La multiplicación `9223372036854775807 * 2` produjo `-2`. Los resultados fuera del rango de long devolvieron cero según la adaptación indicada. Todas las comprobaciones terminaron correctamente.

Queda pendiente repetir las pruebas con GCC en un entorno con long de 64 bits y comparar los resultados contra instrucciones x86-64 ejecutadas directamente. Las pruebas actuales evalúan las funciones C que modelan esas operaciones.

### Salida del harness

Salida obtenida en ambas implementaciones, presentada hasta el total. El programa imprime después su mensaje de cierre.

```text
=== AUDITORIA SESION 31 - Mapeo de TAC a instrucciones mov/add/sub ===
Caso                               esperado:              obtenido:              resultado
[ 1] mnemonico('+')                     esperado: addq         obtenido: addq         OK
[ 2] mnemonico('*')                     esperado: imulq        obtenido: imulq        OK
[ 3] mnemonico('?')                     esperado: nop          obtenido: nop          OK
[ 4] ejecutar_tac("t0 = 4 + 5")         esperado: 9            obtenido: 9            OK
[ 5] ejecutar_tac("t1 = 10 - 25")       esperado: -15          obtenido: -15          OK
[ 6] ejecutar_tac("t2 = 7 * 6")         esperado: 42           obtenido: 42           OK

RESULTADO: 6/6 pruebas superadas
```

La revisión confirmó recorridos sobre cadenas terminadas en nulo, conversión de caracteres a unsigned char antes de isspace y ausencia de reservas dinámicas. Las operaciones aritméticas utilizan enteros sin signo para evitar desbordamiento con signo en C.

* [x] Caso base y límites superados sin *Crash*.
* [x] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

### Reporte Crítico

*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*

> El harness original deja sin comprobar instrucciones que comienzan correctamente pero contienen texto sobrante. Una implementación que revise únicamente la cantidad de conversiones podría aceptar `"t0 = 1 + 2 resto"` y devolver tres. Se agregó esa prueba y ambas versiones devolvieron cero al detectar que la cadena continuaba después del segundo operando.
>
> También se verificó el desbordamiento modular mediante una multiplicación cuyo resultado de 64 bits interpretado con signo es menos dos. Las versiones realizaron la operación con uint64_t y obtuvieron el resultado esperado sin desbordamiento con signo en C.
>
> La versión de IA entregada ya contempla estas condiciones. La limitación pendiente es verificar los resultados que requieren long de 64 bits en el entorno GCC del laboratorio.

---

**Firma digital:** [mi usuario de GitHub]
