# Bitácora de Requerimientos y Auditoría IA — Sesión 29
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Optimización: Dead Code Elimination  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Detección de código inalcanzable  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> La dificultad está en compactar las filas dentro del mismo arreglo sin sobrescribir instrucciones que todavía faltan por leer. El índice de escritura debe mantenerse a la altura del de lectura o por detrás. También importa cuándo cambia la zona de descarte. Un `GOTO` o `RETURN` alcanzable se conserva y activa el descarte para la fila siguiente. Una etiqueta se conserva y desactiva el descarte antes de decidir qué hacer con ella.

**`artesano_sesion29_c.c` — implementación de referencia asistida por IA.** Recorre el arreglo fila por fila y mantiene un indicador de zona muerta.

Se supone que `n` es el número de filas de entrada y que cada fila contiene una cadena terminada en `'\0'` dentro de sus 64 bytes. Para el formato que el laboratorio deja sin detallar, se permite sangría con espacios o tabuladores. `GOTO` y `RETURN` se reconocen como la primera palabra completa, en mayúsculas. Una etiqueta termina en `:` inmediatamente antes del terminador nulo. El resultado ocupa las primeras filas indicadas por el valor devuelto. Las filas posteriores a ese prefijo quedan fuera del resultado.

```c
#include "api_sesion29.h"
#include <string.h>

static int etiqueta(const char *linea)
{
    size_t longitud = strlen(linea);
    return longitud > 0 && linea[longitud - 1] == ':';
}

static int terminador(const char *linea)
{
    linea += strspn(linea, " \t");
    size_t longitud = strcspn(linea, " \t");
    return (longitud == 4 && memcmp(linea, "GOTO", 4) == 0) ||
           (longitud == 6 && memcmp(linea, "RETURN", 6) == 0);
}

int eliminar_muerto(char lineas[][64], int n)
{
    int escritas = 0;
    int zona_muerta = 0;

    for (int i = 0; i < n; ++i) {
        int es_etiqueta = etiqueta(lineas[i]);
        if (es_etiqueta)
            zona_muerta = 0;
        if (zona_muerta)
            continue;

        zona_muerta = !es_etiqueta && terminador(lineas[i]);
        if (escritas != i)
            memcpy(lineas[escritas], lineas[i], sizeof lineas[i]);
        ++escritas;
    }

    return escritas;
}
```

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | Track C con `api_sesion29.h` y un arreglo de instrucciones TAC en filas de 64 bytes. El laboratorio compila con GCC y `-std=c11 -Wall -Wextra -Werror`. |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores que implementa una optimización local de flujo de control. |
| **Especificación (E)** | Conservar el `GOTO` o `RETURN` alcanzable y descartar las filas siguientes hasta la próxima etiqueta o el final. Toda etiqueta termina en `:` y se conserva. Compactar en el mismo arreglo, preservar el orden relativo y devolver el número de filas conservadas. Para `n == 0`, devolver `0` sin leer el arreglo. |
| **Output (O)** | Código completo de `ia_sesion29_c.c`, con la firma original y sin `main()`, seguido del análisis de complejidad temporal y espacial. |

### 2.2 Prompt Estructurado
```text
Contexto
Implementa en C la eliminación local de código inalcanzable de la
sesión 29. Incluye "api_sesion29.h" y usa solo la biblioteca estándar.
El laboratorio enlaza tu archivo con harness_sesion29_c.c mediante
GCC con -std=c11 -Wall -Wextra -Werror.

Rol
Actúa como ingeniero de software de sistemas y compiladores.

Especificación
Conserva exactamente esta firma:

int eliminar_muerto(char lineas[][64], int n);

Recorre las n instrucciones TAC. Conserva las instrucciones alcanzables,
incluido el primer GOTO o RETURN que cierra cada tramo. Descarta lo
que viene después hasta la próxima etiqueta o hasta el final del
arreglo. Considera alcanzable toda etiqueta que termine en ':' y
reanuda el recorrido a partir de ella. Compacta en el mismo arreglo,
preserva el orden de las filas conservadas y devuelve cuántas quedaron.
Si n es cero, devuelve cero sin leer el arreglo.

Supón que cada fila contiene una cadena terminada en nulo dentro de sus
64 bytes. Reconoce GOTO y RETURN como la primera palabra completa en
mayúsculas, con sangría opcional de espacios o tabuladores. Para las
etiquetas, exige ':' inmediatamente antes del terminador nulo. El
resultado se limita al prefijo de filas indicado por el valor devuelto.

Output
Entrega el código completo de ia_sesion29_c.c sin main(). Identifica
tramos contiguos de filas vivas y muévelos con memmove cuando sea
necesario. Incluye el análisis de tiempo y espacio auxiliar.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion29.h"
#include <string.h>

static int etiqueta(const char *linea)
{
    size_t longitud = strlen(linea);
    return longitud > 0 && linea[longitud - 1] == ':';
}

static int terminador(const char *linea)
{
    linea += strspn(linea, " \t");
    size_t longitud = strcspn(linea, " \t");
    return (longitud == 4 && memcmp(linea, "GOTO", 4) == 0) ||
           (longitud == 6 && memcmp(linea, "RETURN", 6) == 0);
}

int eliminar_muerto(char lineas[][64], int n)
{
    int inicio = 0;
    int escritas = 0;

    while (inicio < n) {
        int fin = inicio;
        while (fin < n) {
            const char *linea = lineas[fin++];
            if (!etiqueta(linea) && terminador(linea))
                break;
        }

        int cantidad = fin - inicio;
        if (escritas != inicio)
            memmove(lineas + escritas, lineas + inicio,
                    (size_t)cantidad * sizeof lineas[0]);
        escritas += cantidad;

        inicio = fin;
        while (inicio < n && !etiqueta(lineas[inicio]))
            ++inicio;
    }

    return escritas;
}
```

El modelo delimita cada tramo alcanzable, lo compacta en una sola llamada a `memmove` y busca la siguiente etiqueta desde el final del tramo. `memmove` admite el solapamiento entre el origen y el destino. Artesano copia filas individuales y mantiene el estado de alcance en una variable.

El tiempo es `O(n)` en ambas versiones. Cada fila tiene un ancho fijo de 64 bytes, los índices avanzan sin retroceder y cada fila conservada se mueve como máximo una vez. En el modelo, una etiqueta encontrada al saltar una zona muerta puede examinarse de nuevo al iniciar el siguiente tramo. El espacio auxiliar de ambas implementaciones es `O(1)`.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Eliminación de bloques inalcanzables

Compilé por separado `artesano_sesion29_c.c` e `ia_sesion29_c.c` con el harness original mediante Microsoft Visual C++ (`cl`, herramientas MSVC 14.51.36231), con `/std:c11 /W4 /WX /utf-8`. Ambas ejecuciones superaron los seis casos y terminaron con código `0`.

También ejecuté aserciones complementarias sobre el prefijo completo después de compactar. Cubrieron etiquetas consecutivas, un terminador dentro de la zona muerta, una cola sin etiqueta posterior, una fila vacía descartada y la distinción entre `RETURN` y `RETURNED`. Comprobaron además que `IF x GOTO B` se conserva, que una segunda pasada mantiene el tamaño, que una lista vacía admite `NULL` con `n = 0`, que se acepta una etiqueta de 63 caracteres y que se conserva una fila testigo situada fuera de las `n` filas de entrada. Ambos ejecutables complementarios terminaron con código `0`. Queda pendiente una comprobación dinámica con un detector de accesos fuera de límites.

### Salida del harness
La salida de abajo coincide línea por línea con la de las dos celdas del verificador ejecutadas en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror`. Ambas superaron 6/6 pruebas.

Ambas implementaciones produjeron la misma salida.

```text
=== AUDITORIA SESION 29 - Eliminacion de codigo inalcanzable ===
Caso                               esperado:              obtenido:              resultado
[ 1] tras GOTO: nuevo tamano            esperado: 4            obtenido: 4            OK
[ 2] tras GOTO: etiqueta viva           esperado: L1:          obtenido: L1:          OK
[ 3] tras RETURN: nuevo tamano          esperado: 4            obtenido: 4            OK
[ 4] tras RETURN: etiqueta viva         esperado: L5:          obtenido: L5:          OK
[ 5] sin codigo muerto                  esperado: 3            obtenido: 3            OK
[ 6] lista vacia                        esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion29.md
```

* [x] Caso base y límites superados sin *Crash*. **Ejecución.** El harness y las pruebas complementarias pasaron en ambas implementaciones.
* [x] No existen accesos fuera de límites ni *Memory Leaks*. **Revisión de código y ejecución de casos límite.** Revisé que cada lectura se limite a las `n` filas y que cada movimiento escriba dentro de ese mismo rango. El desplazamiento por tramos usa `memmove`, que admite el solapamiento. Las dos funciones carecen de asignaciones dinámicas y la fila testigo situada en el índice `n` permaneció intacta en la prueba complementaria.
* [x] La complejidad teórica coincide con la implementada. **Revisión de código.** Los índices avanzan a través del arreglo, los movimientos abarcan en total como máximo `n` filas de 64 bytes y el almacenamiento auxiliar es fijo.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> El modelo ya contemplaba dos etiquetas consecutivas después de una zona muerta. El harness original comprueba una sola etiqueta por caso. En la prueba complementaria coloqué `GOTO A`, dos filas que debían descartarse y, a continuación, `A:` y `B:`. La prueba también incluyó un `RETURN x` alcanzable seguido de una cola sin etiqueta. Las aserciones verificaron que ambas versiones devolvieran `6`, que `A:` y `B:` quedaran juntas en los índices `1` y `2` y que las seis filas conservadas coincidieran exactamente con el prefijo esperado. Así se comprobó que la búsqueda se detiene en la primera etiqueta y que la segunda se conserva en su posición relativa.

---
**Firma digital:** `j3sus55`
