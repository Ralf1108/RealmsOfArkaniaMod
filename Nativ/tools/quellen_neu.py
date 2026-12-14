#!/usr/bin/env python3
"""Erzeugt Nativ/src/ neu aus Quelle/ (prepare_sources.py) und stellt danach die Zeilenenden des Repos wieder her.

Unter Windows schreibt prepare_sources.py mit CRLF. Ohne diesen Schritt gelten alle Dateien als geaendert.
Funktionsnummern (dsa_trace_enter) bleiben wie im letzten Commit, sonst verschiebt jede weggefallene Funktion alle folgenden."""
import re, subprocess, sys
from pathlib import Path

NATIV = Path(__file__).resolve().parent.parent
ROOT = NATIV.parent


def git(*args: str) -> bytes:
    return subprocess.run(["git", *args], cwd=ROOT, check=True, capture_output=True).stdout


subprocess.run([sys.executable, str(NATIV / "tools" / "prepare_sources.py")], check=True)
LISTE = "Nativ/src/abdeckung_liste.tsv"
zeilen = lambda b: [z.split("\t") for z in b.decode("latin-1").replace("\r\n", "\n").split("\n") if z]
alt_nr = {f"{z[1]}:{z[2]}": z[0] for z in zeilen(git("show", f"HEAD:{LISTE}")) if z[0].isdigit()}
neu_z, frei = zeilen((ROOT / LISTE).read_bytes()), max(map(int, alt_nr.values())) + 1
nr = {}
for z in neu_z:
    if z[0].isdigit():
        k = f"{z[1]}:{z[2]}"
        z[0] = nr[k] = alt_nr.get(k) or str((frei := frei + 1) - 1)
(ROOT / LISTE).write_bytes("".join("\t".join(z) + "\n" for z in neu_z).encode("latin-1"))
for pfad in (NATIV / "src").glob("*.c"):
    b = pfad.read_bytes()
    n = re.sub(rb'dsa_trace_enter\(\d+, "([^"]+)"', lambda m: b'dsa_trace_enter(%s, "%s"' % (nr[m[1].decode()].encode(), m[1]) if m[1].decode() in nr else m[0], b)
    if n != b: pfad.write_bytes(n)

for name in git("diff", "--name-only", "--", "Nativ/src").decode().splitlines():
    pfad, alt = ROOT / name, git("show", f"HEAD:{name}")
    neu = pfad.read_bytes().replace(b"\r\n", b"\n")
    if neu == alt.replace(b"\r\n", b"\n"):
        neu = alt                                   # nur Zeilenenden verschieden: Stand des Repos behalten
    elif alt.count(b"\r\n") * 2 > alt.count(b"\n"):
        neu = neu.replace(b"\n", b"\r\n")
    pfad.write_bytes(neu)
print("Geaendert:", git("diff", "--name-only", "--", "Nativ/src").decode().split() or "nichts")
