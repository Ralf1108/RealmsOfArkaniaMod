"""Bringt ein Bild in das Format, das ein Abenteuer in ressourcen.json eintragen kann.

  python abenteuer/bild.py ort      <Eingabe> <Ausgabe.png>   Ortsbild: 208 x 135 Bildpunkte, höchstens 31 Farben und Schwarz
  python abenteuer/bild.py portraet <Eingabe> <Ausgabe.png>   Porträt: 32 x 32 Bildpunkte in den 32 festen Farben des Spiels
  python abenteuer/bild.py karte    <Eingabe> <Ausgabe.png>   Landkarte: 320 x 200 Bildpunkte, höchstens 31 Farben
  python abenteuer/bild.py gegenstand <Eingabe> <Ausgabe.png> Gegenstand: 16 x 16, durchsichtig bleibt durchsichtig. Zeigt die Farben
                                                              genau so, wie das Spiel sie umsetzt: alle Gegenstandsbilder teilen sich 31 feste Farben

Die Eingabe darf jedes Bild sein, das Pillow lesen kann, in jeder Größe. Es wird mittig auf das Seitenverhältnis
zugeschnitten und verkleinert. Braucht: pip install pillow
"""
import sys
from PIL import Image

ORT = (208, 135)
KOPF = (32, 32)
KARTE = (320, 200)
DING = (16, 16)
# Farben der Gegenstandsbilder, 0 bis 63 je Anteil (g_palette_unknown4, Quelle/seg120.c). Farbe 0 ist durchsichtig.
# Die Wahl der naechsten Farbe ist dieselbe wie im Spiel (ressourcen_gegenstandsbild, Nativ/abenteuer/ressourcen.c)
DINGFARBEN = [
    (0x00, 0x00, 0x00), (0x38, 0x30, 0x28), (0x30, 0x24, 0x1c), (0x24, 0x18, 0x10), (0x20, 0x14, 0x0c), (0x18, 0x0c, 0x08), (0x14, 0x08, 0x04), (0x0c, 0x04, 0x00),
    (0x3c, 0x38, 0x00), (0x38, 0x28, 0x00), (0x30, 0x1c, 0x00), (0x2c, 0x14, 0x00), (0x3c, 0x24, 0x00), (0x3c, 0x0c, 0x00), (0x3c, 0x00, 0x08), (0x3c, 0x00, 0x20),
    (0x00, 0x10, 0x00), (0x00, 0x14, 0x00), (0x00, 0x1c, 0x00), (0x04, 0x20, 0x00), (0x04, 0x28, 0x00), (0x1c, 0x38, 0x3c), (0x14, 0x2c, 0x34), (0x0c, 0x1c, 0x30),
    (0x04, 0x0c, 0x28), (0x00, 0x00, 0x24), (0x10, 0x10, 0x10), (0x14, 0x14, 0x14), (0x1c, 0x1c, 0x1c), (0x24, 0x24, 0x24), (0x30, 0x30, 0x30), (0x3c, 0x3c, 0x3c)]
# Farben der Porträts, 0 bis 63 je Anteil (g_palette_general, Quelle/seg120.c)
ALLGEMEIN = [
    (0x00, 0x00, 0x00), (0x00, 0x00, 0x3f), (0x00, 0x00, 0x24), (0x3c, 0x30, 0x28), (0x3c, 0x2c, 0x24), (0x3c, 0x28, 0x1c), (0x38, 0x24, 0x18), (0x34, 0x20, 0x14),
    (0x30, 0x1c, 0x14), (0x28, 0x18, 0x10), (0x24, 0x14, 0x0c), (0x1c, 0x10, 0x0c), (0x18, 0x0c, 0x08), (0x14, 0x0c, 0x08), (0x38, 0x38, 0x38), (0x30, 0x30, 0x30),
    (0x2c, 0x2c, 0x2c), (0x28, 0x28, 0x28), (0x20, 0x20, 0x20), (0x1c, 0x1c, 0x1c), (0x14, 0x14, 0x14), (0x10, 0x10, 0x10), (0x00, 0x3f, 0x00), (0x00, 0x24, 0x00),
    (0x3c, 0x38, 0x00), (0x34, 0x2c, 0x00), (0x28, 0x20, 0x00), (0x3c, 0x18, 0x10), (0x30, 0x10, 0x08), (0x24, 0x0c, 0x04), (0x10, 0x08, 0x04), (0x3c, 0x3c, 0x3c)]


def zuschneiden(bild, groesse):
    b, h = bild.size
    soll = groesse[0] / groesse[1]
    if b / h > soll:
        neu = round(h * soll); bild = bild.crop(((b - neu) // 2, 0, (b - neu) // 2 + neu, h))
    else:
        neu = round(b / soll); bild = bild.crop((0, (h - neu) // 2, b, (h - neu) // 2 + neu))
    return bild.resize(groesse, Image.LANCZOS)


def farben(bild, groesse, n):
    bild = zuschneiden(bild.convert('RGB'), groesse)
    # Spielfarben haben 6 Bit je Anteil: so gerundet sieht das Bild aus wie im Spiel
    return bild.quantize(n, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.FLOYDSTEINBERG).convert('RGB').point(lambda v: (v >> 2) * 4 + (v >> 6))


def ort(bild):
    # Farbe 0 bleibt Schwarz, mit ihr malt das Spiel die Oberfläche um das Bild
    return farben(bild, ORT, 31)


def karte(bild):
    # die 32. Farbe ist die rote Reisespur des Spiels
    return farben(bild, KARTE, 31)


def portraet(bild):
    bild = zuschneiden(bild.convert('RGB'), KOPF)
    pal = Image.new('P', (1, 1))
    pal.putpalette([v * 4 + v // 16 for c in ALLGEMEIN for v in c] * 8)
    return bild.quantize(palette=pal, dither=Image.Dither.NONE).convert('RGB')


def gegenstand(bild):
    bild = bild.convert('RGBA')
    if bild.size != DING:
        bild = bild.resize(DING, Image.LANCZOS)
    aus = Image.new('RGBA', DING, (0, 0, 0, 0))
    for y in range(DING[1]):
        for x in range(DING[0]):
            r, g, b, a = bild.getpixel((x, y))
            if a < 128:
                continue
            j = min(range(1, 32), key=lambda j: 3 * (r - DINGFARBEN[j][0] * 4) ** 2 + 4 * (g - DINGFARBEN[j][1] * 4) ** 2 + 2 * (b - DINGFARBEN[j][2] * 4) ** 2)
            aus.putpixel((x, y), tuple(v * 4 for v in DINGFARBEN[j]) + (255,))
    return aus


if __name__ == '__main__':
    arten = {'ort': ort, 'portraet': portraet, 'karte': karte, 'gegenstand': gegenstand}
    if len(sys.argv) != 4 or sys.argv[1] not in arten:
        sys.exit(__doc__)
    aus = arten[sys.argv[1]](Image.open(sys.argv[2]))
    farben = len(aus.getcolors(1 << 16))
    aus.save(sys.argv[3])
    print(f'{sys.argv[3]}: {aus.size[0]} x {aus.size[1]}, {farben} Farben')
