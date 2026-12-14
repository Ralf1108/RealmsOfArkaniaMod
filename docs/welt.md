# Eigene Welt: Karte, Orte, Wege, Dungeons

Entwurf vom 14.12.2026, **noch nicht gebaut**. Ziel: Ein Abenteuer spielt irgendwo in Aventurien, nicht in Thorwal.

## Was bleibt fest, was gehört dem Abenteuer

| Basissystem, für alle gleich | Abenteuer |
|---|---|
| Regeln, Kampf, Talente, Zauber | Landkarte, auch größer als der Bildschirm |
| Heldenbogen und übrige Oberfläche | Orte mit Stadtplan |
| Standardgegenstände (`gegenstand.*`), Monster | Wege, Kreuzungen und was unterwegs geschieht |
| Tempel, Händler, Schmied, Herberge, Kneipe | Dungeons: Karte, Truhen, Kämpfe |
| | Handlung, Gespräche, Texte |

Öffentlich ist nur, was in der linken Spalte steht, dazu die Bausteine für die rechte. `ort.*`, `landweg.*`, Reiseereignisse und Dungeonnummern der Schicksalsklinge werden intern.

## Sprache

Alles bekommt einen eigenen Namen. Nummern vergibt das Spiel und zeigt sie nirgends.

```
dsa_script 1.0
abenteuer "Der Salzpfad"

landkarte "karte"                     # karte.png, darf größer als 320 x 200 sein

ort rehdorf "Rehdorf", 60, 80         # Lage auf der Landkarte
  plan "rehdorf"                      # quelle/rehdorf.toml
  stelle 5,7                          # beim Betreten dieses Felds
    ausgabe "Am Brunnen steht ein Händler."

kreuzung galgenberg "Galgenberg", 140, 95
  ankunft                             # beim Erreichen, danach wählt der Spieler den nächsten Weg
    wenn janein("Hier steht ein altes Grab. Hineingehen?")
      dungeon_betreten grab

weg salzpfad
  von rehdorf nach galgenberg
  länge 40                            # Meilen
  verlauf 60,80, 85,70, 120,90, 140,95
  begegnungen 10                      # Prozent je Tag
  stelle 12                           # nach 12 Meilen
    ausgabe "Ein Wagen liegt im Graben."

dungeon grab "Das alte Grab"
  karte "grab"                        # quelle/grab.toml
  eingang 0,7,14, nord
  stelle 0,7,12                       # beim Betreten dieses Felds
    grube 4

bei weg_gesperrt salzpfad
  zurück jahreszeit() = jahreszeit.winter
```

`stelle` ist überall derselbe Gedanke: Feld in der Stadt, Feld im Dungeon, Meile auf dem Weg. Das ersetzt die nummerierten Reiseereignisse und die Abfrage „stehe ich auf Feld ...“.

## Umsetzung

| Teil | Im Spiel | Stand |
|---|---|---|
| 1. Orte, Wege, Kreuzungen, `stelle` am Weg | `Nativ/abenteuer/welt.c` füllt `g_town_positions`, `g_land_routes`, `g_tevents_tab`, Wegweiser, Ortsnamen und Wegverlauf | offen |
| 2. Dungeons mit Namen, `stelle` im Dungeon | Dateiname aus dem Skript statt `F061`, Haken in `open_and_seek_dat()` | offen |
| 3. Stadtplan aus `.toml`, `stelle` im Ort | `paket_bauen.py` | offen |
| 4. Landkarte aus `.png`, Ausschnitt folgt der Gruppe | `load_map()`, Zeichnen in `seg093`, `seg094` | offen |
| 5. Testabenteuer, automatisch durchgespielt | `abenteuer/salzpfad/` | offen |
| 6. Thorwal-Namen nach `intern.md`, 1.0 festschreiben | `befehle.txt` | offen |

## Im Code gelesen, nicht ausprobiert

- Händler, Tempel, Herbergen und Kneipen brauchen keine neuen Tabellen: Die Ortsliste im Stadtplan verweist auf vorhandene, die Namen stehen in der Textdatei der Stadt.
- Die Karte ist heute genau ein Bildschirm. Der Ausschnitt ändert Ortslagen und Wegpunkte beim Verschieben, dann bleibt das Zeichnen fast gleich. Achtung: x = -1 ist das Endzeichen eines Wegs, und Punkte außerhalb des Bilds dürfen nicht gezeichnet werden.
- Grenzen: 52 Orte und Kreuzungen zusammen, 59 Wege, 15 Stellen je Weg, ein Weg höchstens 255 Meilen und 500 Punkte, 5 Wege je Wegweiser, 15 Dungeons. 15 Dungeons folgen aus den Dateinummern 242 bis 286, mehr bräuchten eine eigene Zählung.
- Der Text bei gesperrtem Weg spricht vom Winter. Das Skript muss ihn ersetzen dürfen.
- Seewege bleiben vorerst bei der Schicksalsklinge.
