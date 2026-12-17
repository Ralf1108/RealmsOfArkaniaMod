# Eigene Welt: Umsetzung im Spiel

Für Entwickler. Orte und Wege schreiben: [dsa-script/welt.md](dsa-script/welt.md).

Stand 17.12.2026: Orte, Wege, Kreuzungen, Städte und Dungeons mit Namen laufen, zu sehen in `abenteuer/suedweg/`. Ziel: Ein Abenteuer spielt irgendwo in Aventurien, nicht in Thorwal.

## Was bleibt fest, was gehört dem Abenteuer

| Basissystem, für alle gleich | Abenteuer |
|---|---|
| Regeln, Kampf, Talente, Zauber | Landkarte, auch größer als der Bildschirm |
| Heldenbogen und übrige Oberfläche | Orte mit Stadtplan |
| Standardgegenstände (`gegenstände.*`), Monster | Wege, Kreuzungen und was unterwegs geschieht |
| Tempel, Händler, Schmied, Herberge, Kneipe | Dungeons: Karte, Truhen, Kämpfe |
| | Handlung, Gespräche, Texte |

Öffentlich ist nur, was in der linken Spalte steht, dazu die Bausteine für die rechte. `orte.*`, `landwege.*`, Reiseereignisse und Dungeonnummern der Schicksalsklinge werden intern.

Sprache und Stadtpläne: [dsa-script/welt.md](dsa-script/welt.md).

## Umsetzung

| Teil | Im Spiel | Stand |
|---|---|---|
| 1. Orte, Wege, Kreuzungen, `stelle` am Weg | `Nativ/abenteuer/welt.c` füllt `g_town_positions`, `g_land_routes`, `g_tevents_tab`, Wegweiser, Ortsnamen und Wegverlauf | **fertig** |
| 2. Dungeons mit Namen, `stelle` im Dungeon | Dateiname aus dem Skript statt `F061`, Haken in `open_and_seek_dat()` | **fertig**, auch `stelle` im Dungeon (Mühle, Vorlage) |
| 3. Stadtplan aus JSON, `stelle` im Ort | `Nativ/abenteuer/daten.c` | **fertig** |
| 4. Landkarte aus `.png`, Ausschnitt folgt der Gruppe | `welt_karte()` nach `load_map()`, Umwandlung in `ressourcen.c` | **eigene Karte fertig** (15.12., im Browser gesehen), Ausschnitt offen |
| 5. Testabenteuer, automatisch durchgespielt | `abenteuer/suedweg/` | **fertig** |
| 6. Thorwal-Namen nach `intern.md` | `befehle.txt` | **fertig** (16.12.): öffentlich ist nichts Thorwal-Eigenes mehr. Die Sprache bleibt bei 0.9, bis der Nutzer 1.0 freigibt |
| 7. Bilder einer Stadt (Häuser, Himmel, Boden) als PNG | `daten.c` baut daraus beim Laden die Dateien des Spiels (`ressourcen_stadtbilder()` in `ressourcen.c`), NVF-Dateien im Abenteuer liest das Spiel nicht mehr | **fertig** (17.12.), geprüft Byte für Byte gegen die NVF-Dateien von Al'Anfa |
| 8. Seewege und Häfen eigener Welten | | offen |

## Im Code gelesen, nicht ausprobiert

- Händler, Tempel, Herbergen und Kneipen brauchen keine neuen Tabellen: Die Ortsliste im Stadtplan verweist auf vorhandene, die Namen stehen in der Textdatei der Stadt.
- Die Karte ist heute genau ein Bildschirm. Der Ausschnitt ändert Ortslagen und Wegpunkte beim Verschieben, dann bleibt das Zeichnen fast gleich. Achtung: x = -1 ist das Endzeichen eines Wegs, und Punkte außerhalb des Bilds dürfen nicht gezeichnet werden.
- Grenzen: 52 Orte und Kreuzungen zusammen, 59 Wege, 15 Stellen je Weg, ein Weg höchstens 255 Meilen und 500 Punkte, 5 Wege je Wegweiser, 15 Dungeons. 15 Dungeons folgen aus den Dateinummern 242 bis 286, mehr bräuchten eine eigene Zählung.
- Beim Betreten einer Stadt schaut die Gruppe auf den Wegweiser, weil `do_travel_mode()` und `leave_location()` sie je einmal umdrehen. Das macht schon das Original so.
- Seewege bleiben vorerst bei der Schicksalsklinge.
