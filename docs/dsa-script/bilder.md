# Bilder

Was ein Bild erfüllen muss, damit das Spiel es richtig zeigt. Grundlage ist der Code des Originals und die Bilder in `SCHICK.DAT`. Alle Einzelheiten mit Fundstellen stehen in [bilder-original.md](../bilder-original.md).

Stand 15.12.2026. **Geprüft** heißt: im Code gelesen und an den Originalbildern nachgezählt. **Ausprobiert** im Spiel sind die Wandbilder der Dungeons, eigene Ortsbilder und Porträts als PNG und ein Bildersatz je Stadt.

## Grundregeln

- Der Bildschirm hat 320 × 200 Punkte und 256 Farben. Ein Bildpunkt ist eine Farbnummer von 0 bis 255, kein RGB-Wert.
- Welche Farbe hinter einer Nummer steht, legt die Palette fest. Ihre Werte reichen je Grundfarbe von 0 bis 63, nicht bis 255.
- Die 256 Nummern sind fest aufgeteilt. Jede Bildart hat ihren eigenen Bereich und darf nur Farben daraus benutzen. Ein Bild mit fremden Nummern zeigt falsche Farben oder übermalt die Oberfläche.
- Durchsichtig ist eine feste Nummer, je nach Bildart **0** oder **128**. Es gibt keine halbe Durchsichtigkeit.
- Die Größe ist bei den meisten Bildarten fest. Die Lage auf dem Bildschirm und die Bedeutung jeder Bildnummer stehen im Code. Ein Ersatzbild muss Nummer und Größe behalten.

## Farbbereiche

Gemessen an den Originalbildern und im Code bestätigt:

| Nummern | Wofür | Palette kommt aus |
|---|---|---|
| 0 bis 31 | Szene: Ortsbild, Stadtboden, Landkarte, Buch, Schatzkarte, im Kampf die Figuren | Bilddatei bzw. Tabelle im Code |
| 32 bis 63 | Porträts und Köpfe | Code |
| 64 bis 95 | Gegenstandsbilder | Code |
| 96 bis 127 | im Kampf der Hintergrund | Kampfhintergrund |
| 128 bis 191 | 3D-Ansicht: Stadtgebäude und Himmel bzw. Dungeonwände | Bilddatei |
| 200 bis 223 | Schrift und Textfenster | Code |
| 224 bis 255 | Spielmaske, Kompass, Uhr | Code |

Ein Bild aus mehreren Teilen teilt sich den Bereich. Ein Vollbild (Abspann, Ende des Spiels) darf 0 bis 63 bzw. 0 bis 95 benutzen. Die Farben der Oberfläche ab 200 bleiben dabei stehen.

## Bildplätze

Ersetzen kann ein Abenteuer heute jede Bilddatei aus `SCHICK.DAT`. Dafür legt es eine gleichnamige Datei in seinen Ordner. Ausnahmen sind Heldenporträts, Intro und Heldenerschaffung. Die Datei gilt dann für das ganze Abenteuer. Je Ort geht ein eigener Satz nur für die Stadtbilder, siehe [Bildersatz einer Stadt](daten.md#bildersatz-einer-stadt). Bei Dungeons gibt es die Wahl `holz`, `marmor` oder `stein`.

Ortsbilder und Porträts ersetzt man besser nicht, sondern ergänzt sie als PNG, siehe unten.

| Datei | Inhalt | Größe | Farben | Durchsichtig |
|---|---|---|---|---|
| `SHIPSL.NVF`, `MARBLESL.NVF`, `STONESL.NVF` | Dungeonwände, 58 Bilder, siehe [daten.md](daten.md#bilder) | Decke 208 × 79, Boden 208 × 56, die übrigen wie im Original | 128 bis 191, Palette 64 Farben in der Datei | 128 |
| `KARTE.DAT` | Landkarte | 320 × 200 | 0 bis 31, Palette 32 Farben in der Datei. Nummer 28 ist die rote Reisespur, mit ihr malt das Spiel auch die Punkte eigener Orte | – |
| `ANIS` | Ortsbilder (Tempel, Händler, Kneipe, Reiseereignisse), 36 Stück, mit Bewegung | 208 × 135 | 0 bis 31 | – |
| `KDBACK.DAT` bis `KSBACK.DAT`, `KDLBACK.DAT` bis `KSLBACK.DAT` | Kampfhintergründe, 8 Stück | 320 × 200 | 96 bis 127, Palette in der Datei | – |
| `MONSTER`, `MFIGS`, `WFIGS` | Figuren im Kampf | je Bild 32 × 40 | 0 bis 31 | 0 |
| `GGSTS.NVF` | Gegenstände, 165 Bilder | 16 × 16 | 64 bis 95 | – |
| `IN_HEADS.NVF` | Köpfe in Gesprächen, 71 Stück | 32 × 32 | 32 bis 63 | – |
| `TEMPICON` | Gottessymbole im Tempel, 13 Stück | 41 × 23 | 0 bis 31 | – |
| `TDIVERSE.NVF`, `HOUSE1.NVF` bis `HOUSE4.NVF`, `TFLOOR1.NVF`, `TFLOOR2.NVF` | Städte: Himmel, Häuser, Boden | Himmel 208 × 67, Boden 208 × 68, sonst wie im Original | Häuser und Himmel 128 bis 191, Boden 0 bis 31 | Häuser 128, Boden 0 |
| `SKARTE.NVF`, Befehl `teilebild` | Schatzkarte aus bis zu 10 Teilen | wie im Original | 0 bis 31, Palette in der Datei | – |
| `SKULL.NVF`, `OUTRO1.NVF` bis `OUTRO3.NVF` | Ende des Spiels, Abspann | 320 × 200 bzw. wie im Original | 0 bis 63, Palette in der Datei | – |

### Grenzen

Feste Puffer im Code. Eine größere Datei überschreibt anderen Speicher, ohne dass das Spiel es merkt:

| Datei | höchstens |
|---|---|
| `GGSTS.NVF` | 16771 Bytes, genau die Größe des Originals |
| `WEAPONS.NVF`, `SPELLOBJ.NVF`, `FIGHTOBJ.NVF` | 6483, 3935, 16919 Bytes, ebenso |
| eine Kampffigur | 20000 Bytes |
| Kampfhintergrund, gepackt | 30000 Bytes |
| `SKARTE.NVF` und `teilebild` | 30000 Bytes, 10 Teile |
| `TEMPICON` | 7000 Bytes |
| Ortsbilder `ANIS` | 36 Stück, je 10 bewegte Bereiche mit 20 Bildern |
| Städte: alle Stadtbilder zusammen | etwa 223000 Bytes (gerechnet, nicht ausprobiert) |

Die Dungeonwände dürfen größer sein als im Original, dafür hat das Basissystem eigenen Speicher.

## PNG

**Gebaut für Ortsbilder und Porträts**, zusätzlich zu denen des Spiels: [Eigene Bilder und Porträts](daten.md#eigene-bilder-und-porträts). Stadtbilder gehen über `abenteuer/stadtbilder.py` als PNG mit Farbtabelle, das Spiel liest dann NVF. Für alle übrigen Bildplätze ist PNG **geplant**. Die Regeln dafür stehen hier, damit Bilder von Anfang an passen:

- Name wie der Bildplatz, mit `.png`, zum Beispiel `karte.png`. Bei mehreren Bildern nummeriert: `wand_00.png` bis `wand_57.png`.
- Die Größe muss genau stimmen. Sonst meldet die Prüfung einen **Fehler** mit dem Sollmaß.
- Ein Bild darf höchstens so viele verschiedene Farben haben, wie sein Bereich fasst, zum Beispiel 32 für die Landkarte. Sonst meldet die Prüfung einen **Fehler** und schlägt vor, das Bild auf diese Zahl Farben zu reduzieren. Das Spiel rechnet nicht selbst um, damit das Bild genau so aussieht, wie es geprüft wurde.
- Völlig durchsichtige Punkte werden zur Farbe „durchsichtig“ des Bildplatzes. Halb durchsichtige Punkte sind ein **Fehler**.
- Die Palette entsteht aus den Farben des Bildes. Bilder, die sich einen Bereich teilen, zum Beispiel alle Dungeonwände, dürfen zusammen nicht mehr Farben haben als der Bereich.
- Die Prüfung ist dieselbe im Werkzeug und beim Start des Spiels.
