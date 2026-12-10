# Entrega — Hito 2: Sentencias, ámbitos y diagnósticos
**Equipo:** Jesus Manuel Rangel Aviles y Rafael Antonio Castillo Basto.
**Repositorio:** https://github.com/bastorafael22-cloud/tecnm-lenguajes-automatas-2
**Fecha de preparación:** 2026-11-05.
**Estado:** implementación y pruebas listas; revisión técnica independiente en
[revision-tecnica.md](revision-tecnica.md); lectura y firma del equipo y demo
presencial pendientes.
**Tag:** `v0.2-hito2` (snapshot integrado con pruebas propias; publicado el 2026-12-04).

## Qué funciona
`make` y `make test-hito2`. Sentencias, ámbitos y diagnósticos implementados.
Consultar README y docs/diseno.md para comandos, interfaces y decisiones.

## Pruebas

Transcripción de la ejecución mostrada en la captura de Ubuntu:

```bash
cd "/mnt/c/Users/EQUIPO 10/Lenguajito-hito2/proyecto_integrador"
git rev-parse --short HEAD
make test-hito2
5199f15
cc -std=c11 -Wall -Wextra -Werror -O2 -o lenguajito src/ast.c src/codegen.c src/compilador.c src/lexer.c src/main.c src/parser.c src/semantica.c src/tac.c
python3 tests/run.py --hito2

Hito 2: 14/14 pruebas superadas
```

![Pruebas del Hito 2 en Ubuntu: 14 de 14 superadas](captura_hito2_ubuntu.png)

Registro histórico de ejecución en Ubuntu (WSL), commit `5199f15`. Para la
versión actual, consultar la ejecución del workflow de GitHub Actions enlazada
en [validación](validacion.md).

Resultado real en Linux: **Hito 2: 14/14 pruebas superadas**.
Suite completa: 20/20. Casos adicionales: 24/24.
El comando `make test-hito2` incluye 14 casos dorados y 7 casos propios del
Hito 2. `make test` también corre la suite ampliada y las pruebas unitarias.
Las pruebas propias están en `tests/propias/` y `pruebas_propias/`; las pruebas
doradas permanecen intactas.

## Reparto de revisión
Jesus Manuel Rangel Aviles: lexer, parser, AST y semántica.
Rafael Antonio Castillo Basto: TAC, backend y pruebas.
Ambos: documentación y pipeline completo.
Es una propuesta de revisión pendiente; el código inicial fue generado por Codex.

## Bitácora C-R-E-O de esta sesión
| Contexto | Rol | Especificación | Output | Auditoría |
| --- | --- | --- | --- | --- |
| Completar el proyecto del fork | Asistente de implementación | C11, parser manual, gramática y tests del curso intactos | Módulos y pruebas automatizadas | Aceptación técnica condicionada a ejecución real |
| Validar los cuatro hitos | Auditor automático | Compilar sin warnings, ejecutar pruebas y comprobar ELF | Suites oficiales, propias y sanitizadores | Se verificaron logs exitosos |
| Revisar recuperación de errores | Depurador | Dos declaraciones inválidas deben reportar dos errores | Prueba propia encontró que se omitía la segunda | Se corrigió el parser; se rechazó dejar el primer resultado como entrega |
| Preparar informe | Documentador | Registrar evidencia sin inventar participación ni demos | README, diseño, guion y bitácoras | Revisión y aceptación humana aún pendientes |

No hubo cuatro consultas históricas separadas: los cuatro hitos se implementaron
en una sesión integrada. Esta tabla documenta el uso real de IA.
El equipo debe añadir qué aceptó o rechazó después de leer el código.

## Demo
Guion disponible en docs/demo.md.
- [x] Guion preparado.
- [ ] Ensayada por ambos.
- [ ] Ambos explican cualquier módulo.
- [ ] Presentada al docente.
