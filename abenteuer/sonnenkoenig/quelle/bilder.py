#!/usr/bin/env python3
"""Malt die Wandbilder des Wuestengrabs als wand_00.png bis wand_57.png.   Aufruf: bilder.py ZIELORDNER  (im Abenteuer: bilder/wand)

Alles hier ist selbst gezeichnet (Formeln, keine Bilder aus dem Spiel). Nur Anzahl, Groesse und Umriss der 58 Bilder
folgen dem Marmor-Satz, damit die Anzeigeroutinen unveraendert bleiben."""
import sys, struct
from pathlib import Path
import numpy as np
D = Path(sys.argv[1])
MASSE = [(208,79),(208,56),(208,56),(19,117),(19,117),(170,117),(102,70),(56,37),(19,133),(34,119),(23,71),(10,38),(23,45),(17,37),(19,133),(34,119),(23,71),(9,36),(23,45),(17,37),
         (19,117),(19,117),(170,117),(102,69),(56,37),(19,133),(34,119),(23,71),(9,38),(23,41),(17,32),(117,91),(71,55),(38,30),(117,91),(69,55),(38,32),(98,21),(57,12),(24,11),(62,12),
         (83,11),(49,5),(27,11),(27,5),(119,106),(70,63),(38,33),(119,105),(70,63),(39,34),(49,103),(28,60),(14,30),(52,129),(62,56),(31,28),(15,14)]
# ---------------------------------------------------------------- Palette: 64 Farben, 6 Bit je Kanal
def verlauf(a, b, n, g=1.0): return [tuple(round(a[k] + (b[k] - a[k]) * (i / (n - 1)) ** g) for k in range(3)) for i in range(n)]
SAND, HOLZ, GOLD, TUERKIS, ROT, BEIN = 2, 42, 48, 53, 57, 61
PAL = [(0,0,0),(1,1,0)] + verlauf((7,4,1),(40,26,8),18) + verlauf((42,28,9),(63,57,36),22) + verlauf((8,4,2),(34,19,8),6) + verlauf((26,16,0),(63,56,16),5) \
    + verlauf((3,18,20),(20,48,46),4) + verlauf((20,4,2),(50,16,8),4) + verlauf((34,31,26),(62,60,54),3)
assert len(PAL) == 64
R = np.random.default_rng(1985)
BAYER = np.array([[0,8,2,10],[12,4,14,6],[3,11,1,9],[15,7,13,5]]) / 16 - .47
def rauschen(h, w, f):
    g = R.random((h // f + 3, w // f + 3)); y, x = np.arange(h) / f, np.arange(w) / f; yi, xi = y.astype(int), x.astype(int); a, b = (y - yi)[:, None], (x - xi)[None]
    G = lambda i, j: g[np.ix_(yi + i, xi + j)]
    return (G(0,0)*(1-a)+G(1,0)*a)*(1-b) + (G(0,1)*(1-a)+G(1,1)*a)*b
class B:
    """Bild: Helligkeit l (0..1) im Sandverlauf, oder Farbgruppe f (>=0) mit Helligkeit; m = sichtbar"""
    def __init__(s, w, h, l=0., m=True): s.w, s.h = w, h; s.l = np.full((h, w), float(l)); s.f = np.full((h, w), SAND); s.m = np.full((h, w), m)
    def px(s):
        n = np.array([{SAND:40,HOLZ:6,GOLD:5,TUERKIS:4,ROT:4,BEIN:3}.get(k, 1) for k in range(64)]); H, W = s.h, s.w
        z = np.tile(BAYER, (H // 4 + 1, W // 4 + 1))[:H, :W]; k = n[s.f]; v = np.clip(np.round(np.clip(s.l, 0, 1) * (k - 1) + z * .9), 0, k - 1).astype(int)
        return np.where(s.m, np.where(s.l <= .002, 1, s.f + v) + 128, 128).astype(np.uint8)
# ---------------------------------------------------------------- Wandtextur
WW, WH = 340, 234
def zeichen():
    """Fries mit eigenen Bildzeichen: Sonne, Welle, Auge, Treppe, Schlange, Pfeil"""
    M = ["...#.#.#... .#..###..#. ..#.....#.. ##..###..## ...#####... ##..###..## ..#.....#.. .#..###..#. ...#.#.#...", "........... .##.....##. #..#...#..# ....#.#.... .....#..... .##.....##. #..#...#..# ....#.#.... .....#.....",
         "........... ...#####... .##.....##. #...###...# #..#####..# #...###...# .##.....##. ...#####... ...#...#...", "##......... ##......... ####....... ####....... ######..... ######..... ########... ########... ###########",
         ".####...... #....#..... #..#.#..... ......#.... .....#..... ....#...... ...#......# ...#.....#. ....#####..", ".....#..... ....###.... ...#.#.#... ..#..#..#.. .....#..... .....#..... .....#..... ...#####... ..........."]
    return [np.array([[c == '#' for c in z] for z in m.split()]) for m in M]
def mauer():
    t = B(WW, WH); l = np.zeros((WH, WW)); hoehe = [0, 38, 76, 124, 162, 200, 234]
    for r in range(6):
        y0, y1 = hoehe[r], hoehe[r+1]; breit = 68 if r != 2 else 340; off = 34 * (r % 2)
        for x0 in range(-off, WW, breit):
            a, b = max(x0, 0), min(x0 + breit, WW); hell = .62 + R.uniform(-.07, .07); l[y0:y1, a:b] = hell
            l[y0:y0+3, a:b] += .16; l[y1-4:y1, a:b] -= .18
            if x0 >= 0: l[y0:y1, a:a+3] += .10
            if x0 + breit <= WW: l[y0:y1, b-3:b] -= .16
            if r != 2:                                       # Ausbrueche und Risse
                for _ in range(2):
                    if R.random() < .5: continue
                    x, y = R.integers(a + 4, b - 3) if b - a > 10 else a, y0 + 4
                    while y < y1 - 5: l[y, min(x, b-1)] -= .24; l[y, min(x + 1, WW-1)] += .07; y += 1; x = int(np.clip(x + R.integers(-1, 2), a + 1, b - 2))
    l += (rauschen(WH, WW, 3) - .5) * .13 + (rauschen(WH, WW, 24) - .5) * .20 + (R.random((WH, WW)) - .5) * .05
    l[81:83] -= .2; l[117:119] -= .2; Z = zeichen(); F = [GOLD, TUERKIS, ROT, TUERKIS, ROT, GOLD]
    for i in range(9):
        z = np.kron(Z[i % 6], np.ones((3, 2), bool)); x, y = 8 + i * 37, 87
        s = (slice(y, y + z.shape[0]), slice(x, x + z.shape[1])); t.f[s][z] = F[i % 6]; l[s][z] = .55 + .3 * R.random(z.sum()); l[y+1:y+1+z.shape[0], x+1:x+1+z.shape[1]][z & (t.f[y+1:y+1+z.shape[0], x+1:x+1+z.shape[1]] == SAND)] -= .25
    l *= np.linspace(1.04, .90, WH)[:, None]; t.l = l; return t
MAUER = mauer()
def probe(t, u, v, hell=1.):
    """Textur t an u,v (0..1) lesen"""
    x, y = np.clip((u * t.w).astype(int), 0, t.w - 1), np.clip((v * t.h).astype(int), 0, t.h - 1); return t.l[y, x] * hell, t.f[y, x]
def gitter(w, h): return np.meshgrid((np.arange(w) + .5) / w, (np.arange(h) + .5) / h)
def front(n, hell, u0=0., u1=1.):
    b = B(*MASSE[n]); u, v = gitter(b.w, b.h); b.l, b.f = probe(MAUER, u0 + (u1 - u0) * u, v, hell); return b
def seite(n, hell, ob, un, u0=0., u1=1., tuer=False):
    """Seitenwand in Perspektive. ob/un: Oberkante und Unterkante links und rechts (Pixel)"""
    b = B(*MASSE[n]); x = (np.arange(b.w) + .5) / b.w; o = ob[0] + (ob[1] - ob[0]) * x; k = un[0] + (un[1] - un[0]) * x; z = 1 / np.maximum(k - o, 1)
    u = u0 + (u1 - u0) * (z - z[0]) / (z[-1] - z[0]) if abs(z[-1] - z[0]) > 1e-9 else u0 + (u1 - u0) * x
    y = np.arange(b.h)[:, None] + .5; v = (y - o) / (k - o); b.m = (v >= 0) & (v < 1); U = np.broadcast_to(u, v.shape)
    b.l, b.f = probe(MAUER, U, np.clip(v, 0, .999), hell); b.l *= (1 - .28 * x)
    if tuer:
        i = (U > .2) & (U < .8) & (v > .2); b.l[i] = .10 * hell; b.f[i] = SAND; r = (U > .14) & (U < .86) & (v > .13) & ~i; b.f[r] = SAND; b.l[r] = .74 * hell * (1 - .25 * np.broadcast_to(x, v.shape)[r])
    return b
def rahmen(n, hell):
    b = front(n, hell); u, v = gitter(b.w, b.h); off = (u > .185) & (u < .835) & (v > .13) & (v < .905); b.m = ~off
    s = (u > .115) & (u < .905) & (v > .10) & ~off; b.f[s] = SAND; b.l[s] = hell * (.78 - .16 * (np.floor(v[s] * 7) % 2)); k = s & (u < .13); b.l[k] += .12 * hell; k = s & (((u > .17) & (u < .185)) | ((u > .835) & (u < .85))); b.l[k] *= .6
    k = (v >= .905) & (u > .115) & (u < .905); b.f[k] = SAND; b.l[k] = hell * np.where(v[k] < .935, .98, .60)      # Schwelle
    so = np.hypot((u - .51) * b.w, (v - .062) * b.h) < b.h * .045; b.f[so] = GOLD; b.l[so] = hell; return b
def tuer(n, hell, kaputt=False):
    b = B(*MASSE[n]); u, v = gitter(b.w, b.h); br = np.floor(u * 7); b.f[:] = HOLZ; b.l = hell * (.62 + .22 * np.sin(br * 2.4) + (rauschen(b.h, b.w, 2) - .5) * .35); b.l[(u * 7) % 1 < .09] *= .3
    for y in (.2, .78):
        s = np.abs(v - y) < .055; b.f[s] = GOLD; b.l[s] = hell * .45; b.l[s & (np.abs(v - y) > .04)] *= .5; b.l[s & ((u * 14) % 1 < .25)] = hell * .9
    s = np.hypot((u - .5) * b.w, (v - .5) * b.h) / b.h; b.f[s < .16] = GOLD; b.l[s < .16] = hell * (.95 - 2.2 * s[s < .16]); b.l[s < .05] = .05
    if kaputt:
        z = np.interp(np.arange(b.w), np.linspace(0, b.w, 15), R.uniform(0, .12, 15)); b.m = (v < .10 + z[None]) | (u < .13 + .10 * np.abs(np.sin(v * 17))) | (u > .87 - .10 * np.abs(np.cos(v * 13)))
    return b
def flaeche(n, boden, dreh=0):
    w, h = MASSE[n]; b = B(w, h); y = np.arange(h)[:, None] + .5; x = np.arange(w)[None] + .5 - w / 2
    d = (y + 14) if boden else (h - y + 1.5); z = 70 / d * (1.0 if boden else 1.15); X = x * z / 70; hell = np.clip(1.12 / (z ** .62), 0, 1.0)
    if boden:
        dune = .10 * np.sin(z * 8.5 + X * 2.2 + 1.6 * np.sin(X * 1.7 + dreh)) + .05 * np.sin(z * 21 + X * 5 + dreh); fug = ((np.abs((X * .95 + .5) % 1 - .5) > .488) | (np.abs((z * .9 + .2) % 1 - .5) > .485)) & (np.sin(X * 3.1 + z * 2 + dreh) > .1)
        b.l = hell * (.74 + dune + (rauschen(h, w, 3) - .5) * .10 + (R.random((h, w)) - .5) * .09); b.l[np.broadcast_to(fug, b.l.shape)] *= .72
        for _ in range(9): yy, xx = int(R.integers(8, h - 2)), int(R.integers(4, w - 5)); b.l[yy, xx:xx+2] *= .5; b.l[yy-1, xx:xx+2] = np.minimum(b.l[yy-1, xx:xx+2] + .2, 1)
    else:
        fx, fz = (X * 1.3 + .5 * (np.floor(z * 1.1) % 2)) % 1, (z * 1.1) % 1; ton = np.sin(np.floor(X * 1.3 + .5 * (np.floor(z * 1.1) % 2)) * 12.9 + np.floor(z * 1.1) * 78.2) * .06
        b.l = hell * (.50 + ton + (rauschen(h, w, 3) - .5) * .12); b.l[(fx < .05) | (fz < .06)] *= .55
    return b
def treppe(n, hell, ab):
    b = B(*MASSE[n]); u, v = gitter(b.w, b.h); b.l, b.f = probe(MAUER, u, v * .5, hell * .9); N = 7
    off = (u > .12) & (u < .88) & (v > .14); b.l[off] = .03; b.f[off] = SAND
    for i in range(N):
        if ab: e = i / N * .34; y0 = .97 - i * .085; y1 = y0 - .085; s = (u > .12 + e) & (u < .88 - e) & (v < y0) & (v > y1); b.l[s] = hell * (.80 - i * .115) * (1 - .45 * (v[s] > y0 - .03))
        else: e = i / N * .26; y0 = 1 - i * .095; y1 = y0 - .095; s = (u > .12 + e) & (u < .88 - e) & (v < y0) & (v > y1); b.l[s] = hell * (.88 - i * .085) * np.where(v[s] < y1 + .035, 1.12, .72)
    w = off & ((u < .12 + (1 - v) * .34) | (u > .88 - (1 - v) * .34)) & (b.l <= .031); b.l[w] = hell * .34 * (.5 + v[w]); so = np.hypot((u - .5) * b.w, (v - .07) * b.h) < b.h * .055; b.f[so] = GOLD; b.l[so] = hell * .95; return b
def grube(n, hell, decke):
    b = B(*MASSE[n]); u, v = gitter(b.w, b.h); q = v if decke else 1 - v; s = .17 * q if not decke else .17 * (v); b.m = (u > s) & (u < 1 - s); b.l[:] = 0.; r = b.m & ((u < s + .05) | (u > 1 - s - .05) | (v < .14) | (v > .86)); b.l[r] = hell * .62; return b
def obelisk(n, hell):
    b = B(*MASSE[n], m=False); u, v = gitter(b.w, b.h); w = .13 + .13 * np.clip((v - .12) / .74, 0, 1); sch = (np.abs(u - .5) < w) & (v > .12) & (v < .88); sp = (v <= .12) & (np.abs(u - .5) < v / .12 * .13); so = (v >= .88) & (np.abs(u - .5) < np.where(v > .94, .46, .37)); b.m = sch | sp | so
    b.l = hell * (.82 - .42 * (u > .5) + (rauschen(b.h, b.w, 2) - .5) * .12); b.f[sp] = GOLD; b.l[sp] = hell * np.where(u[sp] > .5, .55, 1); b.l[so & (v < .90)] = hell; z = sch & (np.abs(u - .5) < w * .45) & ((v * 9) % 1 < .5) & (np.sin(np.floor(v * 9) * 5 + np.floor(u * 22) * 2.2) > 0); b.f[z] = TUERKIS; b.l[z] = hell * .6; return b
def pfosten(n, hell):
    b = B(*MASSE[n], m=False); u, v = gitter(b.w, b.h); b.m = ((u > .17) & (u < .83)) | (v < .1); b.l = hell * (.80 - .3 * np.abs(u - .4)); b.l[(v * 8) % 1 < .05] *= .6; i = (u > .36) & (u < .64) & (v > .1); b.l[i] = .04; return b
def truhe(n, hell):
    b = B(*MASSE[n]); u, v = gitter(b.w, b.h); b.f[:] = HOLZ; b.l = hell * (.70 + .15 * np.sin(np.floor(v * 9) * 2) + (rauschen(b.h, b.w, 2) - .5) * .25); b.l[(v * 9) % 1 < .12] *= .4; b.l[v < .34] *= 1.15
    g = (u < .07) | (u > .93) | (v < .07) | (v > .93) | (np.abs(v - .36) < .035) | (np.abs(u - .22) < .03) | (np.abs(u - .78) < .03); b.f[g] = GOLD; b.l[g] = hell * .62; s = np.hypot((u - .5) * b.w, (v - .42) * b.h) / b.h; b.f[s < .13] = GOLD; b.l[s < .13] = hell * .98; b.l[s < .045] = .02; b.m = ~((v < .12) & ((u < .05) | (u > .95))); return b
def alle():
    s = [None] * 58; s[0] = flaeche(0, False); s[1] = flaeche(1, True); s[2] = flaeche(2, True, 2.1)
    for n in (3, 4): s[n] = front(n, .98, .89, 1.)
    for n in (20, 21): s[n] = front(n, .98, .89, 1.)
    s[5], s[6], s[7] = front(5, 1.), front(6, .80), front(7, .58)
    # Kanten der Seitenwaende: (oben links, oben rechts), (unten links, unten rechts)
    S = {8: (.96, (0, 9), (133, 123), .78, 1.), 9: (.86, (0, 24), (119, 92), 0., 1.), 10: (.66, (0, 17), (71, 55), 0., 1.), 11: (.46, (0, 7), (38, 31), 0., 1.), 12: (.60, (0, 3), (45, 42), 0., 1.), 13: (.42, (0, 2), (37, 35), 0., 1.)}
    for n, (h, o, k, a, e) in S.items():
        for m, t in ((n, False), (n + 6, False), (n + 17, n > 8)):
            f = MASSE[m][1] / MASSE[n][1]; s[m] = seite(m, h, tuple(x * f for x in o), tuple(x * f for x in k), a, e, t)
    for i, h in enumerate((1., .80, .58)):
        s[22+i] = rahmen(22+i, h); s[31+i] = tuer(31+i, h); s[34+i] = tuer(34+i, h, True); s[45+i] = treppe(45+i, h, False); s[48+i] = treppe(48+i, h, True); s[51+i] = obelisk(51+i, h); s[55+i] = truhe(55+i, h)
    for i in range(4): s[37+i] = grube(37+i, 1 - .15 * i, False); s[41+i] = grube(41+i, 1 - .15 * i, True)
    s[54] = pfosten(54, 1.); return [b.px() for b in s]
def png(pfad, p):
    """Bildpunkte 128 = durchsichtig, 128 + k = Farbe k der Palette, als PNG mit Alpha (ohne fremde Pakete)"""
    import zlib
    h, w = p.shape; f = np.array([[c * 255 // 63 for c in x] + [255] for x in PAL], np.uint8); f[0] = 0; rgba = f[p.astype(int) - 128]
    roh = b''.join(b'\0' + rgba[y].tobytes() for y in range(h))
    st = lambda a, d: struct.pack('>I', len(d)) + a + d + struct.pack('>I', zlib.crc32(a + d) & 0xffffffff)
    pfad.write_bytes(b'\x89PNG\r\n\x1a\n' + st(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0)) + st(b'IDAT', zlib.compress(roh, 9)) + st(b'IEND', b''))
if __name__ == '__main__':
    D.mkdir(parents=True, exist_ok=True)
    for i, p in enumerate(alle()): png(D / f'wand_{i:02d}.png', p)
    print('58 Wandbilder nach', D)
