# Bitácora de Requerimientos y Auditoría IA — Sesión 39

**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Auditoría de Rendimiento y Memoria  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)

---

## 1. Fase 1: El Artesano (Dificultad Manual)

*Reto:* Inspección de tiempos y fugas de memoria  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*

> La dificultad técnica consiste en redondear hacia arriba la cantidad de bloques sin desbordar al multiplicar objetos por tamaño. También hay que devolver cero cuando la cantidad total de bytes es cero.
>
> Para analizar la bitácora, el balance de reservas debe mantenerse válido durante todo el recorrido. Una secuencia como `"f m"` es inconsistente desde su primer evento, aunque su balance final sea cero. Además, los eventos deben ser tokens completos, por lo que `"mm"` debe rechazarse.

Implementación de referencia asistida por IA para `artesano_sesion39_c.c`. Calcula los bloques mediante cociente y residuo, y procesa los eventos carácter por carácter comprobando sus límites de token.

Se adopta el modelo de bytes agregados indicado por el criterio de redondeo del laboratorio, calculando el techo de `objetos * tamano / bloque`. Este modelo no incorpora alineación ni desperdicio adicional por objetos indivisibles.

Como decisiones defensivas, cantidades negativas, bloque no positivo, productos no representables o resultados superiores a INT_MAX devuelven `-1`. Un tamaño de objeto cero requiere cero bloques. Una bitácora NULL devuelve `-1`.

Se utiliza el espacio ordinario como separador y se toleran espacios repetidos. La cadena debe terminar en nulo. El análisis contabiliza reservas vivas; el formato m/f carece de identificadores para asociar cada liberación con una reserva específica.

```c
#include "api_sesion39.h"
#include <limits.h>
#include <stdint.h>
#include <stddef.h>

int bloques_arena(int objetos, int tamano, int bloque) {
    if (objetos < 0 || tamano < 0 || bloque <= 0) {
        return -1;
    }

    if (objetos == 0 || tamano == 0) {
        return 0;
    }

    if ((uintmax_t)objetos > UINTMAX_MAX / (uintmax_t)tamano) {
        return -1;
    }

    uintmax_t bytes = (uintmax_t)objetos * (uintmax_t)tamano;
    uintmax_t cantidad = bytes / (uintmax_t)bloque;

    if (bytes % (uintmax_t)bloque != 0) {
        ++cantidad;
    }

    if (cantidad > INT_MAX) {
        return -1;
    }

    return (int)cantidad;
}

int fugas_en_log(const char *log) {
    if (log == NULL) return -1;

    int vivas = 0;
    const char *p = log;

    while (*p != '\0') {
        while (*p == ' ') {
            ++p;
        }

        if (*p == '\0') break;

        char evento = *p++;

        if (*p != '\0' && *p != ' ') {
            return -1;
        }

        if (evento == 'm') {
            if (vivas == INT_MAX) return -1;
            ++vivas;
        } else if (evento == 'f') {
            if (vivas == 0) return -1;
            --vivas;
        } else {
            return -1;
        }
    }

    return vivas;
}
```

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal

| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 y bibliotecas estándar. El harness utiliza GCC con `-std=c11 -Wall -Wextra -Werror`. |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores. |
| **Especificación (E)** | Compilador sin memory leaks en Heap. Calcular bloques mediante división redondeada y auditar el balance de reservas con tokens completos, utilizando strspn y strcspn. |
| **Output (O)** | Solo código modular y análisis de complejidad. |

### 2.2 Prompt Estructurado

```text
Contexto:
Implementa un módulo C que incluya api_sesion39.h.
El harness utiliza -std=c11 -Wall -Wextra -Werror.
La bitácora termina en nulo y utiliza espacios ordinarios como separadores.

Rol:
Actúa como ingeniero de software de sistemas y compiladores.

Especificación:
Conserva las firmas:
int bloques_arena(int objetos, int tamano, int bloque);
int fugas_en_log(const char *log);

En bloques_arena:
Calcula el techo de objetos * tamano / bloque.
Devuelve cero cuando objetos o tamano sean cero.
Para bytes positivos, utiliza:
1 + (bytes - 1) / bloque.

Realiza el producto mediante uintmax_t y comprueba su rango
antes de multiplicar.
Devuelve -1 para cantidades negativas, bloque no positivo
o un resultado que exceda INT_MAX.

En fugas_en_log:
Usa strspn para saltar espacios y strcspn para medir cada token.
Acepta únicamente tokens de un carácter:
m incrementa las reservas vivas.
f decrementa las reservas vivas.

Devuelve -1 si aparece una liberación con balance cero,
un token desconocido o un incremento que excedería INT_MAX.
La cadena vacía o formada únicamente por espacios devuelve cero.
Como decisión defensiva, log NULL devuelve -1.
Conserva el contenido de la bitácora.

Output:
Entrega ia_sesion39_c.c sin main() y explica su complejidad.
```

---

## 3. Código Devuelto por el Modelo

```c
#include "api_sesion39.h"
#include <limits.h>
#include <stdint.h>
#include <string.h>

int bloques_arena(int objetos, int tamano, int bloque) {
    if (objetos < 0 || tamano < 0 || bloque <= 0) {
        return -1;
    }

    if (objetos == 0 || tamano == 0) {
        return 0;
    }

    if ((uintmax_t)objetos > UINTMAX_MAX / (uintmax_t)tamano) {
        return -1;
    }

    uintmax_t bytes = (uintmax_t)objetos * (uintmax_t)tamano;

    uintmax_t cantidad =
        1 + (bytes - 1) / (uintmax_t)bloque;

    if (cantidad > INT_MAX) {
        return -1;
    }

    return (int)cantidad;
}

int fugas_en_log(const char *log) {
    if (log == NULL) return -1;

    int vivas = 0;

    while (*log != '\0') {
        log += strspn(log, " ");

        if (*log == '\0') break;

        size_t largo = strcspn(log, " ");

        if (largo != 1) {
            return -1;
        }

        switch (*log) {
            case 'm':
                if (vivas == INT_MAX) return -1;
                ++vivas;
                break;

            case 'f':
                if (vivas == 0) return -1;
                --vivas;
                break;

            default:
                return -1;
        }

        log += largo;
    }

    return vivas;
}
```

`bloques_arena` tiene tiempo `O(1)` y espacio auxiliar `O(1)` en ambas versiones. Utiliza un número fijo de operaciones y evita la fórmula `bytes + bloque - 1`, cuya suma podría desbordarse.

Sea `L` la longitud de la bitácora. `fugas_en_log` tiene tiempo `O(L)` y espacio auxiliar `O(1)`. Artesano examina directamente los eventos y sus delimitadores. La versión de IA localiza los espacios y mide los tokens mediante funciones de la biblioteca estándar.

Ambas versiones conservan las cadenas recibidas y carecen de reservas dinámicas.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)

*Pruebas ejecutadas:* Compilación de programas largos

Ambas implementaciones se compilaron con MSVC en modo C11 y las opciones `/W4 /WX`. Las dos superaron los seis casos del harness original y terminaron con código de salida cero.

También se comprobaron cantidades de bytes que llenan exactamente un bloque, casos que requieren un bloque adicional, cero objetos, tamaño cero, argumentos inválidos y cálculos próximos a INT_MAX.

Para las bitácoras se probaron puntero NULL, cadena vacía, espacios repetidos, tokens inválidos, eventos concatenados y liberaciones excesivas en posiciones intermedias. Se verificó que una cadena mutable conservara su contenido después del análisis.

La prueba de volumen utilizó una bitácora de 40,000 caracteres con 10,000 pares de reserva y liberación. Ambas versiones devolvieron cero. Todas las comprobaciones terminaron correctamente.

Queda pendiente repetir las pruebas con GCC, medir tiempos de forma sistemática y ejecutar un detector de memoria sobre un compilador completo. El harness comprueba estas funciones de cálculo y análisis; la compilación de programas largos queda pendiente de integración.

### Salida del harness

Salida obtenida en ambas implementaciones, presentada hasta el total. El programa imprime después su mensaje de cierre.

```text
=== AUDITORIA SESION 39 - Inspeccion de tiempos y fugas de memoria ===
Caso                               esperado:              obtenido:              resultado
[ 1] bloques_arena(1000, 32, 4096)      esperado: 8            obtenido: 8            OK
[ 2] bloques_arena(10, 32, 1024)        esperado: 1            obtenido: 1            OK
[ 3] bloques_arena(0, 32, 4096)         esperado: 0            obtenido: 0            OK
[ 4] fugas_en_log("m f")                esperado: 0            obtenido: 0            OK
[ 5] fugas_en_log("m m f")              esperado: 1            obtenido: 1            OK
[ 6] fugas_en_log("f")                  esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
```

La revisión confirmó comprobaciones antes de multiplicar o incrementar, recorridos sobre cadenas terminadas en nulo y ausencia de reservas dinámicas. Las pruebas ejecutadas verificaron entradas límite, conservación de la bitácora y procesamiento de un registro largo.

* [x] Caso base y límites superados sin *Crash*.
* [x] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

### Reporte Crítico

*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*

> El harness original deja sin comprobar una bitácora cuyo balance final es cero pero contiene una liberación inválida en un punto intermedio. Se agregó `"m f f m"` y ambas implementaciones devolvieron `-1` al encontrar la segunda liberación, porque en ese momento el balance ya era cero.
>
> También se verificó que `"mm f"` sea rechazado. Contar caracteres aislados podría interpretar incorrectamente ese primer token como dos reservas, aunque el contrato únicamente acepta los tokens completos m y f.
>
> La versión de IA entregada ya contempla estas condiciones. La auditoría amplió la cobertura del harness y comprobó una bitácora larga sin requerir una corrección del código.

---

**Firma digital:** [mi usuario de GitHub]
