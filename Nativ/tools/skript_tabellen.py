"""Erzeugt aus Nativ/abenteuer/befehle.txt und den Kopfdateien des Spiels die Tabellen der Skriptsprache:
Nativ/abenteuer/skript_tabellen.c (Merker, feste Namen, Befehle) und docs/skript-befehle.md.

    python Nativ/tools/skript_tabellen.py"""
import re
from pathlib import Path
N = Path(__file__).resolve().parents[1]; SRC = N / 'src'

def lies_befehle():
    """-> Befehle [(name, cfunktion, muster, ergebnis, text, gruppe)], Merker [(name, ausdruck, n, m, text)], Namen {vorsatz: C-Vorsatz}, Truhen {name: cfunktion}"""
    B, M, V, T = [], [], {}, {}; teil = 'befehle'; gruppe = ''
    for nr, z in enumerate((N / 'abenteuer/befehle.txt').read_text(encoding='utf-8').splitlines(), 1):
        z = z.strip()
        if z.startswith('## '): gruppe = z[3:]; continue
        if not z or z.startswith('#'): continue
        if z[0] == '[': teil = z.strip('[]'); continue
        kopf, _, text = z.partition('|'); name, _, rest = kopf.partition('='); name = name.strip(); rest = rest.strip(); text = text.strip()
        if teil == 'befehle':
            m = re.fullmatch(r'(\*?\w+)\s*(\S*)\s*>\s*([-zht])', rest)
            if not m: raise SystemExit(f'befehle.txt:{nr}: {z}')
            B.append((name, m[1], m[2], m[3], text, gruppe))
        elif teil == 'merker':
            m = re.fullmatch(r'(\S+?)(?:\s+(\d+))?(?:\s+(\d+))?', rest); M.append((name, m[1], int(m[2] or 1), int(m[3] or 1), text))
        elif teil == 'namen': V[name] = rest
        else: T[name] = rest
    return B, M, V, T

def spielmerker():
    """Alle gespeicherten Merker mit Zahlen: name -> (typ, anzahl)"""
    D = {}; d = (SRC / 'datseg.h').read_text(encoding='latin-1')
    for m in re.finditer(r'^extern\s+(?:volatile\s+)?((?:unsigned |signed )?\w+)\s+(gs_\w+)((?:\[[^\]]+\])*)\s*;', d, re.M): D[m[2]] = (m[1], m[3])
    G = {'int8_t': (1, 1), 'signed char': (1, 1), 'uint8_t': (1, 0), 'unsigned char': (1, 0), 'char': (1, 1), 'int16_t': (2, 1), 'uint16_t': (2, 0), 'int32_t': (4, 1), 'uint32_t': (4, 0)}
    return {v: G[D[v][0]] + (D[v][1],) for v in re.findall(r'^STATUS_VAR\([^,]+,[^,]+, (\w+)\)', (SRC / 'datseg_status.h').read_text(encoding='latin-1'), re.M) if v in D and D[v][0] in G}

def feste_namen(V):
    t = re.sub(r'/\*.*?\*/|//[^\n]*', '', (SRC / 'common.h').read_text(encoding='latin-1') + (N / 'abenteuer/abenteuer.h').read_text(encoding='utf-8'), flags=re.S); A = {}
    for e in re.findall(r'\benum\s*\w*\s*\{(.*?)\}', t, re.S):
        for n in re.findall(r'(?:^|,)\s*([A-Za-z]\w*)', e):
            p = max((v for v in V.items() if n.startswith(v[1])), key=lambda v: len(v[1]), default=None)
            if p: A[n] = f'{p[0]}.{re.sub("_+", "_", n[len(p[1]):].lower()).strip("_")}'
    return A

def main():
    B, M, V, T = lies_befehle(); GS = spielmerker(); A = feste_namen(V)
    A |= {'NORTH': 'nord', 'EAST': 'ost', 'SOUTH': 'süd', 'WEST': 'west', 'DUNGEON_HOLZ': 'wand.holz', 'DUNGEON_MARMOR': 'wand.marmor', 'DUNGEON_STEIN': 'wand.stein',
          'KAMPF_ZWEIKAMPF': 'merkmal.zweikampf', 'KAMPF_LAGER_WILDNIS': 'merkmal.lager_wildnis', 'KAMPF_LAGER_DUNGEON': 'merkmal.lager_dungeon', 'STADT_WACHE': 'merkmal.wache', 'STADT_BREIT': 'merkmal.breit'}
    KOPF = [f'#include "{h}"' for h in ('v302de.h', 'common.h', 'abenteuer.h', 'skript.h')]
    ABENTEUER = {f'seg{i:03d}.h' for i in (*range(68, 74), *range(77, 92), *range(109, 119))}
    braucht = {b[1] for b in B if b[1][0] != '*'} | set(T.values())
    for h in sorted(SRC.glob('seg*.h')):
        if h.name not in ABENTEUER and braucht & set(re.findall(r'\b(\w+)\s*\(', h.read_text(encoding='latin-1'))): KOPF.append(f'#include "{h.name}"')
    Z = ['/* Automatisch erzeugt von Nativ/tools/skript_tabellen.py aus befehle.txt, datseg_status.h und common.h. Nicht von Hand aendern. */', *KOPF, '',
         '#define H(i) ((i) < 0 ? NULL : get_hero(i))', '#define HP(p) ((p) ? (int32_t)((struct struct_hero *)(p) - g_heroes) : -1)', '#define T(w) ((w) ? skript_text(w) : NULL)', '']
    # Merker mit Ausdruck
    L = []
    for k, (name, c, n, m, _) in enumerate(M):
        zeiger = c[0] == '*'; c = c.lstrip('*')
        if zeiger: Z.append(f'static int32_t l{k}(int i, int j) {{ return HP({c}); }} static void s{k}(int i, int j, int32_t w) {{ *(struct struct_hero **)&{c} = H(w); }}')
        else: Z.append(f'static int32_t l{k}(int i, int j) {{ return {c}; }} static void s{k}(int i, int j, int32_t w) {{ {c} = w; }}')
        L.append(f'\t{{ "{name}", NULL, {n * m}, 0, 0, {m}, l{k}, s{k} }},')
    for v, (g, s, dim) in GS.items(): L.append(f'\t{{ "{v}", (void *){v if dim else "&" + v}, sizeof({v}) / {g}, {g}, {s}, 1 }},')
    Z += ['', 'const struct skript_merker skript_merker_liste[] = {', *L, '\t{ NULL }', '};', '', 'const struct skript_name skript_namen[] = {']
    Z += [f'\t{{ "{n}", {c} }},' for c, n in sorted(A.items(), key=lambda z: z[1].encode())]
    Z += ['};', 'const int skript_namen_anzahl = sizeof(skript_namen) / sizeof(skript_namen[0]);', '', 'const struct skript_truhenteil skript_truhenteile[] = {', *[f'\t{{ "{n}", (void (*)(void)){c} }},' for n, c in T.items()], '\t{ NULL }', '};', '']
    P = []
    for k, (name, c, muster, erg, _, _) in enumerate(B):
        if c[0] == '*': f = 'bf_' + c[1:]; Z.append(f'int32_t {f}(int n, const int32_t *w);')
        else:
            f = f'b{k}'; arg = [{'z': 'w[%d]', 'h': 'get_hero(w[%d])', 'H': 'H(w[%d])', 't': 'skript_text(w[%d])', 'T': 'T(w[%d])', 'm': 'skript_merker_zeiger(w[%d])'}[x] % i for i, x in enumerate(muster)]
            ruf = f'{c}({", ".join(arg)})'; Z.append(f'static int32_t {f}(int n, const int32_t *w) {{ ' + {'-': f'{ruf}; return 0;', 'z': f'return {ruf};', 'h': f'return HP({ruf});', 't': f'return skript_text_neu((char *){ruf});'}[erg] + ' }')
        P.append(f'\t{{ "{name}", "{muster}", {f} }},')
    Z += ['', 'const struct skript_befehl skript_befehle[] = {', *P, '\t{ NULL }', '};', '']
    (N / 'abenteuer/skript_tabellen.c').write_text('\n'.join(Z), encoding='utf-8', newline='\n')
    # Beschreibung
    D = ['# Befehle und Merker der Skriptsprache', '', 'Erzeugt von `Nativ/tools/skript_tabellen.py` aus `Nativ/abenteuer/befehle.txt`, nicht von Hand ändern. Einführung: [skriptsprache.md](skriptsprache.md).', '']
    g = None
    for name, _, muster, erg, text, gruppe in B:
        if gruppe != g: D += ['', f'## {gruppe}', '', '| Befehl | Ergebnis | Wirkung |', '|---|---|---|']; g = gruppe
        m = re.match(r'(.*?)\s*\(([^()]*)\)$', text); D.append(f'| `{name}({m[2] if m else ""})` | {dict(zip("-zht", ("", "Zahl", "Held", "Text")))[erg]} | {m[1] if m else text} |')
    D += ['', '## Merker', '', 'Lesen und setzen wie eine Variable. Dazu kommen alle gespeicherten Merker des Spiels unter ihrem Namen `gs_...` (`Nativ/src/datseg_status.h`).', '', '| Merker | Bedeutung |', '|---|---|']
    D += [f'| `{n}{"[i, j]" if m > 1 else "[i]" if k > 1 else ""}` | {t or "(" + c.lstrip("*") + ")"} |' for n, c, k, m, t in M]
    D += ['', '## Feste Namen', '', '| Vorsatz | Herkunft in `common.h` |', '|---|---|', *[f'| `{v}.` | `{c}...` |' for v, c in V.items()], '', 'Dazu `nord`, `ost`, `süd`, `west`.', '', '## Fertige Truhenteile', '', ', '.join(f'`{t}`' for t in T), '']
    (N.parent / 'docs/skript-befehle.md').write_text('\n'.join(D), encoding='utf-8', newline='\n')
    print(f'{len(B)} Befehle, {len(M)} + {len(GS)} Merker, {len(A)} Namen')
if __name__ == '__main__': main()
