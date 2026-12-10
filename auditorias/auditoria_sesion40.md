# Bitácora de Requerimientos y Auditoría IA — Sesión 40

**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Hito 4: Demostración Final del Compilador  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)

---

## 1. Fase 1: El Artesano (Dificultad Manual)

*Reto:* Compilador Modular Funcional Completo  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*

> La dificultad técnica consiste en conservar el estado de las variables durante el recorrido y actualizar una entrada existente cuando se reasigna su nombre. Crear una entrada nueva en cada asignación agotaría innecesariamente la tabla y podría dejar lecturas con valores anteriores.
>
> También hay que reconocer return como una palabra completa. Un identificador como return_value debe tratarse como variable. El primer return termina inmediatamente la ejecución y las variables que todavía no tienen asignación se evalúan como cero.

Implementación de referencia asistida por IA para `artesano_sesion40_c.c`. Conserva los ayudantes proporcionados por el laboratorio y busca las variables desde el inicio de la tabla.

Se utiliza una tabla local de hasta dieciséis variables, reiniciada en cada llamada. Los identificadores deben tener como máximo quince caracteres. Como decisión defensiva, una nueva variable que exceda la capacidad o un identificador de asignación demasiado largo termina con resultado cero.

Los ayudantes originales realizan aritmética con long sin comprobar desbordamientos. Por ello, se supone que los literales, sus magnitudes, las negaciones y los resultados intermedios son representables en long. Se reciben programas válidos del lenguaje descrito, con como máximo un operador binario por expresión.

```c
#include "api_sesion40.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Ayudantes proporcionados por el laboratorio. */
const char *saltar(const char *p) {
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') p++;
    return p;
}

int es_letra(char c) {
    return isalpha((unsigned char)c) || c == '_';
}

int es_alnum(char c) {
    return isalnum((unsigned char)c) || c == '_';
}

const char *leer_nombre(const char *p, char *destino, int cap) {
    int len = 0;
    while (es_alnum(*p)) {
        if (len < cap - 1) destino[len++] = *p;
        p++;
    }
    destino[len] = '\0';
    return p;
}

long buscar(const Variable *vars, int n, const char *nombre) {
    for (int i = 0; i < n; i++) {
        if (strcmp(vars[i].nombre, nombre) == 0) return vars[i].valor;
    }
    return 0;
}

const char *leer_atomo(const char *p, const Variable *vars, int n, long *valor) {
    p = saltar(p);
    int signo = 1;
    if (*p == '+' || *p == '-') {
        if (*p == '-') signo = -1;
        p++;
        p = saltar(p);
    }
    if (*p >= '0' && *p <= '9') {
        long v = 0;
        while (*p >= '0' && *p <= '9') {
            v = v * 10 + (*p - '0');
            p++;
        }
        *valor = signo * v;
        return p;
    }
    if (es_letra(*p)) {
        char nombre[16];
        p = leer_nombre(p, nombre, 16);
        *valor = signo * buscar(vars, n, nombre);
        return p;
    }
    *valor = 0;
    return p;
}

long evaluar(const char *p, const Variable *vars, int n, const char **fin) {
    long a = 0;
    long b = 0;
    p = leer_atomo(p, vars, n, &a);
    p = saltar(p);
    if (*p == '+' || *p == '-' || *p == '*') {
        char op = *p;
        p++;
        p = leer_atomo(p, vars, n, &b);
        if (op == '+') a += b;
        else if (op == '-') a -= b;
        else a *= b;
    }
    *fin = p;
    return a;
}

long ejecutar_programa(const char *fuente) {
    if (fuente == NULL) return 0;

    Variable vars[16] = {{0}};
    int total = 0;
    const char *p = fuente;

    while (*(p = saltar(p)) != '\0') {
        if (*p == ';') {
            ++p;
            continue;
        }

        if (strncmp(p, "return", 6) == 0 && !es_alnum(p[6])) {
            return evaluar(p + 6, vars, total, &p);
        }

        if (!es_letra(*p)) return 0;

        char nombre[16];
        const char *inicio = p;

        p = leer_nombre(p, nombre, 16);

        if (p - inicio > 15) return 0;

        p = saltar(p);

        if (*p != '=') return 0;

        ++p;

        long valor = evaluar(p, vars, total, &p);

        p = saltar(p);

        if (*p != ';' && *p != '\0') return 0;

        int indice = 0;

        while (indice < total &&
               strcmp(vars[indice].nombre, nombre) != 0) {
            ++indice;
        }

        if (indice == total) {
            if (total == 16) return 0;

            memcpy(vars[indice].nombre, nombre, strlen(nombre) + 1);
            ++total;
        }

        vars[indice].valor = valor;
    }

    return 0;
}
```

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal

| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 y bibliotecas estándar. El harness utiliza GCC con `-std=c11 -Wall -Wextra -Werror`. |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores. |
| **Especificación (E)** | Reporte Final de Arquitectura y Pruebas. Integrar lectura de sentencias, tabla de variables, evaluación de expresiones y terminación por return utilizando los ayudantes del laboratorio. |
| **Output (O)** | Solo código modular y análisis de complejidad. |

### 2.2 Prompt Estructurado

```text
Contexto:
Implementa un módulo C que incluya api_sesion40.h.
El harness utiliza -std=c11 -Wall -Wextra -Werror.
Conserva los ayudantes proporcionados por el laboratorio.

Los programas utilizan asignaciones y return.
Cada expresión contiene como máximo un operador binario entre átomos.
Los identificadores tienen hasta quince caracteres.
Los cálculos son representables en long.

Rol:
Actúa como ingeniero de software de sistemas y compiladores.

Especificación:
Conserva la firma:
long ejecutar_programa(const char *fuente);

Utiliza una tabla local de dieciséis variables.
Reinicia el estado en cada llamada.

Lee primero el nombre inicial de cada sentencia.
Si el nombre completo es return, evalúa su expresión y devuelve
inmediatamente el resultado.
Un nombre como return_value debe seguir siendo un identificador.

Para una asignación:
Exige el signo igual.
Evalúa la expresión usando la tabla actual.
Busca la variable desde el final de la tabla.
Actualiza su valor si existe o agrega una entrada si hay capacidad.

Utiliza evaluar para resolver +, - y *.
Las variables no asignadas valen cero según buscar.
Tolera espacios y separadores vacíos.
Devuelve cero para NULL, programa vacío o ausencia de return.

Como validación defensiva, devuelve cero si se exceden dieciséis
variables, un identificador de asignación supera quince caracteres
o la estructura de una asignación es inválida.

Output:
Entrega ia_sesion40_c.c completo, sin main(), incluyendo los
ayudantes originales y el análisis de complejidad.
```

---

## 3. Código Devuelto por el Modelo

```c
#include "api_sesion40.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Ayudantes proporcionados por el laboratorio. */
const char *saltar(const char *p) {
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') p++;
    return p;
}

int es_letra(char c) {
    return isalpha((unsigned char)c) || c == '_';
}

int es_alnum(char c) {
    return isalnum((unsigned char)c) || c == '_';
}

const char *leer_nombre(const char *p, char *destino, int cap) {
    int len = 0;
    while (es_alnum(*p)) {
        if (len < cap - 1) destino[len++] = *p;
        p++;
    }
    destino[len] = '\0';
    return p;
}

long buscar(const Variable *vars, int n, const char *nombre) {
    for (int i = 0; i < n; i++) {
        if (strcmp(vars[i].nombre, nombre) == 0) return vars[i].valor;
    }
    return 0;
}

const char *leer_atomo(const char *p, const Variable *vars, int n, long *valor) {
    p = saltar(p);
    int signo = 1;
    if (*p == '+' || *p == '-') {
        if (*p == '-') signo = -1;
        p++;
        p = saltar(p);
    }
    if (*p >= '0' && *p <= '9') {
        long v = 0;
        while (*p >= '0' && *p <= '9') {
            v = v * 10 + (*p - '0');
            p++;
        }
        *valor = signo * v;
        return p;
    }
    if (es_letra(*p)) {
        char nombre[16];
        p = leer_nombre(p, nombre, 16);
        *valor = signo * buscar(vars, n, nombre);
        return p;
    }
    *valor = 0;
    return p;
}

long evaluar(const char *p, const Variable *vars, int n, const char **fin) {
    long a = 0;
    long b = 0;
    p = leer_atomo(p, vars, n, &a);
    p = saltar(p);
    if (*p == '+' || *p == '-' || *p == '*') {
        char op = *p;
        p++;
        p = leer_atomo(p, vars, n, &b);
        if (op == '+') a += b;
        else if (op == '-') a -= b;
        else a *= b;
    }
    *fin = p;
    return a;
}

long ejecutar_programa(const char *fuente) {
    if (fuente == NULL) return 0;

    Variable vars[16] = {{0}};
    int total = 0;
    const char *p = fuente;

    while (*(p = saltar(p)) != '\0') {
        if (*p == ';') {
            ++p;
            continue;
        }

        if (!es_letra(*p)) return 0;

        char nombre[16];
        const char *inicio = p;

        p = leer_nombre(p, nombre, 16);

        if (p - inicio > 15) return 0;

        if (strcmp(nombre, "return") == 0) {
            return evaluar(p, vars, total, &p);
        }

        p = saltar(p);

        if (*p != '=') return 0;

        ++p;

        long valor = evaluar(p, vars, total, &p);

        p = saltar(p);

        if (*p != ';' && *p != '\0') return 0;

        int indice = total - 1;

        while (indice >= 0 &&
               strcmp(vars[indice].nombre, nombre) != 0) {
            --indice;
        }

        if (indice < 0) {
            if (total == 16) return 0;

            indice = total++;
            memcpy(vars[indice].nombre, nombre, strlen(nombre) + 1);
        }

        vars[indice].valor = valor;
    }

    return 0;
}
```

Sea `L` la longitud del programa. Ambas implementaciones tienen tiempo `O(L)` para los límites establecidos, porque cada búsqueda revisa como máximo dieciséis variables y cada nombre tiene longitud acotada.

El espacio auxiliar es `O(1)`, dado que la tabla y los buffers locales tienen tamaños fijos.

Los ayudantes se conservan en ambas versiones porque el laboratorio solicita reutilizarlos. Artesano detecta return antes de leer el nombre y busca las asignaciones desde el inicio. La versión de IA reconoce primero el identificador completo y busca las variables desde el final.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)

*Pruebas ejecutadas:* Seis programas representativos (la batería de 10 va en el proyecto)

Ambas implementaciones se compilaron con MSVC en modo C11 y las opciones `/W4 /WX`. Las dos superaron los seis programas del harness original y terminaron con código de salida cero.

También se ejecutaron trece comprobaciones complementarias de fuente NULL, programa vacío, separadores vacíos, ausencia de return, reasignación de variables y terminación inmediata al encontrar el primer return.

Se comprobó además un identificador llamado return_value, signos unarios sobre números y variables, lectura de una variable no asignada y reinicio del estado entre llamadas.

Las pruebas de capacidad confirmaron que dieciséis variables permiten reasignar una existente y que intentar agregar una decimoséptima termina con cero. Todas las comprobaciones terminaron correctamente.

Queda pendiente repetir las pruebas con GCC, ejecutar la batería formal de diez programas del proyecto y comprobar el pipeline completo hasta ensamblado, enlace y ejecución nativa. Los ayudantes requieren controles adicionales si se desea admitir aritmética fuera del rango de long o entradas sintácticamente arbitrarias.

### Salida del harness

Salida obtenida en ambas implementaciones, presentada hasta el total. El programa imprime después su mensaje de cierre.

```text
=== AUDITORIA SESION 40 - Compilador Modular Funcional Completo ===
Caso                               esperado:              obtenido:              resultado
[ 1] x = 5; return x + 3                esperado: 8            obtenido: 8            OK
[ 2] x = 2; y = x * 3; return y - 1     esperado: 5            obtenido: 5            OK
[ 3] a = 4; b = a * a; return b         esperado: 16           obtenido: 16           OK
[ 4] return 7                           esperado: 7            obtenido: 7            OK
[ 5] x = 0; return x                    esperado: 0            obtenido: 0            OK
[ 6] return z                           esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
```

La revisión confirmó controles de capacidad antes de insertar variables, copia de nombres de asignación validados y ausencia de reservas dinámicas. Las verificaciones se realizaron dentro de los supuestos de longitud de identificadores, sintaxis válida y aritmética representable establecidos anteriormente.

* [x] Caso base y límites superados sin *Crash*.
* [x] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

### Reporte Crítico

*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*

> El harness original deja sin comprobar la reasignación de una variable. Se agregó `"x=1;x=x+2;return x"` y ambas versiones devolvieron tres, confirmando que actualizan la entrada existente y evalúan la expresión con el estado anterior.
>
> También se comprobó `"return_value=9;return return_value"`. Ambas implementaciones devolvieron nueve, evitando confundir el prefijo del identificador con la palabra reservada return.
>
> La versión de IA entregada ya contempla estas condiciones. La auditoría amplió las pruebas y confirmó el reinicio de la tabla entre llamadas. Los controles de desbordamiento aritmético permanecen como una limitación de los ayudantes originales.

---

**Firma digital:** [mi usuario de GitHub]
