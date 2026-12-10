# Bitácora de Requerimientos y Auditoría IA — Sesión 36

**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Traducción de Comparaciones y Saltos  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)

---

## 1. Fase 1: El Artesano (Dificultad Manual)

*Reto:* Instrucciones cmp, jmp y saltos condicionales  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*

> La dificultad técnica consiste en elegir familias diferentes de saltos para comparaciones con signo y sin signo. Menor que utiliza jl con signo y jb sin signo, mientras que igualdad y diferencia conservan je y jne en ambos casos.
>
> También hay que comparar el operador completo para distinguir `<` de `<=`. Al evaluar los operandos conviene utilizar comparaciones directas, porque calcular primero `a - b` puede desbordarse con valores extremos.

Implementación de referencia asistida por IA para `artesano_sesion36_c.c`. Utiliza condiciones explícitas para seleccionar cada salto y evaluar cada operador.

Como decisión defensiva, un operador NULL produce `"nop"` en `salto_para` y cero en `evaluar_salto`. Cualquier valor distinto de cero en `con_signo` selecciona los saltos con signo.

`evaluar_salto` recibe valores long con signo y carece de una bandera de signo. Por ello evalúa comparaciones con signo. La selección de mnemónicos sin signo se realiza mediante `salto_para`. Las cadenas recibidas deben terminar en nulo.

```c
#include "api_sesion36.h"
#include <string.h>

const char *salto_para(const char *operador, int con_signo) {
    if (operador == NULL) return "nop";

    if (strcmp(operador, "==") == 0) return "je";
    if (strcmp(operador, "!=") == 0) return "jne";

    if (con_signo) {
        if (strcmp(operador, "<") == 0) return "jl";
        if (strcmp(operador, "<=") == 0) return "jle";
        if (strcmp(operador, ">") == 0) return "jg";
        if (strcmp(operador, ">=") == 0) return "jge";
    } else {
        if (strcmp(operador, "<") == 0) return "jb";
        if (strcmp(operador, "<=") == 0) return "jbe";
        if (strcmp(operador, ">") == 0) return "ja";
        if (strcmp(operador, ">=") == 0) return "jae";
    }

    return "nop";
}

int evaluar_salto(const char *operador, long a, long b) {
    if (operador == NULL) return 0;

    if (strcmp(operador, "<") == 0) return a < b;
    if (strcmp(operador, "<=") == 0) return a <= b;
    if (strcmp(operador, ">") == 0) return a > b;
    if (strcmp(operador, ">=") == 0) return a >= b;
    if (strcmp(operador, "==") == 0) return a == b;
    if (strcmp(operador, "!=") == 0) return a != b;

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
| **Especificación (E)** | Mapeo de banderas de estado de CPU. Seleccionar saltos mediante una tabla y evaluar las relaciones menor, igual y mayor mediante máscaras de resultados aceptados. |
| **Output (O)** | Solo código modular y análisis de complejidad. |

### 2.2 Prompt Estructurado

```text
Contexto:
Implementa un módulo C que incluya api_sesion36.h.
El harness utiliza -std=c11 -Wall -Wextra -Werror.
Las cadenas recibidas terminan en nulo.

Rol:
Actúa como ingeniero de software de sistemas y compiladores.

Especificación:
Conserva las firmas:
const char *salto_para(const char *operador, int con_signo);
int evaluar_salto(const char *operador, long a, long b);

Construye una tabla para los operadores:
<, <=, >, >=, == y !=.

Relaciona los cuatro operadores de orden con:
jl, jle, jg y jge cuando con_signo sea distinto de cero.
jb, jbe, ja y jae cuando con_signo sea cero.
Usa je para igualdad y jne para diferencia en ambos modos.

Asocia a cada operador una máscara de relaciones aceptadas:
menor=1, igual=2 y mayor=4.
Determina la relación entre a y b mediante comparaciones directas,
evitando restarlos.
Devuelve exactamente uno o cero según la máscara.

Devuelve nop para un operador desconocido o NULL.
Una comparación desconocida o NULL devuelve cero.
Busca los operadores por coincidencia completa mediante strcmp.

Output:
Entrega ia_sesion36_c.c sin main() y explica su complejidad.
```

---

## 3. Código Devuelto por el Modelo

```c
#include "api_sesion36.h"
#include <string.h>

typedef struct {
    const char *operador;
    const char *con_signo;
    const char *sin_signo;
    unsigned int resultados;
} Regla;

/* Bits de resultados aceptados: menor=1, igual=2, mayor=4. */
static const Regla reglas[] = {
    {"<",  "jl",  "jb",  1},
    {"<=", "jle", "jbe", 3},
    {">",  "jg",  "ja",  4},
    {">=", "jge", "jae", 6},
    {"==", "je",  "je",  2},
    {"!=", "jne", "jne", 5}
};

static const Regla *buscar_regla(const char *operador) {
    if (operador == NULL) return NULL;

    for (unsigned int i = 0; i < sizeof reglas / sizeof reglas[0]; ++i) {
        if (strcmp(operador, reglas[i].operador) == 0) {
            return &reglas[i];
        }
    }

    return NULL;
}

const char *salto_para(const char *operador, int con_signo) {
    const Regla *regla = buscar_regla(operador);

    if (regla == NULL) return "nop";

    if (con_signo) {
        return regla->con_signo;
    }

    return regla->sin_signo;
}

int evaluar_salto(const char *operador, long a, long b) {
    const Regla *regla = buscar_regla(operador);

    if (regla == NULL) return 0;

    unsigned int resultado = 2;

    if (a < b) {
        resultado = 1;
    } else if (a > b) {
        resultado = 4;
    }

    return (regla->resultados & resultado) != 0;
}
```

Ambas funciones tienen tiempo `O(1)` y espacio auxiliar `O(1)`. El conjunto contiene seis operadores de longitud máxima dos, por lo que la búsqueda realiza una cantidad acotada de comparaciones.

Artesano evalúa cada relación mediante condiciones específicas. La versión de IA obtiene una relación básica entre los operandos y consulta si el operador la acepta mediante una máscara de bits.

Las cadenas de los mnemónicos tienen almacenamiento estático y permanecen válidas después de terminar la llamada.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)

*Pruebas ejecutadas:* Estructuras if y ciclos en ensamblador

Ambas implementaciones se compilaron con MSVC en modo C11 y las opciones `/W4 /WX`. Las dos superaron los seis casos del harness original y terminaron con código de salida cero.

También se verificaron los seis operadores en los modos con signo y sin signo, además de una bandera de signo negativa. Para cada operador se comprobaron operandos menores, iguales y mayores, incluyendo valores negativos y las combinaciones LONG_MIN con LONG_MAX.

Las pruebas adicionales de operador NULL, vacío, desconocido o acompañado de texto sobrante también terminaron correctamente.

Queda pendiente repetir las pruebas con GCC y contrastar las comparaciones con secuencias cmp y saltos ejecutadas en ensamblador. En MSVC, long tiene 32 bits, por lo que también queda pendiente verificar los extremos de long de 64 bits en el entorno del laboratorio.

### Salida del harness

Salida obtenida en ambas implementaciones, presentada hasta el total. El programa imprime después su mensaje de cierre.

```text
=== AUDITORIA SESION 36 - Instrucciones cmp, jmp y saltos condicionales ===
Caso                               esperado:              obtenido:              resultado
[ 1] salto_para("<", 1)                 esperado: jl           obtenido: jl           OK
[ 2] salto_para("<", 0)                 esperado: jb           obtenido: jb           OK
[ 3] salto_para("==", 0)                esperado: je           obtenido: je           OK
[ 4] evaluar_salto("<", 3, 5)           esperado: 1            obtenido: 1            OK
[ 5] evaluar_salto(">=", 5, 5)          esperado: 1            obtenido: 1            OK
[ 6] evaluar_salto("!=", 7, 7)          esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
```

La revisión confirmó comprobaciones de NULL antes de comparar cadenas, recorridos acotados de la tabla y ausencia de reservas dinámicas. Las pruebas ejecutadas verificaron todos los mnemónicos y las relaciones entre operandos, incluidos los extremos del tipo long del entorno utilizado.

* [x] Caso base y límites superados sin *Crash*.
* [x] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

### Reporte Crítico

*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*

> El harness original deja sin comprobar comparaciones entre extremos del tipo long. Una implementación que calcule `a - b` para determinar el orden puede desbordarse al comparar LONG_MIN con LONG_MAX. Ambas versiones utilizan comparaciones directas y superaron las pruebas de orden en las dos direcciones.
>
> También se comprobó que los saltos de igualdad y diferencia permanezcan iguales en ambos modos de signo, y que los operadores con texto sobrante sean rechazados.
>
> La versión de IA entregada ya contempla estas condiciones. La auditoría amplió las pruebas del harness sin requerir una corrección del código.

---

**Firma digital:** [mi usuario de GitHub]
