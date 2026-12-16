"""Icons der Erweiterung aus den Spieldaten: die Kugel aus dem Logo „Das Schwarze Auge“ (DSALOGO.DAT in DSAGEN.DAT) und der
rote Schriftzug „Die Schicksalsklinge“ vom Titelbild des Intros (TLOGO.ULI in INTRODAT.VOL).

    python editor/vscode/icon.py <Spielordner> <Zielordner>    schreibt icon.png (256 x 256) und datei.png (64 x 64, für .abt-Dateien)

Die Bilder sind geschützt und kommen nicht ins Repo. packen.py ruft dieses Skript beim Packen auf, sie stehen nur in der .vsix.
Formate wie in DSA1/tools/nlt.py und 06_extras.py: Archiv DSAGEN.DAT, NVF Modus 2 mit PowerPacker, ULI mit Lauflängen.
Die Farben des Logos stehen nicht in der Datei, sondern im Generator: g_pal_dsalogo in Nativ/src/ngen_embed.c."""
import re, struct, sys
from pathlib import Path
from PIL import Image, ImageDraw

REPO = Path(__file__).resolve().parents[2]
u16 = lambda b, o=0: struct.unpack_from('<H', b, o)[0]
u32 = lambda b, o=0: struct.unpack_from('<I', b, o)[0]

def pp20(d):
    """PowerPacker-Variante von Attic: vorn die gepackte Länge statt 'PP20', gelesen wird von hinten"""
    n = u32(d) if u32(d) <= len(d) else len(d)
    d = d[:len(d) if n + 8 == len(d) else n]
    groesse = d[4:8]; pos = len(d) - 4; vorrat = zahl = 0
    def bits(k):
        nonlocal pos, vorrat, zahl
        r = 0
        for _ in range(k):
            if not zahl: pos -= 1; vorrat = d[pos]; zahl = 8
            r = (r << 1) | (vorrat & 1); vorrat >>= 1; zahl -= 1
        return r
    aus = bytearray(int.from_bytes(d[-4:-1], 'big')); w = len(aus)
    bits(d[-1])
    while w > 0:
        if not bits(1):
            k = 1
            while True:
                a = bits(2); k += a
                if a != 3: break
            for _ in range(k):
                w -= 1
                if w < 0: return bytes(aus)
                aus[w] = bits(8)
            if w <= 0: break
        i = bits(2); k = i + 2
        if i == 3:
            weit = bits(groesse[i]) if bits(1) else bits(7)
            while True:
                a = bits(3); k += a
                if a != 7: break
        else: weit = bits(groesse[i])
        for _ in range(k):
            w -= 1
            if w < 0: return bytes(aus)
            aus[w] = aus[w + weit + 1]
    return bytes(aus)

def dsagen(spiel, name):
    d = (spiel / 'DSAGEN.DAT').read_bytes(); L = []
    for i in range(0x33):
        n = d[16*i:16*i+12].split(b'\0')[0].decode('cp437'); o = u32(d, 16*i+12)
        if o: L.append((n, o))
    for k, (n, o) in enumerate(L):
        if n == name: return d[o:L[k+1][1] if k + 1 < len(L) else len(d)]
    raise SystemExit(f'{name} fehlt in DSAGEN.DAT')

def kugel(spiel):
    d = dsagen(spiel, 'DSALOGO.DAT')
    if d[0] != 2: raise SystemExit(f'DSALOGO.DAT: NVF-Modus {d[0]}, erwartet 2')
    w, h = u16(d, 3), u16(d, 5); px = pp20(d[11:11 + u32(d, 7)])[:w*h]
    t = (REPO / 'Nativ/src/ngen_embed.c').read_text(encoding='latin-1')
    m = re.search(r'g_pal_dsalogo\[32\]\s*=\s*\{(.*?)\n\};', t, re.S)
    farben = [int(x, 16) * 255 // 63 for x in re.findall(r'0x([0-9a-fA-F]+)', m[1])]
    im = Image.frombytes('P', (w, h), bytes(px)); im.putpalette(farben + [0] * (768 - len(farben)))
    return im.convert('RGB')

def titel(spiel):
    di = (spiel / 'INTRODAT.DIR').read_bytes(); vo = (spiel / 'INTRODAT.VOL').read_bytes()
    for i in range(0, len(di) - 31, 32):
        e = di[i:i+32]
        if e[1:1+e[0]] != b'TLOGO.ULI': continue
        o, l = struct.unpack_from('<IH', e, 26); d = vo[o:o+l]
        if not d.startswith(b'(C) 1991 by Ulrich Walther'): continue
        w, h, pn = struct.unpack_from('<HHB', d, 29); w += 1; h += 1; pn = pn or 256
        c = d[34:]; aus = bytearray(); k = 0
        while k < len(c):
            m = c[k]; k += 1
            if m < 0x80: aus += bytes([c[k]]) * m if k < len(c) else b''; k += 1
            else: aus += c[k:k + m - 0x80]; k += m - 0x80
        pal = [min(255, x * 255 // 63) for x in aus[:3*pn]]; px = aus[3*pn:]
        if pn <= 16:
            b = 1
            while 2 ** b < pn: b *= 2
            px = bytes((v >> s) & (2**b - 1) for v in px for s in range(8 - b, -1, -b))
        im = Image.frombytes('P', (w, h), (bytes(px) + bytes(w*h))[:w*h]); im.putpalette(pal + [0] * (768 - len(pal)))
        return im.convert('RGB')
    raise SystemExit('TLOGO.ULI fehlt in INTRODAT.VOL')

def rahmen(im, x0, y0, x1, y1, gut):
    p = [(x, y) for x in range(x0, x1) for y in range(y0, y1) if gut(im.getpixel((x, y)))]
    if not p: raise SystemExit('Bild nicht wie erwartet')
    return min(a for a, _ in p), min(b for _, b in p), max(a for a, _ in p) + 1, max(b for _, b in p) + 1

def platte(n, rand):
    a = Image.new('RGBA', (n, n), (0, 0, 0, 0))
    ImageDraw.Draw(a).rounded_rectangle((0, 0, n - 1, n - 1), radius=max(2, n // 7), fill=(0, 0, 0, 255), outline=(120, 16, 16, 255), width=rand)
    return a

def main():
    if len(sys.argv) != 3: raise SystemExit(__doc__)
    spiel, ziel = Path(sys.argv[1]), Path(sys.argv[2]); ziel.mkdir(parents=True, exist_ok=True)
    logo, tl = kugel(spiel), titel(spiel)
    k = logo.crop(rahmen(logo, 114, 0, 206, 54, lambda c: sum(c) > 60))   # die Kugel über dem Schriftzug
    for y in range(39, k.height):   # Reste des Logorahmens neben der Kugel
        for x in list(range(12)) + list(range(k.width - 12, k.width)): k.putpixel((x, y), (0, 0, 0))
    t = tl.crop(rahmen(tl, 0, 100, 320, 200, lambda c: c[0] > 150 and c[1] < 80))   # „Die Schicksalsklinge“ in Rot
    n = 256; a = platte(n, n // 48)
    kk = k.resize((int(n * .72), int(k.height * n * .72 / k.width)), Image.LANCZOS); tt = t.resize((int(n * .86), int(t.height * n * .86 / t.width)), Image.LANCZOS)
    luft = n // 24; y = (n - kk.height - luft - tt.height) // 2
    a.paste(kk, ((n - kk.width) // 2, y)); a.paste(tt, ((n - tt.width) // 2, y + kk.height + luft)); a.save(ziel / 'icon.png')
    n = 64; a = platte(n, n // 16); kk = k.resize((int(n * .86), int(k.height * n * .86 / k.width)), Image.LANCZOS)
    a.paste(kk, ((n - kk.width) // 2, (n - kk.height) // 2 + n // 16)); a.save(ziel / 'datei.png')
    print(f'{ziel / "icon.png"}, {ziel / "datei.png"}')

if __name__ == '__main__': main()
