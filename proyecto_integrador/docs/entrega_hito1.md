# Entrega — Hito 1: Léxico, parser y AST
**Equipo:** Jesus Manuel Rangel Aviles y Rafael Antonio Castillo Basto.
**Repositorio:** https://github.com/bastorafael22-cloud/tecnm-lenguajes-automatas-2
**Fecha de preparación:** 2026-11-05.
**Estado:** implementación y pruebas listas; revisión técnica independiente en
[revision-tecnica.md](revision-tecnica.md); lectura y firma del equipo y demo
presencial pendientes.
**Tag:** `v0.1-hito1` (snapshot integrado con pruebas propias; publicado el 2026-12-04).

## Qué funciona
`make` y `make test-hito1`. Léxico, parser y AST implementados.
Consultar README y docs/diseno.md para comandos, interfaces y decisiones.

## Pruebas

Transcripción de la ejecución mostrada en la captura de PowerShell:

```powershell
Set-Location "$env:USERPROFILE\Documents\Codex\2026-12-02\oy\work\hito1-pruebas\proyecto_integrador"
git rev-parse --short HEAD
5199f15
$env:PYTHONIOENCODING = 'utf-8'
& 'C:\Program Files\pgAdmin 4\python\python.exe' tests/run.py --hito1

Hito 1: 4/4 pruebas superadas
```

![Pruebas del Hito 1 en PowerShell: 4 de 4 superadas](captura_hito1_powershell.png)

Registro histórico de ejecución en Windows sobre el commit `5199f15`, con
`tests/run.py --hito1`. Para la versión actual, consultar la ejecución del
workflow de GitHub Actions enlazada en [validación](validacion.md).


Resultado real en Linux: **Hito 1: 4/4 pruebas superadas**.
Suite completa: 20/20. Casos adicionales: 24/24.
El comando `make test-hito1` incluye los 4 casos dorados y 5 casos propios del
Hito 1. `make test` también corre la suite ampliada y las pruebas unitarias.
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
