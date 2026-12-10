#!/usr/bin/env python3
"""End-to-end Hito 4 checks: AT&T assembly, ELF, and generated execution."""
from __future__ import annotations

import platform
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BIN = ROOT / "lenguajito"
SOURCE = ROOT / "tests" / "propias" / "hito4" / "01_backend.lj"
EXPECTED = SOURCE.with_suffix(".out").read_text(encoding="utf-8")


def run(*args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(args, capture_output=True, text=True, check=False)


def require(condition: bool, message: str) -> None:
    if not condition:
        raise SystemExit(f"FALLO: {message}")


def main() -> int:
    require(platform.system() == "Linux", "esta prueba requiere Linux x86-64")
    require(BIN.is_file(), f"no existe {BIN}; ejecuta make")

    asm = run(str(BIN), str(SOURCE), "--asm")
    require(asm.returncode == 0, f"--asm terminó con {asm.returncode}: {asm.stderr}")
    for directive in (".text", ".globl main", "main:", "pushq %rbp", "leave", "ret"):
        require(directive in asm.stdout, f"falta {directive!r} en el ensamblador")

    with tempfile.TemporaryDirectory(prefix="lenguajito-hito4-") as tmp:
        directory = Path(tmp)
        assembly = directory / "program.s"
        obj = directory / "program.o"
        binary = directory / "program"
        assembly.write_text(asm.stdout, encoding="utf-8")

        assembled = run("as", "--64", str(assembly), "-o", str(obj))
        require(assembled.returncode == 0, f"as falló: {assembled.stderr}")
        linked = run("gcc", str(obj), "-o", str(binary))
        require(linked.returncode == 0, f"gcc falló: {linked.stderr}")

        file_info = run("file", str(binary))
        require(file_info.returncode == 0, f"file falló: {file_info.stderr}")
        require("ELF 64-bit" in file_info.stdout and "x86-64" in file_info.stdout,
                f"tipo de binario inesperado: {file_info.stdout.strip()}")

        elf_header = run("readelf", "-h", str(binary))
        require(elf_header.returncode == 0, f"readelf falló: {elf_header.stderr}")
        require("ELF64" in elf_header.stdout, "readelf no reportó ELF64")
        require("X86-64" in elf_header.stdout, "readelf no reportó x86-64")

        direct = run(str(binary))
        require(direct.returncode == 0, f"el ELF terminó con {direct.returncode}")
        require(direct.stdout == EXPECTED,
                f"salida ELF distinta: {direct.stdout!r}; esperada {EXPECTED!r}")

    compiler_run = run(str(BIN), str(SOURCE), "--run")
    require(compiler_run.returncode == 0,
            f"--run terminó con {compiler_run.returncode}: {compiler_run.stderr}")
    require(compiler_run.stdout == EXPECTED,
            f"salida de --run distinta: {compiler_run.stdout!r}; esperada {EXPECTED!r}")

    print("Hito 4 backend: 1/1 prueba superada")
    print("Ensamblador AT&T, enlace, ELF64 x86-64 y salida de --run: OK")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
