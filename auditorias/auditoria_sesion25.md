# Bitácora de Requerimientos y Auditoría IA — Sesión 25
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Control de Flujo: Bucles while y for  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Estructura de ciclo en instrucciones TAC  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> La bitácora anterior contenía código de la sesión 24. Para esta sesión, el reto es reservar dos etiquetas por ciclo y ubicar la actualización del `for` antes del salto de regreso. Artesano prepara y valida todas las filas antes de copiarlas. Referencia asistida por IA. [Archivo Artesano](../laboratorios/sesion25/artesano_sesion25_c.c)

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C11 con GCC y biblioteca estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Garantía de actualización de iterador |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Emite los esqueletos TAC de while y for, con dos etiquetas consecutivas. Omite inicio y post si son NULL. Comprueba capacidad y longitud de filas antes de escribir, y actualiza los contadores al finalizar. Mantén la cabecera oficial y entrega código sin main.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion25.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

static void emitir(char lineas[][64], int max, int *n, const char *inicio,
                   const char *cond, const char *post, int *etiquetas) {
    int total = 4 + (inicio != NULL) + (post != NULL);
    if (!lineas || !n || !etiquetas || !cond || *n < 0 || max < *n ||
        total > max - *n || *etiquetas < 0 || *etiquetas > INT_MAX - 2) return;
    int entrada = *etiquetas;
    int salida = entrada + 1;
    int salto = snprintf(NULL, 0, "IFFALSE %s GOTO L%d", cond, salida);
    if (salto < 0 || salto >= 64 || (inicio && strlen(inicio) >= 64) ||
        (post && strlen(post) >= 64)) return;

    int i = *n;
    if (inicio) { strcpy(lineas[i++], inicio); }
    snprintf(lineas[i++], 64, "L%d:", entrada);
    snprintf(lineas[i++], 64, "IFFALSE %s GOTO L%d", cond, salida);
    if (post) { strcpy(lineas[i++], post); }
    snprintf(lineas[i++], 64, "GOTO L%d", entrada);
    snprintf(lineas[i++], 64, "L%d:", salida);
    *n = i;
    *etiquetas += 2;
}

void emitir_while(char lineas[][64], int max, int *n, const char *cond, int *etiquetas) {
    emitir(lineas, max, n, NULL, cond, NULL, etiquetas);
}

void emitir_for(char lineas[][64], int max, int *n, const char *inicio,
                const char *cond, const char *post, int *etiquetas) {
    emitir(lineas, max, n, inicio, cond, post, etiquetas);
}
```

Artesano formatea primero en filas temporales. Científico mide las cadenas antes de escribir directamente. Ambas usan O(L) de tiempo para procesar las cadenas de entrada de longitud total `L` y O(1) de espacio auxiliar.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Seis casos del harness oficial en las dos implementaciones.

### Salida del harness
Ejecutado en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror` en un directorio temporal por sesión.

**Artesano**

```text
=== AUDITORIA SESION 25 - Esqueleto TAC de while y for ===
Caso                               esperado:              obtenido:              resultado
[ 1] while: marca de inicio             esperado: L0:          obtenido: L0:          OK
[ 2] while: condicion
     esperado: IFFALSE a < b GOTO L1
     obtenido: IFFALSE a < b GOTO L1
     -> OK
[ 3] dos ciclos sin colision            esperado: L2:          obtenido: L2:          OK
[ 4] for: inicializacion                esperado: i = 0        obtenido: i = 0        OK
[ 5] for: actualizacion                 esperado: i = i + 1    obtenido: i = i + 1    OK
[ 6] for sin post (NULL)                esperado: 5            obtenido: 5            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion25.md
```

**Científico**

```text
=== AUDITORIA SESION 25 - Esqueleto TAC de while y for ===
Caso                               esperado:              obtenido:              resultado
[ 1] while: marca de inicio             esperado: L0:          obtenido: L0:          OK
[ 2] while: condicion
     esperado: IFFALSE a < b GOTO L1
     obtenido: IFFALSE a < b GOTO L1
     -> OK
[ 3] dos ciclos sin colision            esperado: L2:          obtenido: L2:          OK
[ 4] for: inicializacion                esperado: i = 0        obtenido: i = 0        OK
[ 5] for: actualizacion                 esperado: i = i + 1    obtenido: i = i + 1    OK
[ 6] for sin post (NULL)                esperado: 5            obtenido: 5            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion25.md
```

* [x] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

La ejecución no utilizó sanitizadores. Por revisión, las dos versiones carecen de asignaciones dinámicas.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> El caso 6 comprobó que un `for` con `post == NULL` emite cinco filas. Ambas versiones omiten la actualización y conservan las demás instrucciones. El caso 3 confirmó que el segundo ciclo comienza en `L2`, de modo que no reutiliza la etiqueta de entrada del primero.

---
**Firma digital:** `j3sus55`
