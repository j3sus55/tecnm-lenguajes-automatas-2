#!/usr/bin/env python3
"""Pruebas propias del equipo (criterio "Pruebas" de la rubrica).

Se ejecutan de forma independiente de las doradas, sin modificarlas.

Uso (desde proyecto_integrador/):
    python3 tests/propias/run.py           # todas
    python3 tests/propias/run.py --hito1   # solo las del Hito 1
    python3 tests/propias/run.py --hito2
    python3 tests/propias/run.py --hito3

Convencion: cada `caso.lj` trae un archivo hermano con la expectativa:
    .tokens -> salida de --tokens
    .ast    -> salida de --ast
    .tac    -> salida de --tac
    .chk    -> --check sin errores (salida vacia, exit 0)
    .err    -> --check con errores: una linea "<linea> <codigo>"
    .out    -> salida de --run (requiere Linux)
"""
from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

RAIZ = Path(__file__).resolve().parent        # tests/propias/
BIN = RAIZ.parent.parent / "lenguajito"       # proyecto_integrador/lenguajito
ES_LINUX = sys.platform.startswith(("linux", "darwin"))

EXT_MODO = {
    ".tokens": "--tokens",
    ".ast": "--ast",
    ".tac": "--tac",
    ".chk": "--check",
    ".err": "--check",
    ".out": "--run",
}


def correr(archivo: Path, modo: str) -> subprocess.CompletedProcess:
    return subprocess.run(
        [str(BIN), str(archivo), modo],
        capture_output=True,
        text=True,
    )


def temporales_muertos(tac: str) -> list[str]:
    """Devuelve los temporales _tN definidos que nadie lee.

    Es el criterio real de 'eliminacion de codigo muerto' del Hito 3: no deben
    quedar temporales sin consumidores. Las variables NO se cuentan (sus valores
    pueden vivir a traves de saltos; ver src/tac.c: dead_temporaries).

    Una linea con '=' define a la izquierda y consume a la derecha. Una linea
    sin '=' (etiquetas, goto, ifFalso, print) solo consume.
    """
    definidos: list[str] = []
    leidos: list[str] = []
    for linea in tac.splitlines():
        izq, sep, der = linea.partition("=")
        if sep:
            definidos += re.findall(r"_t\d+", izq)
            leidos += re.findall(r"_t\d+", der)
        else:
            leidos += re.findall(r"_t\d+", linea)
    return [t for t in dict.fromkeys(definidos) if t not in leidos]


def revisar(caso: Path, esperado: Path, errores: list[str]) -> str:
    """Revisa un caso; devuelve 'ok', 'linux' o 'fallo'."""
    ext = esperado.suffix
    modo = EXT_MODO[ext]

    # --run genera ELF de Linux; en Windows no se puede ensamblar.
    if modo == "--run" and not ES_LINUX:
        return "linux"

    r = correr(caso, modo)
    texto = esperado.read_text(encoding="utf-8")
    salida = r.stdout.replace("\r\n", "\n")

    if ext == ".err":
        if r.returncode != 1:
            errores.append(f"{caso.name}: --check debio salir con 1, salio con {r.returncode}")
            return "fallo"
        for linea in texto.strip().splitlines():
            num, codigo = linea.split()
            patron = rf":{num}:\d+: error {codigo}:"
            if not re.search(patron, salida):
                errores.append(
                    f"{caso.name}: se esperaba {codigo} en la linea {num}\n"
                    f"  obtenido: {salida!r}"
                )
                return "fallo"
        return "ok"

    if ext == ".chk":
        if r.returncode != 0:
            errores.append(f"{caso.name}: --check debio salir con 0, salio con {r.returncode}")
            return "fallo"
        if salida.strip():
            errores.append(f"{caso.name}: --check debio no reportar nada, obtuvo {salida!r}")
            return "fallo"
        return "ok"

    if r.returncode != 0:
        errores.append(f"{caso.name}: {modo} termino con {r.returncode}\n  {r.stderr.strip()}")
        return "fallo"

    if salida.rstrip("\n") != texto.rstrip("\n"):
        errores.append(
            f"{caso.name}: salida distinta en {modo}\n"
            f"  esperado: {texto!r}\n"
            f"  obtenido: {salida!r}"
        )
        return "fallo"

    # Invariante del Hito 3: el TAC no debe dejar temporales sin consumidores.
    if ext == ".tac":
        muertos = temporales_muertos(salida)
        if muertos:
            errores.append(
                f"{caso.name}: temporales sin uso (codigo muerto): {', '.join(muertos)}"
            )
            return "fallo"
    return "ok"


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--hito1", action="store_true")
    ap.add_argument("--hito2", action="store_true")
    ap.add_argument("--hito3", action="store_true")
    args = ap.parse_args()

    if not BIN.exists():
        print(f"No existe {BIN}. Ejecuta `make` primero.")
        return 1

    carpetas = []
    if args.hito1:
        carpetas.append("hito1")
    if args.hito2:
        carpetas.append("hito2")
    if args.hito3:
        carpetas.append("hito3")
    if not carpetas:
        carpetas = ["hito1", "hito2", "hito3"]

    errores: list[str] = []
    ok = 0
    pendientes_linux = 0
    total = 0

    for carpeta in carpetas:
        for caso in sorted((RAIZ / carpeta).glob("*.lj")):
            total += 1
            esperados = [caso.with_suffix(e) for e in EXT_MODO if caso.with_suffix(e).exists()]
            if not esperados:
                errores.append(f"{caso.name}: sin archivo de expectativa (.ast/.out/.err/...)")
                continue
            for esperado in esperados:
                estado = revisar(caso, esperado, errores)
                if estado == "ok":
                    ok += 1
                elif estado == "linux":
                    pendientes_linux += 1

    for error in errores:
        print(f"X {error}")

    print(f"\nPropias: {ok}/{total} pruebas superadas", end="")
    if pendientes_linux:
        print(f"  (+{pendientes_linux} de --run pendientes: requieren Linux)")
    else:
        print()
    if not ES_LINUX:
        print("Nota: las de --run se ejecutan en el CI (Ubuntu) o con WSL.")
    return 0 if not errores else 1


if __name__ == "__main__":
    sys.exit(main())
