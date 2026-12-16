# Grenzen des heutigen Spiels

Stand 16.12.2026. Die Sprache beschreibt das Abenteuer, nicht das Spiel von heute (Grundsatz in [dsa-script.md](../../dsa-script.md#für-die-arbeit-an-der-sprache)). Manche Zahlen begrenzt aber noch das Spiel darunter. Hier steht jede solche Grenze und woher sie kommt. Gesammelt aus den Fehlermeldungen des Übersetzers und der Datenprüfung.

**Wie damit umgehen:** Erst ändern, wenn ein Abenteuer sie braucht. Dann wird aus dem Fehler ein Hinweis mit Ersatz, und das Spiel darunter lernt mehr. Ein Abenteuer muss dafür nicht geändert werden. Bisher so umgebaut: `"haus"` (siehe unten).

## Technische Grenzen

Diese kommen aus dem Spiel, nicht aus den Regeln. Heute sind sie Fehler beim Übersetzen, wenn nichts anderes dasteht.

| Grenze | Woher | Wo im Code | Möglicher Ersatz |
|---|---|---|---|
| **Hausformen:** 4 (`"haus": 1` bis `4`, Wohnhäuser `a` bis `d`) | `HOUSE1.NVF` bis `HOUSE4.NVF` und vier Puffer `g_town_tex[2..5]` in der Stadtansicht | `Nativ/abenteuer/daten.c`, `Quelle/seg066.c` | **schon umgebaut:** höhere Zahl ist ein Hinweis, das Spiel zeigt Form 1 |
| Gebäude in einem Stadtplan: Buchstaben `A` bis `Z` | Zeichen im Plan | `daten.c` | mehr Zeichen erlauben |
| 149 Felder mit Gebäuden je Stadt, je Art eine feste Zahl | Größe der Ortsliste einer Stadt im Original | `GEBAEUDE_MAX`, `daten.c` | eigene, größere Liste |
| 255 Gebäude im ganzen Abenteuer | Nummer als ein Byte | `skript.c` | 2 Bytes |
| 5400 Zeichen Text je Stadt | Textpuffer, der längste des Originals hat 5413 | `STADTTEXT_MAX`, `daten.c` | größerer Puffer |
| 52 Orte und Kreuzungen | Ortstabelle des Originals | `skript.c` | größere Tabelle |
| 59 Wege, 15 Stellen je Weg, 150 an allen Wegen | Wegetabelle `struct_land_route` und Ereignistabelle des Originals | `skript.c` | größere Tabellen |
| 15 Dungeons, 15 Ebenen je Dungeon | Dungeontabellen des Originals (Grund nicht im Einzelnen geprüft) | `skript.c`, `daten.c` | größere Tabellen |
| 44 Türen, 19 Treppen, 44 Kämpfe je Dungeon | feste Listen je Dungeon im Original | `TUEREN_MAX`, `TREPPEN_MAX`, `KAEMPFE_MAX`, `daten.c` | längere Listen |
| Dungeonwände: `holz`, `marmor`, `stein` | drei Wandsätze des Originals | `skript.c` | unbekannter Name wird `stein` mit Hinweis, später eigene Sätze wie bei Städten |
| 20 Antworten bei `frage` und `dialog` | Auswahlfenster `GUI_radio` | `skript.c` | seitenweise wie bei Truhen |
| 420 Zeichen je Textfenster | Größe des Textfensters | `daten.c`, `skript.c` | auf mehrere Fenster verteilen |
| Namen: Gegenstand 25, Monster 20, Begleiter 15 Zeichen | feste Felder in den Listen des Spiels | `skript.c` | kürzen mit Hinweis |
| 256 eigene Gegenstände (mit `kennt`), 40 eigene Monster, 16 Begleiter | Platz hinter den Tabellen des Originals, im neuen Bau freigemacht | `SKRIPT_EIGENE_*`, `skript.h`, `ITEM_ID__PLATZ` in `Quelle/common.h` | größerer Platz |
| 100 eigene Bilder je Gruppe in `ressourcen.json` | Nummern hinter denen des Spiels | `SKRIPT_EIGENE_BILDER`, `skript.h` | größerer Platz |
| 1000 Dinge in einem `inhalt` | Puffer der Truhe | `SKRIPT_INHALT`, `skript.h` | größer |
| 64 eigene Werte in einem Block | Platz für lokale Werte | `MAX_LOKAL`, `skript.c` | größer |
| `merker` zusammen höchstens 4000 Werte | Spielstand: siehe 64 KB unten | `GESPEICHERT`, `skript.c` | mit der 64-KB-Grenze aufheben |
| Gegenstandsbild höchstens 4 KB | Spielstand: siehe 64 KB unten | `daten.c`, `paket.c` | mit der 64-KB-Grenze aufheben |
| Farben: Ortsbild 31 und Schwarz, Porträt 32 feste, Gegenstand 31 feste | Bildschirm mit 256 Farben, jede Bildart hat ihren Bereich in der Palette | `ressourcen.c`, [bilder.md](bilder.md) | bleibt, solange das Spiel 256 Farben zeigt |
| Landkarte höchstens 320 × 200 | Bildschirm | `ressourcen.c` | Ausschnitt, der der Gruppe folgt |
| Karte 320 × 200: Orte bei 0 bis 318, 0 bis 198 | ebenso | `skript.c` | ebenso |
| 256 Skriptdateien | Tabelle der Dateien | `skript.c` | größer |

## Der Spielstand: 64 KB je Datei

Das Spiel hält, was sich im Spiel ändert, in Dateien im Ordner `TEMP/`: Stadtpläne, Dungeonkarten, Kämpfe und bei eigenen Abenteuern `TEMP/PHEX2.LTX` mit Merkern, Truheninhalten und Steckbriefen. Beim Speichern schreibt das Original alle diese Dateien hintereinander in die Spielstanddatei, davor eine Tabelle mit ihren Längen.

Die Längen stehen dort als 32 Bit, beim Kopieren nimmt das Original aber nur die unteren 16 Bit (`(uint16_t)g_saved_files_buf[i]` in `Quelle/seg026.c`). Unter DOS war das der größte Block, den man in einem Zug lesen konnte. Eine Datei über 65535 Bytes würde also abgeschnitten. Darum:

- `TEMP/PHEX2.LTX` darf höchstens 60000 Bytes haben (`STANDPLATZ` in `Nativ/abenteuer/paket.c`).
- Merker zusammen höchstens 4000 Werte.
- Jedes Gegenstandsbild reist als PNG-Datei in Hex-Ziffern mit, also doppelt so groß. Ein Bild mit 16 × 16 Punkten hat 300 bis 500 Bytes. Mit höchstens 4 KB je Bild passen auch viele in den Platz. Reicht er doch nicht, reist der Gegenstand mit dem Bild seines Vorbilds.

**Wie man sie aufheben könnte:** Beides ginge nur im neuen Bau, das Original bleibt gleich.
1. Die Längen in `seg026.c` ganz lesen, also 32 Bit statt 16. Alte Spielstände bleiben lesbar, weil keine ihrer Dateien größer als 64 KB ist.
2. Oder ein eigener Block hinter allem, was das Original schreibt. Eigene Abenteuer prüfen ihren Spielstand ohnehin selbst (`abenteuer_passt()` in `paket.c`).

Danach entfallen die 4000 Merker und die 4 KB je Bild.

## Spielregeln

Diese Bereiche sind gewollt und bleiben, sie gehören zum Regelwerk, nicht zur Technik:

| Angabe | Bereich |
|---|---|
| Begleiter | `stufe` 1 bis 20, `le` 1 bis 200, `ae` 0 bis 200, Eigenschaften 1 bis 30 |
| Monster | `at` und `pa` 0 bis 30, `rs` 0 bis 20, `ap` 0 bis 127, `bp` 1 bis 20, Würfel 1 bis 15 |
| Kampf | `gegner` 1 bis 20 |
| Weg | `länge` 1 bis 255 Meilen, `tempo` -50 bis 100 %, `begegnungen` 0 bis 100 %, `überfälle` 0 bis 85 % am Tag |
| Gegenstand | `gewicht` 0 bis 32767 Unzen, `preis` 0 bis 3276700 Heller |
| Stadt | `geruechte` 1 bis 10 |
