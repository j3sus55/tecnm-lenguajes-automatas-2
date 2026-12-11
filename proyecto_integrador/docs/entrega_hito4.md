# Entrega — Hito 4: Backend x86-64 y ELF
**Equipo:** Jesus Manuel Rangel Aviles y Rafael Antonio Castillo Basto.
**Repositorio:** https://github.com/bastorafael22-cloud/tecnm-lenguajes-automatas-2
**Fecha de preparación:** 2026-11-05.
**Estado:** implementación y pruebas listas; revisión técnica independiente en
[revision-tecnica.md](revision-tecnica.md); lectura y firma del equipo y demo
presencial pendientes.
**Tag:** `v1.0-hito4` (snapshot Hito 4 publicado el 2026-12-09 tras pasar CI).

## Qué funciona
`make` y `make test-hito4`. Backend x86-64 y ELF implementados.
Consultar README y docs/diseno.md para comandos, interfaces y decisiones.

## Pruebas
La suite dorada previa reportó **Hito 4: 16/16 pruebas superadas**.
Suite completa: 20/20. Casos adicionales: 24/24.
También pasan con AddressSanitizer y UndefinedBehaviorSanitizer.
La evidencia está en docs/validacion.md; las pruebas propias están en
pruebas_propias/run.py sin alterar las doradas.

La prueba propia actual de Hito 4 valida el ensamblador AT&T, el enlace, ELF64
x86-64 con `file` y `readelf`, y la salida del binario y de `--run`. Se ejecuta
con `make test-hito4`; el resultado actualizado se publica en [validacion.md](validacion.md).
En el CI del snapshot actual pasaron las 16 pruebas doradas y la prueba propia
de backend (1/1).

### Evidencia de GitHub Actions

La ejecución [#43](https://github.com/bastorafael22-cloud/tecnm-lenguajes-automatas-2/actions/runs/48360729069)
del workflow **Lenguajito - Hitos 1 a 4** terminó correctamente para `main`,
commit `f1ceccb864feb47b9ac3263731a67b7e425a5b56`. El trabajo `pruebas` aparece
exitoso. La captura corresponde a esa página de Actions; el enlace conserva el
resultado verificable y los detalles de la ejecución.

![Ejecución exitosa de GitHub Actions para Hito 4](captura_hito4_ci.png)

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
