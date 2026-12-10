# Revisión técnica del proyecto

**Fecha:** 2026-12-04  
**Revisor:** asistente Codex; revisión de código y evidencia automatizada.  
**Commit revisado:** `a5060a2722de9d240b12e325123cc5b56bcd0c6b`.

Esta revisión ayuda a preparar la revisión del equipo. No representa la firma,
aceptación individual ni la exposición presencial de sus integrantes.

## Alcance revisado

- Lexer, posiciones de token y diagnósticos léxicos (`src/lexer.c`).
- Parser recursivo descendente, precedencia y recuperación de errores
  (`src/parser.c`).
- AST, tabla de símbolos, ámbitos, shadowing y flujo de inicialización
  (`src/ast.c`, `src/semantica.c`).
- TAC, plegado y eliminación de temporales muertos (`src/tac.c`).
- Generación x86-64 System V, alineación de pila y ejecución del ELF
  (`src/codegen.c`).
- Interfaz, asignación y liberación de recursos (`src/main.c`,
  `src/compilador.c`).
- Pruebas doradas y propias de los hitos.

## Resultado

No encontré defectos bloqueantes en el alcance revisado. La ejecución de CI del
commit terminó correctamente: compila con `-Wall -Wextra -Werror`; pasan las
pruebas de cada hito, la suite completa, las pruebas propias y las unitarias de
temporales muertos. [Ver ejecución de CI](https://github.com/bastorafael22-cloud/tecnm-lenguajes-automatas-2/actions/runs/47386147269).

La revisión comprobó en particular que el parser conserva la siguiente
sentencia tras un error sintáctico; que la inicialización posterior a un `if`
solo se acepta cuando ambas ramas asignan; que los bloques retiran sus nombres
al salir; y que la optimización elimina definiciones temporales sin uso sin
eliminar asignaciones a variables.

## Límites que deben conocer quienes expongan

- El backend genera ELF x86-64 con ABI System V; `--run` requiere Linux x86-64,
  GNU `as` y GCC.
- No se exige controlar una división por cero cuyo divisor solo se conoce en
  tiempo de ejecución.
- Los tres tags de hitos apuntan al mismo snapshot integrado, porque el trabajo
  se implementó y validó conjuntamente; no representan tres snapshots
  históricos separados.

## Preparación de defensa

El guion está en [demo.md](demo.md). Cada integrante debe leer y explicar los
módulos asignados en su bitácora antes de presentar. No marco como ensayada ni
presentada una demo que el equipo todavía no ha realizado.

| Integrante | Revisión de sus módulos | Ensayo | Presentación |
| --- | --- | --- | --- |
| Jesus Manuel Rangel Aviles | Pendiente de confirmar por el integrante | Pendiente | Pendiente |
| Rafael Antonio Castillo Basto | Pendiente de confirmar por el integrante | Pendiente | Pendiente |
