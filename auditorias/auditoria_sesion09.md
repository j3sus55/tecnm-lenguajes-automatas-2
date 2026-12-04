# Bitácora de Requerimientos y Auditoría IA — Sesión 09
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Reporte Formal de Errores Semánticos  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Diagnóstico con línea y columna  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> La dificultad es reproducir exactamente el diagnóstico, incluso con línea o columna cero, y reservar el último byte del búfer para `\0`. Artesano es una referencia asistida por IA que usa una sola llamada a `snprintf`. [Archivo Artesano](../laboratorios/sesion09/artesano_sesion09_c.c)

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C11 con GCC y biblioteca estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Formato `archivo:línea:columna: error: mensaje`, truncado a un máximo de `cap - 1` caracteres. |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Implementa reportar con la firma de api_sesion09.h. Forma solo la ubicación
numérica en un arreglo temporal. Copia por segmentos el nombre del archivo,
la ubicación, el literal « error: » y el mensaje. Usa un cursor y reserva
un byte para el terminador. Con cap <= 0 o salida NULL, retorna sin escribir.
Supón cadenas válidas y separadas del búfer de salida. Entrega el módulo
sin main y su análisis de complejidad.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion09.h"
#include <limits.h>
#include <stdio.h>

static void agregar(char **cursor, size_t *restantes, const char *texto) {
    while (*restantes > 0 && *texto != '\0') {
        **cursor = *texto;
        ++*cursor;
        ++texto;
        --*restantes;
    }
}

void reportar(const char *archivo, int linea, int columna,
              const char *mensaje, char *salida, int cap) {
    if (salida == NULL || cap <= 0) {
        return;
    }

    char ubicacion[2 * sizeof(int) * CHAR_BIT + 4];
    int escritos = snprintf(ubicacion, sizeof ubicacion, ":%d:%d:",
                            linea, columna);
    if (escritos < 0) {
        salida[0] = '\0';
        return;
    }

    char *cursor = salida;
    size_t restantes = (size_t)cap - 1;
    agregar(&cursor, &restantes, archivo);
    agregar(&cursor, &restantes, ubicacion);
    agregar(&cursor, &restantes, " error: ");
    agregar(&cursor, &restantes, mensaje);
    *cursor = '\0';
}
```

Con `n` caracteres en el diagnóstico completo y capacidad positiva `cap`, Artesano dedica O(n) al formateo. Científico copia a lo sumo `cap - 1` caracteres y usa O(1 + min(n, cap)) de tiempo para un tamaño fijo de `int`. Ambas usan O(1) de memoria auxiliar.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Formato con distintas ubicaciones, línea y columna cero, y truncamiento con capacidad de 10 bytes.

### Salida del harness
Ejecuté el harness oficial en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror`.

**Artesano**

```text
=== AUDITORIA SESION 09 - Diagnostico con linea y columna ===
Caso                               esperado:              obtenido:              resultado
[ 1] main.c:14:5
     esperado: main.c:14:5: error: tipo incompatible
     obtenido: main.c:14:5: error: tipo incompatible
     -> OK
[ 2] a.c:1:1
     esperado: a.c:1:1: error: x
     obtenido: a.c:1:1: error: x
     -> OK
[ 3] linea 0
     esperado: x.c:0:0: error: y
     obtenido: x.c:0:0: error: y
     -> OK
[ 4] cap=10 trunca                      esperado: main.c:14    obtenido: main.c:14    OK

RESULTADO: 4/4 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion09.md
```

**Científico**

```text
=== AUDITORIA SESION 09 - Diagnostico con linea y columna ===
Caso                               esperado:              obtenido:              resultado
[ 1] main.c:14:5
     esperado: main.c:14:5: error: tipo incompatible
     obtenido: main.c:14:5: error: tipo incompatible
     -> OK
[ 2] a.c:1:1
     esperado: a.c:1:1: error: x
     obtenido: a.c:1:1: error: x
     -> OK
[ 3] linea 0
     esperado: x.c:0:0: error: y
     obtenido: x.c:0:0: error: y
     -> OK
[ 4] cap=10 trunca                      esperado: main.c:14    obtenido: main.c:14    OK

RESULTADO: 4/4 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion09.md
```

* [x] Caso base y límites superados sin *Crash*.
* [x] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

El harness comprobó que la salida truncada puede leerse como cadena. Por revisión, ambas versiones reservan el terminador y carecen de asignaciones dinámicas. La prueba se ejecutó sin sanitizadores.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> El caso borde fue `cap=10`. Ambas versiones ya reservaban un byte para `\0`. El caso 4 del harness comprobó en Colab que el diagnóstico se recorta exactamente a `main.c:14` en ambas versiones. Revisé además que Científico inicializa los bytes disponibles a `cap - 1` y escribe el terminador en la posición final del cursor.

---
**Firma digital:** `j3sus55`
