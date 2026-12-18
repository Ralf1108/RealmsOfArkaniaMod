# Karten und Kämpfe

Stadtpläne, Dungeons und Kämpfe stehen in JSON-Dateien. Eine Karte ist darin einfach aus Zeichen gemalt: `#` ist eine Wand, `.` ein Gang. Am schnellsten geht es, eine Karte der [Vorlage](../../abenteuer/vorlage/) zu ändern.

Alle Dateien eines Abenteuers:

| Datei | Inhalt | Format |
|---|---|---|
| `start.abt`, weitere `*.abt` | was geschieht: Handlung, Gespräche, Truhen, Orte und Wege, siehe [sprache.md](sprache.md) | Text |
| `*.json` | was da ist: Stadtpläne, Dungeonkarten, Kämpfe | JSON |
| `bilder/wand/wand_00.png` … | Wandbilder für Dungeons als PNG, freiwillig, siehe [bilder-technik.md](bilder-technik.md#wandbilder-der-dungeons) | PNG |
| `allgemein/ressourcen.json`, `bilder/*.png` | eigene Bilder, freiwillig, siehe [bilder.md](bilder.md) | JSON, PNG |

Karten liegen in `orte/`, `kaempfe.json` in `allgemein/`, siehe [Dateien eines Abenteuers](abenteuer-bauen.md). Es gibt keinen Übersetzungsschritt: Das Spiel liest JSON selbst und prüft es beim Start. Fehler nennt es mit Datei und Zeile, zum Beispiel `orte/flomersheim.json, Zeile 26: K auf Feld 7,5: vor der Tür ist keine Straße`.

Welche JSON-Datei wozu gehört, steht im Skript:

| Im Skript | Datei | Art |
|---|---|---|
| `ort flomersheim "Flomersheim", 226, 172` mit `plan "flomersheim"` | `orte/flomersheim.json` | [Stadt](#stadt) |
| `dungeon grab "grab"` | `orte/grab.json` | [Dungeon](#dungeon) |
| – | `allgemein/kaempfe.json` | [Kämpfe](#kämpfe) ohne Dungeon, freiwillig |

## Regeln für alle JSON-Dateien

- UTF-8, das oberste Element ist ein Objekt `{ }`. Zahlen sind ganze Zahlen.
- JSON kennt keine Kommentare. Dafür darf in jedem Objekt `"notiz": "..."` stehen, das Spiel überliest es.
- Unbekannte Schlüssel sind ein Fehler, damit Tippfehler auffallen.
- Umlaute sind in Schlüsseln und festen Namen freigestellt: `türen` = `tueren`, `süd` = `sued`.
- Karten sind Listen aus 16 Texten mit je 16 Zeichen. x zählt von links, y von oben, beide ab 0. Norden ist oben.
- Richtungen heißen `nord`, `ost`, `süd`, `west`.
- Texte: höchstens 420 Zeichen, das Spiel zeigt sie in Großbuchstaben. Es kennt Ä Ö Ü ß é á „ “ – ’ und die Zeichen einer einfachen Tastatur. `\n` beginnt eine neue Zeile.

## Felder mit Namen

Unter `felder` bekommt ein Feld der Karte einen Namen. Links steht entweder ein kleiner Buchstabe oder eine Ziffer, die im Plan steht, oder die Lage des Felds: in der Stadt und im Dungeon mit nur einer Ebene `"x,y"`, im Dungeon mit mehreren Ebenen `"Ebene,x,y"`. Gezählt wird ab 0 von links oben, x nach rechts, y nach unten. Ebenso darf bei nur einer Ebene `"feld": [x, y]` statt `[ebene, x, y]` stehen. Das geht in Dungeons und Städten gleich:

```
  "felder": {
    "h": "harun",
    "k": {"name": "kiste", "art": "truhe"},
    "5,2": "spinnen"
  }
```

- Ein Buchstabe ist genau ein Feld. Nicht möglich sind in Dungeons `v`, in Städten `a` bis `d`, denn sie haben schon eine Bedeutung. Mit der Lage braucht das Feld keinen Buchstaben im Plan, etwa für Kampffelder.
- Dort liegt ein Gang oder eine Straße. Soll im Dungeon etwas anderes dort sein, steht es bei `art` als Wort: `gang`, `tür`, `säule`, `truhe`, `geheimwand`, `treppe_hinab`, `treppe_hinauf`, `ausgang` oder `ausgang_hinab`, im Beispiel eine Truhe. Ein `ausgang` sieht aus wie eine Treppe hinauf (`ausgang_hinab`: hinab) und führt aus dem Dungeon, dorthin, wo die Gruppe ihn betrat. Mehr braucht es dafür nicht: kein Eintrag in `tore`, keine Zeile im Skript. Das Bild zeigt zum Gang davor. Im Plan selbst bleibt jedes Feld ein Zeichen, damit er ein Bild der Karte bleibt.
- Namen: kleine Buchstaben, Ziffern und `_`.
- Im Skript heißt das Feld dann `stelle harun`, siehe [sprache.md](sprache.md#felder-mit-namen). In der JSON-Datei steht der Name überall, wo sonst `[ebene, x, y]` steht: `{"feld": "mutter", "flucht": "vor_der_mutter", ...}`.
- Bewirkt ein Feld nichts (keine `art`, kein `stelle` oder `truhe` im Skript, kein `"feld"` in der Karte nennt es), meldet die Prüfung einen Hinweis.
- Bis zur Erweiterung 0.6.4 hieß der Block `marken` und die Art `feld`. Die Prüfung sagt, was umzustellen ist.
- Im Editor: Nach `stelle ` und `truhe ` schlägt er die Felder der Karte vor. F12 springt von `stelle harun` zum Namen und vom Namen zu seinem Block, vom Buchstaben unter `felder` ins Feld im Plan und markiert es, vom Zeichen im Plan zurück zu seinem Namen, Umschalt+F12 zeigt alle Stellen, die Maus zeigt Buchstabe und Feld.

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
| `felder` | Namen für Felder, siehe [Felder mit Namen](#felder-mit-namen) |
| `haustür` | genau zwei Antworten an gewöhnlichen Wohnhäusern: jemand ist da, niemand ist da |
| `gerüchte` | 1 bis 10 Sätze, die man in der Kneipe hört |
| `bilder` | Unterordner mit einem eigenen Bildersatz für diese Stadt, siehe [Bildersatz einer Stadt](bilder.md#bildersatz-einer-stadt) |

Der Name der Stadt steht im Skript bei `ort`, nicht hier.

Jeder Text hier darf auch `"texte.name"` aus `texte_de.json` sein, jeder Name `"namen.name"` aus `namen.json`, siehe [Texte und Sprachen](texte.md).

### Zeichen im Stadtplan

Ziffern und Kleinbuchstaben (außer `a` bis `d`) sind [Felder mit Namen](#felder-mit-namen).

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
| `nummer` | `wegweiser`: die Zahl hinter dem Ort bei `von ... nach`, sonst wird durchgezählt. Bei `sonder` nicht nötig, das Spiel zählt selbst |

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
  "felder": {
    "0,3,15": {"name": "ausgang", "art": "ausgang"}
  },
  "türen": [
    {"feld": [0, 7, 3], "einschlagen": 22, "schloss": 2, "foramen": 2}
  ]
}
```

| Schlüssel | Bedeutung |
|---|---|
| `name` | **Pflicht.** Anzeige im Spiel |
| `ebenen` | **Pflicht.** 1 bis 15 Karten, Ebene 0 ist die oberste |
| `felder` | Namen für Felder, siehe [Felder mit Namen](#felder-mit-namen) |
| `treppen` | für jedes `v` und `^`, das auf eine andere Ebene führt |
| `tore` | selten nötig: für ein `v` oder `^`, das nur wie eine Treppe aussieht und bei dem das Skript mit `stelle` bestimmt, was geschieht. Der gewöhnliche Ausgang ist ein Feld mit `"art": "ausgang"` unter `felder` |
| `türen` | verschlossene Türen. Jede Tür ohne Eintrag ist nicht verschlossen |
| `kämpfe` | siehe [Kämpfe](#kämpfe) |

### Zeichen in den Ebenen

Ziffern und Kleinbuchstaben (außer `v`) sind [Felder mit Namen](#felder-mit-namen).

| Zeichen | Feld |
|---|---|
| `#` | Wand |
| `.` | Gang |
| `D` | Tür |
| `v` `^` | Treppe hinab, hinauf |
| `B` | Säule, versperrt den Weg |
| `C` | Truhe, ihr Inhalt steht im Skript bei `truhe` |
| `G` | sieht aus wie eine Wand, das Skript kann sie öffnen |

Ein Feld ist immer `[ebene, x, y]`, bei nur einer Ebene auch `[x, y]`, oder ein Name aus `felder`.

| Schlüssel | Bedeutung |
|---|---|
| `bild` | zu dieser Seite ist die Treppe offen, also dorthin, wo der Gang liegt |
| `ziel`, `zielblick` | Ankunftsfeld genau eine Ebene höher oder tiefer, und die Blickrichtung dort. Das Feld daneben wählen, nicht die Gegentreppe |
| `einschlagen` | 1 bis 255: nötige Körperkraft zum Einschlagen, zusammen von den ersten beiden Helden. 0 = die Tür ist nicht verschlossen. Über 127 nimmt das Spiel 127 ([Grenzen](grenzen.md#technische-grenzen)), dann geht Einschlagen nicht |
| `schloss`, `foramen` | Erschwernis 0 bis 255 beim Schlösserknacken und beim Zauber Foramen. Über 127 nimmt das Spiel 127 |

Höchstens 44 Türen, 44 Kämpfe und 19 Treppen je Dungeon.

## Kämpfe

Im Dungeon steht die Liste `kämpfe` in dessen Datei. Kämpfe, die nur das Skript mit `kampf nummer` beginnt, können auch in `allgemein/kaempfe.json` stehen:

```json
{
  "kämpfe": [
    {
      "notiz": "zwei Skelette auf einer Wiese",
      "nummer": 24,
      "kampfplatz": "kampfplätze.land",
      "gegner": [
        {"art": "monster.skelett_stufe_1", "x": 9, "y": 12, "blick": "süd"},
        {"art": "monster.skelett_stufe_1", "x": 7, "y": 14, "blick": "süd", "runde": 2}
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
      "beute": ["gegenstände.heiltrank", "gegenstände.silberschmuck"],
      "geld": {"dukaten": 1, "silber": 8}
    }
  ]
}
```

| Schlüssel | Bedeutung |
|---|---|
| `nummer` | **Pflicht.** 1 bis 257, im Abenteuer nur einmal. Das Skript nennt sie bei `kampf` und `kampftext` |
| `kampfplatz` | Gelände des Spiels: ein Name wie `kampfplätze.dungeon_gewölbe` ([namen.md](namen.md#kampfplätze)) oder eine Nummer von 1 bis 251, siehe [Aufstellung](#aufstellung). Fehlt es, gilt im Dungeon `kampfplätze.dungeon_raum` (203), sonst `kampfplätze.land` (209) |
| `gegner` | **Pflicht.** 1 bis 20. Der Name wie im Skript, `monster.oger`, aus [namen.md](namen.md) oder ein eigenes Monster, oder ein Objekt: `art`, dazu freiwillig der Platz `x`, `y`, `blick` und `runde` (kommt erst in dieser Runde) |
| `helden` | freiwillig: genau 7 Plätze, sechs Helden und ein Begleiter |
| `beute` | bis zu 30 Namen wie im Skript, `gegenstände.heiltrank` |
| `geld` | `dukaten`, `silber`, `heller` |

Nur im Dungeon, alle vier zusammen. Fehlt `feld`, beginnt den Kampf nur das Skript:

| Schlüssel | Bedeutung |
|---|---|
| `feld` | **Pflicht.** beim Betreten beginnt der Kampf |
| `flucht` | dort steht die Gruppe nach einer Flucht. Ohne Angabe: das Feld, von dem sie kam |
| `fluchtblick` | wohin sie dann schaut. Ohne Angabe: weg vom Kampf. Nötig nur, wenn `flucht` kein Nachbarfeld des Kampfs ist |
| `ap` | **Pflicht.** Abenteuerpunkte für den Sieg |

### Aufstellung

Am einfachsten ohne Plätze:

```
{"nummer": 24, "gegner": ["monster.skelett_stufe_1", "monster.skelett_stufe_1", "monster.zombie"]}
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
