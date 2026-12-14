# Eigene Welt: Orte, Wege, Städte

Nur in eigenständigen Abenteuern. Sobald ein Abenteuer einen `ort` hat, gelten nur noch seine eigenen Orte und Wege, die der Schicksalsklinge sind weg. Vorbild: [abenteuer/suedweg/](../../abenteuer/suedweg/).

Jeder Ort, jede Kreuzung, jeder Weg und jeder Dungeon bekommt einen Namen. Er gilt überall im Skript, egal in welcher Datei und Reihenfolge.

```
dsa_script 1.0
abenteuer "Der Salzpfad"

beginn flomersheim, 8, 4, nord              # Ort, Feld x, y und Blickrichtung

ort flomersheim "Flomersheim", 226, 172         # Name, Aufschrift, Lage auf der Landkarte
  plan "flomersheim"                        # Stadtplan, siehe unten
  stelle 8,4                            # beim Betreten dieses Felds, jedes Mal
    ausgabe "Am Brunnen steht ein Händler."

kreuzung galgenberg "Galgenberg", 238, 185
  ankunft                               # danach wählt der Spieler den nächsten Weg
    wenn janein("Hier liegt ein altes Grab. Hineingehen?")
      dungeon_betreten grab

weg salzpfad
  von flomersheim 2 nach galgenberg         # 2 = Wegweiser Nummer 2 in Flomersheim, ohne Zahl Nummer 1
  länge 20                              # Meilen
  über 230,178, 236,180                 # freiwillig: Punkte auf der Karte, sonst gerade Linie
  tempo -20                             # freiwillig: Prozent, hier langsamer
  begegnungen 10                        # freiwillig: Prozent je Tag
  stelle 12                             # nach 12 Meilen, vom ersten Ort aus gezählt
    ausgabe "Ein Wagen liegt im Graben."

dungeon grab "grab"                     # Dateien grab.DNG, grab.DDT, grab.DTX
  eingang 0,7,14, nord
  stelle 0,7,12                         # Ebene, x, y
    ausgabe "Der Boden knirscht."

bei weg_gesperrt salzpfad
  wenn jahreszeit() = jahreszeit.winter
    ausgabe "Der Pfad ist verschneit."
    zurück 1
```

- `stelle` gilt bei jedem Betreten. Soll etwas nur einmal geschehen, hilft ein eigener `merker`.
- `auf_karte galgenberg` stellt die Gruppe an eine Kreuzung, zum Beispiel beim Verlassen eines Dungeons.
- Die Landkarte (320 x 200 Punkte) ist bisher die des Spiels. Eigene Orte werden als rote Punkte eingezeichnet, die aufgemalten alten Orte bleiben sichtbar, haben aber keine Wirkung.

## Stadtplan

Eine Datei `quelle/stadt_<name>.toml`, gezeichnet wie eine Dungeonkarte: 16 Zeilen mit 16 Zeichen.

```
name = "Flomersheim"
datei = "flomersheim"
plan = """
,,,,,,,,,,,,,,,,
,,,,,,W,,,,,,,,,
,,,,a,.,bb,,,,,,
,,,,H.....K,,,,,
...
"""
haustuer = ["Wir kaufen nichts!", "Niemand öffnet."]     # jemand da, niemand da
geruechte = ["Am Galgenberg soll es spuken."]            # bis zu 10, für die Kneipe

[gebaeude.W]
art = "wegweiser"
nummer = 1                     # die Zahl hinter dem Ort bei "von ... nach"

[gebaeude.K]
art = "kraemer"
name = "Alrik Wagenknecht"
haus = 2                       # freiwillig: Aussehen 1 bis 4
tuer = "west"                  # freiwillig: sonst sucht das Werkzeug eine Straße daneben
```

| Zeichen | Feld |
|---|---|
| `.` `,` `~` | Straße, Wiese, Wasser |
| `a` `b` `c` `d` | Wohnhaus in vier Formen |
| `A` bis `Z` | Gebäude, erklärt unter `[gebaeude.X]` |

| `art` | Baustein |
|---|---|
| `kraemer`, `waffenhaendler`, `kraeuterhaendler` | Läden mit Waren und Preisen des Spiels |
| `schmied`, `heiler`, `herberge`, `kneipe` | wie im Spiel |
| `tempel` | dazu `gott = "peraine"`: praios, rondra, efferd, travia, boron, hesinde, firun, phex, peraine, ingerimm, rahja, swafnir, ifirn |
| `markt` | Marktplatz, ein Straßenfeld |
| `wegweiser` | Ausgang aus der Stadt. Wohin es geht, steht im Skript beim `weg` |
| `sonder` | eigenes Gebäude mit `nummer`, das Skript behandelt es in `bei sondergebäude` |

Wohin ein Wegweiser führt, steht nur beim Weg: Jeder Weg, der an diesem Wegweiser beginnt oder endet, erscheint dort zur Auswahl.

Übersetzen mit `python Nativ/tools/paket_bauen.py abenteuer/<name>`. Das Werkzeug meldet Gebäude ohne Straße, unbekannte Zeichen und fehlende Angaben.

## Grenzen

52 Orte und Kreuzungen zusammen, 59 Wege, 5 Wege je Wegweiser, 15 Stellen je Weg und 150 insgesamt, 255 Meilen je Weg, 15 Dungeons, 149 Gebäudefelder je Stadt. Seewege gibt es für eigene Orte noch nicht.

Geprüft durch automatisches Durchspielen: Reise, Stellen am Weg und in der Stadt, Kreuzung, Umkehren, Speichern und Laden, Herberge und Krämer betreten. Noch nicht ausprobiert: `sonder`, `stelle` im Dungeon, `auf_karte`, `tempo`, `begegnungen`, Einkaufen und Übernachten in eigenen Städten.
