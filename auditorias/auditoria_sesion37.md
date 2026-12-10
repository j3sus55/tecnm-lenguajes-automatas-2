# Bitácora de Requerimientos y Auditoría IA — Sesión 37

**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Integración de Pipeline del Compilador  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)

---

## 1. Fase 1: El Artesano (Dificultad Manual)

*Reto:* Conexión de Frontend, TAC y Backend  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*

> La dificultad técnica consiste en emitir las secciones e instrucciones en el orden correcto, con un salto de línea después de cada pieza. Al utilizar snprintf, los porcentajes de los registros deben escribirse como `%%` dentro del formato.
>
> El contrato exige conservar completamente el buffer cuando falta capacidad. Por ello, primero se calcula el tamaño necesario, incluyendo el terminador nulo, y después se escribe la salida.

Implementación de referencia asistida por IA para `artesano_sesion37_c.c`.

Se supone que nombre es un símbolo válido para el ensamblador, terminado en nulo y almacenado independientemente de salida. El llamador proporciona al menos cap bytes accesibles cuando cap es positivo. Una capacidad no positiva devuelve `-1` sin escribir.

```c
#include "api_sesion37.h"
#include <stdio.h>

int emitir_funcion(const char *nombre, int retorno, char *salida, int cap) {
    if (nombre == NULL || salida == NULL || cap <= 0) {
        return -1;
    }

    const char *formato =
        ".text\n"
        ".globl %s\n"
        "%s:\n"
        "pushq %%rbp\n"
        "movq %%rsp, %%rbp\n"
        "movq $%d, %%rax\n"
        "leave\n"
        "ret\n";

    int necesarios =
        snprintf(NULL, 0, formato, nombre, nombre, retorno);

    if (necesarios < 0 || necesarios >= cap) {
        return -1;
    }

    snprintf(salida, (size_t)cap, formato, nombre, nombre, retorno);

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
| **Especificación (E)** | Flujo modular completo sin fisuras. Emitir sección, símbolo global, prólogo, retorno y epílogo mediante fragmentos con validación previa de capacidad. |
| **Output (O)** | Solo código modular y análisis de complejidad. |

### 2.2 Prompt Estructurado

```text
Contexto:
Implementa un módulo C que incluya api_sesion37.h.
El harness utiliza -std=c11 -Wall -Wextra -Werror.
El nombre es un símbolo válido de ensamblador, terminado en nulo,
independiente del destino y estable durante la llamada.

Rol:
Actúa como ingeniero de software de sistemas y compiladores.

Especificación:
Conserva la firma:
int emitir_funcion(const char *nombre, int retorno, char *salida, int cap);

Construye la salida mediante un arreglo local de fragmentos.
Convierte el retorno a decimal en un buffer local.

Emite, en este orden y con salto de línea después de cada pieza:
.text
.globl nombre
nombre:
pushq %rbp
movq %rsp, %rbp
movq $retorno, %rax
leave
ret

Comprueba las longitudes contra la capacidad restante antes de copiar.
Reserva un byte para el terminador nulo.
Devuelve -1 y conserva la salida si algún puntero es NULL,
cap no es positivo o falta espacio.

Copia los fragmentos únicamente cuando la salida completa quepa.
Agrega el terminador nulo y devuelve cero al completar la emisión.

Output:
Entrega ia_sesion37_c.c sin main() y analiza su complejidad.
```

---

## 3. Código Devuelto por el Modelo

```c
#include "api_sesion37.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

int emitir_funcion(const char *nombre, int retorno, char *salida, int cap) {
    if (nombre == NULL || salida == NULL || cap <= 0) {
        return -1;
    }

    char numero[sizeof(int) * CHAR_BIT + 2];

    int largo = snprintf(numero, sizeof numero, "%d", retorno);

    if (largo < 0 || (size_t)largo >= sizeof numero) {
        return -1;
    }

    const char *partes[] = {
        ".text\n.globl ",
        nombre,
        "\n",
        nombre,
        ":\npushq %rbp\nmovq %rsp, %rbp\nmovq $",
        numero,
        ", %rax\nleave\nret\n"
    };

    size_t restantes = (size_t)cap;

    for (unsigned int i = 0; i < sizeof partes / sizeof partes[0]; ++i) {
        size_t longitud = strlen(partes[i]);

        if (longitud >= restantes) {
            return -1;
        }

        restantes -= longitud;
    }

    size_t usados = 0;

    for (unsigned int i = 0; i < sizeof partes / sizeof partes[0]; ++i) {
        size_t longitud = strlen(partes[i]);

        memcpy(salida + usados, partes[i], longitud);

        usados += longitud;
    }

    salida[usados] = '\0';

    return 0;
}
```

Sea `L` la longitud del nombre y `d` la cantidad de dígitos del retorno, incluyendo el signo cuando corresponde. Ambas implementaciones tienen tiempo `O(L + d)` y espacio auxiliar `O(1)` para los tipos de la plataforma.

Artesano utiliza una plantilla completa y consulta previamente su longitud. La versión de IA valida y copia un arreglo de fragmentos. El buffer local del retorno tiene tamaño fijo suficiente para representar cualquier int.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)

*Pruebas ejecutadas:* Compilación de código fuente a ASM

Ambas implementaciones se compilaron y ejecutaron con MSVC en modo C11 y las opciones `/W4 /WX`. Cada una obtuvo seis pruebas superadas y código de salida cero.

También se ejecutaron pruebas de salida completa, capacidad exacta con y sin espacio para el terminador, conservación completa del buffer ante error y conservación de un centinela posterior.

Se comprobaron además punteros NULL, capacidades cero y negativa, nombres largos y retornos cero, negativos, INT_MIN e INT_MAX. Todas las comprobaciones terminaron correctamente.

Queda pendiente repetir las pruebas con GCC, ensamblar la salida mediante GNU as y enlazar y ejecutar el programa resultante.

### Salida del harness

Salida real obtenida en ambas implementaciones, presentada hasta el total. El harness imprime después su mensaje de cierre.

```text
=== AUDITORIA SESION 37 - Conexion de Frontend, TAC y Backend ===
Caso                               esperado:              obtenido:              resultado
[ 1] emitir_funcion("main", 7)          esperado: 0            obtenido: 0            OK
[ 2] salida .globl main                 esperado: 1            obtenido: 1            OK
[ 3] salida pushq %rbp                  esperado: 1            obtenido: 1            OK
[ 4] salida movq $7, %rax               esperado: 1            obtenido: 1            OK
[ 5] emitir_funcion(NULL)               esperado: -1           obtenido: -1           OK
[ 6] buffer de 16 bytes                 esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
```

Las verificaciones de memoria se respaldan en la revisión de las escrituras acotadas y en las pruebas de conservación del buffer y centinelas. Ambas implementaciones carecen de reservas dinámicas. La complejidad se verificó mediante revisión de los recorridos.

* [x] Caso base y límites superados sin *Crash*.
* [x] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

### Reporte Crítico

*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*

> El harness original comprueba que un buffer pequeño produzca `-1`, pero deja sin verificar que su contenido permanezca intacto. Una implementación que escriba directamente mediante snprintf antes de comprobar el tamaño podría modificar parcialmente la salida.
>
> Se agregó una prueba con el buffer lleno de centinelas y una capacidad igual a la longitud del texto, sin espacio para el terminador. Ambas implementaciones devolvieron `-1` y conservaron todos los bytes. Con un byte adicional emitieron correctamente la función y conservaron el siguiente byte centinela.
>
> La versión de IA ya contempla este caso mediante validación previa. La auditoría amplió las pruebas sin requerir una corrección del código. La integración con el ensamblador permanece pendiente.

---

**Firma digital:** [mi usuario de GitHub]
