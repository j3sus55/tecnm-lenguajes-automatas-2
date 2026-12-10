# Pruebas propias

Programas de prueba del equipo. **No se modifican las doradas** (`validos/`,
`invalidos/`, `hito1/`, `tac/`): si cambias esas, el criterio "Pruebas" vale 0.

## Ejecutar

Desde `proyecto_integrador/`:

```bash
make                       # construye ./lenguajito
python3 tests/propias/run.py           # todas
python3 tests/propias/run.py --hito1   # solo Hito 1
python3 tests/propias/run.py --hito2   # solo Hito 2
python3 tests/propias/run.py --hito3   # solo Hito 3
python3 tests/propias/test_temporales.py  # unitarias del detector de codigo muerto
```

## Convención

Cada `caso.lj` tiene un archivo hermano con la expectativa:

| Extensión | Modo | Qué comprueba |
| :--- | :--- | :--- |
| `.tokens` | `--tokens` | tokens con `linea:columna TIPO lexema` |
| `.ast` | `--ast` | árbol sintáctico exacto |
| `.tac` | `--tac` | código intermedio y optimizaciones |
| `.chk` | `--check` | programa válido, sin errores, exit 0 |
| `.err` | `--check` | errores esperados: una línea `<linea> <codigo>` |
| `.out` | `--run` | salida en tiempo de ejecución |

## Qué cubre cada hito

### Hito 1 — léxico, sintaxis y AST (5 pruebas)
| Caso | Comprueba |
| :--- | :--- |
| `hito1/01_tokens` | tokens con línea:columna, `KW`, `ID`, `NUM`, `EOF` |
| `hito1/02_ast_expresion` | precedencia: `1+2*3` → `(+ 1 (* 2 3))` |
| `hito1/03_ast_if` | `if/else` con bloques anidados |
| `hito1/04_check_ok` | programa válido sin diagnósticos |
| `hito1/05_check_error` | `S01` por `;` faltante |

### Hito 2 — sentencias, ámbitos y diagnósticos (7 pruebas)
| Caso | Comprueba |
| :--- | :--- |
| `hito2/01_bloque_anidado` | shadowing: imprime `5` luego `2` |
| `hito2/02_if_else` | `if/else` toma la rama verdadera |
| `hito2/03_while` | acumulación en bucle → `6` |
| `hito2/04_redeclaracion` | `E02` en el mismo ámbito |
| `hito2/05_no_declarada` | `E01` variable no declarada |
| `hito2/06_multiples_errores` | **3 errores en una sola pasada** (E02, E01, E04) |
| `hito2/07_if_sin_else` | `if` sin `else` es válido |

### Hito 3 — TAC y optimización (4 pruebas)
| Caso | Comprueba |
| :--- | :--- |
| `hito3/01_plegado` | plegado: `2*3+4` → `print 10` (sin operaciones entre constantes) |
| `hito3/02_variables_conservadas` | las variables **no** se eliminan (sus valores viven entre saltos) |
| `hito3/03_tac_while` | `while` a TAC con etiquetas y temporales `_tN` |
| `hito3/04_tac_if` | `if/else` a TAC con saltos |

Además, `run.py` aplica un **invariante** sobre cada `.tac`: no puede quedar un
temporal `_tN` definido que nadie lea (ese es el criterio real de "eliminación de
código muerto" del Hito 3). Está cubierto por `test_temporales.py` (8 unitarias).

### Hito 4 - backend y ELF

`hito4/01_backend.lj` y su `.out` son el caso propio de backend. `test_backend.py`
comprueba que `--asm` emita el esqueleto AT&T esperado, ensambla y enlaza el
programa, valida ELF64 x86-64 con `file` y `readelf`, ejecuta el ELF y compara
su salida con la expectativa. Tambien comprueba que
`--run` produzca la misma salida. Este caso requiere Linux x86-64 y se ejecuta
con `make test-hito4` y en GitHub Actions.

## Nota sobre `--run` en Windows

Las 4 pruebas con `.out` ensamblan ELF con ABI de Linux y no corren en Windows
nativo. En Windows el script las reporta como *pendientes* (no como fallo) y se
ejecutan en el CI de GitHub Actions (Ubuntu) o con WSL.
