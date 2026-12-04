# Bitácora de Requerimientos y Auditoría IA — Sesión 24

**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Control de Flujo: Sentencia if-else  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)

---

## 1. Fase 1: El Artesano (Dificultad Manual)

*Reto:* Saltos condicionales y evaluación booleana  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*

> La dificultad técnica consiste en seleccionar correctamente el salto que permite el cortocircuito. Para AND se utiliza `IFFALSE`, porque encontrar un operando falso determina el resultado. Para OR se utiliza `IFTRUE`, porque un operando verdadero permite saltar directamente al destino.
>
> Cada operando debe conservar su propia instrucción y ambos saltos deben utilizar la misma etiqueta. Si el segundo operando es NULL, se genera una sola línea. También hay que comprobar la capacidad antes de escribir y conservar espacio para el terminador nulo de cada línea.

Implementación de referencia asistida por IA para `artesano_sesion24_c.c`. Selecciona el salto mediante condiciones y prepara las instrucciones en un buffer local antes de copiarlas a la salida.

Para los casos que el contrato deja sin definir, ambas versiones devuelven `-1` si reciben argumentos obligatorios NULL, un operador distinto de `&` o `|`, capacidad insuficiente o una instrucción que exceda 63 caracteres. Estos errores conservan la salida anterior.

El llamador debe proporcionar `max` filas accesibles de 64 bytes. Los operandos y la etiqueta deben ser cadenas válidas almacenadas independientemente de la salida. Una cadena vacía se conserva como entrada; únicamente `b == NULL` indica ausencia del segundo operando.

```c
#include "api_sesion24.h"
#include <stdio.h>
#include <string.h>

int emitir_condicion(char lineas[][64], int max, const char *a,
                     const char *b, char op, const char *etiqueta) {
    if (lineas == NULL || a == NULL || etiqueta == NULL) {
        return -1;
    }

    int cantidad = 1;

    if (b != NULL) {
        cantidad = 2;
    }

    if (max < cantidad) {
        return -1;
    }

    const char *salto;

    if (op == '&') {
        salto = "IFFALSE";
    } else if (op == '|') {
        salto = "IFTRUE";
    } else {
        return -1;
    }

    char borrador[2][64];

    int n = snprintf(borrador[0], 64, "%s %s GOTO %s",
                     salto, a, etiqueta);

    if (n < 0 || n >= 64) {
        return -1;
    }

    if (b != NULL) {
        n = snprintf(borrador[1], 64, "%s %s GOTO %s",
                     salto, b, etiqueta);

        if (n < 0 || n >= 64) {
            return -1;
        }
    }

    for (int i = 0; i < cantidad; ++i) {
        memcpy(lineas[i], borrador[i], strlen(borrador[i]) + 1);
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
| **Especificación (E)** | Cortocircuito lógico en expresiones. Emitir IFFALSE para AND e IFTRUE para OR, conservando el orden de operandos y la etiqueta común. Seleccionar el salto mediante una tabla y validar las longitudes antes de escribir. |
| **Output (O)** | Solo código modular y análisis de complejidad. |

### 2.2 Prompt Estructurado

```text
Contexto:
Implementa un módulo C que incluya api_sesion24.h.
El harness utiliza -std=c11 -Wall -Wextra -Werror.
La salida dispone de max filas de 64 bytes.
Los operandos y la etiqueta son cadenas válidas independientes
del almacenamiento de salida.

Rol:
Actúa como ingeniero de software de sistemas y compiladores.

Especificación:
Conserva la firma:
int emitir_condicion(char lineas[][64], int max, const char *a,
                     const char *b, char op, const char *etiqueta);

Usa una tabla constante para relacionar:
& con IFFALSE.
| con IFTRUE.

Emite las instrucciones en este orden:
SALTO a GOTO etiqueta
SALTO b GOTO etiqueta

Si b es NULL, emite únicamente la primera línea.
Devuelve la cantidad de instrucciones emitidas.

Comprueba la capacidad antes de escribir.
Calcula previamente la longitud de cada instrucción mediante
snprintf con destino NULL y capacidad cero.
Acepta hasta 63 caracteres más el terminador nulo por línea.

Devuelve -1 para salida NULL, a NULL, etiqueta NULL,
operador desconocido, capacidad insuficiente o línea demasiado larga.
Conserva la salida cuando alguna validación falle.
Distingue una cadena vacía de un segundo operando NULL.

Output:
Entrega ia_sesion24_c.c sin main() y explica su complejidad
temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo

```c
#include "api_sesion24.h"
#include <stdio.h>

int emitir_condicion(char lineas[][64], int max, const char *a,
                     const char *b, char op, const char *etiqueta) {
    static const struct {
        char operador;
        const char *salto;
    } reglas[] = {
        {'&', "IFFALSE"},
        {'|', "IFTRUE"}
    };

    if (lineas == NULL || a == NULL || etiqueta == NULL) {
        return -1;
    }

    const char *salto = NULL;

    for (unsigned int i = 0; i < sizeof reglas / sizeof reglas[0]; ++i) {
        if (op == reglas[i].operador) {
            salto = reglas[i].salto;
        }
    }

    if (salto == NULL) {
        return -1;
    }

    int cantidad = 1;

    if (b != NULL) {
        cantidad = 2;
    }

    if (max < cantidad) {
        return -1;
    }

    const char *operandos[] = {a, b};

    for (int i = 0; i < cantidad; ++i) {
        int n = snprintf(NULL, 0, "%s %s GOTO %s",
                         salto, operandos[i], etiqueta);

        if (n < 0 || n >= 64) {
            return -1;
        }
    }

    for (int i = 0; i < cantidad; ++i) {
        snprintf(lineas[i], 64, "%s %s GOTO %s",
                 salto, operandos[i], etiqueta);
    }

    return cantidad;
}
```

Sea `L` la suma de las longitudes de los operandos presentes y de la etiqueta. Ambas versiones tienen tiempo `O(L)` y espacio auxiliar `O(1)`, porque generan como máximo dos instrucciones.

Artesano reserva dos filas locales para preparar la salida. La versión de IA calcula las longitudes antes de escribir directamente en el arreglo recibido. Ambas evitan devolver instrucciones truncadas como resultados válidos.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)

*Pruebas ejecutadas:* Condiciones compuestas con AND y OR

Ambas implementaciones se compilaron con MSVC en modo C11 y las opciones `/W4 /WX`. Las dos superaron los seis casos del harness original y terminaron con código de salida cero.

También se ejecutaron pruebas complementarias de capacidad insuficiente para dos saltos, condición simple OR, capacidades cero y negativa, argumentos obligatorios NULL, operador desconocido y segundo operando vacío.

Se comprobó la aceptación de una instrucción de exactamente 63 caracteres y el rechazo de una de 64. También se verificó que una segunda instrucción demasiado larga conserve la salida anterior y que las filas externas a la capacidad utilizada permanezcan intactas.

Durante la preparación de la prueba de longitud exacta se corrigió un conteo inicial del texto fijo. Después de ajustar el dato de prueba a 63 caracteres, ambas versiones superaron todas las comprobaciones.

Queda pendiente repetir las pruebas con GCC y comprobar la ejecución de las instrucciones mediante un intérprete TAC para observar el cortocircuito con operandos que tengan efectos secundarios.

### Salida del harness

Ejecutado en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror` en un directorio temporal por sesión.

**Artesano**

```text
=== AUDITORIA SESION 24 - Saltos condicionales con cortocircuito ===
Caso                               esperado:              obtenido:              resultado
[ 1] a && b (primer salto)
     esperado: IFFALSE a GOTO L9
     obtenido: IFFALSE a GOTO L9
     -> OK
[ 2] a && b (segundo salto)
     esperado: IFFALSE b GOTO L9
     obtenido: IFFALSE b GOTO L9
     -> OK
[ 3] a && b (dos saltos)                esperado: 2            obtenido: 2            OK
[ 4] a || b (primer salto)
     esperado: IFTRUE a GOTO L9
     obtenido: IFTRUE a GOTO L9
     -> OK
[ 5] a || b (segundo salto)
     esperado: IFTRUE b GOTO L9
     obtenido: IFTRUE b GOTO L9
     -> OK
[ 6] condicion simple (b NULL)
     esperado: IFFALSE a GOTO L0
     obtenido: IFFALSE a GOTO L0
     -> OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion24.md
```

**Científico**

```text
=== AUDITORIA SESION 24 - Saltos condicionales con cortocircuito ===
Caso                               esperado:              obtenido:              resultado
[ 1] a && b (primer salto)
     esperado: IFFALSE a GOTO L9
     obtenido: IFFALSE a GOTO L9
     -> OK
[ 2] a && b (segundo salto)
     esperado: IFFALSE b GOTO L9
     obtenido: IFFALSE b GOTO L9
     -> OK
[ 3] a && b (dos saltos)                esperado: 2            obtenido: 2            OK
[ 4] a || b (primer salto)
     esperado: IFTRUE a GOTO L9
     obtenido: IFTRUE a GOTO L9
     -> OK
[ 5] a || b (segundo salto)
     esperado: IFTRUE b GOTO L9
     obtenido: IFTRUE b GOTO L9
     -> OK
[ 6] condicion simple (b NULL)
     esperado: IFFALSE a GOTO L0
     obtenido: IFFALSE a GOTO L0
     -> OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion24.md
```

* [x] Caso base y límites superados sin *Crash* en las pruebas ejecutadas.
* [x] La revisión confirma controles de filas y longitudes, además de ausencia de reservas dinámicas. Las pruebas confirmaron la conservación de filas externas y de la salida ante errores de validación.
* [x] La complejidad teórica coincide con la implementada.

### Reporte Crítico

*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*

> El harness original proporciona espacio suficiente para todas las instrucciones y deja sin comprobar una condición compuesta cuando max vale uno. Una implementación que escriba ambos saltos sin revisar la capacidad podría acceder fuera de las filas permitidas. Se agregó esa prueba y ambas versiones devolvieron `-1`, conservando la primera fila y el centinela de la siguiente.
>
> También se comprobó una segunda instrucción demasiado larga. Las validaciones previas evitaron que quedara escrita únicamente la primera parte de una condición rechazada.
>
> La versión de IA entregada ya contempla estas condiciones. La auditoría amplió las pruebas del harness sin requerir una corrección del código.

---

**Firma digital:** `j3sus55`
