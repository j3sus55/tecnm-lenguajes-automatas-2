# Bitácora de Requerimientos y Auditoría IA — Sesión 02
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Gestión en GitHub Web y Nodos Dinámicos  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Lista enlazada de tokens en Heap  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> El código Artesano existente es una referencia asistida por IA. La dificultad técnica es agregar al final sin perder la cabeza y conservar el enlace siguiente antes de liberar cada nodo. El campo `lexema` tiene 16 bytes, incluido el terminador. [Archivo Artesano](../laboratorios/sesion02/artesano_sesion02_c.c)

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C11 con GCC y biblioteca estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Lista enlazada con `malloc`, `free` y lexemas de hasta 15 bytes más el terminador |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Implementa las tres funciones declaradas en api_sesion02.h sin cambiar sus
firmas ni NodoToken. Reserva cada nodo con malloc y agrega al final.
Devuelve la cabeza y deja el último enlace en NULL. Usa memcpy para copiar
hasta 15 bytes y escribe el terminador. Conserva la cabeza ante un lexema
NULL o fallo de malloc. Cuenta y libera listas vacías sin fallar. Usa un
puntero al último nodo para insertar. Entrega código sin main que compile
con GCC en C11 y explica su complejidad.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion02.h"
#include <stdlib.h>
#include <string.h>

NodoToken *agregar_token(NodoToken *cabeza, const char *lexema) {
    if (lexema == NULL) return cabeza;

    NodoToken *nuevo = malloc(sizeof *nuevo);
    if (nuevo == NULL) return cabeza;

    size_t longitud = strlen(lexema);
    if (longitud >= sizeof nuevo->lexema) longitud = sizeof nuevo->lexema - 1;
    memcpy(nuevo->lexema, lexema, longitud);
    nuevo->lexema[longitud] = '\0';
    nuevo->siguiente = NULL;

    if (cabeza == NULL) return nuevo;

    NodoToken *ultimo = cabeza;
    while (ultimo->siguiente != NULL) ultimo = ultimo->siguiente;
    ultimo->siguiente = nuevo;
    return cabeza;
}

int contar_tokens(NodoToken *cabeza) {
    int total = 0;
    while (cabeza != NULL) {
        ++total;
        cabeza = cabeza->siguiente;
    }
    return total;
}

void liberar_lista(NodoToken *cabeza) {
    while (cabeza != NULL) {
        NodoToken *actual = cabeza;
        cabeza = cabeza->siguiente;
        free(actual);
    }
}
```

Con `n` nodos y longitud de lexema `m`, agregar cuesta O(n + m) por el recorrido y `strlen`. Contar y liberar cuestan O(n). Las tres funciones usan O(1) de memoria auxiliar, aparte del nodo que agrega la primera.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Inserción en lista vacía, conteo, orden, enlace final y conteo y liberación con `NULL`.

### Salida del harness
Ejecuté el harness oficial en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror`.

**Artesano**

```text
=== AUDITORIA SESION 02 - Lista enlazada de tokens en heap ===
Caso                               esperado:              obtenido:              resultado
[ 1] agregar_token(NULL,"if")           esperado: if           obtenido: if           OK
[ 2] contar_tokens(3 tokens)            esperado: 3            obtenido: 3            OK
[ 3] orden: segundo token               esperado: dos          obtenido: dos          OK
[ 4] ultimo->siguiente == NULL          esperado: 1            obtenido: 1            OK
[ 5] contar_tokens(NULL)                esperado: 0            obtenido: 0            OK
[ 6] liberar_lista(NULL)                esperado: sin crash    obtenido: sin crash    OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion02.md
```

**Científico**

```text
=== AUDITORIA SESION 02 - Lista enlazada de tokens en heap ===
Caso                               esperado:              obtenido:              resultado
[ 1] agregar_token(NULL,"if")           esperado: if           obtenido: if           OK
[ 2] contar_tokens(3 tokens)            esperado: 3            obtenido: 3            OK
[ 3] orden: segundo token               esperado: dos          obtenido: dos          OK
[ 4] ultimo->siguiente == NULL          esperado: 1            obtenido: 1            OK
[ 5] contar_tokens(NULL)                esperado: 0            obtenido: 0            OK
[ 6] liberar_lista(NULL)                esperado: sin crash    obtenido: sin crash    OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion02.md
```

* [x] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

Por revisión, la copia está acotada y el enlace se lee antes de liberar el nodo. Queda pendiente verificar fugas con un detector. El harness oficial no libera las listas de sus primeras cuatro pruebas.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> La versión anterior usaba `calloc`, que dejaba un cero después del lexema. La revisión del contrato detectó que la reserva debía hacerse con `malloc`. Al cambiarla, añadí la escritura explícita de `\0` tras copiar hasta 15 bytes. El caso 1 confirmó que el lexema corto `if` se lee correctamente en ambas versiones. El límite de 15 bytes se comprobó por revisión. El caso 6 confirmó que `liberar_lista(NULL)` termina sin error, un caso que ambas versiones ya contemplaban.

---
**Firma digital:** `j3sus55`
