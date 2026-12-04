# Bitácora de Requerimientos y Auditoría IA — Sesión 07
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Evaluación de Expresiones Aritméticas  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Evaluador recursivo de operaciones  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> Artesano es una referencia asistida por IA que comparte un estado de error entre llamadas recursivas. La dificultad está en distinguir el cero válido del valor devuelto al fallar y cortar el recorrido cuando falla un hijo. [Archivo Artesano](../laboratorios/sesion07/artesano_sesion07_c.c)

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C11 con GCC y biblioteca estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Valida los nodos, detecta división y módulo por cero y propaga el primer error. |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Implementa evaluar(ASTNode *n, int *error) con api_sesion07.h.
Devuelve el valor y el estado de cada llamada interna en una estructura.
Evalúa primero el hijo izquierdo y propaga su error de inmediato. Haz
lo mismo con el derecho antes de aplicar +, -, *, / o %. Valida el divisor
antes de / y %. Usa error 1 para divisor cero y 2 para nodos inválidos
o resultados fuera del rango int. Conserva la firma pública y entrega
el módulo sin main con un análisis de complejidad.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion07.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    int valor;
    int error;
} Resultado;

static Resultado evaluar_interno(const ASTNode *n) {
    if (n == NULL) return (Resultado){0, 2};
    if (n->tipo == NODO_NUM) return (Resultado){n->valor, 0};
    if (n->tipo != NODO_BINOP) return (Resultado){0, 2};

    Resultado izq = evaluar_interno(n->izq);
    if (izq.error) return izq;
    Resultado der = evaluar_interno(n->der);
    if (der.error) return der;

    int64_t a = izq.valor;
    int64_t b = der.valor;
    int64_t valor;
    switch (n->op) {
        case '+': valor = a + b; break;
        case '-': valor = a - b; break;
        case '*': valor = a * b; break;
        case '/':
            if (b == 0) return (Resultado){0, 1};
            valor = a / b;
            break;
        case '%':
            if (b == 0) return (Resultado){0, 1};
            valor = a % b;
            break;
        default: return (Resultado){0, 2};
    }
    if (valor < INT_MIN || valor > INT_MAX) return (Resultado){0, 2};
    return (Resultado){(int)valor, 0};
}

int evaluar(ASTNode *n, int *error) {
    Resultado r = evaluar_interno(n);
    if (error != NULL) *error = r.error;
    return r.valor;
}
```

Con `n` nodos y altura `h`, ambas versiones usan O(n) de tiempo en el peor caso y O(h) de pila. Trabajan con árboles finitos y acíclicos. En Colab, `int` tiene 32 bits y `int64_t` permite comprobar el rango antes de convertir el resultado.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Expresiones aritméticas, división y módulo por cero, árbol nulo y propagación del primer error al padre.

### Salida del harness
Ejecuté el harness oficial en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror`.

**Artesano**

```text
=== AUDITORIA SESION 07 - Evaluador recursivo con deteccion de errores ===
Caso                               esperado:              obtenido:              resultado
[ 1] (2+3)*4                            esperado: 20           obtenido: 20           OK
[ 2] 7/0 -> error 1                     esperado: 1            obtenido: 1            OK
[ 3] 7%0 -> error 1                     esperado: 1            obtenido: 1            OK
[ 4] arbol NULL -> error 2              esperado: 2            obtenido: 2            OK
[ 5] 10-2-3                             esperado: 5            obtenido: 5            OK
[ 6] (8/2)+1                            esperado: 5            obtenido: 5            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion07.md
```

**Científico**

```text
=== AUDITORIA SESION 07 - Evaluador recursivo con deteccion de errores ===
Caso                               esperado:              obtenido:              resultado
[ 1] (2+3)*4                            esperado: 20           obtenido: 20           OK
[ 2] 7/0 -> error 1                     esperado: 1            obtenido: 1            OK
[ 3] 7%0 -> error 1                     esperado: 1            obtenido: 1            OK
[ 4] arbol NULL -> error 2              esperado: 2            obtenido: 2            OK
[ 5] 10-2-3                             esperado: 5            obtenido: 5            OK
[ 6] (8/2)+1                            esperado: 5            obtenido: 5            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion07.md
```

Prueba adicional de propagación.

```text
artesano: OK: el padre conserva el error 1 del hijo izquierdo.
ia: OK: el padre conserva el error 1 del hijo izquierdo.
```

* [x] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

Por revisión, ambas versiones validan los nodos antes de acceder a sus campos y carecen de asignaciones dinámicas. No se ejecutaron sanitizadores ni pruebas de profundidad extrema.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> Ambas implementaciones ya propagaban el primer error. Para comprobarlo, construí un nodo padre con `7 / 0` a la izquierda y un hijo `NULL` a la derecha. Si se evaluara el derecho y se sobrescribiera el error, aparecería el código `2`. En Colab ambas versiones devolvieron `0` con error `1`, el código de la división por cero. El retorno temprano también se confirmó revisando el código.

---
**Firma digital:** `j3sus55`
