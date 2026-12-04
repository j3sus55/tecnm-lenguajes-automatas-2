# Bitácora de Requerimientos y Auditoría IA — Sesión 03
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Google Colab, Mágicos y Flujo de Entrega  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Escritura y conteo de líneas en archivos  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> El código Artesano existente se incluye como referencia asistida por IA. La dificultad es distinguir un archivo vacío de una última línea sin `\n`, y cerrar el flujo incluso cuando falla una lectura o escritura. [Archivo Artesano](../laboratorios/sesion03/artesano_sesion03_c.c)

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C11 con GCC y biblioteca estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Escritura y recuento de líneas con `stdio.h`. Devuelve `-1` ante errores de archivo. |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Implementa escribir_texto y contar_lineas con las firmas de api_sesion03.h.
Escribe con fopen y fputs. Devuelve 0 al completar o -1 ante error.
Lee con fgetc y cuenta cada línea al consumir su primer carácter.
Cuenta también la última línea sin salto. Un archivo vacío cuenta 0.
Devuelve -1 ante errores de apertura, lectura o cierre, o si el conteo
no cabe en int. Cierra todo archivo que abras. Entrega código sin main
y explica la complejidad.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion03.h"
#include <limits.h>
#include <stdio.h>

int escribir_texto(const char *ruta, const char *texto)
{
    FILE *archivo;

    if (ruta == NULL || texto == NULL) {
        return -1;
    }

    archivo = fopen(ruta, "w");

    if (archivo == NULL) {
        return -1;
    }

    if (fputs(texto, archivo) == EOF) {
        fclose(archivo);
        return -1;
    }

    if (fclose(archivo) == EOF) {
        return -1;
    }

    return 0;
}

int contar_lineas(const char *ruta)
{
    if (ruta == NULL) return -1;
    FILE *archivo = fopen(ruta, "r");
    if (archivo == NULL) return -1;

    int lineas = 0;
    int inicio_de_linea = 1;
    int caracter;
    while ((caracter = fgetc(archivo)) != EOF) {
        if (inicio_de_linea) {
            if (lineas == INT_MAX) {
                fclose(archivo);
                return -1;
            }
            ++lineas;
        }
        inicio_de_linea = caracter == '\n';
    }

    int error = ferror(archivo);
    return fclose(archivo) == EOF || error ? -1 : lineas;
}
```

Para `n` caracteres, cada función usa O(n) de tiempo y O(1) de espacio auxiliar.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Archivo vacío, sin salto final y ruta inexistente

### Salida del harness
Ejecuté el harness oficial en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror`.

**Artesano**

```text
=== AUDITORIA SESION 03 - Archivos: escribir y contar lineas ===
Caso                               esperado:              obtenido:              resultado
[ 1] escribir_texto(...)==0             esperado: 0            obtenido: 0            OK
[ 2] contar_lineas(3 lineas)            esperado: 3            obtenido: 3            OK
[ 3] contar_lineas(sin salto final)     esperado: 2            obtenido: 2            OK
[ 4] contar_lineas(archivo vacio)       esperado: 0            obtenido: 0            OK
[ 5] contar_lineas(inexistente)         esperado: -1           obtenido: -1           OK
[ 6] escribir_texto(ruta invalida)      esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion03.md
```

**Científico**

```text
=== AUDITORIA SESION 03 - Archivos: escribir y contar lineas ===
Caso                               esperado:              obtenido:              resultado
[ 1] escribir_texto(...)==0             esperado: 0            obtenido: 0            OK
[ 2] contar_lineas(3 lineas)            esperado: 3            obtenido: 3            OK
[ 3] contar_lineas(sin salto final)     esperado: 2            obtenido: 2            OK
[ 4] contar_lineas(archivo vacio)       esperado: 0            obtenido: 0            OK
[ 5] contar_lineas(inexistente)         esperado: -1           obtenido: -1           OK
[ 6] escribir_texto(ruta invalida)      esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion03.md
```

* [x] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

La revisión del código confirmó el cierre del flujo y el uso de memoria auxiliar constante. El harness se ejecutó sin sanitizadores ni detector de fugas.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> La última línea sin salto final ya estaba contemplada. El caso 3 del harness escribió `a\nb` sin salto al final y obtuvo 2 en ambas versiones. Científico cuenta la segunda línea cuando lee `b`. El caso 4 comprobó que un archivo vacío devuelve 0. La protección de Científico contra conteos superiores a `INT_MAX` se revisó en el código y queda fuera de las pruebas del harness.

---
**Firma digital:** `j3sus55`
