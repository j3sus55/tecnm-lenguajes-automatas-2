# Bitácora de Requerimientos y Auditoría IA — Sesión 26
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** TAC para Llamadas a Funciones  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Instrucciones param, call y return  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> La dificultad técnica consiste en coordinar la posición de escritura `*n`, la capacidad disponible y el número real de argumentos. Si `a1` es `NULL` y `a2` está presente, se debe emitir un solo `PARAM`, seguido de `CALL …, 1`. En una llamada anidada, cada invocación agrega sus filas a partir de `*n`, lo que conserva las instrucciones de la llamada interna. Cada fila admite hasta 63 bytes de texto más el terminador `'\0'`.

**`artesano_sesion26_c.c` — implementación de referencia asistida por IA.** Prepara las instrucciones en un arreglo local y las copia al destino cuando comprueba que todas caben.

El laboratorio deja sin definir la convención de éxito y error, el manejo de capacidad insuficiente y el solapamiento de búferes. Ambas versiones adoptan `1` al completar la llamada y `0` al rechazarla por entradas requeridas nulas, índice inválido, espacio insuficiente o una línea demasiado larga. Si se rechaza, se conservan `lineas` y `*n`. Para `emitir_return`, se omite la escritura con destino nulo o capacidad menor o igual a cero y, con capacidad positiva, se escribe un prefijo terminado en `'\0'` si el texto no cabe. Se supone que las cadenas proporcionadas son válidas y están terminadas en `'\0'`, que los destinos tienen las capacidades declaradas y que las entradas de texto se mantienen estables y no se solapan con la memoria que la función modifica.

```c
#include "api_sesion26.h"
#include <stdio.h>
#include <string.h>

int emitir_llamada(char lineas[][64], int max, int *n, const char *funcion,
                   const char *a1, const char *a2, const char *resultado)
{
    char nuevas[3][64] = {{0}};
    int cantidad = (a1 != NULL) + (a2 != NULL);
    int i = 0;
    int longitud;

    if (!lineas || !n || !funcion || *n < 0 || *n > max ||
        max - *n < cantidad + 1)
        return 0;
    if (a1) {
        longitud = snprintf(nuevas[i], 64, "PARAM %s", a1);
        if (longitud < 0 || longitud >= 64)
            return 0;
        ++i;
    }
    if (a2) {
        longitud = snprintf(nuevas[i], 64, "PARAM %s", a2);
        if (longitud < 0 || longitud >= 64)
            return 0;
        ++i;
    }
    longitud = resultado
        ? snprintf(nuevas[i], 64, "%s = CALL %s, %d", resultado, funcion, cantidad)
        : snprintf(nuevas[i], 64, "CALL %s, %d", funcion, cantidad);
    if (longitud < 0 || longitud >= 64)
        return 0;

    memcpy(lineas + *n, nuevas, (size_t)(cantidad + 1) * sizeof nuevas[0]);
    *n += cantidad + 1;
    return 1;
}

void emitir_return(char *dst, int cap, const char *valor)
{
    if (!dst || cap <= 0)
        return;
    if (valor)
        snprintf(dst, (size_t)cap, "RETURN %s", valor);
    else
        snprintf(dst, (size_t)cap, "RETURN");
}
```

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | Track C con `api_sesion26.h`, biblioteca estándar y filas de 64 bytes en `lineas`. El comando del laboratorio usa GCC con `-std=c11 -Wall -Wextra -Werror`. |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores que implementa la emisión de código de tres direcciones (TAC) para llamadas y retornos. |
| **Especificación (E)** | Emitir `PARAM <arg>` por cada argumento distinto de `NULL`, en orden `a1`, `a2`. Agregar `<resultado> = CALL <funcion>, <k>` o `CALL <funcion>, <k>` si `resultado` es `NULL`. `k` es el número de `PARAM` emitidos. Agregar las filas desde `*n` y actualizarlo. Para el retorno, escribir `RETURN <valor>` o `RETURN` si `valor` es `NULL`. |
| **Output (O)** | Código completo de `ia_sesion26_c.c` con las dos firmas de la cabecera, sin `main()`, seguido del análisis de tiempo y espacio auxiliar. |

### 2.2 Prompt Estructurado
```text
Contexto
Implementa el emisor de TAC de la sesión 26 en C. Incluye "api_sesion26.h"
y usa solo la biblioteca estándar. El laboratorio enlaza tu archivo con
harness_sesion26_c.c mediante GCC y -std=c11 -Wall -Wextra -Werror.

Rol
Actúa como ingeniero de software de sistemas y compiladores.

Especificación
Respeta estas firmas exactas:

int emitir_llamada(char lineas[][64], int max, int *n, const char *funcion, const char *a1, const char *a2, const char *resultado);
void emitir_return(char *dst, int cap, const char *valor);

Emite "PARAM <arg>" por cada argumento distinto de NULL, en el orden
a1, a2. Agrega al final "<resultado> = CALL <funcion>, <k>" cuando
resultado tiene valor, o "CALL <funcion>, <k>" cuando es NULL.
Usa como k el número real de PARAM emitidos, incluso si es cero.

Agrega las filas desde *n, dentro de las max filas de 64 bytes, y aumenta
*n en el número de filas agregadas. Conserva las filas anteriores para
que, en f(g(x)), el temporal de g siga disponible como argumento de f.
En emitir_return, escribe "RETURN <valor>" cuando valor no es NULL y
"RETURN" cuando es NULL. Usa cap como capacidad en bytes.

Como convenciones para los puntos que deja abiertos el laboratorio,
retorna 1 al completar la llamada y 0 si lineas, n o funcion son NULL,
el índice es inválido, faltan filas o una instrucción no cabe con su
terminador. En esos casos conserva lineas y *n. Para emitir_return,
omite la escritura si dst es NULL o cap <= 0. Con capacidad positiva,
trunca si hace falta y conserva la terminación nula. Supón capacidades
reales, cadenas válidas y estables, y ausencia de solapamiento entre
las entradas de texto y la memoria modificada.

Output
Devuelve el código completo de ia_sesion26_c.c sin main(). Usa una
primera pasada para medir las instrucciones y una segunda para escribir
directamente en lineas. Agrega el análisis de complejidad temporal y
espacial de las dos funciones.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion26.h"
#include <stdio.h>

int emitir_llamada(char lineas[][64], int max, int *n, const char *funcion,
                   const char *a1, const char *a2, const char *resultado)
{
    const char *args[2] = {a1, a2};
    int cantidad = (a1 != NULL) + (a2 != NULL);

    if (!lineas || !n || !funcion || *n < 0 || *n > max ||
        max - *n < cantidad + 1)
        return 0;

    for (int pasada = 0; pasada < 2; ++pasada) {
        int fila = *n;
        for (int j = 0; j < 2; ++j) {
            if (!args[j])
                continue;
            int longitud = snprintf(pasada ? lineas[fila] : NULL,
                                    pasada ? 64 : 0, "PARAM %s", args[j]);
            if (longitud < 0 || longitud >= 64)
                return 0;
            ++fila;
        }

        char *destino = pasada ? lineas[fila] : NULL;
        size_t capacidad = pasada ? 64 : 0;
        int longitud = resultado
            ? snprintf(destino, capacidad, "%s = CALL %s, %d", resultado, funcion, cantidad)
            : snprintf(destino, capacidad, "CALL %s, %d", funcion, cantidad);
        if (longitud < 0 || longitud >= 64)
            return 0;
    }

    *n += cantidad + 1;
    return 1;
}

void emitir_return(char *dst, int cap, const char *valor)
{
    if (dst && cap > 0)
        snprintf(dst, (size_t)cap, "RETURN%s%s",
                 valor ? " " : "", valor ? valor : "");
}
```

La primera pasada calcula las longitudes con `snprintf(NULL, 0, ...)`. La segunda escribe las instrucciones directamente en el arreglo de destino. Con hasta dos argumentos, el tiempo de `emitir_llamada` es `O(1 + L)`, donde `L` es la suma de las longitudes en bytes de las cadenas de entrada presentes. Las dos pasadas multiplican el trabajo por un factor constante. Artesano tiene la misma cota temporal y copia como máximo tres filas de 64 bytes.

`emitir_return` tarda `O(1 + V)`, donde `V` es la longitud en bytes de `valor` si está presente y cero si es `NULL`. `snprintf` calcula la longitud completa incluso cuando trunca la salida. Las dos funciones de ambas versiones usan `O(1)` de espacio auxiliar. Artesano reserva tres filas locales de tamaño fijo y el modelo usa dos punteros de argumentos y variables escalares.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Llamadas anidadas f(g(x))

Compilé por separado `artesano_sesion26_c.c` e `ia_sesion26_c.c` con el harness original, usando Microsoft Visual C++ (`cl`, herramientas MSVC 14.51.36231) en Windows con `/std:c11 /W4 /WX /utf-8`. Ambos ejecutables superaron los seis casos del harness y terminaron con código de salida `0`.

En ambos ejecutables complementarios, las aserciones verificaron capacidad de filas insuficiente, rechazo de una instrucción larga sin escritura parcial, uso exacto de las filas disponibles, `a1 == NULL` con `a2` presente, `CALL` sin asignación, `RETURN` sin valor y las capacidades de retorno `0` y `4`. Ambos terminaron con código `0`. Queda pendiente una pasada con un detector de accesos fuera de límites.

### Salida del harness
La salida de abajo coincide línea por línea con la de las dos celdas del verificador ejecutadas en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror`. Ambas superaron 6/6 pruebas.

La salida fue idéntica para Artesano y para el código devuelto por el modelo.

```text
=== AUDITORIA SESION 26 - Llamadas, parametros y retorno ===
Caso                               esperado:              obtenido:              resultado
[ 1] PARAM x                            esperado: PARAM x      obtenido: PARAM x      OK
[ 2] PARAM y                            esperado: PARAM y      obtenido: PARAM y      OK
[ 3] CALL con dos argumentos
     esperado: _t0 = CALL f, 2
     obtenido: _t0 = CALL f, 2
     -> OK
[ 4] llamada anidada f(g(x))
     esperado: _t1 = CALL f, 1
     obtenido: _t1 = CALL f, 1
     -> OK
[ 5] CALL sin argumentos
     esperado: _t0 = CALL p, 0
     obtenido: _t0 = CALL p, 0
     -> OK
[ 6] RETURN con valor                   esperado: RETURN _t0   obtenido: RETURN _t0   OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion26.md
```

* [x] Caso base y límites superados sin *Crash*. **Ejecución.** Pasaron el harness y las aserciones complementarias en ambas versiones.
* [x] No existen accesos fuera de límites ni *Memory Leaks*. **Revisión de código y ejecución de casos límite.** Revisé el cálculo de las filas disponibles y los tamaños pasados a `snprintf` bajo las precondiciones indicadas. Las aserciones comprobaron que las filas testigo se conservaron en los casos probados. Las implementaciones carecen de asignaciones dinámicas.
* [x] La complejidad teórica coincide con la implementada. **Revisión de código.** Se verificaron el máximo de dos argumentos, las pasadas de formato, la copia de hasta tres filas en Artesano y el tamaño fijo del almacenamiento auxiliar.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> La implementación del modelo ya contemplaba el rechazo de una instrucción que excede el tamaño de una fila. El harness original deja ese caso sin cubrir. Lo verifiqué en ambas versiones con `n = 1`, cuatro filas disponibles, `a1 = "x"` y un `a2` de 59 caracteres ASCII. El segundo `PARAM` necesitaría 65 bytes de texto más el terminador, aunque el primero sí cabría. Las aserciones comprobaron que `emitir_llamada` devolvió `0`, que `n` siguió en `1` y que las dos filas preparadas como testigo conservaron el texto `"marca"`. Así se comprobó que el rechazo tampoco dejó escrito el primer `PARAM`.

---
**Firma digital:** `j3sus55`
