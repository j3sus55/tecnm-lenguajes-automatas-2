# Bitácora de Requerimientos y Auditoría IA — Sesión 18
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Arreglos y Verificación de Límites  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Cálculo de tamaño de arreglo en memoria  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> Hay que validar el número de elementos antes de multiplicar y excluir el índice igual al tamaño. Referencia asistida por IA. [Archivo Artesano](../laboratorios/sesion18/artesano_sesion18_c.c)

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C11 con GCC y biblioteca estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Indexación entera no negativa |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Asigna los anchos del laboratorio por nombre de tipo. Rechaza tipos desconocidos, tamaños negativos y productos que no caben en long. Admite índices de 0 a elementos - 1. Mantén la cabecera oficial y entrega código sin main.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion18.h"
#include <limits.h>
#include <string.h>

static long ancho_tipo(const char *tipo) {
    if (strcmp(tipo, "char") == 0) return 1;
    if (strcmp(tipo, "short") == 0) return 2;
    if (strcmp(tipo, "int") == 0 || strcmp(tipo, "float") == 0) return 4;
    if (strcmp(tipo, "double") == 0 || strcmp(tipo, "puntero") == 0) return 8;
    return -1;
}

long bytes_arreglo(const char *tipo, int elementos) {
    if (tipo == NULL || elementos < 0) return -1;
    long ancho = ancho_tipo(tipo);
    if (ancho < 0 || (elementos != 0 && ancho > LONG_MAX / elementos)) return -1;
    return elementos * ancho;
}

int indice_en_rango(int indice, int elementos) {
    return elementos > 0 && indice >= 0 && indice <= elementos - 1;
}
```

Artesano consulta una tabla fija. Científico selecciona los anchos con condiciones y usa el mayor índice válido como límite. Ambas versiones usan O(1) de tiempo y espacio en el conjunto fijo de tipos del laboratorio.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Seis casos del harness oficial en las dos implementaciones.

### Salida del harness
Ejecutado en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror` en un directorio temporal por sesión.

**Artesano**

```text
=== AUDITORIA SESION 18 - Tamano de arreglo y limites ===
Caso                               esperado:              obtenido:              resultado
[ 1] int[10]                            esperado: 40           obtenido: 40           OK
[ 2] double[3]                          esperado: 24           obtenido: 24           OK
[ 3] int[-4]                            esperado: -1           obtenido: -1           OK
[ 4] indice 0 de 5                      esperado: 1            obtenido: 1            OK
[ 5] indice 5 de 5                      esperado: 0            obtenido: 0            OK
[ 6] indice negativo                    esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion18.md
```

**Científico**

```text
=== AUDITORIA SESION 18 - Tamano de arreglo y limites ===
Caso                               esperado:              obtenido:              resultado
[ 1] int[10]                            esperado: 40           obtenido: 40           OK
[ 2] double[3]                          esperado: 24           obtenido: 24           OK
[ 3] int[-4]                            esperado: -1           obtenido: -1           OK
[ 4] indice 0 de 5                      esperado: 1            obtenido: 1            OK
[ 5] indice 5 de 5                      esperado: 0            obtenido: 0            OK
[ 6] indice negativo                    esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion18.md
```

* [x] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

La ejecución no utilizó sanitizadores. Por revisión, las dos versiones carecen de asignaciones dinámicas.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> El caso 5 comprobó que el índice `5` queda fuera de un arreglo de cinco elementos. Artesano ya lo excluía con una desigualdad estricta y Científico usa como máximo `elementos - 1` cuando el arreglo contiene elementos.

---
**Firma digital:** `j3sus55`
