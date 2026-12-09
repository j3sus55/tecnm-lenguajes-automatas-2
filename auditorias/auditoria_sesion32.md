# Bitácora de Requerimientos y Auditoría IA — Sesión 32

**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Asignación Ingenua de Registros  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)

---

## 1. Fase 1: El Artesano (Dificultad Manual)

*Reto:* Asignador directo de temporales a registros  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*

> La dificultad técnica consiste en interpretar completamente el nombre del temporal antes de calcular su desplazamiento. El nombre debe comenzar con `t` y contener al menos un dígito. Una cadena como `"t7x"` debe rechazarse aunque tenga un prefijo numérico válido.
>
> También hay que aplicar correctamente la fórmula `-8 * (N + 1)`. El temporal cero ocupa el desplazamiento menos ocho. Para valores grandes de N, se debe comprobar que el desplazamiento sea representable mediante int antes de efectuar las operaciones.

Implementación de referencia asistida por IA para `artesano_sesion32_c.c`. Valida los caracteres, convierte el número mediante strtoumax y selecciona los registros mediante switch.

Como decisión defensiva para un caso que el contrato deja sin definir, un desplazamiento fuera del rango de int devuelve cero. Un temporal NULL también devuelve cero. Los ceros iniciales son válidos porque el nombre sigue siendo t seguida de dígitos.

El límite se calcula a partir de INT_MIN para admitir también el desplazamiento negativo extremo cuando corresponde. La expresión final evita convertir una magnitud positiva que exceda INT_MAX.

```c
#include "api_sesion32.h"
#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <stddef.h>

int slot_temporal(const char *temporal) {
    if (temporal == NULL || temporal[0] != 't') {
        return 0;
    }

    const char *digitos = temporal + 1;

    if (*digitos == '\0') return 0;

    for (const char *p = digitos; *p != '\0'; ++p) {
        if (*p < '0' || *p > '9') {
            return 0;
        }
    }

    errno = 0;

    char *fin;
    uintmax_t numero = strtoumax(digitos, &fin, 10);

    if (errno == ERANGE || *fin != '\0') {
        return 0;
    }

    uintmax_t magnitud_minima = (uintmax_t)(-(INT_MIN + 1)) + 1;
    uintmax_t limite = magnitud_minima / 8 - 1;

    if (numero > limite) return 0;

    uintmax_t bytes = 8 * (numero + 1);

    return -(int)(bytes - 1) - 1;
}

const char *registro_de_trabajo(int indice) {
    switch (indice) {
        case 0: return "%rax";
        case 1: return "%rbx";
        case 2: return "%r10";
        case 3: return "%r11";
        default: return "ninguno";
    }
}
```

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal

| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 y bibliotecas estándar. El harness utiliza GCC con `-std=c11 -Wall -Wextra -Werror`. |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores. |
| **Especificación (E)** | Uso de registros de propósito general y ranuras fijas de pila. Convertir manualmente el índice del temporal y consultar una tabla de registros con validación de límites. |
| **Output (O)** | Solo código modular y análisis de complejidad. |

### 2.2 Prompt Estructurado

```text
Contexto:
Implementa un módulo C que incluya api_sesion32.h.
El harness utiliza -std=c11 -Wall -Wextra -Werror.
Las cadenas recibidas terminan en nulo.

Rol:
Actúa como ingeniero de software de sistemas y compiladores.

Especificación:
Conserva las firmas:
int slot_temporal(const char *temporal);
const char *registro_de_trabajo(int indice);

En slot_temporal:
Acepta exclusivamente t seguida de uno o más dígitos decimales.
Permite ceros iniciales.
Devuelve cero para NULL o nombres inválidos.

Convierte el índice manualmente mediante un acumulador sin signo.
Calcula el mayor índice cuyo desplazamiento -8 * (N + 1)
puede representarse mediante int.
Comprueba el límite antes de multiplicar el acumulador por diez.
Devuelve cero cuando el índice exceda ese límite.

Calcula el desplazamiento sin desbordamiento.
Admite el extremo INT_MIN cuando corresponda.

En registro_de_trabajo:
Usa una tabla constante con:
0 -> %rax
1 -> %rbx
2 -> %r10
3 -> %r11

Devuelve ninguno para índices negativos o mayores que tres.
Valida el índice antes de acceder al arreglo.

Output:
Entrega ia_sesion32_c.c sin main() y explica su complejidad.
```

---

## 3. Código Devuelto por el Modelo

```c
#include "api_sesion32.h"
#include <limits.h>
#include <stddef.h>

int slot_temporal(const char *temporal) {
    if (temporal == NULL || *temporal != 't') {
        return 0;
    }

    ++temporal;

    if (*temporal == '\0') return 0;

    unsigned int magnitud_minima =
        (unsigned int)(-(INT_MIN + 1)) + 1U;

    unsigned int limite = magnitud_minima / 8U - 1U;
    unsigned int numero = 0;

    while (*temporal != '\0') {
        if (*temporal < '0' || *temporal > '9') {
            return 0;
        }

        unsigned int digito = (unsigned int)(*temporal - '0');

        if (numero > (limite - digito) / 10U) {
            return 0;
        }

        numero = numero * 10U + digito;
        ++temporal;
    }

    unsigned int bytes = 8U * (numero + 1U);

    return -(int)(bytes - 1U) - 1;
}

const char *registro_de_trabajo(int indice) {
    static const char *const registros[] = {
        "%rax", "%rbx", "%r10", "%r11"
    };

    if (indice < 0 || indice >= 4) {
        return "ninguno";
    }

    return registros[indice];
}
```

Sea `L` la longitud del nombre del temporal. En ambas versiones, `slot_temporal` tiene tiempo `O(L)` y espacio auxiliar `O(1)`.

Artesano realiza la validación y después la conversión mediante la biblioteca estándar. La versión de IA valida los caracteres y acumula el índice en un mismo recorrido.

`registro_de_trabajo` tiene tiempo `O(1)` y espacio auxiliar `O(1)` en ambas implementaciones. Devuelve punteros a literales de cadena que permanecen válidos después de terminar la llamada.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)

*Pruebas ejecutadas:* Mapeo eficiente de registros RAX, RBX

Ambas implementaciones se compilaron con MSVC en modo C11 y las opciones `/W4 /WX`. Las dos superaron los seis casos del harness original y terminaron con código de salida cero.

También se ejecutaron pruebas complementarias de temporal NULL, cadena vacía, nombre sin dígitos, signos después de t, espacios, sufijos, prefijo incorrecto y diferencias de mayúsculas.

Se comprobaron además ceros iniciales, temporales de varios dígitos, una secuencia numérica excesivamente larga, el mayor índice representable y el siguiente índice fuera de rango. Con int de 32 bits, el temporal `t268435455` produjo INT_MIN y `t268435456` devolvió cero.

Las pruebas de registros verificaron también los índices uno y dos, además de índices negativos, INT_MIN e INT_MAX. Todas las comprobaciones terminaron correctamente.

Queda pendiente repetir las pruebas con GCC y comprobar la integración de estos desplazamientos con un backend que reserve y utilice el marco de pila.

### Salida del harness

Salida obtenida en ambas implementaciones, presentada hasta el total. El programa imprime después su mensaje de cierre.

```text
=== AUDITORIA SESION 32 - Asignador directo de temporales a registros ===
Caso                               esperado:              obtenido:              resultado
[ 1] slot_temporal("t0")                esperado: -8           obtenido: -8           OK
[ 2] slot_temporal("t7")                esperado: -64          obtenido: -64          OK
[ 3] slot_temporal("x")                 esperado: 0            obtenido: 0            OK
[ 4] registro_de_trabajo(0)             esperado: %rax         obtenido: %rax         OK
[ 5] registro_de_trabajo(3)             esperado: %r11         obtenido: %r11         OK
[ 6] registro_de_trabajo(4)             esperado: ninguno      obtenido: ninguno      OK

RESULTADO: 6/6 pruebas superadas
```

La revisión confirmó validación del índice antes de acceder a la tabla, recorridos sobre cadenas terminadas en nulo y ausencia de reservas dinámicas. Los límites numéricos y los índices fuera del arreglo se comprobaron mediante ejecución.

* [x] Caso base y límites superados sin *Crash*.
* [x] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

### Reporte Crítico

*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*

> El harness original deja sin comprobar nombres con un prefijo válido y texto sobrante, como `"t1x"`. Una conversión que acepte únicamente el prefijo numérico podría devolver menos dieciséis para ese nombre inválido. Se agregó la prueba y ambas implementaciones devolvieron cero.
>
> También se verificó el mayor desplazamiento negativo representable. Calcular directamente `-8 * (N + 1)` con int puede desbordarse antes de obtener el resultado. Las versiones calculan el límite y la magnitud mediante tipos sin signo, y construyen el resultado negativo sin exceder el rango.
>
> La versión de IA entregada ya contempla estas condiciones. La auditoría confirmó la aceptación del último índice válido y el rechazo del siguiente, ampliando la cobertura del harness.

---

**Firma digital:** [mi usuario de GitHub]
