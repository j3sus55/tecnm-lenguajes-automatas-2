# Bitácora de Requerimientos y Auditoría IA — Sesión 38

**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Enlace y Creación de Binarios ELF  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)

---

## 1. Fase 1: El Artesano (Dificultad Manual)

*Reto:* Llamada a ensamblador as y enlazador gcc  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*

> La dificultad técnica consiste en conservar únicamente los ocho bits bajos del retorno. Por ejemplo, 256 produce cero y menos uno produce 255. Utilizar solamente el residuo de una división puede producir valores negativos y requiere normalización.
>
> Para contar símbolos pendientes, hay que comprobar el final completo de cada token. Una cadena como `"printf:Uextra"` contiene `:U`, pero debe excluirse del conteo porque ese texto no está al final del token. Además, el recorrido debe conservar la tabla recibida.

Implementación de referencia asistida por IA para `artesano_sesion38_c.c`. Aplica una máscara al retorno y recorre los límites de cada token para comprobar su sufijo.

Se utiliza el espacio ordinario como separador, conforme al contrato. Los espacios repetidos se toleran. Como decisión defensiva, una tabla NULL devuelve cero. Se supone una cadena terminada en nulo y una cantidad de símbolos contables representable mediante int.

Cada token terminado en `:U` se cuenta de forma independiente, incluso si el mismo nombre aparece repetido.

```c
#include "api_sesion38.h"
#include <stddef.h>

int codigo_salida(int retorno_main) {
    return (int)((unsigned int)retorno_main & 0xFFU);
}

int simbolos_sin_resolver(const char *tabla) {
    if (tabla == NULL) return 0;

    int cantidad = 0;
    const char *p = tabla;

    while (*p != '\0') {
        while (*p == ' ') {
            ++p;
        }

        const char *inicio = p;

        while (*p != '\0' && *p != ' ') {
            ++p;
        }

        if (p - inicio >= 2 && p[-2] == ':' && p[-1] == 'U') {
            ++cantidad;
        }
    }

    return cantidad;
}
```

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal

| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 y bibliotecas estándar. El harness utiliza GCC con `-std=c11 -Wall -Wextra -Werror`. |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores. |
| **Especificación (E)** | Generación de binario ejecutable nativo como contexto del enlace. Calcular el código de salida y contar símbolos pendientes mediante reconocimiento directo del sufijo al final de cada token. |
| **Output (O)** | Solo código modular y análisis de complejidad. |

### 2.2 Prompt Estructurado

```text
Contexto:
Implementa un módulo C que incluya api_sesion38.h.
El harness utiliza -std=c11 -Wall -Wextra -Werror.
La tabla es una cadena terminada en nulo con tokens separados
por espacios ordinarios. El conteo cabe en int.

Rol:
Actúa como ingeniero de software de sistemas y compiladores.

Especificación:
Conserva las firmas:
int codigo_salida(int retorno_main);
int simbolos_sin_resolver(const char *tabla);

Implementa codigo_salida mediante residuo módulo 256.
Si el residuo es negativo, suma 256 para obtener un valor
entre cero y 255, equivalente al recorte de los ocho bits bajos.

Implementa simbolos_sin_resolver recorriendo la cadena sin modificarla.
Cuenta una aparición de :U únicamente cuando el carácter siguiente
sea un espacio o el terminador nulo.
Evita accesos posteriores al final mediante evaluación en cortocircuito.

Una tabla vacía o formada únicamente por espacios devuelve cero.
Como decisión defensiva, una tabla NULL también devuelve cero.
Cada token terminado en :U cuenta por separado, aunque repita nombre.

Output:
Entrega ia_sesion38_c.c sin main() y explica su complejidad.
```

---

## 3. Código Devuelto por el Modelo

```c
#include "api_sesion38.h"
#include <stddef.h>

int codigo_salida(int retorno_main) {
    int codigo = retorno_main % 256;

    if (codigo < 0) {
        codigo += 256;
    }

    return codigo;
}

int simbolos_sin_resolver(const char *tabla) {
    if (tabla == NULL) return 0;

    int cantidad = 0;

    for (const char *p = tabla; *p != '\0'; ++p) {
        if (*p == ':' && p[1] == 'U' &&
            (p[2] == '\0' || p[2] == ' ')) {
            ++cantidad;
        }
    }

    return cantidad;
}
```

`codigo_salida` tiene tiempo `O(1)` y espacio auxiliar `O(1)` en ambas implementaciones. Artesano aplica una máscara de bits y la versión de IA normaliza el residuo módulo 256.

Sea `L` la longitud de la tabla. `simbolos_sin_resolver` tiene tiempo `O(L)` y espacio auxiliar `O(1)` en ambas versiones.

Artesano identifica los límites de cada token y revisa sus últimos caracteres. La versión de IA reconoce directamente el sufijo `:U` seguido del límite del token. Ninguna versión copia ni modifica la tabla.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)

*Pruebas ejecutadas:* Comprobación de código de salida ($?)

Ambas implementaciones se compilaron con MSVC en modo C11 y las opciones `/W4 /WX`. Las dos superaron los seis casos del harness original y terminaron con código de salida cero.

También se comprobaron 2,049 retornos consecutivos, desde menos 1024 hasta 1024, contrastando el resultado con la máscara de ocho bits. Se verificaron además los extremos INT_MIN e INT_MAX y valores cercanos a los límites 255 y 256.

Para los símbolos se probaron tabla NULL, espacios repetidos, tokens definidos e indefinidos mezclados, sufijos incompletos, diferencias de mayúsculas, nombres repetidos y un token largo terminado en `:U`. También se comprobó que la tabla mutable conservara su contenido después de la consulta. Todas las pruebas terminaron correctamente.

Queda pendiente repetir las pruebas con GCC y contrastar las predicciones con el código de salida de programas ELF ejecutados en Linux y con símbolos pendientes de archivos objeto reales.

### Salida del harness

Salida obtenida en ambas implementaciones, presentada hasta el total. El programa imprime después su mensaje de cierre.

```text
=== AUDITORIA SESION 38 - Llamada a ensamblador as y enlazador gcc ===
Caso                               esperado:              obtenido:              resultado
[ 1] codigo_salida(42)                  esperado: 42           obtenido: 42           OK
[ 2] codigo_salida(256)                 esperado: 0            obtenido: 0            OK
[ 3] codigo_salida(-1)                  esperado: 255          obtenido: 255          OK
[ 4] simbolos_sin_resolver("printf:U malloc:U main:T") esperado: 2            obtenido: 2            OK
[ 5] simbolos_sin_resolver("")          esperado: 0            obtenido: 0            OK
[ 6] simbolos_sin_resolver("main:T")    esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
```

La revisión confirmó recorridos sobre cadenas terminadas en nulo, protección de los accesos mediante condiciones previas y ausencia de reservas dinámicas. La ejecución verificó los límites numéricos, los sufijos y la conservación de la tabla.

* [x] Caso base y límites superados sin *Crash*.
* [x] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

### Reporte Crítico

*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*

> El harness original deja sin comprobar tokens que contienen `:U` en una posición intermedia. Buscar únicamente esa subcadena podría contar incorrectamente `"a:Uextra"`. Se agregó una prueba con `"a:Ux b:Uextra c:UT"` y ambas implementaciones devolvieron cero.
>
> También se verificó el retorno menos 257. Su residuo en C es negativo, por lo que la versión de IA suma 256 para obtener 255, coincidiendo con el recorte a ocho bits.
>
> La versión de IA entregada ya contempla estas condiciones. La auditoría amplió la cobertura del harness sin requerir una corrección del código.

---

**Firma digital:** [mi usuario de GitHub]
