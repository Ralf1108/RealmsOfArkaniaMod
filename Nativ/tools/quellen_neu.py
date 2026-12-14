#!/usr/bin/env python3
"""Erzeugt Nativ/src/ neu aus Quelle/ (prepare_sources.py) und stellt danach die Zeilenenden des Repos wieder her.

Unter Windows schreibt prepare_sources.py mit CRLF. Ohne diesen Schritt gelten alle Dateien als geaendert."""
import subprocess, sys
from pathlib import Path

NATIV = Path(__file__).resolve().parent.parent
ROOT = NATIV.parent


def git(*args: str) -> bytes:
    return subprocess.run(["git", *args], cwd=ROOT, check=True, capture_output=True).stdout


subprocess.run([sys.executable, str(NATIV / "tools" / "prepare_sources.py")], check=True)
for name in git("diff", "--name-only", "--", "Nativ/src").decode().splitlines():
    pfad, alt = ROOT / name, git("show", f"HEAD:{name}")
    neu = pfad.read_bytes().replace(b"\r\n", b"\n")
    if neu == alt.replace(b"\r\n", b"\n"):
        neu = alt                                   # nur Zeilenenden verschieden: Stand des Repos behalten
    elif alt.count(b"\r\n") * 2 > alt.count(b"\n"):
        neu = neu.replace(b"\n", b"\r\n")
    pfad.write_bytes(neu)
print("Geaendert:", git("diff", "--name-only", "--", "Nativ/src").decode().split() or "nichts")
