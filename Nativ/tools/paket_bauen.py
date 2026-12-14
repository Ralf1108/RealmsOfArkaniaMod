#!/usr/bin/env python3
"""Uebersetzt die lesbaren Quellen eines Abenteuers in die Dateiformate des Spiels.

    python Nativ/tools/paket_bauen.py abenteuer/sonnenkoenig

Liest quelle/dungeon*.toml, schreibt daneben F<n>.DNG (Karten), .DDT (Kaempfe, Tueren, Treppen), .DTX (Name) und KAEMPFE.LST.
quelle/bilder.py wird ausgefuehrt, falls vorhanden (Wandbilder). Aufbau der Quellen: docs/dsa-script/abenteuer-bauen.md"""
import re, struct, subprocess, sys, tomllib
from pathlib import Path

ORDNER = Path(sys.argv[1]).resolve(); Q = ORDNER / 'quelle'
SRC = Path(__file__).resolve().parents[1] / 'src'
FELD = {'#': 0xf0, '.': 0x01, 'D': 0x11, 'B': 0x70, 'C': 0x80, 'G': 0xa0}   # Bit 0: beleuchtet
BLICK = {'nord': 0, 'ost': 1, 'süd': 2, 'west': 3}

def stirb(t): sys.exit(f'{aktuell}: {t}')
def blick(b): return BLICK[b] if b in BLICK else stirb(f'Blick {b!r} gibt es nicht: nord, ost, süd, west')
def pos(f, b=0):
    e, x, y = f
    if not (0 <= e < 16 and 0 <= x < 16 and 0 <= y < 16): stirb(f'Feld {f} gibt es nicht')
    return e << 12 | x << 8 | b << 4 | y

def namen(vorsatz):
    """feste Zahlen aus common.h: gegenstand, monster, figur"""
    t = (SRC / 'common.h').read_text(encoding='latin-1')
    return {m[1].lower(): int(m[2]) for m in re.finditer(rf'\b{vorsatz}(\w+)\s*=\s*(\d+)', t)}
GEGENSTAND, MONSTER = namen('ITEM_ID_'), namen('MONSTER_ID_')
def nummer(w, liste, art): return w if isinstance(w, int) else liste[w] if w in liste else stirb(f'{art} {w!r} gibt es nicht')

def karten(d):
    z = [k.split() for k in d['ebenen']]
    for e, k in enumerate(z):
        if len(k) != 16 or any(len(q) != 16 for q in k): stirb(f'Ebene {e}: eine Karte hat 16 Zeilen mit 16 Feldern')
        for y, q in enumerate(k):
            for x, c in enumerate(q):
                if c not in FELD and c not in 'v^': stirb(f'Ebene {e}, Feld {x},{y}: Zeichen {c!r} gibt es nicht')
    return z

def dungeon(d):
    K = karten(d); treppen = {tuple(t['feld']): t for t in d.get('treppe', [])}; bild = {tuple(t['feld']): t for t in d.get('tor', [])}
    tueren = {tuple(t['feld']): t for t in d.get('tuer', [])}; dng = b''; liste = b''
    zeichen = lambda f: K[f[0]][f[2]][f[1]]
    for f in (*treppen, *bild):
        if zeichen(f) not in 'v^': stirb(f'Feld {f}: hier steht auf der Karte keine Treppe')
    for f in tueren:
        if zeichen(f) != 'D': stirb(f'Feld {f}: hier steht auf der Karte keine Tür')
    for e, k in enumerate(K):
        for y in range(16):
            for x in range(16):
                c = k[y][x]; f = (e, x, y)
                if c in 'v^':
                    t = treppen.get(f) or bild.get(f) or stirb(f'Treppe auf {f} hat keinen Eintrag treppe oder tor')
                    dng += bytes([(0x30 if c == 'v' else 0x40) | blick(t['bild'])])
                else: dng += bytes([FELD[c]])
                if c == 'D':   # ohne Eintrag laesst sich eine Tuer nicht oeffnen
                    t = tueren.get(f, {}); liste += struct.pack('<H3B', pos(f), t.get('einschlagen', 0), t.get('schloss', 0), t.get('foramen', 0))
        dng += bytes(64)
    kampf = b''.join(struct.pack('<7H', pos(q['feld']), q['nummer'], *[pos(q['flucht'], blick(q['fluchtblick']))] * 4, q['ap']) for q in d.get('kampf', [])) + b'\xff\xff'
    for q in d.get('kampf', []):
        for f in (q['feld'], q['flucht']):
            if zeichen(f) not in '.': stirb(f"Kampf {q['nummer']}: Feld {f} ist nicht begehbar")
    stufen = b''
    for f, t in treppen.items():
        if zeichen(t['ziel']) == '#': stirb(f'Treppe {f} führt in eine Wand')
        stufen += struct.pack('<H2B', pos(f), t['ziel'][1] | (0x80 if t['ziel'][0] > f[0] else 0), t['ziel'][2] | blick(t['zielblick']) << 4)
        if abs(t['ziel'][0] - f[0]) != 1: stirb(f'Treppe {f}: Ziel muss eine Ebene höher oder tiefer liegen')
    ddt = struct.pack('<2H', len(kampf), len(kampf) + len(liste) + 5) + kampf + liste + b'\xff\xff\0\0\0' + stufen + b'\xff\xff\0\0'
    return dng, ddt, d['name'].replace('ß', 'ss').upper().encode('cp437') + b'\0'

def kampf(q):
    if len(q['helden']) != 7: stirb(f"Kampf {q['nummer']}: es braucht 7 Plätze für Helden")
    g = b''.join(bytes([nummer(a, MONSTER, 'Monster'), x, y, b, r]) for a, x, y, b, r in q['gegner']).ljust(100, b'\0'); h = b''.join(bytes((*e, 0)) for e in q['helden'])
    beute = [nummer(i, GEGENSTAND, 'Gegenstand') for i in q.get('beute', [])]
    r = f"KAMPF{q['nummer']}".encode().ljust(20, b'\0') + struct.pack('<H', q['platz']) + g + h + struct.pack('<30H', *(beute + [0] * (30 - len(beute)))) + struct.pack('<3H', *q.get('geld', (0, 0, 0)))
    assert len(r) == 216
    return struct.pack('<H', q['nummer']) + r

alle = {}
for p in sorted(Q.glob('dungeon*.toml')):
    aktuell = p.name; d = tomllib.loads(p.read_text(encoding='utf-8')); n = f"F{d['datei']:03d}"
    for endung, b in zip(('DNG', 'DDT', 'DTX'), dungeon(d)): (ORDNER / f'{n}.{endung}').write_bytes(b); print(f'{n}.{endung}', len(b))
    for q in d.get('kampf', []):
        if q['nummer'] in alle: stirb(f"Kampf {q['nummer']} gibt es schon")
        alle[q['nummer']] = kampf(q)
if alle: (ORDNER / 'KAEMPFE.LST').write_bytes(b''.join(alle.values())); print('KAEMPFE.LST', len(alle), 'Kaempfe')
if (Q / 'bilder.py').exists(): subprocess.run([sys.executable, str(Q / 'bilder.py'), str(ORDNER)], check=True)
