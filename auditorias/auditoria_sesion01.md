# Bitácora de Requerimientos y Auditoría IA — Sesión 01
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Encuadre, Diagnóstico de Punteros y Metodología IA  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Inversión de buffer in-place (char*)  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> La dificultad es intercambiar caracteres dentro del búfer sin mover el terminador `\0` ni acceder fuera de sus límites. La implementación Artesano usa dos índices y una variable temporal. [Código Artesano](../laboratorios/sesion01/artesano_sesion01_c.c)

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Punteros, O(n) tiempo, O(1) memoria |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Implementa void invertir(char *s) en C con la firma de api_sesion01.h.
Invierte la cadena mutable en el mismo búfer con dos punteros y una
variable temporal. Conserva el terminador nulo y maneja NULL, la cadena
vacía y cadenas de un carácter. No reserves memoria ni definas main.
Entrega el código y explica el tiempo O(n) y el espacio auxiliar O(1).
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion01.h"
#include <string.h>

void invertir(char *s) {
    if (s == NULL || *s == '\0') return;

    char *last = s + strlen(s) - 1;
    while (s < last) {
        char first = *s;
        *s++ = *last;
        *last-- = first;
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Valores NULL, buffers vacios y longitudes impares

### Salida del harness
Ejecuté el harness oficial con MSVC en Windows (`/std:c11 /W4 /WX /utf-8`).

**Artesano**

```text
=== AUDITORIA SESION 01 - Inversion de buffer in-place ===
Caso                               esperado:              obtenido:              resultado
[ 1] invertir("HOLA")                   esperado: ALOH         obtenido: ALOH         OK
[ 2] invertir("abc")                    esperado: cba          obtenido: cba          OK
[ 3] invertir("")                       esperado:              obtenido:              OK
[ 4] invertir("AB")                     esperado: BA           obtenido: BA           OK
[ 5] invertir("a")                      esperado: a            obtenido: a            OK
[ 6] invertir(NULL)                     esperado: sin crash    obtenido: sin crash    OK

RESULTADO: 6/6 pruebas superadas
```

**Versión IA**

```text
=== AUDITORIA SESION 01 - Inversion de buffer in-place ===
Caso                               esperado:              obtenido:              resultado
[ 1] invertir("HOLA")                   esperado: ALOH         obtenido: ALOH         OK
[ 2] invertir("abc")                    esperado: cba          obtenido: cba          OK
[ 3] invertir("")                       esperado:              obtenido:              OK
[ 4] invertir("AB")                     esperado: BA           obtenido: BA           OK
[ 5] invertir("a")                      esperado: a            obtenido: a            OK
[ 6] invertir(NULL)                     esperado: sin crash    obtenido: sin crash    OK

RESULTADO: 6/6 pruebas superadas
```

* [x] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*. La revisión comprobó los límites de los recorridos y que el código no reserva memoria dinámica. La ejecución se realizó sin instrumentación de memoria.
* [x] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> El caso borde fue la cadena vacía (`""`). Al revisar el cálculo del último carácter, observé que `s + strlen(s) - 1` formaría un puntero anterior al búfer si se ejecutara con longitud cero. La versión de IA entregada ya evita ese problema con `if (s == NULL || *s == '\0') return;`. El caso 3 del harness confirmó que la cadena vacía quedó intacta y el caso 6 confirmó que `NULL` se manejó sin caída. Ambas pruebas pasaron en las dos implementaciones.

---
**Firma digital:** `j3sus55`
