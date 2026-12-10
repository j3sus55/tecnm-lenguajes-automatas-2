# Pruebas doradas de Lenguajito

Estos archivos son el **contrato de comportamiento** del compilador. No se
modifican: si cambias un programa o su salida esperada, el criterio "Pruebas" del
hito vale 0.

## Cómo se ejecutan

Desde `proyecto_integrador/`:

```bash
make            # construye ./lenguajito
make test       # todas las pruebas
make test-hito1 # solo las del Hito 1
make test-hito2 # Hito 2
make test-hito3 # Hito 3
make test-hito4 # Hito 4
```

Los comandos `make test-hito1` a `make test-hito4` ejecutan
también los casos propios correspondientes. `make test` ejecuta la suite dorada,
los casos propios por hito, las pruebas de integración adicionales de
`pruebas_propias/` y las unitarias de temporales muertos.

## Qué hay aquí

| Carpeta | Qué prueba | Cómo |
| :--- | :--- | :--- |
| `hito1/*.lj` | AST de expresiones, declaraciones y asignaciones | `--ast` comparado con `.ast` |
| `hito1/*.err` | error de sintaxis en el Hito 1 | `--check` con código y línea |
| `validos/*.lj` | programas correctos | `--run` comparado con `.out` |
| `invalidos/*.lj` | errores semánticos | `--check` con código y línea |
| `tac/*.lj` | plegado de constantes | `--tac` sin operaciones entre constantes |
| `propias/hito4/01_backend.lj` | programa anidado del test de backend; expectativa en `.out` | `make test-hito4` en Linux |
| `propias/test_backend.py` | ensamblado, enlace, ELF64 x86-64 y `--run` | `make test-hito4` en Linux |

Los códigos de error (`S01`, `E01`, `E02`, `E04`) están definidos en
[`docs/gramatica.md`](../docs/gramatica.md).

## Agregar pruebas propias

Las pruebas adicionales están en [`propias/`](propias/). Agrega ahí casos con
expectativas hermanas (`.ast`, `.tac`, `.err`, `.out`, etc.). Las carpetas
`validos/`, `invalidos/`, `hito1/` y `tac/` son doradas y se mantienen intactas.
