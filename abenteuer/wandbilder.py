"""Wandbilder eines Dungeons als PNG: auspacken, Farben zählen und verringern.

  python abenteuer/wandbilder.py auspacken holz|marmor|stein <Ordner>   Satz aus der eigenen Kopie des Spiels als wand_00.png ...
  python abenteuer/wandbilder.py nvf <Datei.NVF> <Ordner>               ebenso aus einer NVF-Datei (Art 5), zum Beispiel einer alten eigenen
  python abenteuer/wandbilder.py farben <Ordner>                        alle wand_*.png auf gemeinsame 63 Farben bringen (überschreibt sie)

Im Skript steht beim Dungeon dann bilder marmor "ordner": das Spiel liest wand_00.png bis wand_57.png (stein: bis wand_60.png)
aus dem Unterordner und baut daraus beim Laden selbst seine Datei. Größe und Zahl der Bilder wie im genannten Satz,
alle Bilder zusammen höchstens 63 Farben, durchsichtig ist jeder Punkt mit Alpha unter 128. Beschreibung:
docs/dsa-script/bilder-technik.md, Abschnitt Wandbilder der Dungeons.
Was aus dem Spiel ausgepackt wird, sind Originaldaten: nicht veröffentlichen. Braucht: pip install pillow
"""
import os, pathlib, struct, sys
from PIL import Image

SATZ = {'holz': 181, 'marmor': 183, 'stein': 182}   # Dateinummern in SCHICK.DAT: SHIPSL, MARBLESL, STONESL


def spieldaten():
    for o in [os.environ.get('DSA_GAME_DIR'), 'C:/Program Files/GOG Galaxy/Games/Realms of Arkania']:
        if o and (pathlib.Path(o) / 'SCHICK.DAT').exists(): return (pathlib.Path(o) / 'SCHICK.DAT').read_bytes()
    sys.exit('SCHICK.DAT nicht gefunden: DSA_GAME_DIR auf den Spielordner setzen')


def bilder(nvf):
    """NVF Art 5 -> Liste von (Breite, Höhe, Bildpunkte), Palette [(r, g, b)] mit 0 bis 63"""
    if nvf[0] & 0x7f != 5: sys.exit(f'keine Wandbilder: NVF der Art {nvf[0] & 0x7f}, erwartet 5')
    n = struct.unpack_from('<H', nvf, 1)[0]; k = [struct.unpack_from('<HHI', nvf, 3 + 8 * i) for i in range(n)]; o = 3 + 8 * n; B = []
    for b, h, l in k:
        roh, p, i = nvf[o:o + l], [], 0
        while i < len(roh) and len(p) < b * h:   # 0x7f, Anzahl, Farbe; ungepackt geht genauso, dort kommt 0x7f nicht vor
            if roh[i] == 0x7f: p += [roh[i + 2]] * roh[i + 1]; i += 3
            else: p.append(roh[i]); i += 1
        B.append((b, h, (p + [128] * (b * h))[:b * h])); o += l
    f = struct.unpack_from('<H', nvf, o)[0]; pal = [tuple(nvf[o + 2 + 3 * i:o + 5 + 3 * i]) for i in range(f)]
    return B, pal


def schreiben(B, pal, ziel):
    ziel.mkdir(parents=True, exist_ok=True)
    for i, (b, h, p) in enumerate(B):
        im = Image.new('RGBA', (b, h))
        im.putdata([(0, 0, 0, 0) if v == 128 else tuple(c * 255 // 63 for c in pal[(v - 128) % len(pal)]) + (255,) for v in p])
        im.save(ziel / f'wand_{i:02d}.png')
    print(f'{len(B)} Bilder nach {ziel}')


def farben(ordner):
    D = sorted(ordner.glob('wand_*.png')); I = [Image.open(d).convert('RGBA') for d in D]
    alle = {px[:3] for im in I for px in im.get_flattened_data() if px[3] >= 128}
    print(f'{len(alle)} Farben in {len(D)} Bildern');
    if len({tuple(c >> 2 for c in x) for x in alle}) <= 63: return
    blatt = Image.new('RGB', (sum(im.width for im in I), max(im.height for im in I))); x = 0
    for im in I: blatt.paste(im.convert('RGB'), (x, 0)); x += im.width
    q = blatt.quantize(63); x = 0
    for d, im in zip(D, I):
        t = q.crop((x, 0, x + im.width, im.height)).convert('RGB').convert('RGBA'); x += im.width
        t.putalpha(im.getchannel('A').point(lambda a: 255 if a >= 128 else 0)); t.save(d)
    print('auf 63 Farben gebracht')


if __name__ == '__main__':
    a = sys.argv[1:]
    if len(a) == 3 and a[0] == 'auspacken' and a[1] in SATZ:
        d = spieldaten(); s, e = struct.unpack_from('<II', d, SATZ[a[1]] * 4); schreiben(*bilder(d[s:e]), pathlib.Path(a[2]))
    elif len(a) == 3 and a[0] == 'nvf': schreiben(*bilder(pathlib.Path(a[1]).read_bytes()), pathlib.Path(a[2]))
    elif len(a) == 2 and a[0] == 'farben': farben(pathlib.Path(a[1]))
    else: sys.exit(__doc__)
