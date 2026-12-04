# Bitácora de Requerimientos y Auditoría IA — Sesión 10
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Hito 1: Mini-Evaluador de Expresiones  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Integración AST y Tipado Estático  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> Artesano es una referencia asistida por IA. La dificultad es resolver primero las operaciones de mayor precedencia, respetar el agrupamiento y detectar operandos ausentes antes de operar. Esta versión conserva un umbral de precedencia. [Archivo Artesano](../laboratorios/sesion10/artesano_sesion10_c.c)

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C11 con GCC y biblioteca estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Enteros decimales, espacios, paréntesis y operaciones binarias con precedencia. Error 1 para división entre cero. Error 2 para entrada inválida. |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Implementa evaluar_expresion según api_sesion10.h. Separa el análisis
en primaria para enteros y paréntesis, termino para multiplicación y
división, y expr para suma y resta. Respeta la asociatividad izquierda,
consume toda la entrada y rechaza variables y menos unario. Usa error 1
para división entre cero y error 2 para sintaxis inválida o desbordamiento
de long. Entrega el módulo sin main y su complejidad.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion10.h"

#include <ctype.h>
#include <limits.h>
#include <stdlib.h>

typedef struct {
    const char *s;
    int error;
} Parser;

static long expr(Parser *p);

static void saltar(Parser *p) {
    while (isspace((unsigned char)*p->s)) {
        ++p->s;
    }
}

static long primaria(Parser *p) {
    saltar(p);
    if (*p->s == '(') {
        ++p->s;
        long valor = expr(p);
        saltar(p);
        if (p->error == 0) {
            if (*p->s == ')') {
                ++p->s;
            } else {
                p->error = 2;
            }
        }
        return valor;
    }

    if (*p->s < '0' || *p->s > '9') {
        p->error = 2;
        return 0;
    }

    long valor = 0;
    while (*p->s >= '0' && *p->s <= '9') {
        int digito = *p->s++ - '0';
        if (valor > (LONG_MAX - digito) / 10) {
            p->error = 2;
            return 0;
        }
        valor = valor * 10 + digito;
    }
    return valor;
}

static int desborda_producto(long a, long b) {
    if (a > 0) {
        return b > LONG_MAX / a || b < LONG_MIN / a;
    }
    if (a < 0) {
        return (b > 0 && a < LONG_MIN / b)
            || (b < 0 && a < LONG_MAX / b);
    }
    return 0;
}

static long termino(Parser *p) {
    long valor = primaria(p);
    while (p->error == 0) {
        saltar(p);
        char op = *p->s;
        if (op != '*' && op != '/') {
            break;
        }
        ++p->s;
        long derecho = primaria(p);
        if (p->error != 0) {
            break;
        }
        if (op == '*') {
            if (desborda_producto(valor, derecho)) {
                p->error = 2;
                break;
            }
            valor *= derecho;
        } else {
            if (derecho == 0) {
                p->error = 1;
                break;
            }
            if (valor == LONG_MIN && derecho == -1) {
                p->error = 2;
                break;
            }
            valor /= derecho;
        }
    }
    return valor;
}

static long expr(Parser *p) {
    long valor = termino(p);
    while (p->error == 0) {
        saltar(p);
        char op = *p->s;
        if (op != '+' && op != '-') {
            break;
        }
        ++p->s;
        long derecho = termino(p);
        if (p->error != 0) {
            break;
        }
        if (op == '+') {
            if ((derecho > 0 && valor > LONG_MAX - derecho)
                || (derecho < 0 && valor < LONG_MIN - derecho)) {
                p->error = 2;
                break;
            }
            valor += derecho;
        } else {
            if ((derecho > 0 && valor < LONG_MIN + derecho)
                || (derecho < 0 && valor > LONG_MAX + derecho)) {
                p->error = 2;
                break;
            }
            valor -= derecho;
        }
    }
    return valor;
}

long evaluar_expresion(const char *fuente, int *error) {
    Parser p = {fuente, 0};
    long valor = 0;
    if (fuente == NULL) {
        p.error = 2;
    } else {
        valor = expr(&p);
        saltar(&p);
        if (p.error == 0 && *p.s != '\0') {
            p.error = 2;
        }
    }
    if (error != NULL) {
        *error = p.error;
    }
    return p.error == 0 ? valor : 0;
}
```

Ambos analizadores usan O(n) de tiempo para `n` caracteres y O(1 + p) de pila, donde `p` es la profundidad de anidamiento de paréntesis. La gramática tiene dos niveles fijos de precedencia.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Precedencia, paréntesis, división entre cero, sintaxis inválida, espacios y resta con resultado negativo.

### Salida del harness
Ejecuté el harness oficial en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror`.

**Artesano**

```text
=== AUDITORIA SESION 10 - Mini-evaluador de expresiones (Hito 1) ===
Caso                               esperado:              obtenido:              resultado
[ 1] "2+3*4"                            esperado: 14           obtenido: 14           OK
[ 2] "(2+3)*4"                          esperado: 20           obtenido: 20           OK
[ 3] "10/0" -> error 1                  esperado: 1            obtenido: 1            OK
[ 4] "2+" -> error 2                    esperado: 2            obtenido: 2            OK
[ 5] "  7 "                             esperado: 7            obtenido: 7            OK
[ 6] "5-10"                             esperado: -5           obtenido: -5           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion10.md
```

**Científico**

```text
=== AUDITORIA SESION 10 - Mini-evaluador de expresiones (Hito 1) ===
Caso                               esperado:              obtenido:              resultado
[ 1] "2+3*4"                            esperado: 14           obtenido: 14           OK
[ 2] "(2+3)*4"                          esperado: 20           obtenido: 20           OK
[ 3] "10/0" -> error 1                  esperado: 1            obtenido: 1            OK
[ 4] "2+" -> error 2                    esperado: 2            obtenido: 2            OK
[ 5] "  7 "                             esperado: 7            obtenido: 7            OK
[ 6] "5-10"                             esperado: -5           obtenido: -5           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion10.md
```

* [x] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

Por revisión, ambas implementaciones carecen de asignaciones dinámicas. Esta ejecución no usó sanitizadores ni probó niveles extremos de anidamiento.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> El caso borde es `2+`, que termina justo donde falta un operando. Ambas versiones ya detectaban que el fin de cadena no es una primaria válida y devolvían el código de sintaxis `2`. Lo comprobé con el caso 4 del harness en Colab. El caso 3 comprobó además que `10/0` produce el código `1` en ambas versiones.

---
**Firma digital:** `j3sus55`
