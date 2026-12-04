# Bitácora de Requerimientos y Auditoría IA — Sesión 16
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Firmas de Función y Parámetros  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Registro de prototipos y aridad  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> La búsqueda debe comparar el nombre completo antes de validar la aridad. La entrada con una aridad negativa devuelve `-1`, incluso si el nombre existe. Referencia asistida por IA. [Archivo Artesano](../laboratorios/sesion16/artesano_sesion16_c.c)

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C11 con GCC y biblioteca estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Coincidencia estricta de parámetros |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Busca por coincidencia exacta carácter a carácter. Devuelve 1 si la cantidad coincide, 0 si difiere y -1 para un nombre ausente o argumentos inválidos. Mantén la cabecera oficial y entrega código sin main.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion16.h"
#include <stddef.h>

static int coincide(const char *a, const char *b) {
    if (a == NULL) return 0;
    while (*a != '\0' && *a == *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

int verificar_llamada(const Funcion *catalogo, int total, const char *nombre, int nargs) {
    if (catalogo == NULL || nombre == NULL || nargs < 0) return -1;
    for (int i = 0; i < total; ++i) {
        if (coincide(catalogo[i].nombre, nombre)) return nargs == catalogo[i].aridad;
    }
    return -1;
}
```

Científico compara caracteres hasta el terminador y Artesano usa `strcmp`. Con `n` firmas y nombres de hasta `L` caracteres, la búsqueda cuesta O(n · L) en el peor caso y O(1) de memoria auxiliar.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Seis casos del harness oficial en las dos implementaciones.

### Salida del harness
Ejecutado en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror` en un directorio temporal por sesión.

**Artesano**

```text
=== AUDITORIA SESION 16 - Registro de prototipos y aridad ===
Caso                               esperado:              obtenido:              resultado
[ 1] suma con 3 argumentos              esperado: 1            obtenido: 1            OK
[ 2] suma con 2 argumentos              esperado: 0            obtenido: 0            OK
[ 3] suma con 4 argumentos              esperado: 0            obtenido: 0            OK
[ 4] funcion no registrada              esperado: -1           obtenido: -1           OK
[ 5] main sin argumentos                esperado: 1            obtenido: 1            OK
[ 6] nombre NULL                        esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion16.md
```

**Científico**

```text
=== AUDITORIA SESION 16 - Registro de prototipos y aridad ===
Caso                               esperado:              obtenido:              resultado
[ 1] suma con 3 argumentos              esperado: 1            obtenido: 1            OK
[ 2] suma con 2 argumentos              esperado: 0            obtenido: 0            OK
[ 3] suma con 4 argumentos              esperado: 0            obtenido: 0            OK
[ 4] funcion no registrada              esperado: -1           obtenido: -1           OK
[ 5] main sin argumentos                esperado: 1            obtenido: 1            OK
[ 6] nombre NULL                        esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion16.md
```

* [x] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

La ejecución no utilizó sanitizadores. Por revisión, las dos versiones carecen de asignaciones dinámicas.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> El caso 5 comprobó que la firma de `main` con aridad cero acepta cero argumentos. El caso 6 comprobó que un nombre NULL devuelve `-1`. Ambas versiones ya contemplan ambos casos. En Artesano ajusté por revisión la validación de aridad negativa para que devuelva `-1` incluso cuando el nombre existe. Ese ajuste queda fuera de la cobertura del harness oficial.

---
**Firma digital:** `j3sus55`
