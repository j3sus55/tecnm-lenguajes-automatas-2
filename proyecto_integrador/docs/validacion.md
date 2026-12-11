# Validación reproducible

## Ejecución actual en GitHub Actions

El workflow [Lenguajito - Hitos 1 a 4, ejecución #43](https://github.com/bastorafael22-cloud/tecnm-lenguajes-automatas-2/actions/runs/48360729069)
terminó correctamente para `main`, commit `f1ceccb864feb47b9ac3263731a67b7e425a5b56`.
El trabajo `pruebas` finalizó con `success`; ejecutó las suites de Hitos 1–4 y
la suite completa en Ubuntu. La captura está en
[`captura_hito4_ci.png`](captura_hito4_ci.png). GitHub requiere iniciar sesión
para ver los logs detallados de los pasos.

## Snapshot integrado actual

Commit `cea6708aef8b2c754efcf9f18dd392f093424200` en este repositorio.
[GitHub Actions: compilación, Hitos 1–3, suite completa, pruebas propias y
unitarias](https://github.com/bastorafael22-cloud/tecnm-lenguajes-automatas-2/actions/runs/48322800452)
terminó correctamente el 2026-12-09.

Los targets `make test-hito1`, `make test-hito2` y `make test-hito3` ahora
ejecutan los casos dorados y propios correspondientes. `make test` incluye la
suite oficial, todas las pruebas propias de hitos, los casos ampliados y las
unitarias del detector de temporales muertos.

## Hito 4

`make test-hito4` ejecuta las 16 pruebas doradas y una integración propia del
backend: verifica AT&T, ensambla y enlaza, confirma ELF64 x86-64 con `file` y
`readelf`, compara la salida del ejecutable y valida `--run`. El resultado de
Linux en el snapshot `cea6708` fue 16/16 doradas + 1/1 propia, todas superadas.
[Ver GitHub Actions](https://github.com/bastorafael22-cloud/tecnm-lenguajes-automatas-2/actions/runs/48322800452).

---

Fecha: 2026-11-05. Revisión técnica: `058a674ce940ec9ff71e375545306224c8aeb3e5`.
[Workflow exitoso](https://github.com/j3sus55/tecnm-lenguajes-automatas-2/actions/runs/42102391957).
Entorno: Ubuntu x86-64, GCC, GNU as y Python 3.

```text
Hito 1: 4/4 pruebas superadas
Hito 2: 14/14 pruebas superadas
Hito 3: 15/15 pruebas superadas
Hito 4: 16/16 pruebas superadas
todos: 20/20 pruebas superadas
Propias: 24/24 pruebas superadas
```

Compilación C11 con -Wall -Wextra -Werror -O2 sin advertencias.
Segunda compilación con AddressSanitizer y UndefinedBehaviorSanitizer:
20/20 oficiales y 24/24 propias; sin errores reportados.

`file entrega/anidado`:
```text
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked
```
readelf confirmó ELF64 y máquina x86-64. El binario se ejecutó y su salida
coincidió mediante diff con tests/validos/08_anidado.out.

Artefacto descargable en el workflow: **lenguajito-linux-x86-64**.
Incluye lenguajito, anidado.s, anidado.o, anidado y anidado.out.
Los artefactos de Actions caducan; se pueden regenerar con los comandos de demo.md.

## Auditoría de la primera ejecución
La compilación y todas las pruebas doradas pasaron. Una prueba propia encontró
que, después de consumir el punto y coma de una declaración inválida, el parser
descartaba la siguiente sentencia durante la recuperación.
Se corrigió sequence() para no sincronizar de nuevo si ya consumió un delimitador.
La segunda revisión pasó la suite completa y los sanitizadores.
No se cambiaron las pruebas para ocultar el fallo.

Estos resultados son evidencia automatizada, no sustituyen la revisión humana
ni demuestran que se hayan presentado las exposiciones.
