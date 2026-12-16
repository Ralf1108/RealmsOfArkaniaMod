# Daten und Bilder eines Abenteuers

Ein Abenteuer besteht aus drei Arten von Dateien, mehr gibt es nicht:

| Datei | Inhalt | Format |
|---|---|---|
| `start.abt`, weitere `*.abt` | was geschieht: Handlung, Gespräche, Truhen, Orte und Wege, siehe [sprache.md](sprache.md) | Text |
| `*.json` | was da ist: Stadtpläne, Dungeonkarten, Kämpfe | JSON |
| `*.NVF` | Bilder, freiwillig, siehe [bilder.md](bilder.md) | binär |
| `ressourcen.json`, `*.png` | eigene Ortsbilder und Porträts, freiwillig, siehe [Eigene Bilder und Porträts](#eigene-bilder-und-porträts) | JSON, PNG |

Alle liegen direkt im Ordner des Abenteuers. Es gibt keinen Übersetzungsschritt: Das Spiel liest JSON selbst und prüft es beim Start. Fehler nennt es mit Datei und Zeile, zum Beispiel `flomersheim.json, Zeile 26: K auf Feld 7,5: vor der Tür ist keine Straße`.

Welche JSON-Datei wozu gehört, steht im Skript:

| Im Skript | Datei | Art |
|---|---|---|
| `ort flomersheim "Flomersheim", 226, 172` mit `plan "flomersheim"` | `flomersheim.json` | [Stadt](#stadt) |
| `dungeon grab "grab"` | `grab.json` | [Dungeon](#dungeon) |
| – | `kaempfe.json` | [Kämpfe](#kämpfe) ohne Dungeon, freiwillig |

## Regeln für alle JSON-Dateien

- UTF-8, das oberste Element ist ein Objekt `{ }`. Zahlen sind ganze Zahlen.
- JSON kennt keine Kommentare. Dafür darf in jedem Objekt `"notiz": "..."` stehen, das Spiel überliest es.
- Unbekannte Schlüssel sind ein Fehler, damit Tippfehler auffallen.
- Umlaute sind in Schlüsseln und festen Namen freigestellt: `türen` = `tueren`, `süd` = `sued`.
- Karten sind Listen aus 16 Texten mit je 16 Zeichen. x zählt von links, y von oben, beide ab 0. Norden ist oben.
- Richtungen heißen `nord`, `ost`, `süd`, `west`.
- Texte: höchstens 420 Zeichen, das Spiel zeigt sie in Großbuchstaben. Es kennt Ä Ö Ü ß é á „ “ – ’ und die Zeichen einer einfachen Tastatur. `\n` beginnt eine neue Zeile.

## Marken

Eine Marke gibt einem Feld der Karte einen Namen. In den Plan kommt ein kleiner Buchstabe oder eine Ziffer, unter `marken` steht, was er bedeutet. Das geht in Dungeons und Städten gleich:

```
  "marken": {
    "h": "harun",
    "k": {"name": "kiste", "feld": "C"}
  }
```

- Jede Marke ist genau ein Feld. Nicht möglich sind in Dungeons `v`, in Städten `a` bis `d`, denn sie haben schon eine Bedeutung.
- Unter der Marke liegt ein Gang oder eine Straße. Soll im Dungeon etwas anderes dort sein, steht es bei `feld`, im Beispiel eine Truhe.
- Namen: kleine Buchstaben, Ziffern und `_`.
- Im Skript heißt das Feld dann `stelle harun`, siehe [sprache.md](sprache.md#marken). In der JSON-Datei steht der Name überall, wo sonst `[ebene, x, y]` steht: `{"feld": "kiste", ...}`.

## Stadt

```json
{
  "plan": [
    ",,,,,,,,,,,,,,,,",
    ",,,,,,W,,,,,,,,,",
    ",,,,a,.,bb,,,,,,",
    ",,,,H.....K,,,,,",
    ",,,,,.MM.,,,,,,,",
    ",,,,T.MM.G,,,,,,",
    ",~~,,....,,,,,,,",
    "~~~~,,S,c,,,,,,,",
    "~~~~,,,,,,,,,,,,",
    ",,,,,,,,,,,,,,,,",
    ",,,,,,,,,,,,,,,,",
    ",,,,,,,,,,,,,,,,",
    ",,,,,,,,,,,,,,,,",
    ",,,,,,,,,,,,,,,,",
    ",,,,,,,,,,,,,,,,",
    ",,,,,,,,,,,,,,,,"
  ],
  "gebäude": {
    "W": {"art": "wegweiser", "nummer": 1, "notiz": "nach Thorwal"},
    "H": {"art": "herberge", "name": "Zum müden Wanderer", "haus": 3},
    "K": {"art": "krämer", "name": "Alrik Wagenknecht", "tür": "west"},
    "T": {"art": "kneipe", "name": "Rehkeule"},
    "G": {"art": "tempel", "gott": "peraine", "name": "Tempel der Peraine"},
    "S": {"art": "schmied", "name": "Grimmo, Sohn des Garox"},
    "M": {"art": "markt"}
  },
  "haustür": ["Wir kaufen nichts!", "Niemand öffnet."],
  "gerüchte": ["Am Galgenberg soll es spuken."]
}
```

| Schlüssel | Bedeutung |
|---|---|
| `plan` | **Pflicht.** Die Karte, Zeichen siehe unten |
| `gebäude` | je Großbuchstabe im Plan ein Eintrag. Steht ein Buchstabe auf mehreren Feldern, ist es dasselbe Gebäude |
| `marken` | Namen für Felder, siehe [Marken](#marken) |
| `haustür` | genau zwei Antworten an gewöhnlichen Wohnhäusern: jemand ist da, niemand ist da |
| `gerüchte` | 1 bis 10 Sätze, die man in der Kneipe hört |
| `bilder` | Unterordner mit einem eigenen Bildersatz für diese Stadt, siehe [Bildersatz einer Stadt](#bildersatz-einer-stadt) |

Der Name der Stadt steht im Skript bei `ort`, nicht hier.

| Zeichen | Feld |
|---|---|
| `.` | Straße, nur hier kann man gehen |
| `,` | Wiese |
| `~` | Wasser |
| `a` `b` `c` `d` | Wohnhaus in vier Formen |
| `A` bis `Z` | Gebäude aus `gebäude` |

| Schlüssel eines Gebäudes | Bedeutung |
|---|---|
| `art` | **Pflicht**, siehe nächste Tabelle |
| `name` | Aufschrift, **Pflicht** außer bei `markt` und `wegweiser`. Mit diesem Namen spricht das Skript das Haus an: `gebäude "Rehkeule"` |
| `haus` | Aussehen ab 1, ohne Angabe 1. Tempel haben ihr eigenes. Das Spiel von heute kennt 4 Hausformen: Für eine höhere Zahl zeigt es Form 1, die Prüfung gibt einen Hinweis |
| `tür` | Richtung der Tür. Ohne Angabe nimmt das Spiel die erste Straße in der Reihenfolge süd, ost, west, nord |
| `gott` | nur `tempel`, **Pflicht** |
| `nummer` | `wegweiser`: die Zahl hinter dem Ort bei `von ... nach`, sonst wird durchgezählt. `sonder`: 1 bis 255, **Pflicht** |

| `art` | Baustein | Je Stadt höchstens |
|---|---|---|
| `krämer`, `waffenhändler`, `kräuterhändler` | Läden mit Waren und Preisen des Spiels | 12, 8, 8 |
| `schmied`, `heiler`, `herberge`, `kneipe` | wie im Spiel | 9, 7, 10, 10 |
| `tempel` | `gott`: praios, rondra, efferd, travia, boron, hesinde, firun, phex, peraine, ingerimm, rahja, swafnir, ifirn | einer je Gott |
| `markt` | Marktplatz, begehbar wie Straße | – |
| `wegweiser` | Ausgang und Ankunft. Wohin es geht, steht im Skript beim [weg](welt.md) | – |
| `sonder` | eigenes Gebäude. Was darin geschieht, steht im Skript beim Ort unter `gebäude "Name"` | – |

Geprüft wird: Jedes Gebäude grenzt an eine Straße, höchstens 149 Felder mit Gebäuden, zusammen höchstens 5.400 Zeichen Text.

## Dungeon

```json
{
  "name": "Der alte Keller",
  "ebenen": [
    [
      "################",
      "#v..#####......#",
      "###.#####......#",
      "###....D.......#",
      "###.#####..B...#",
      "###.#####......#",
      "###.############",
      "###.############",
      "###.############",
      "###.############",
      "###.############",
      "###.############",
      "###.############",
      "###.############",
      "###.############",
      "###^############"
    ],
    [
      "################",
      "#^....C#########",
      "################",
      "################",
      "################",
      "################",
      "################",
      "################",
      "################",
      "################",
      "################",
      "################",
      "################",
      "################",
      "################",
      "################"
    ]
  ],
  "treppen": [
    {"feld": [0, 1, 1], "bild": "ost", "ziel": [1, 2, 1], "zielblick": "ost"},
    {"feld": [1, 1, 1], "bild": "ost", "ziel": [0, 2, 1], "zielblick": "ost"}
  ],
  "tore": [
    {"feld": [0, 3, 15], "bild": "nord", "notiz": "Ausgang, das Skript entscheidet"}
  ],
  "türen": [
    {"feld": [0, 7, 3], "einschlagen": 22, "schloss": 2, "foramen": 2}
  ]
}
```

| Schlüssel | Bedeutung |
|---|---|
| `name` | **Pflicht.** Anzeige im Spiel |
| `ebenen` | **Pflicht.** 1 bis 15 Karten, Ebene 0 ist die oberste |
| `marken` | Namen für Felder, siehe [Marken](#marken) |
| `treppen` | für jedes `v` und `^`, das auf eine andere Ebene führt |
| `tore` | für jedes `v` und `^`, das nur wie eine Treppe aussieht, zum Beispiel der Ausgang. Was beim Betreten geschieht, bestimmt `ausgang` oder `stelle` im Skript |
| `türen` | verschlossene Türen. Jede Tür ohne Eintrag ist nicht verschlossen |
| `kämpfe` | siehe [Kämpfe](#kämpfe) |

| Zeichen | Feld |
|---|---|
| `#` | Wand |
| `.` | Gang |
| `D` | Tür |
| `v` `^` | Treppe hinab, hinauf |
| `B` | Säule, versperrt den Weg |
| `C` | Truhe, ihr Inhalt steht im Skript bei `truhe` |
| `G` | sieht aus wie eine Wand, das Skript kann sie öffnen |

Ein Feld ist immer `[ebene, x, y]` oder der Name einer Marke.

| Schlüssel | Bedeutung |
|---|---|
| `bild` | zu dieser Seite ist die Treppe offen, also dorthin, wo der Gang liegt |
| `ziel`, `zielblick` | Ankunftsfeld genau eine Ebene höher oder tiefer, und die Blickrichtung dort. Das Feld daneben wählen, nicht die Gegentreppe |
| `einschlagen` | 1 bis 255: nötige Körperkraft zum Einschlagen. 0 = die Tür ist nicht verschlossen |
| `schloss`, `foramen` | Erschwernis 0 bis 255 beim Schlösserknacken und beim Zauber Foramen |

Höchstens 44 Türen, 44 Kämpfe und 19 Treppen je Dungeon.

## Kämpfe

Im Dungeon steht die Liste `kämpfe` in dessen Datei. Kämpfe, die nur das Skript mit `kampf nummer` beginnt, können auch in `kaempfe.json` stehen:

```json
{
  "kämpfe": [
    {
      "notiz": "zwei Skelette auf einer Wiese",
      "nummer": 24,
      "kampfplatz": 209,
      "gegner": [
        {"art": "skelett_stufe_1", "x": 9, "y": 12, "blick": "süd"},
        {"art": "skelett_stufe_1", "x": 7, "y": 14, "blick": "süd", "runde": 2}
      ],
      "helden": [
        {"x": 11, "y": 3, "blick": "nord"},
        {"x": 9, "y": 3, "blick": "nord"},
        {"x": 13, "y": 2, "blick": "nord"},
        {"x": 11, "y": 1, "blick": "nord"},
        {"x": 8, "y": 1, "blick": "nord"},
        {"x": 14, "y": 1, "blick": "nord"},
        {"x": 15, "y": 1, "blick": "nord"}
      ],
      "beute": ["heiltrank", "silberschmuck"],
      "geld": {"dukaten": 1, "silber": 8}
    }
  ]
}
```

| Schlüssel | Bedeutung |
|---|---|
| `nummer` | **Pflicht.** 1 bis 257, im Abenteuer nur einmal. Das Skript nennt sie bei `kampf` und `kampftext` |
| `kampfplatz` | **Pflicht.** 1 bis 251, Gelände des Spiels, siehe [Aufstellung](#aufstellung) |
| `gegner` | **Pflicht.** 1 bis 20. Nur der Name aus `monster.*` in [namen.md](namen.md) oder eines eigenen Monsters, ohne `monster.`, oder ein Objekt: `art`, dazu freiwillig der Platz `x`, `y`, `blick` und `runde` (kommt erst in dieser Runde) |
| `helden` | freiwillig: genau 7 Plätze, sechs Helden und ein Begleiter |
| `beute` | bis zu 30 Namen aus `gegenstände.*`, ohne `gegenstände.` |
| `geld` | `dukaten`, `silber`, `heller` |

Nur im Dungeon, alle vier zusammen. Fehlt `feld`, beginnt den Kampf nur das Skript:

| Schlüssel | Bedeutung |
|---|---|
| `feld` | **Pflicht.** beim Betreten beginnt der Kampf |
| `flucht`, `fluchtblick` | **Pflicht.** dort steht die Gruppe nach einer Flucht |
| `ap` | **Pflicht.** Abenteuerpunkte für den Sieg |

### Aufstellung

Am einfachsten ohne Plätze:

```
{"nummer": 24, "kampfplatz": 203, "gegner": ["skelett_stufe_1", "skelett_stufe_1", "zombie"]}
```

Dann stehen Helden und Gegner wie in einem Kampf des Originals auf demselben Kampfplatz. Sind es mehr Gegner als dort, kommen sie auf freie Felder daneben. Das geht bei 196 der 251 Kampfplätze, zum Beispiel:

| Gelände | Kampfplatz (so viele Gegner hat das Original dort) |
|---|---|
| Dungeon | 203 (4), 101 (6), 127 (6), 79 (8), 189 (8), 110 (10), 120 (10), 169 (10) |
| Land | 36 (3), 215 (4), 210 (5), 206 (7), 207 (8), 40 (10), 209 (13), 208 (15) |
| Stadt | 220 (6), 224 (10), 223 (12), 225 (12) |
| Schiff | 12 (2), 33 (5), 248 (8) |

Wer selbst aufstellt: Das Brett hat 24 x 24 Felder, x und y gehen von 0 bis 23. Wo Platz ist, zeigt:

```
python Nativ/tools/kampfplatz.py          alle Plätze mit Art: Dungeon, Land, Stadt, Schiff
python Nativ/tools/kampfplatz.py 209      Karte eines Platzes:  . frei   # Hindernis
```

Steht eine Figur auf einem Hindernis oder außerhalb, bricht das Spiel beim Start mit einer Meldung ab. Alle Kämpfe des Originals halten diese Regel ein.

## Bilder

Eigene Wandbilder ersetzen einen der drei Sätze des Spiels. Die Datei heißt wie das Original, im Skript steht beim Dungeon `bilder` mit dem passenden Wort:

| Datei | `bilder` |
|---|---|
| `SHIPSL.NVF` | `holz` |
| `MARBLESL.NVF` | `marmor` |
| `STONESL.NVF` | `stein` |

Aufbau der Datei, alle Zahlen Little Endian:

| Bytes | Inhalt |
|---|---|
| 1 | Art, hier 5 |
| 2 | Zahl der Bilder: 58 |
| 58 x 8 | je Bild: Breite (2), Höhe (2), Länge der Daten (4) = Breite x Höhe |
| ... | die Bildpunkte aller Bilder, zeilenweise, 1 Byte je Punkt. 128 = durchsichtig, 129 bis 191 = Farbe 1 bis 63 |
| 2 | Zahl der Farben: 64 |
| 64 x 3 | Palette: Rot, Grün, Blau, je 0 bis 63 |

Die Reihenfolge der 58 Bilder. Drei Bilder bedeuten dasselbe in drei Entfernungen, von nah nach fern:

| Bild | Inhalt |
|---|---|
| 0 | Decke |
| 1, 2 | Boden, abwechselnd bei jedem Schritt |
| 3, 4 und 20, 21 | schmale Wandstreifen am linken und rechten Bildrand |
| 5 bis 7 | Wand von vorn |
| 8 bis 13, 14 bis 19 | Seitenwände links, rechts |
| 22 bis 24 | Türrahmen von vorn |
| 25 bis 30 | Seitenwände mit Tür |
| 31 bis 33, 34 bis 36 | Tür geschlossen, eingeschlagen |
| 37 bis 40, 41 bis 44 | Grube im Boden, Loch in der Decke |
| 45 bis 47, 48 bis 50 | Treppe hinauf, hinab |
| 51 bis 53 | Säule |
| 54 | Türpfosten von der Seite |
| 55 bis 57 | Truhe |

Die Maße müssen zu denen des Spiels passen. Sie stehen in der Liste `MASSE` in [abenteuer/sonnenkoenig/quelle/bilder.py](../../abenteuer/sonnenkoenig/quelle/bilder.py). Dieses Programm malt einen vollständigen Satz und taugt als Vorlage: `python abenteuer/sonnenkoenig/quelle/bilder.py abenteuer/sonnenkoenig`.

## Eigene Bilder und Porträts

Eigene Bilder kommen zu denen des Spiels dazu, sie ersetzen keines. `ressourcen.json` gibt jedem PNG im Ordner des Abenteuers einen Namen:

```json
{
 "karte": "karte.png",
 "bilder": {"borontempel": "borontempel.png"},
 "gesichter": {"gubbruz": "gubbruz.png"},
 "gegenstände": {"feuerauge": "feuerauge.png"}
}
```

Im Skript heißen sie dann wie die des Spiels: `bild bilder.borontempel`, `gesicht gesichter.gubbruz`, ebenso bei `dialog_kurz` und überall, wo ein Porträt steht.

| Gruppe | Größe | Farben | Nummern |
|---|---|---|---|
| `bilder` | 208 x 135, ganz deckend | höchstens 31 beliebige und Schwarz. Schwarz ist immer Farbe 0, mit ihr malt das Spiel die Oberfläche um das Bild | ab 37, hinter den 36 des Spiels |
| `gesichter` | 32 x 32 | jede Farbe wird zur nächsten der 32 festen Porträtfarben des Spiels | ab 71, hinter den 71 des Spiels |
| `gegenstände` | 16 x 16, durchsichtig erlaubt | jede Farbe wird zur nächsten der 31 Farben der Gegenstandsbilder, durchsichtig bleibt durchsichtig. Höchstens 4 KB | nur für Gegenstände aus `gegenstand`. Die Datei reist unverändert im Spielstand und in der Übergabe mit |
| `karte` | 320 x 200, ganz deckend | höchstens 31 beliebige, die 32. ist die rote Reisespur des Spiels | ersetzt die Landkarte des Spiels |

- **Namen:** Kleinbuchstaben, Ziffern und `_`. Einen Namen, den es im Spiel schon gibt, etwa `bilder.tempel`, meldet die Prüfung als Fehler. Je Gruppe gehen 100 eigene.
- **Umwandeln:** `python abenteuer/bild.py ort <Bild> <Ausgabe.png>` schneidet jedes Bild mittig zu, verkleinert es und setzt es auf 31 Farben. `python abenteuer/bild.py portraet <Bild> <Ausgabe.png>` macht ein Porträt in den Farben des Spiels. Braucht `pip install pillow`.
- **Prüfung:** Beim Start liest das Spiel jedes eingetragene PNG ganz. Falsche Größe, zu viele Farben oder ein unlesbares PNG sind Fehler mit Dateinamen. Ein PNG, das `ressourcen.json` nicht nennt, gibt einen Hinweis.
- **Landkarte:** ein einziges Bild, kein Name. Das Spiel zeigt es überall, wo es die Landkarte zeigt: auf Reisen, an Kreuzungen und Wegweisern. Eigene Orte malt es als rote Punkte an ihre Lage aus dem Skript, die Reisespur ebenfalls rot. Namen der Orte, Flüsse und Gebirge malt man selbst ins Bild. Umwandeln: `python abenteuer/bild.py karte <Bild> <Ausgabe.png>`. Größer als der Bildschirm geht noch nicht.
- **Ortsbilder bewegen sich nicht.** Die des Spiels haben bewegte Teile, etwa Flammen. Eigene sind ein einziges Standbild.
- Das Spiel liest PNG mit `stb_image` (`Nativ/third_party/stb_image/`), umgewandelt wird beim Laden in `Nativ/abenteuer/ressourcen.c`.

## Bildersatz einer Stadt

Mit `"bilder": "alanfa_bilder"` im Stadtplan nimmt das Spiel die Bilder dieser Stadt zuerst aus dem Unterordner `alanfa_bilder/`. Was dort fehlt, kommt aus dem Spiel. Andere Städte behalten ihre Bilder. Jeder Unterordner des Abenteuers außer `quelle/` gilt als Bildersatz und wird geprüft.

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

## Was sich noch nicht austauschen lässt

| Teil | Stand |
|---|---|
| Landkarte | eigene als PNG, siehe oben. Größer als der Bildschirm, mit Ausschnitt, der der Gruppe folgt, geht noch nicht |
| Startgruppe | kommt aus dem Spiel |
| Musik | die 12 Stücke des Spiels. Das Skript wählt eines mit `musik musikstücke.kampf`, bis das Spiel beim nächsten Haus, Ort, Dungeon oder Kampf selbst wechselt. Eigene Stücke gehen noch nicht |
| Aussehen der Städte | ein eigener Satz je Stadt geht, siehe oben. Mehr als vier Hausformen zeigt das Spiel noch nicht, `"haus": 5` gibt Form 1 und einen Hinweis |
| Gegenstände | eigene mit Name, Gewicht, Preis und Wirkung, Bild und Art von einem des Spiels, siehe [sprache.md](sprache.md#eigene-gegenstände). Eigene Bilder als PNG in `ressourcen.json` |
| Begleiter | eigene mit Name, Porträt, Stufe, LE, AE und Eigenschaften, alles Übrige von einem der sechs Begleiter des Spiels, siehe [sprache.md](sprache.md#eigene-begleiter) |
| Monster | eigene mit Name und Werten, Figur und Zauber von einem Monster des Spiels, siehe [sprache.md](sprache.md#eigene-monster) |
| Waren der Läden | fest im Basissystem |
| Eigene Kampfplätze | nicht vorgesehen, es gibt 251 |

Für Bilder und andere Dateien aus `SCHICK.DAT` gilt allgemein: Eine gleichnamige Datei im Ordner des Abenteuers hat Vorrang. Ausprobiert ist das nur mit den Wandbildern. Was jedes Bild erfüllen muss: [bilder.md](bilder.md).

## Prüfen ohne zu spielen

```
node abenteuer/pruefen.mjs abenteuer/suedweg
```

Prüft Skripte und Daten wie das Spiel beim Start und gibt dazu Hinweise. Was es findet und was nicht: [dsa-script.md](../../dsa-script.md#die-prüfung).
