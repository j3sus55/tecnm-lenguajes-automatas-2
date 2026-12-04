# Bitácora de Requerimientos y Auditoría IA — Sesión 27

**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Indexación de Arreglos en TAC  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)

---

## 1. Fase 1: El Artesano (Dificultad Manual)

*Reto:* Cálculo de desplazamientos base + offset  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*

> La dificultad técnica consiste en distinguir el índice lógico del desplazamiento en bytes. En un arreglo unidimensional, primero se multiplica el índice por el ancho y después se utiliza ese temporal para la lectura indexada.
>
> En dos dimensiones hay que conservar el orden de las operaciones. Primero se calcula `i * filas`, después se suma `j`, luego se multiplica el índice lineal por el ancho y finalmente se emite la lectura. También hay que conservar la numeración de temporales entre llamadas para evitar sobrescribir resultados anteriores.

Implementación de referencia asistida por IA para `artesano_sesion27_c.c`. Construye explícitamente cada instrucción en un borrador y confirma la salida después de validar todas las longitudes.

Se conserva el nombre `filas` de la interfaz y la fórmula exacta `i * filas + j` indicada por el laboratorio.

Ambas versiones devuelven dos líneas para un acceso 1D, cuatro para uno 2D y cero cuando no pueden emitir el acceso. Como decisiones defensivas, se rechazan argumentos obligatorios NULL, capacidad insuficiente, dimensiones o anchos no positivos, contadores inválidos y líneas que excedan 63 caracteres. En esos casos se conservan la salida y el contador.

El llamador debe proporcionar `max` filas accesibles de 64 bytes. Las cadenas y el contador deben ocupar almacenamiento independiente de la salida. Los índices recibidos son expresiones de texto; su rango se comprueba en otra etapa.

```c
#include "api_sesion27.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

static int confirmar(char lineas[][64], char borrador[][64],
                     const int largos[], int cantidad, int *temporales) {
    for (int k = 0; k < cantidad; ++k) {
        if (largos[k] < 0 || largos[k] >= 64) return 0;
    }

    for (int k = 0; k < cantidad; ++k) {
        memcpy(lineas[k], borrador[k], (size_t)largos[k] + 1);
    }

    *temporales += cantidad;

    return cantidad;
}

int emitir_acceso(char lineas[][64], int max, const char *base,
                  const char *indice, int ancho, int *temporales) {
    if (lineas == NULL || base == NULL || indice == NULL ||
        temporales == NULL || max < 2 || ancho <= 0) {
        return 0;
    }

    int t = *temporales;

    if (t < 0 || t > INT_MAX - 2) return 0;

    char borrador[2][64];
    int largos[2];

    largos[0] = snprintf(borrador[0], 64,
                         "_t%d = %s * %d", t, indice, ancho);

    largos[1] = snprintf(borrador[1], 64,
                         "_t%d = %s[_t%d]", t + 1, base, t);

    return confirmar(lineas, borrador, largos, 2, temporales);
}

int emitir_acceso_2d(char lineas[][64], int max, const char *base,
                     const char *i, const char *j, int filas,
                     int ancho, int *temporales) {
    if (lineas == NULL || base == NULL || i == NULL || j == NULL ||
        temporales == NULL || max < 4 || filas <= 0 || ancho <= 0) {
        return 0;
    }

    int t = *temporales;

    if (t < 0 || t > INT_MAX - 4) return 0;

    char borrador[4][64];
    int largos[4];

    largos[0] = snprintf(borrador[0], 64,
                         "_t%d = %s * %d", t, i, filas);

    largos[1] = snprintf(borrador[1], 64,
                         "_t%d = _t%d + %s", t + 1, t, j);

    largos[2] = snprintf(borrador[2], 64,
                         "_t%d = _t%d * %d", t + 2, t + 1, ancho);

    largos[3] = snprintf(borrador[3], 64,
                         "_t%d = %s[_t%d]", t + 3, base, t + 2);

    return confirmar(lineas, borrador, largos, 4, temporales);
}
```

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal

| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 y bibliotecas estándar. El harness utiliza GCC con `-std=c11 -Wall -Wextra -Werror`. |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores. |
| **Especificación (E)** | Aplanado de direcciones unidimensionales. Construir el índice lineal 2D y reutilizar el emisor 1D para calcular el desplazamiento por ancho y la lectura. |
| **Output (O)** | Solo código modular y análisis de complejidad. |

### 2.2 Prompt Estructurado

```text
Contexto:
Implementa un módulo C que incluya api_sesion27.h.
El harness utiliza -std=c11 -Wall -Wextra -Werror.
La salida dispone de max filas de 64 bytes.
Las cadenas y el contador son independientes del almacenamiento de salida.

Rol:
Actúa como ingeniero de software de sistemas y compiladores.

Especificación:
Conserva las firmas:
int emitir_acceso(char lineas[][64], int max, const char *base,
                  const char *indice, int ancho, int *temporales);
int emitir_acceso_2d(char lineas[][64], int max, const char *base,
                     const char *i, const char *j, int filas,
                     int ancho, int *temporales);

Para 1D, emite:
_tK = indice * ancho
_tK+1 = base[_tK]

Valida las longitudes antes de escribir y devuelve dos.
Incrementa *temporales en dos.

Para 2D, prepara en un borrador:
_tK = i * filas
_tK+1 = _tK + j

Reutiliza emitir_acceso sobre las siguientes filas del borrador,
pasando el nombre del índice lineal y un contador local.
Así se generan la multiplicación por ancho y la lectura.
Copia las cuatro líneas y actualiza el contador original
únicamente cuando toda la operación termine correctamente.

Respeta la fórmula i * filas + j.
Devuelve cero para base NULL y conserva la salida.

Como decisiones defensivas, devuelve cero para argumentos
obligatorios inválidos, capacidad insuficiente, ancho o filas
no positivos, líneas mayores de 63 caracteres o riesgo de
desbordamiento del contador. Conserva salida y contador.

Output:
Entrega ia_sesion27_c.c sin main() y explica su complejidad.
```

---

## 3. Código Devuelto por el Modelo

```c
#include "api_sesion27.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

int emitir_acceso(char lineas[][64], int max, const char *base,
                  const char *indice, int ancho, int *temporales) {
    if (lineas == NULL || base == NULL || indice == NULL ||
        temporales == NULL || max < 2 || ancho <= 0) {
        return 0;
    }

    int t = *temporales;

    if (t < 0 || t > INT_MAX - 2) return 0;

    int a = snprintf(NULL, 0,
                     "_t%d = %s * %d", t, indice, ancho);

    int b = snprintf(NULL, 0,
                     "_t%d = %s[_t%d]", t + 1, base, t);

    if (a < 0 || a >= 64 || b < 0 || b >= 64) return 0;

    snprintf(lineas[0], 64,
             "_t%d = %s * %d", t, indice, ancho);

    snprintf(lineas[1], 64,
             "_t%d = %s[_t%d]", t + 1, base, t);

    *temporales += 2;

    return 2;
}

int emitir_acceso_2d(char lineas[][64], int max, const char *base,
                     const char *i, const char *j, int filas,
                     int ancho, int *temporales) {
    if (lineas == NULL || base == NULL || i == NULL || j == NULL ||
        temporales == NULL || max < 4 || filas <= 0 || ancho <= 0) {
        return 0;
    }

    int t = *temporales;

    if (t < 0 || t > INT_MAX - 4) return 0;

    char borrador[4][64];

    int a = snprintf(borrador[0], 64,
                     "_t%d = %s * %d", t, i, filas);

    int b = snprintf(borrador[1], 64,
                     "_t%d = _t%d + %s", t + 1, t, j);

    if (a < 0 || a >= 64 || b < 0 || b >= 64) return 0;

    char indice_lineal[32];

    snprintf(indice_lineal, sizeof indice_lineal, "_t%d", t + 1);

    int siguiente = t + 2;

    if (emitir_acceso(borrador + 2, 2, base, indice_lineal,
                      ancho, &siguiente) != 2) {
        return 0;
    }

    for (int k = 0; k < 4; ++k) {
        memcpy(lineas[k], borrador[k], strlen(borrador[k]) + 1);
    }

    *temporales = siguiente;

    return 4;
}
```

Sea `L` la suma de las longitudes de los nombres y expresiones recibidos, y `d` la cantidad de dígitos de los enteros formateados.

Ambas implementaciones tienen tiempo `O(L + d)` y espacio auxiliar `O(1)`. Cada acceso genera una cantidad fija de instrucciones y utiliza buffers locales de tamaño fijo.

Artesano construye explícitamente las dos o cuatro instrucciones. La versión de IA reutiliza la traducción 1D para completar el acceso 2D después de calcular el índice lineal.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)

*Pruebas ejecutadas:* Arreglos multidimensionales en TAC

Ambas implementaciones se compilaron con MSVC en modo C11 y las opciones `/W4 /WX`. Las dos superaron los seis casos del harness original y terminaron con código de salida cero.

También se ejecutaron pruebas complementarias de acceso 2D iniciado en el temporal siete, comprobación de la suma intermedia, actualización del contador y acceso 1D posterior con ancho uno.

Se comprobaron además capacidades exactas e insuficientes, base NULL, salida NULL, índice NULL, contador NULL, ancho cero, dimensión cero, base demasiado larga y contadores próximos a `INT_MAX`. Las pruebas verificaron la conservación de la salida y del contador ante errores, además de una fila centinela situada después de las cuatro instrucciones. Todas terminaron correctamente.

Queda pendiente repetir las pruebas con GCC, verificar exhaustivamente las longitudes límite y ejecutar las instrucciones mediante un intérprete TAC para contrastar las lecturas con arreglos reales.

### Salida del harness

Ejecutado en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror` en un directorio temporal por sesión.

**Artesano**

```text
=== AUDITORIA SESION 27 - Desplazamientos para arreglos 1D y 2D ===
Caso                               esperado:              obtenido:              resultado
[ 1] 1D: i * 4                          esperado: _t0 = i * 4  obtenido: _t0 = i * 4  OK
[ 2] 1D: A[_t0]                         esperado: _t1 = A[_t0] obtenido: _t1 = A[_t0] OK
[ 3] 2D: i * 3                          esperado: _t0 = i * 3  obtenido: _t0 = i * 3  OK
[ 4] 2D: offset por ancho
     esperado: _t2 = _t1 * 4
     obtenido: _t2 = _t1 * 4
     -> OK
[ 5] 2D: M[_t2]                         esperado: _t3 = M[_t2] obtenido: _t3 = M[_t2] OK
[ 6] base NULL (sin acceso)             esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion27.md
```

**Científico**

```text
=== AUDITORIA SESION 27 - Desplazamientos para arreglos 1D y 2D ===
Caso                               esperado:              obtenido:              resultado
[ 1] 1D: i * 4                          esperado: _t0 = i * 4  obtenido: _t0 = i * 4  OK
[ 2] 1D: A[_t0]                         esperado: _t1 = A[_t0] obtenido: _t1 = A[_t0] OK
[ 3] 2D: i * 3                          esperado: _t0 = i * 3  obtenido: _t0 = i * 3  OK
[ 4] 2D: offset por ancho
     esperado: _t2 = _t1 * 4
     obtenido: _t2 = _t1 * 4
     -> OK
[ 5] 2D: M[_t2]                         esperado: _t3 = M[_t2] obtenido: _t3 = M[_t2] OK
[ 6] base NULL (sin acceso)             esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion27.md
```

La revisión del código confirmó controles de capacidad, longitud y contador, además de ausencia de reservas dinámicas. Las comprobaciones de memoria realizadas se basaron en revisión del código y conservación de centinelas durante las pruebas.

* [x] Caso base y límites superados sin *Crash*.
* [x] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

### Reporte Crítico

*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*

> El harness original inicia todos los accesos con el contador en cero y deja sin comprobar que la numeración continúe correctamente entre llamadas. Se agregó una prueba iniciada en siete y se obtuvieron `_t7`, `_t8`, `_t9` y `_t10`, con el contador actualizado a once. El acceso 1D posterior utilizó `_t11` y `_t12`.
>
> También se comprobó explícitamente la suma intermedia del acceso 2D, obteniendo `_t8 = _t7 + j`. Así se verificó que el índice lineal respeta el orden `i * filas + j` antes de multiplicarlo por el ancho.
>
> La versión de IA entregada ya contempla estas condiciones. La auditoría amplió las pruebas del harness sin requerir una corrección del código.

---

**Firma digital:** `j3sus55`
