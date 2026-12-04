# Bitácora de Requerimientos y Auditoría IA — Sesión 04
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Anatomía de un Árbol Sintáctico (AST)  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Estructura de nodo binario (ASTNode)  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> La versión Artesano existente es una referencia asistida por IA. La dificultad técnica es respetar el orden de los hijos y distinguir hojas numéricas de operaciones al construir y recorrer el árbol. [Archivo Artesano](../laboratorios/sesion04/artesano_sesion04_c.c)

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C11 con GCC y biblioteca estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | AST con nodos numéricos y binarios para `+`, `-` y `*` |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Implementa las tres funciones declaradas en api_sesion04.h. Reserva los
nodos en el heap y conserva el orden de los hijos y el tipo de cada nodo.
Evalúa ambos hijos antes de aplicar +, - o *. Devuelve -1 para una raíz
nula. Separa el estado interno del valor calculado, pues -1 es un resultado
válido. Comprueba que el resultado cabe en int antes de convertirlo.
Entrega el módulo C sin main, con su análisis de tiempo y espacio.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion04.h"
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

ASTNode *crear_numero(int v)
{
    ASTNode *n = malloc(sizeof(ASTNode));

    if (n == NULL) {
        return NULL;
    }

    n->tipo = NODO_NUM;
    n->valor = v;
    n->op = '\0';
    n->izq = NULL;
    n->der = NULL;

    return n;
}

ASTNode *crear_binario(char op, ASTNode *izq, ASTNode *der)
{
    ASTNode *n;

    if (op != '+' && op != '-' && op != '*') {
        return NULL;
    }

    if (izq == NULL || der == NULL) {
        return NULL;
    }

    n = malloc(sizeof(ASTNode));

    if (n == NULL) {
        return NULL;
    }

    n->tipo = NODO_BINOP;
    n->valor = 0;
    n->op = op;
    n->izq = izq;
    n->der = der;

    return n;
}

/* Separa el estado de la evaluación de valores válidos como -1. */
static bool evaluar_nodo(const ASTNode *n, int *valor)
{
    if (n == NULL) return false;
    if (n->tipo == NODO_NUM) {
        *valor = n->valor;
        return true;
    }
    if (n->tipo != NODO_BINOP) return false;

    int izq, der;
    if (!evaluar_nodo(n->izq, &izq) || !evaluar_nodo(n->der, &der)) {
        return false;
    }

    int64_t resultado;
    switch (n->op) {
        case '+': resultado = (int64_t)izq + der; break;
        case '-': resultado = (int64_t)izq - der; break;
        case '*': resultado = (int64_t)izq * der; break;
        default: return false;
    }
    if (resultado < INT_MIN || resultado > INT_MAX) return false;
    *valor = (int)resultado;
    return true;
}

int evaluar(ASTNode *n)
{
    int valor;
    return evaluar_nodo(n, &valor) ? valor : -1;
}
```

Crear un nodo cuesta O(1). Evaluar un árbol de `n` nodos y altura `h` cuesta O(n) en tiempo y O(h) en pila. En el entorno probado, `int` es de 32 bits y `int64_t` permite comprobar el rango antes de convertir el resultado.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Árbol vacío, evaluación y estructura de nodos, y resultado intermedio negativo.

### Salida del harness
Ejecutado en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror`.

**Artesano**

```text
=== AUDITORIA SESION 04 - Nodo binario de AST ===
Caso                               esperado:              obtenido:              resultado
[ 1] evaluar(nodo 42)                   esperado: 42           obtenido: 42           OK
[ 2] evaluar(3+5*2)                     esperado: 13           obtenido: 13           OK
[ 3] hijo izquierdo de (* 5 2)          esperado: 5            obtenido: 5            OK
[ 4] operador guardado                  esperado: *            obtenido: *            OK
[ 5] evaluar(NULL)                      esperado: -1           obtenido: -1           OK
[ 6] evaluar(10-4)                      esperado: 6            obtenido: 6            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion04.md
```

**Científico**

```text
=== AUDITORIA SESION 04 - Nodo binario de AST ===
Caso                               esperado:              obtenido:              resultado
[ 1] evaluar(nodo 42)                   esperado: 42           obtenido: 42           OK
[ 2] evaluar(3+5*2)                     esperado: 13           obtenido: 13           OK
[ 3] hijo izquierdo de (* 5 2)          esperado: 5            obtenido: 5            OK
[ 4] operador guardado                  esperado: *            obtenido: *            OK
[ 5] evaluar(NULL)                      esperado: -1           obtenido: -1           OK
[ 6] evaluar(10-4)                      esperado: 6            obtenido: 6            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion04.md
```

Prueba adicional ejecutada contra ambas implementaciones.

```text
artesano: OK: (3 - 4) * 2 = -2
ia: OK: (3 - 4) * 2 = -2
```

* [x] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

El harness oficial no libera los árboles que construye. Queda pendiente la verificación dinámica de fugas. El caso adicional usa nodos automáticos.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> Identifiqué por revisión que Científico confundía `-1`, un resultado válido, con un error devuelto por un hijo. Separé ambos mediante un estado booleano interno y un parámetro para el valor. En Colab comprobé que ambas versiones devuelven `-1` para `3 - 4` y `-2` para `(3 - 4) * 2`. El caso 5 oficial confirmó además que `evaluar(NULL)` devuelve `-1` sin fallo.

---
**Firma digital:** `j3sus55`
