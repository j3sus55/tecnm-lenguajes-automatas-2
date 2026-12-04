"""Prueba unitaria del detector de temporales muertos y de su uso en revisar()."""
import sys
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).parent))
import run
from run import temporales_muertos

fallos = 0


def caso(desc, tac, esperado):
    global fallos
    obtenido = temporales_muertos(tac)
    ok = obtenido == esperado
    if not ok:
        fallos += 1
    print(f"{'OK ' if ok else 'FALLO'} {desc}: esperado={esperado} obtenido={obtenido}")


print("--- temporales_muertos ---")
caso("ifFalso consume _t0", "_t0 = i < 4\nifFalso _t0 goto L2\nprint s", [])
caso("_t0 definido y no leido", "_t0 = 1 + 2\nprint 5", ["_t0"])
caso("cascada de temporales", "_t0 = a + b\n_t1 = _t0 * 2\nc = _t1", [])
caso("_t1 muerto, _t0 vivo", "_t0 = 1 + 2\n_t1 = 9 + 9\nx = _t0", ["_t1"])
caso("etiquetas sin temporales", "goto L1\nL1:", [])
caso("print sin temporales", "print 3", [])

# --- revisar() debe reportar el invariante aunque la salida coincida ---
print("\n--- invariante dentro de revisar() ---")


def probar_revisar(tac_salida, descripcion, debe_fallar):
    """Simula un compilador que imprime `tac_salida` y llama a revisar()."""
    global fallos
    with tempfile_dir() as d:
        caso_lj = Path(d) / "x.lj"
        esp = Path(d) / "x.tac"
        caso_lj.write_text("print(1);", encoding="utf-8")
        esp.write_text(tac_salida, encoding="utf-8")

        class R:
            returncode = 0
            stdout = tac_salida
            stderr = ""

        with mock.patch.object(run, "correr", return_value=R()):
            errores = []
            estado = run.revisar(caso_lj, esp, errores)

        fallo_esperado = "fallo" if debe_fallar else "ok"
        ok = estado == fallo_esperado
        if not ok:
            fallos += 1
        detalle = errores[0] if errores else "(sin errores)"
        print(f"{'OK ' if ok else 'FALLO'} {descripcion}: estado={estado} | {detalle}")


from contextlib import contextmanager
import tempfile


@contextmanager
def tempfile_dir():
    with tempfile.TemporaryDirectory() as d:
        yield d


# Salida limpia -> debe pasar
probar_revisar("print 10", "TAC limpio pasa", False)
# Salida con temporal muerto -> debe FALLAR aunque la expectativa coincida
probar_revisar("print 10\n_t9 = 999 + 1", "temporal muerto hace fallar", True)

total = 8
print(f"\nUnitarias: {total - fallos}/{total} pasan")
sys.exit(1 if fallos else 0)
