# Entrega — Hito 3: TAC y optimizaciones
**Equipo:** Jesus Manuel Rangel Aviles y Rafael Antonio Castillo Basto.
**Repositorio:** https://github.com/bastorafael22-cloud/tecnm-lenguajes-automatas-2
**Fecha de preparación:** 2026-11-05.
**Estado:** implementación y pruebas listas; revisión técnica independiente en
[revision-tecnica.md](revision-tecnica.md); lectura y firma del equipo y demo
presencial pendientes.
**Tag:** `v0.3-hito3` (snapshot integrado con pruebas propias; publicado el 2026-12-04).

## Qué funciona
`make` y `make test-hito3`. TAC y optimizaciones implementados.
Consultar README y docs/diseno.md para comandos, interfaces y decisiones.

## Pruebas

Transcripción de la ejecución mostrada en la captura de Ubuntu:

```bash
cd ~
git clone --branch v0.3-hito3 https://github.com/bastorafael22-cloud/tecnm-lenguajes-automatas-2.git lenguajito-hito3
cd lenguajito-hito3/proyecto_integrador
git rev-parse --short HEAD
make test-hito3

Cloning into 'lenguajito-hito3'...
remote: Enumerating objects: 1177, done.
remote: Counting objects: 100% (239/239), done.
remote: Compressing objects: 100% (91/91), done.
remote: Total 1177 (delta 183), reused 155 (delta 148), pack-reused 938 (from 2)
Receiving objects: 100% (1177/1177), 957.95 KiB | 887.00 KiB/s, done.
Resolving deltas: 100% (659/659), done.
Note: switching to '7ea26109bc7ad2a10b9c9410d5cb66598693d530'.

You are in 'detached HEAD' state. You can look around, make experimental
changes and commit them, and you can discard any commits you make in this
state without impacting any branches by switching back to a branch.

If you want to create a new branch to retain commits you create, you may
do so (now or later) by using -c with the switch command. Example:

  git switch -c <new-branch-name>

Or undo this operation with:

  git switch -

Turn off this advice by setting config variable advice.detachedHead to false

7ea2610
cc -std=c11 -Wall -Wextra -Werror -O2 -o lenguajito src/ast.c src/codegen.c src/compilador.c src/lexer.c src/main.c src/parser.c src/semantica.c src/tac.c
python3 tests/run.py --hito3

Hito 3: 15/15 pruebas superadas
```

![Pruebas del Hito 3 en Ubuntu: 15 de 15 superadas](captura_hito3_ubuntu.png)

Registro histórico de ejecución en Ubuntu (WSL), commit `7ea2610` del fork
original. Para la versión integrada actual, consultar la ejecución del workflow
de GitHub Actions enlazada en [validación](validacion.md).

Resultado real en Linux: **Hito 3: 15/15 pruebas superadas**.
Suite completa: 20/20. Casos adicionales: 24/24.
El comando `make test-hito3` incluye 15 casos dorados y 4 casos propios del
Hito 3. `make test` también corre la suite ampliada y las pruebas unitarias.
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
