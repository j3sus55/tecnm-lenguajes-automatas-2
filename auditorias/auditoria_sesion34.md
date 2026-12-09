# Bitácora de Requerimientos y Auditoría IA — Sesión 33

**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Derramamiento a Memoria (Spilling)  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)

---

## 1. Fase 1: El Artesano (Dificultad Manual)

*Reto:* Manejo de pila ante agotamiento de registros  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*

> La dificultad técnica consiste en reservar únicamente las ranuras correspondientes a los valores vivos que exceden los registros disponibles. Si ambas cantidades son iguales, el resultado debe ser cero.
>
> Para seleccionar la víctima, hay que devolver el índice del próximo uso más lejano. El desempate también importa, porque dos valores pueden tener el mismo próximo uso. Al recorrer de izquierda a derecha, actualizar la víctima únicamente cuando aparece un valor estrictamente mayor conserva el índice menor.
>
> Antes de consultar el primer elemento es necesario comprobar que el arreglo exista y contenga elementos.

Implementación de referencia asistida por IA para `artesano_sesion33_c.c`. Recorre los próximos usos desde el principio y conserva la primera aparición del máximo.

Como decisión defensiva para casos que el laboratorio deja sin definir, `ranuras_derrame` devuelve `-1` si alguna cantidad es negativa. Un tamaño de arreglo no positivo devuelve `-1` en `victima_desalojo`.

Los próximos usos se comparan como valores enteros, sin asignar un significado especial a números negativos. El llamador debe proporcionar al menos `n` elementos accesibles cuando `n` sea positivo.

```c
#include "api_sesion33.h"
#include <stddef.h>

int ranuras_derrame(int vivas, int registros) {
    if (vivas < 0 || registros < 0) {
        return -1;
    }

    if (vivas <= registros) {
        return 0;
    }

    return vivas - registros;
}

int victima_desalojo(const int *proximos, int n) {
    if (proximos == NULL || n <= 0) {
        return -1;
    }

    int victima = 0;

    for (int i = 1; i < n; ++i) {
        if (proximos[i] > proximos[victima]) {
            victima = i;
        }
    }

    return victima;
}
```

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal

| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 y bibliotecas estándar. El harness utiliza GCC con `-std=c11 -Wall -Wextra -Werror`. |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores. |
| **Especificación (E)** | Instrucciones push/pop hacia stack frame. Calcular las ranuras necesarias y elegir la víctima mediante un recorrido inverso, conservando el menor índice ante empate. |
| **Output (O)** | Solo código modular y análisis de complejidad. |

### 2.2 Prompt Estructurado

```text
Contexto:
Implementa un módulo C que incluya api_sesion33.h.
El harness utiliza -std=c11 -Wall -Wextra -Werror.
Cuando n es positivo, proximos contiene al menos n elementos accesibles.

Rol:
Actúa como ingeniero de software de sistemas y compiladores.

Especificación:
Conserva las firmas:
int ranuras_derrame(int vivas, int registros);
int victima_desalojo(const int *proximos, int n);

En ranuras_derrame:
Devuelve cero cuando los valores vivos caben en los registros.
En otro caso devuelve vivas - registros.
Como validación adicional, devuelve -1 para cantidades negativas.

En victima_desalojo:
Devuelve el índice del valor con el próximo uso más lejano.
Ante empate, devuelve el índice menor.
Implementa un recorrido desde el último elemento hacia el primero.
Actualiza la víctima cuando encuentres un valor mayor o igual,
para que el empate termine favoreciendo el índice menor.

Devuelve -1 si proximos es NULL o n no es positivo.
Conserva el contenido del arreglo.
Compara los próximos usos como enteros, sin interpretar
valores negativos como indicadores especiales.

Output:
Entrega ia_sesion33_c.c sin main() y explica su complejidad.
```

---

## 3. Código Devuelto por el Modelo

```c
#include "api_sesion33.h"
#include <stddef.h>

int ranuras_derrame(int vivas, int registros) {
    if (vivas < 0 || registros < 0) {
        return -1;
    }

    int sobrantes = vivas - registros;

    if (sobrantes < 0) {
        sobrantes = 0;
    }

    return sobrantes;
}

int victima_desalojo(const int *proximos, int n) {
    if (proximos == NULL || n <= 0) {
        return -1;
    }

    int victima = n - 1;
    int posicion = n - 1;

    while (posicion > 0) {
        --posicion;

        if (proximos[posicion] >= proximos[victima]) {
            victima = posicion;
        }
    }

    return victima;
}
```

`ranuras_derrame` tiene tiempo `O(1)` y espacio auxiliar `O(1)` en ambas versiones. Después de rechazar cantidades negativas, la resta entre dos valores del intervalo de cero a INT_MAX permanece dentro del rango de int.

`victima_desalojo` tiene tiempo `O(n)` y espacio auxiliar `O(1)`. Artesano recorre de izquierda a derecha utilizando una comparación estricta. La versión de IA recorre de derecha a izquierda y actualiza también ante igualdad. Ambas estrategias devuelven el menor índice que contiene el máximo.

Las funciones calculan decisiones de asignación. La emisión de las instrucciones que guardan y recuperan valores de la pila corresponde a una etapa posterior.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)

*Pruebas ejecutadas:* Estrés con más de 10 variables activas

Ambas implementaciones se compilaron con MSVC en modo C11 y las opciones `/W4 /WX`. Las dos superaron los seis casos del harness original y terminaron con código de salida cero.

También se ejecutaron pruebas complementarias de cero valores vivos, igualdad entre valores y registros, ausencia de registros, cantidades negativas y valores próximos a INT_MAX.

Para la selección de víctima se comprobaron un arreglo de un elemento, tamaños cero y negativo, puntero NULL con tamaño positivo, máximos repetidos en posiciones separadas, valores negativos y extremos INT_MIN e INT_MAX.

La prueba de estrés utilizó doce próximos usos y confirmó la selección del índice diez, donde estaba el máximo. Todas las comprobaciones terminaron correctamente.

Queda pendiente repetir las pruebas con GCC y comprobar la integración con un backend que reserve el área de derrame y emita las instrucciones de almacenamiento y recuperación.

### Salida del harness

Salida obtenida en ambas implementaciones, presentada hasta el total. El programa imprime después su mensaje de cierre.

```text
=== AUDITORIA SESION 33 - Manejo de pila ante agotamiento de registros ===
Caso                               esperado:              obtenido:              resultado
[ 1] ranuras_derrame(12, 8)             esperado: 4            obtenido: 4            OK
[ 2] ranuras_derrame(10, 8)             esperado: 2            obtenido: 2            OK
[ 3] ranuras_derrame(3, 8)              esperado: 0            obtenido: 0            OK
[ 4] victima_desalojo({1,9,4}, 3)       esperado: 1            obtenido: 1            OK
[ 5] victima_desalojo({2,2,2}, 3)       esperado: 0            obtenido: 0            OK
[ 6] victima_desalojo(NULL, 0)          esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
```

La revisión confirmó validaciones antes del primer acceso, recorridos limitados a los elementos indicados por n y ausencia de reservas dinámicas. La ejecución comprobó los límites de entrada, los desempates y la conservación de los valores observados del arreglo.

* [x] Caso base y límites superados sin *Crash*.
* [x] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

### Reporte Crítico

*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*

> El harness original comprueba un empate entre tres elementos iguales, pero deja sin evaluar máximos repetidos en posiciones separadas. Se agregó el arreglo `{1, 9, 4, 9}` y ambas versiones devolvieron el índice uno. Esto confirmó que el recorrido inverso de IA actualiza ante igualdad y termina seleccionando el menor índice.
>
> También se verificó un arreglo con valores negativos y otro cuyo único elemento era INT_MIN. Inicializar el máximo en cero podría fallar en esos casos. Las implementaciones inicializan la víctima a partir de un elemento real y superaron ambas pruebas.
>
> La versión de IA entregada ya contempla estas condiciones. La auditoría amplió la cobertura del harness sin requerir una corrección del código.

---

**Firma digital:** [mi usuario de GitHub]
