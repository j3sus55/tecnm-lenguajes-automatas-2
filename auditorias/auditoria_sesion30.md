# Bitácora de Requerimientos y Auditoría IA — Sesión 30
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Hito 3: Generador de TAC End-to-End  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Traductor completo de AST a TAC  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> La dificultad consiste en decidir, al regresar de cada subárbol, si el padre recibirá un literal, una variable o un temporal. En `x + 2 * 3`, la multiplicación se convierte en `6` y la suma debe usar `_t0`, porque la multiplicación plegada no consume un temporal. Si una identidad elimina instrucciones provisionales, hay que recuperar su numeración. También hay que distinguir las instrucciones descartables de una división que debe llegar al backend, incluso si el resultado de la expresión que la contiene se simplifica.

**`artesano_sesion30_c.c` — implementación de referencia asistida por IA.** Recorre el árbol en postorden mediante recursión y guarda el contador de instrucciones al entrar en cada nodo binario.

Se usa el `Nodo` de la cabecera. Los tipos `N`, `V` y `B` representan número, variable y operación binaria. Se supone un árbol finito y acíclico, nombres de variables que dejan `_t0`, `_t1`, etc. reservados para el emisor, y búferes válidos sin solapamiento entre sí ni con el árbol. Los números son enteros decimales completos con signo inicial opcional y rango `long long`. Se implementan `+`, `-`, `*` y `/`, con división entera hacia cero. Las expresiones son puras. Para descartar código por `x * 0`, se asume que `+`, `-` y `*` con operandos variables no producen excepciones observables en el backend. Se conservan las divisiones pendientes y las operaciones constantes cuyo resultado queda fuera de rango.

Como convención para los errores que el laboratorio deja abiertos, ambas funciones devuelven `-1` ante entrada inválida o capacidad insuficiente. Si `resultado` es utilizable, queda vacío en caso de error. Solo el prefijo indicado por un retorno no negativo forma parte del TAC válido. Las filas pueden contener escrituras provisionales dentro de `max`, incluso fuera de ese prefijo o tras un error. Con `max == 0`, se permite `lineas == NULL`.

```c
#include "api_sesion30.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char texto[32];
    long long numero;
    int constante;
    int pendiente;
} Valor;

static int hoja(const Nodo *n, Valor *v)
{
    const char *fin = memchr(n->valor, '\0', sizeof n->valor);
    if (!fin || fin == n->valor || (n->tipo != 'N' && n->tipo != 'V'))
        return 0;
    *v = (Valor){0};
    memcpy(v->texto, n->valor, (size_t)(fin - n->valor) + 1);
    if (n->tipo == 'V')
        return 1;

    const char *p = v->texto;
    p += *p == '+' || *p == '-';
    if (*p < '0' || *p > '9')
        return 0;
    char *resto;
    errno = 0;
    v->numero = strtoll(v->texto, &resto, 10);
    v->constante = errno != ERANGE && *resto == '\0';
    return v->constante;
}

static int calcular(char op, long long a, long long b, long long *r)
{
    switch (op) {
    case '+':
        if ((b > 0 && a > LLONG_MAX - b) || (b < 0 && a < LLONG_MIN - b))
            return 0;
        *r = a + b;
        return 1;
    case '-':
        if ((b > 0 && a < LLONG_MIN + b) || (b < 0 && a > LLONG_MAX + b))
            return 0;
        *r = a - b;
        return 1;
    case '*':
        if (a > 0 && (b > LLONG_MAX / a || b < LLONG_MIN / a))
            return 0;
        if (a < 0 && ((b > 0 && a < LLONG_MIN / b) ||
                      (b < 0 && a < LLONG_MAX / b)))
            return 0;
        *r = a * b;
        return 1;
    case '/':
        if (b == 0 || (b == -1 && a < -LLONG_MAX))
            return 0;
        *r = a / b;
        return 1;
    default:
        return 0;
    }
}

static int combinar(char op, Valor a, Valor b, size_t inicio, Valor *v,
                    char lineas[][64], int max, size_t *usadas)
{
    if (op == '\0' || !strchr("+-*/", op))
        return 0;
    *v = (Valor){0};
    if (a.constante && b.constante && calcular(op, a.numero, b.numero, &v->numero)) {
        v->constante = 1;
        v->pendiente = a.pendiente || b.pendiente;
        snprintf(v->texto, sizeof v->texto, "%lld", v->numero);
    } else if (b.constante && ((op == '+' && b.numero == 0) ||
                               (op == '*' && b.numero == 1))) {
        *v = a;
        v->pendiente |= b.pendiente;
    } else if (b.constante && op == '*' && b.numero == 0) {
        if (!a.pendiente && !b.pendiente)
            *usadas = inicio;
        v->constante = 1;
        v->pendiente = a.pendiente || b.pendiente;
        v->texto[0] = '0';
    } else {
        v->pendiente = a.pendiente || b.pendiente || op == '/' ||
                       (a.constante && b.constante);
        int largo = snprintf(v->texto, sizeof v->texto, "_t%zu", *usadas);
        if (largo < 0 || (size_t)largo >= sizeof v->texto)
            return 0;
        if (*usadas < (size_t)max) {
            largo = snprintf(lineas[*usadas], 64, "%s = %s %c %s",
                             v->texto, a.texto, op, b.texto);
            if (largo < 0 || largo >= 64)
                return 0;
        }
        ++*usadas;
    }
    return 1;
}

static int visitar(const Nodo *n, Valor *v, char lineas[][64],
                   int max, size_t *usadas)
{
    if (!n)
        return 0;
    if (n->tipo != 'B')
        return hoja(n, v);

    size_t inicio = *usadas;
    Valor a, b;
    return visitar(n->izq, &a, lineas, max, usadas) &&
           visitar(n->der, &b, lineas, max, usadas) &&
           combinar(n->op, a, b, inicio, v, lineas, max, usadas);
}

int generar_tac_opt(const Nodo *raiz, char lineas[][64], int max,
                    char *resultado, int cap)
{
    if (!resultado || cap <= 0)
        return -1;
    resultado[0] = '\0';
    if (max < 0 || (max > 0 && !lineas))
        return -1;

    Valor final;
    size_t usadas = 0;
    if (!visitar(raiz, &final, lineas, max, &usadas) ||
        usadas > (size_t)max || strlen(final.texto) >= (size_t)cap)
        return -1;

    memcpy(resultado, final.texto, strlen(final.texto) + 1);
    return (int)usadas;
}
```

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | Track C con `api_sesion30.h` y su estructura `Nodo`, que contiene `tipo`, `op`, `valor[16]`, `izq` y `der`. El TAC se escribe en filas de 64 bytes. El laboratorio compila con GCC y `-std=c11 -Wall -Wextra -Werror`. |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores que integra la traducción de un AST a TAC con el plegado de constantes. |
| **Especificación (E)** | Plegar las operaciones con operandos numéricos conocidos y resolver `x + 0`, `x * 1` y `x * 0`. Conservar la división entre cero como instrucción para el backend. Emitir las operaciones restantes en orden de dependencias con temporales `_t0`, `_t1`, etc. Devolver el número de filas válidas y escribir en `resultado` el literal, la variable o el temporal donde queda el valor final. |
| **Output (O)** | Código completo de `ia_sesion30_c.c`, con la firma de la cabecera, sin `main()` y con análisis de tiempo y espacio auxiliar. |

### 2.2 Prompt Estructurado
```text
Contexto
Implementa la traducción de AST a TAC optimizado de la sesión 30 en C.
Incluye "api_sesion30.h". Usa su estructura Nodo sin modificarla:
tipo y op son char, valor es char[16] e izq y der son punteros a Nodo.
El laboratorio compila con GCC y -std=c11 -Wall -Wextra -Werror.

Rol
Actúa como ingeniero de software de sistemas y compiladores.

Especificación
Respeta exactamente esta firma:

int generar_tac_opt(const Nodo *raiz, char lineas[][64], int max, char *resultado, int cap);

Procesa hojas N numéricas, hojas V de variable y nodos B binarios.
Visita primero el hijo izquierdo y después el derecho. Pliega las
operaciones con dos operandos numéricos conocidos. Resuelve x + 0,
x * 1 y x * 0 sin emitir la operación de identidad. Emite la división
entre cero como TAC para el backend, aunque una identidad superior
simplifique el valor final. Numera las operaciones conservadas a
partir de _t0, en orden de dependencias. Escribe el literal, la variable
o el temporal final en resultado y devuelve el número de filas válidas.

Para los aspectos abiertos, usa enteros decimales de rango long long
con signo inicial opcional y sin caracteres sobrantes. Implementa
+, -, * y /. La división entera trunca hacia cero. Deja en el TAC
las divisiones pendientes y las operaciones constantes fuera de rango.
Supón expresiones puras y que +, - y * con operandos variables no
producen excepciones observables en el backend. Reserva los nombres
_t0, _t1, etc. para el emisor.

Supón un árbol finito y acíclico y búferes válidos sin solapamiento.
Respeta max filas de 64 bytes y cap bytes en resultado, incluido su
terminador. Devuelve -1 ante entrada inválida o capacidad insuficiente.
Si resultado es utilizable, déjalo vacío en caso de error. Con max
igual a cero, permite lineas igual a NULL. Solo cuenta como TAC el
prefijo indicado por un retorno no negativo.

Output
Entrega ia_sesion30_c.c completo, sin main() y con la biblioteca
estándar. Usa un recorrido iterativo en postorden con una pila explícita
de marcos que crezca según la profundidad. Libera la pila al terminar.
Incluye el análisis de complejidad temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion30.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char texto[32];
    long long numero;
    int constante;
    int pendiente;
} Valor;

static int hoja(const Nodo *n, Valor *v)
{
    const char *fin = memchr(n->valor, '\0', sizeof n->valor);
    if (!fin || fin == n->valor || (n->tipo != 'N' && n->tipo != 'V'))
        return 0;
    *v = (Valor){0};
    memcpy(v->texto, n->valor, (size_t)(fin - n->valor) + 1);
    if (n->tipo == 'V')
        return 1;

    const char *p = v->texto;
    p += *p == '+' || *p == '-';
    if (*p < '0' || *p > '9')
        return 0;
    char *resto;
    errno = 0;
    v->numero = strtoll(v->texto, &resto, 10);
    v->constante = errno != ERANGE && *resto == '\0';
    return v->constante;
}

static int calcular(char op, long long a, long long b, long long *r)
{
    switch (op) {
    case '+':
        if ((b > 0 && a > LLONG_MAX - b) || (b < 0 && a < LLONG_MIN - b))
            return 0;
        *r = a + b;
        return 1;
    case '-':
        if ((b > 0 && a < LLONG_MIN + b) || (b < 0 && a > LLONG_MAX + b))
            return 0;
        *r = a - b;
        return 1;
    case '*':
        if (a > 0 && (b > LLONG_MAX / a || b < LLONG_MIN / a))
            return 0;
        if (a < 0 && ((b > 0 && a < LLONG_MIN / b) ||
                      (b < 0 && a < LLONG_MAX / b)))
            return 0;
        *r = a * b;
        return 1;
    case '/':
        if (b == 0 || (b == -1 && a < -LLONG_MAX))
            return 0;
        *r = a / b;
        return 1;
    default:
        return 0;
    }
}

static int combinar(char op, Valor a, Valor b, size_t inicio, Valor *v,
                    char lineas[][64], int max, size_t *usadas)
{
    if (op == '\0' || !strchr("+-*/", op))
        return 0;
    *v = (Valor){0};
    if (a.constante && b.constante && calcular(op, a.numero, b.numero, &v->numero)) {
        v->constante = 1;
        v->pendiente = a.pendiente || b.pendiente;
        snprintf(v->texto, sizeof v->texto, "%lld", v->numero);
    } else if (b.constante && ((op == '+' && b.numero == 0) ||
                               (op == '*' && b.numero == 1))) {
        *v = a;
        v->pendiente |= b.pendiente;
    } else if (b.constante && op == '*' && b.numero == 0) {
        if (!a.pendiente && !b.pendiente)
            *usadas = inicio;
        v->constante = 1;
        v->pendiente = a.pendiente || b.pendiente;
        v->texto[0] = '0';
    } else {
        v->pendiente = a.pendiente || b.pendiente || op == '/' ||
                       (a.constante && b.constante);
        int largo = snprintf(v->texto, sizeof v->texto, "_t%zu", *usadas);
        if (largo < 0 || (size_t)largo >= sizeof v->texto)
            return 0;
        if (*usadas < (size_t)max) {
            largo = snprintf(lineas[*usadas], 64, "%s = %s %c %s",
                             v->texto, a.texto, op, b.texto);
            if (largo < 0 || largo >= 64)
                return 0;
        }
        ++*usadas;
    }
    return 1;
}

typedef struct {
    const Nodo *nodo;
    Valor izquierda;
    size_t inicio;
    int fase;
} Marco;

static int apilar(Marco **pila, size_t *altura, size_t *capacidad,
                  const Nodo *nodo, size_t inicio)
{
    if (!nodo)
        return 0;
    if (*altura == *capacidad) {
        if (*capacidad > ((size_t)-1) / sizeof **pila / 2)
            return 0;
        size_t nueva = *capacidad ? *capacidad * 2 : 1;
        Marco *memoria = realloc(*pila, nueva * sizeof **pila);
        if (!memoria)
            return 0;
        *pila = memoria;
        *capacidad = nueva;
    }
    Marco marco = {0};
    marco.nodo = nodo;
    marco.inicio = inicio;
    (*pila)[(*altura)++] = marco;
    return 1;
}

int generar_tac_opt(const Nodo *raiz, char lineas[][64], int max,
                    char *resultado, int cap)
{
    if (!resultado || cap <= 0)
        return -1;
    resultado[0] = '\0';
    if (max < 0 || (max > 0 && !lineas))
        return -1;

    Marco *pila = NULL;
    size_t altura = 0, capacidad = 0, usadas = 0;
    Valor v = {0};
    int bien = apilar(&pila, &altura, &capacidad, raiz, 0);
    while (bien && altura) {
        Marco *m = &pila[altura - 1];
        if (m->nodo->tipo != 'B') {
            bien = hoja(m->nodo, &v);
            --altura;
        } else if (m->fase == 0) {
            m->fase = 1;
            bien = apilar(&pila, &altura, &capacidad, m->nodo->izq, usadas);
        } else if (m->fase == 1) {
            m->izquierda = v;
            m->fase = 2;
            bien = apilar(&pila, &altura, &capacidad, m->nodo->der, usadas);
        } else {
            bien = combinar(m->nodo->op, m->izquierda, v, m->inicio,
                            &v, lineas, max, &usadas);
            --altura;
        }
    }
    free(pila);
    if (!bien || usadas > (size_t)max || strlen(v.texto) >= (size_t)cap)
        return -1;

    memcpy(resultado, v.texto, strlen(v.texto) + 1);
    return (int)usadas;
}
```

Ambas implementaciones recorren en postorden los `n` nodos del árbol y realizan trabajo de tamaño acotado en cada uno. Artesano usa `O(n)` de tiempo y `O(h)` de espacio auxiliar en la pila de llamadas, donde `h` es la altura del AST. El modelo almacena la fase y el resultado izquierdo en marcos explícitos. Su tiempo total también es `O(n)`. El crecimiento geométrico de la pila añade como máximo `O(h)` de trabajo acumulado de copia. Usa `O(h)` de espacio auxiliar en memoria dinámica y `O(1)` de profundidad en la pila de llamadas. Estas cotas excluyen el AST de entrada y los búferes proporcionados por quien llama.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Suite de 5 programas complejos

La línea anterior pertenece a la plantilla. El harness adjunto ejecutó seis verificaciones sobre cuatro formas de AST. Compilé cada implementación por separado con el harness original mediante Microsoft Visual C++ (`cl`, herramientas MSVC 14.51.36231) con `/std:c11 /W4 /WX /utf-8`. Ambas ejecuciones superaron las seis verificaciones y terminaron con código `0`.

Las pruebas complementarias comprobaron la conservación de una división entre cero bajo una multiplicación por cero, el rechazo de una división emitida con `max = 0`, un búfer de resultado demasiado corto, la eliminación de `(x + y) * 0` con cero filas disponibles, la identidad `(x + y) * 1`, un hijo ausente y la conservación de un producto constante fuera de rango. También comprobaron que una fila testigo situada fuera de `max` quedó intacta. Ambos ejecutables complementarios terminaron con código `0`. Quedan pendientes la comprobación dinámica de memoria, una prueba de profundidad extrema y una prueba que inyecte un fallo de `realloc`.

### Salida del harness
La salida de abajo coincide línea por línea con la de las dos celdas del verificador ejecutadas en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror`. Ambas superaron 6/6 pruebas.

Ambas implementaciones produjeron la misma salida.

```text
=== AUDITORIA SESION 30 - AST a TAC optimizado de punta a punta ===
Caso                               esperado:              obtenido:              resultado
[ 1] x + 2 * 3 (linea)                  esperado: _t0 = x + 6  obtenido: _t0 = x + 6  OK
[ 2] x + 2 * 3 (resultado)              esperado: _t0          obtenido: _t0          OK
[ 3] x * y + 2 * 3
     esperado: _t1 = _t0 + 6
     obtenido: _t1 = _t0 + 6
     -> OK
[ 4] todo constante: sin lineas         esperado: 0            obtenido: 0            OK
[ 5] todo constante: resultado          esperado: 45           obtenido: 45           OK
[ 6] x + 0 (identidad)                  esperado: x            obtenido: x            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion30.md
```

* [x] Caso base y límites superados sin *Crash*. **Ejecución.** Ambas versiones completaron el harness y las aserciones de capacidad y aritmética descritas.
* [x] No existen accesos fuera de límites ni *Memory Leaks*. **Revisión de código y ejecución de casos límite.** Revisé las escrituras en `lineas` y `resultado` bajo las precondiciones indicadas. Artesano carece de asignaciones dinámicas. El modelo mantiene el puntero anterior si falla `realloc` y libera la pila después del recorrido, tanto al completar como al detectar un error. Las pruebas verificaron el rechazo de salidas insuficientes y la conservación de la fila testigo.
* [x] La complejidad teórica coincide con la implementada. **Revisión de código.** Cada nodo pasa por un número acotado de fases. El almacenamiento activo depende de la altura del árbol y la pila explícita crece por duplicación.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> El modelo entregado contempla el caso `(10 / -0) * -0`, ausente del harness original. Aplicar `x * 0` permite devolver el literal `0`, pero borrar las instrucciones de sus hijos también borraría la división que el contrato exige enviar al backend. Lo verifiqué en ambas versiones con capacidad para una sola fila. Las aserciones comprobaron que la función devolvió `1`, que la fila válida fue exactamente `_t0 = 10 / -0`, que `resultado` fue `"0"` y que la fila testigo siguiente quedó intacta. El indicador `pendiente` conserva la división y permite omitir la multiplicación.

---
**Firma digital:** `j3sus55`
