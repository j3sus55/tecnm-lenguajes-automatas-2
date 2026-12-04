# Bitácora de Requerimientos y Auditoría IA — Sesión 08
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Inferencia y Promoción de Tipos  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Reglas de casteo implícito  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> Artesano es una referencia asistida por IA. La dificultad es reconocer `TIPO_ERROR` antes de ordenar los tipos numéricos y mantener la dirección destino/origen al evaluar pérdida. Artesano resuelve la promoción con condiciones explícitas y decide la pérdida según el origen. [Archivo Artesano](../laboratorios/sesion08/artesano_sesion08_c.c)

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C11 con GCC y biblioteca estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Promoción según `CHAR < INT < FLOAT`, propagación de `TIPO_ERROR` y detección de estrechamiento. |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Implementa promover, hay_perdida y nombre_tipo con api_sesion08.h.
Usa el orden del enum para seleccionar el tipo de mayor rango, comprobando
primero TIPO_ERROR en ambos operandos. Detecta pérdida solo de un origen
numérico a un destino numérico de menor rango. Usa una tabla de nombres,
valida el índice antes de acceder y devuelve "error" fuera de rango.
Entrega el módulo sin main y el análisis de complejidad.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion08.h"

Tipo promover(Tipo a, Tipo b) {
    if (a == TIPO_ERROR || b == TIPO_ERROR) {
        return TIPO_ERROR;
    }
    return a > b ? a : b;
}

int hay_perdida(Tipo destino, Tipo origen) {
    return destino != TIPO_ERROR && origen != TIPO_ERROR && destino < origen;
}

const char *nombre_tipo(Tipo t) {
    static const char *const nombres[] = {
        [TIPO_ERROR] = "error",
        [TIPO_CHAR] = "char",
        [TIPO_INT] = "int",
        [TIPO_FLOAT] = "float"
    };

    if (t < TIPO_ERROR || t > TIPO_FLOAT) {
        return nombres[TIPO_ERROR];
    }
    return nombres[t];
}
```

Ambas implementaciones usan O(1) de tiempo y espacio auxiliar. Científico compara los rangos del enum y usa una tabla fija de nombres.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Promoción de `CHAR`, `INT` y `FLOAT`, propagación de `TIPO_ERROR` y conversiones en ambos sentidos entre `CHAR` e `INT`.

### Salida del harness
Ejecuté el harness oficial en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror`.

**Artesano**

```text
=== AUDITORIA SESION 08 - Reglas de promocion y perdida ===
Caso                               esperado:              obtenido:              resultado
[ 1] promover(CHAR,INT)                 esperado: int          obtenido: int          OK
[ 2] promover(INT,FLOAT)                esperado: float        obtenido: float        OK
[ 3] promover(FLOAT,FLOAT)              esperado: float        obtenido: float        OK
[ 4] promover(ERROR,INT)                esperado: error        obtenido: error        OK
[ 5] hay_perdida(CHAR,INT)              esperado: 1            obtenido: 1            OK
[ 6] hay_perdida(INT,CHAR)              esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion08.md
```

**Científico**

```text
=== AUDITORIA SESION 08 - Reglas de promocion y perdida ===
Caso                               esperado:              obtenido:              resultado
[ 1] promover(CHAR,INT)                 esperado: int          obtenido: int          OK
[ 2] promover(INT,FLOAT)                esperado: float        obtenido: float        OK
[ 3] promover(FLOAT,FLOAT)              esperado: float        obtenido: float        OK
[ 4] promover(ERROR,INT)                esperado: error        obtenido: error        OK
[ 5] hay_perdida(CHAR,INT)              esperado: 1            obtenido: 1            OK
[ 6] hay_perdida(INT,CHAR)              esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion08.md
```

* [x] Caso base y límites superados sin *Crash*.
* [x] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

La revisión confirmó que no hay reservas dinámicas de memoria y que Científico valida el índice antes de consultar la tabla de nombres. El harness verifica el comportamiento funcional para los tipos declarados.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> El caso borde es combinar `TIPO_ERROR` con un tipo válido. Tomar el máximo directamente devolvería `TIPO_INT` porque su rango es mayor. Ambas versiones ya trataban `TIPO_ERROR` antes de aplicar la jerarquía. En el caso 4 del harness, `promover(TIPO_ERROR, TIPO_INT)` produjo `error` en las dos ejecuciones de Colab. Por revisión, la comprobación también cubre `TIPO_ERROR` en el segundo operando.

---
**Firma digital:** `j3sus55`
