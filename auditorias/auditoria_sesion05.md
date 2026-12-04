# Bitácora de Requerimientos y Auditoría IA — Sesión 05
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Recorridos del AST y Notación Polaca  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Jesus Manuel Rangel Aviles  
**Matrícula:** 24531356  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Impresión en Postorden / RPN  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
> El código de Artesano existente se conservó. El reto es emitir primero los hijos y después la raíz, reservando espacio para cada token completo, su separador y el terminador nulo. [Archivo Artesano](../laboratorios/sesion05/artesano_sesion05_c.c)

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C11 con GCC y biblioteca estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Invariantes de recorrido recursivo |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Implementa postorden con la firma de api_sesion05.h. Recorre izquierda,
derecha y raíz. Separa los tokens por un espacio y termina con '\0'.
Si el árbol es NULL, deja una cadena vacía cuando el búfer sea válido.
No escribas si cap <= 0 o buf es NULL. Cuando un token completo no quepa,
detén la emisión y conserva el prefijo. Calcula con strlen la longitud
ocupada antes de añadir un token. Entrega código sin main y su complejidad.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion05.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static bool emitir(const ASTNode *n, char *buf, size_t cap)
{
    if (n == NULL) return true;
    if (!emitir(n->izq, buf, cap) || !emitir(n->der, buf, cap)) return false;

    char token[32];
    int longitud;
    if (n->tipo == NODO_NUM) {
        longitud = snprintf(token, sizeof token, "%d", n->valor);
    } else {
        token[0] = n->op;
        token[1] = '\0';
        longitud = 1;
    }

    size_t usado = strlen(buf);
    size_t separador = usado != 0;
    if (longitud < 0 || (size_t)longitud >= sizeof token ||
        separador + (size_t)longitud >= cap - usado) return false;

    if (separador) buf[usado++] = ' ';
    memcpy(buf + usado, token, (size_t)longitud);
    buf[usado + (size_t)longitud] = '\0';
    return true;
}

void postorden(ASTNode *n, char *buf, int cap)
{
    if (buf == NULL || cap <= 0) return;
    buf[0] = '\0';
    (void)emitir(n, buf, (size_t)cap);
}
```

Con `n` nodos, altura `h` y hasta `L` caracteres de salida, Científico usa O(n · (1 + L)) en tiempo por las llamadas a `strlen` y O(h) de pila. Artesano conserva el cursor y recorre en O(n + L), con O(h) de pila.

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Cinco casos oficiales de postorden y una prueba adicional de capacidad y terminación.

### Salida del harness
Ejecutado en Google Colab con GCC 13.3.0 y `-std=c11 -Wall -Wextra -Werror`.

**Artesano**

```text
=== AUDITORIA SESION 05 - Recorrido postorden y RPN ===
Caso                               esperado:              obtenido:              resultado
[ 1] hoja 42                            esperado: 42           obtenido: 42           OK
[ 2] 3+(5*2)                            esperado: 3 5 2 * +    obtenido: 3 5 2 * +    OK
[ 3] arbol NULL                         esperado:              obtenido:              OK
[ 4] (1+2)*(3+4)
     esperado: 1 2 + 3 4 + *
     obtenido: 1 2 + 3 4 + *
     -> OK
[ 5] 8-3                                esperado: 8 3 -        obtenido: 8 3 -        OK

RESULTADO: 5/5 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion05.md
```

**Científico**

```text
=== AUDITORIA SESION 05 - Recorrido postorden y RPN ===
Caso                               esperado:              obtenido:              resultado
[ 1] hoja 42                            esperado: 42           obtenido: 42           OK
[ 2] 3+(5*2)                            esperado: 3 5 2 * +    obtenido: 3 5 2 * +    OK
[ 3] arbol NULL                         esperado:              obtenido:              OK
[ 4] (1+2)*(3+4)
     esperado: 1 2 + 3 4 + *
     obtenido: 1 2 + 3 4 + *
     -> OK
[ 5] 8-3                                esperado: 8 3 -        obtenido: 8 3 -        OK

RESULTADO: 5/5 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion05.md
```

Prueba adicional en ambas implementaciones.

```text
artesano: OK: cap=2 conserva el prefijo y el centinela; cap=7 admite la salida exacta.
ia: OK: cap=2 conserva el prefijo y el centinela; cap=7 admite la salida exacta.
```

* [x] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [x] La complejidad teórica coincide con la implementada.

La prueba adicional comprobó el centinela y el terminador. Las implementaciones no asignan memoria dinámica. Queda pendiente la verificación con sanitizadores y árboles de profundidad extrema.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> La versión Científico anterior omitía un token que no cabía y seguía con los posteriores. Lo detecté al revisar un árbol cuyo primer token era `42` y tenía `cap=2`. Un token posterior de un carácter podía caber y producir una secuencia que no era prefijo del postorden. Propagué el fallo de escritura por la recursión. En Colab comprobé que ambas versiones dejan la cadena vacía y conservan el centinela con `cap=2`, y escriben `42 1 +` completo con `cap=7`.

---
**Firma digital:** `j3sus55`
