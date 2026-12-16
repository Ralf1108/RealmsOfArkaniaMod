# Bilder

Eigene Bilder sind normale PNG-Dateien im Ordner deines Abenteuers. So geht es:

1. **Umwandeln:** `python abenteuer/bild.py ort mein_bild.jpg abenteuer/mein_abenteuer/bilder/tempel_alt.png` bringt ein Bild auf die richtige Größe und Farbzahl. Einmal vorher: `pip install pillow`.
2. **Eintragen:** in `ressourcen.json` einen Namen geben: `"tempel_alt": "bilder/tempel_alt.png"`.
3. **Benutzen:** im Skript `bild ressourcen.tempel_alt`.

| Was | `bild.py` mit | Größe |
|---|---|---|
| Ortsbild, zum Beispiel beim Betreten eines Hauses | `ort` | 208 × 135 |
| Porträt für Gespräche | `portraet` | 32 × 32 |
| Gegenstand im Gepäck | `gegenstand` | 16 × 16 |
| Landkarte | `karte` | 320 × 200 |

Häuser und Himmel einer Stadt: [Bildersatz einer Stadt](#bildersatz-einer-stadt). Wände im Dungeon und alle technischen Einzelheiten: [bilder-technik.md](bilder-technik.md).

## Eigene Bilder und Porträts

Eigene Bilder kommen zu denen des Spiels dazu, sie ersetzen keines. Sie liegen am besten im Unterordner `bilder/`. Ab `dsa_script 1.1` gibt `ressourcen.json` jeder Datei nur einen Namen, wofür sie dient, sagt das Skript:

```json
{
 "landkarte": "bilder/karte.png",
 "borontempel": "bilder/borontempel.png",
 "gubbruz": "bilder/gubbruz.png",
 "feuerauge": "bilder/feuerauge.png",
 "wand": "bilder/wand"
}
```

```
karte ressourcen.landkarte              # oben im Skript, außerhalb von Blöcken

gegenstand feuerauge namen.feuerauge
  wie gegenstände.kristall
  icon ressourcen.feuerauge             # Bild im Gepäck

dungeon grab "grab"
  bilder marmor ressourcen.wand         # Ordner mit Wandbildern

bei zeit_tag
  bild ressourcen.borontempel           # Ortsbild
  gesicht ressourcen.gubbruz            # Porträt, ebenso bei dialog, dialog_kurz und begleiter
```

- Pfade stehen mit `/`, ein `\` wird dazu. Ein Name ist ein Bild oder ein Ordner.
- Derselbe Name kann an mehreren Stellen stehen. Ob Größe und Farben zur Stelle passen, prüft das Spiel beim Laden.
- Im Editor (VS Code und Browser) schlägt `ressourcen.` die Namen vor, die Hilfe zeigt das Bild, F12 springt in `ressourcen.json`, Umschalt+F12 zeigt alle Stellen, F2 benennt überall um.
- Eine Datei in `bilder/`, die `ressourcen.json` nicht nennt, und ein Name, den das Skript nicht nutzt, sind Hinweise.

**Die alte Form**, in 1.0 die einzige, gilt weiter: Gruppen mit festem Zweck, im Skript heißen die Bilder dann wie die des Spiels (`bild bilder.borontempel`, `gesicht gesichter.gubbruz`), ein Gegenstandsbild gehört zum Gegenstand gleichen Namens:

```json
{
 "karte": "karte.png",
 "bilder": {"borontempel": "borontempel.png"},
 "gesichter": {"gubbruz": "gubbruz.png"},
 "gegenstände": {"feuerauge": "feuerauge.png"}
}
```

In der alten Form liegen die Bilder direkt im Ordner des Abenteuers. Ist ein Wert ein Gruppenobjekt wie `"bilder": {…}`, gilt die ganze Datei als alte Form.

| Verwendung (alte Gruppe) | Größe | Farben | Nummern |
|---|---|---|---|
| `bild` (`bilder`) | 208 x 135, ganz deckend | höchstens 31 beliebige und Schwarz. Schwarz ist immer Farbe 0, mit ihr malt das Spiel die Oberfläche um das Bild | ab 37, hinter den 36 des Spiels |
| `gesicht` (`gesichter`) | 32 x 32 | jede Farbe wird zur nächsten der 32 festen Porträtfarben des Spiels | ab 71, hinter den 71 des Spiels |
| `icon` (`gegenstände`) | 16 x 16, durchsichtig erlaubt | jede Farbe wird zur nächsten der 31 Farben der Gegenstandsbilder, durchsichtig bleibt durchsichtig | nur für Gegenstände aus `gegenstand`. Die Datei reist unverändert im Spielstand und in der Übergabe mit |
| `karte` (`karte`) | 320 x 200, ganz deckend | höchstens 31 beliebige, die 32. ist die rote Reisespur des Spiels | ersetzt die Landkarte des Spiels |

- **Namen:** Kleinbuchstaben, Ziffern und `_`. In der alten Form meldet die Prüfung einen Namen, den es im Spiel schon gibt, etwa `bilder.tempel`, als Fehler. Je Art gehen 100 eigene Ortsbilder und Porträts.
- **Umwandeln:** `python abenteuer/bild.py ort <Bild> <Ausgabe.png>` schneidet jedes Bild mittig zu, verkleinert es und setzt es auf 31 Farben. `python abenteuer/bild.py portraet <Bild> <Ausgabe.png>` macht ein Porträt in den Farben des Spiels, `gegenstand` und `karte` ebenso. Braucht `pip install pillow`.
- **Prüfung:** Beim Start liest das Spiel jedes eingetragene PNG ganz. Falsche Größe, zu viele Farben oder ein unlesbares PNG sind Fehler mit Dateinamen. Ein PNG, das `ressourcen.json` nicht nennt, gibt einen Hinweis.
- **Landkarte:** ein einziges Bild, kein Name. Das Spiel zeigt es überall, wo es die Landkarte zeigt: auf Reisen, an Kreuzungen und Wegweisern. Eigene Orte malt es als rote Punkte an ihre Lage aus dem Skript, die Reisespur ebenfalls rot. Namen der Orte, Flüsse und Gebirge malt man selbst ins Bild. Umwandeln: `python abenteuer/bild.py karte <Bild> <Ausgabe.png>`. Größer als der Bildschirm geht noch nicht.
- **Ortsbilder bewegen sich nicht.** Die des Spiels haben bewegte Teile, etwa Flammen. Eigene sind ein einziges Standbild.
- Das Spiel liest PNG mit `stb_image` (`Nativ/third_party/stb_image/`), umgewandelt wird beim Laden in `Nativ/abenteuer/ressourcen.c`.

## Bildersatz einer Stadt

Mit `"bilder": "alanfa_bilder"` im Stadtplan nimmt das Spiel die Bilder dieser Stadt zuerst aus dem Unterordner `alanfa_bilder/`. Was dort fehlt, kommt aus dem Spiel. Andere Städte behalten ihre Bilder. Jeder Unterordner des Abenteuers gilt als Bildersatz und wird geprüft, außer `quelle/` und Ordnern, in denen Dateien aus `ressourcen.json` liegen (etwa `bilder/`).

**Wechsel während des Spiels:** Der Block `bilder` beim Ort im Skript sagt, welcher Satz gerade gilt:

```
merker brand

ort alanfa "Al'Anfa", 250, 190
  plan "alanfa"
  bilder
    wenn brand
      zurück "alanfa_brand"
  stelle 3,12
    brand = 1
```

`zurück "ordner"` nimmt diesen Satz, `zurück ""` die Bilder des Spiels, ohne `zurück` gilt der aus dem Stadtplan. Das Spiel fragt den Block bei jedem Schritt in der Stadt. Ändert sich die Antwort, lädt es die Bilder sofort neu, die Gruppe sieht den Wechsel ohne die Stadt zu verlassen. Weil die Antwort an Merkern hängt, gilt sie nach dem Laden eines Spielstands wieder. Ob es den genannten Ordner gibt, prüft erst das Spiel: Fehlt er, zeigt es die Bilder des Spiels.

| Datei | Inhalt | Bilder |
|---|---|---|
| `HOUSE1.NVF` bis `HOUSE4.NVF` | die vier Hausformen, `a` bis `d` und `"haus"`, von vorn und von der Seite in mehreren Entfernungen | je 20 |
| `TDIVERSE.NVF` | Himmel, Wegweiser, Tempel. Am Ende die Farben für Gebäude und Himmel | 9 |
| `TFLOOR1.NVF`, `TFLOOR2.NVF` | Boden: Straße, Wiese, Wasser. Am Ende die Farben des Bodens. Der Port nutzt nur `TFLOOR2.NVF` | je 31 |
| `FINGER.NVF`, `LTURM.NVF` | Schild an Gasthaus und Kneipe, Turm am Händler | je 4 |

Zahl und Größe der Bilder müssen bleiben wie im Spiel, denn wo das Spiel sie hinzeichnet, steht fest im Code. Die Prüfung meldet jede Abweichung als Fehler.

**Farben:** Alle Gebäudebilder teilen sich 32 Farben (0x80 bis 0x9f, 0x80 ist durchsichtig), der Himmel hat 32 eigene (0xa0 bis 0xbf), der Boden 32 (0x00 bis 0x1f). Nachts blendet das Spiel wie immer zu seinen Nachtfarben, am Morgen zurück zu denen des Satzes.

**Werkzeug:** `python abenteuer/stadtbilder.py auspacken <PNG-Ordner>` packt die Bilder des Spiels als PNG mit Farbtabelle aus, zum Beispiel `HOUSE1_00.png`. Bearbeiten, dabei zählt die Nummer der Farbe. `python abenteuer/stadtbilder.py einpacken <PNG-Ordner> <Abenteuer>/alanfa_bilder` packt jede Datei ein, von der alle Bilder da sind. Die Farben nimmt es aus `TDIVERSE_00.png` (Gebäude, Himmel) und `TFLOOR2_00.png` (Boden). Am einfachsten ist ein anderer Farbton: nur diese beiden Farbtabellen ändern.

Ausgepackte Bilder sind Originaldaten. Ein Satz, der auf ihnen beruht, darf nicht veröffentlicht werden. Für ein Abenteuer zum Weitergeben braucht es selbst gemalte Bilder in denselben Maßen.

Ausprobiert mit Al'Anfa (nur lokal): weiß gekalkte Häuser, Sandstraße, türkises Wasser, violetter Himmel. Im Browser gesehen: die Ankunft, der Wechsel zu einem verrußten Satz mitten in der Stadt durch einen Merker und die Rückkehr nach Kuslik mit den Bildern des Spiels. Ungeprüft: der Morgen nach einer Nacht in der Stadt.
