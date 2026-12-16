"""Bringt ein Bild in das Format, das ein Abenteuer in ressourcen.json eintragen kann.

  python abenteuer/bild.py ort      <Eingabe> <Ausgabe.png>   Ortsbild: 208 x 135 Bildpunkte, höchstens 31 Farben und Schwarz
  python abenteuer/bild.py portraet <Eingabe> <Ausgabe.png>   Porträt: 32 x 32 Bildpunkte in den 32 festen Farben des Spiels
  python abenteuer/bild.py karte    <Eingabe> <Ausgabe.png>   Landkarte: 320 x 200 Bildpunkte, höchstens 31 Farben

Die Eingabe darf jedes Bild sein, das Pillow lesen kann, in jeder Größe. Es wird mittig auf das Seitenverhältnis
zugeschnitten und verkleinert. Braucht: pip install pillow
"""
import sys
from PIL import Image

ORT = (208, 135)
KOPF = (32, 32)
KARTE = (320, 200)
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


if __name__ == '__main__':
    arten = {'ort': ort, 'portraet': portraet, 'karte': karte}
    if len(sys.argv) != 4 or sys.argv[1] not in arten:
        sys.exit(__doc__)
    aus = arten[sys.argv[1]](Image.open(sys.argv[2]))
    farben = len(aus.getcolors(1 << 16))
    aus.save(sys.argv[3])
    print(f'{sys.argv[3]}: {aus.size[0]} x {aus.size[1]}, {farben} Farben')
