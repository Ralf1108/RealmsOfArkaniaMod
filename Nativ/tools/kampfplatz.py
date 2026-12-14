#!/usr/bin/env python3
"""Zeigt die Kampfplaetze des Spiels: wo Figuren stehen koennen.

    python Nativ/tools/kampfplatz.py          Liste aller 251 Plaetze mit Art und Zahl der freien Felder
    python Nativ/tools/kampfplatz.py 209      Karte eines Platzes:  . frei  # Hindernis  (leer) ausserhalb

Liest SCHICK.DAT aus DSA_GAME_DIR oder dem ueblichen GOG-Ordner. Die Karten sind Originaldaten, also nicht einchecken."""
import os, re, struct, sys
from pathlib import Path

SPIEL = Path(os.environ.get('DSA_GAME_DIR', 'C:/Program Files/GOG Galaxy/Games/Realms of Arkania'))
KOPF = (Path(__file__).resolve().parents[1] / 'src/common.h').read_text(encoding='latin-1')
ART = ['Dungeon mit Rand', 'Stadt mit Rand', 'Land mit Rand', 'Schiff mit Rand', 'Dungeon', 'Stadt', 'Land', 'Schiff']

d = (SPIEL / 'SCHICK.DAT').read_bytes(); i = int(re.search(r'ARCHIVE_FILE_SCENARIO_LST\s*=\s*(\d+)', KOPF)[1])
a, b = struct.unpack_from('<2I', d, i * 4); d = d[a:b]; ZAHL = struct.unpack_from('<H', d)[0]

def platz(n):
    r = d[2 + (n - 1) * 621:][:621]; brett = struct.unpack('<600b', r[21:])
    return ART[r[20]], [''.join('.' if w == 0 else ' ' if w < 0 else '#' for w in brett[y * 25:y * 25 + 24]) for y in range(24)]

if len(sys.argv) < 2:
    for n in range(1, ZAHL + 1): art, z = platz(n); print(f'{n:4} {art:17} {sum(q.count(".") for q in z):4} frei')
else:
    n = int(sys.argv[1])
    if not 1 <= n <= ZAHL: sys.exit(f'Kampfplätze: 1 bis {ZAHL}')
    art, z = platz(n); print(f'Kampfplatz {n}: {art}\n\n    x ' + ''.join(str(x // 10) if x > 9 else ' ' for x in range(24)) + '\n  y   ' + ''.join(str(x % 10) for x in range(24)))
    for y, q in enumerate(z): print(f' {y:2}   {q}')
