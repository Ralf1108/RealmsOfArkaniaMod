# DSA Script: Wissen und Arbeitsweise

Einstieg für alle, die mit DSA Script arbeiten, ob Mensch oder KI. Hier steht, was wir beim Bau gelernt und entschieden haben. Die Sprache selbst beschreibt [docs/dsa-script/](docs/dsa-script/README.md).

## Ein Abenteuer schreiben

1. Lesen: [sprache.md](docs/dsa-script/sprache.md), [welt.md](docs/dsa-script/welt.md), [daten.md](docs/dsa-script/daten.md). Nachschlagen: [befehle.md](docs/dsa-script/befehle.md), [ereignisse.md](docs/dsa-script/ereignisse.md), [namen.md](docs/dsa-script/namen.md).
2. Ordner in `abenteuer/` anlegen, Einstieg ist `start.abt`. Vorbilder: `abenteuer/sonnenkoenig/` (Dungeon), `abenteuer/suedweg/` (Stadt und Wege).
3. Prüfen, bis keine Fehler mehr kommen:
   ```
   node abenteuer/pruefen.mjs abenteuer/mein_abenteuer
   ```
4. Hinweise durchgehen: Jeder ist entweder ein Versehen oder gewollt.
5. Spielen, im Browser oder mit `--abenteuer ORDNER`.

Eine KI soll nur Befehle und Namen aus den genannten Dateien verwenden. Erfundene meldet die Prüfung als `unbekannt`.

## Dateien eines Abenteuers

| Datei | Inhalt |
|---|---|
| `start.abt` | Pflicht. Fassung, Titel, Beginn. Lädt weitere Skripte mit `lade "name"` |
| weitere `*.abt` | Teile der Handlung. Dürfen `dsa_script` wiederholen, dann muss die Fassung gleich sein |
| `*.json` | Stadtpläne, Dungeonkarten, Kämpfe |
| `*.NVF` | eigene Bilder, freiwillig. Regeln: [bilder.md](docs/dsa-script/bilder.md) |

Keine weiteren Text- oder Binärformate einführen. Binär sind nur Bilder. Die Formate des Originals (DAT, LTX, DNG, DDT, DTX, FIGHT.LST) baut das Spiel selbst im Speicher, in `Nativ/abenteuer/daten.c`.

## Die Prüfung

Dieselbe Prüfung läuft an zwei Stellen:

| Wo | Fehler | Hinweise |
|---|---|---|
| Werkzeug `abenteuer/pruefen.mjs` | ja, Ende mit 1 | ja |
| Spiel, bei jedem Start | ja, das Spiel beginnt nicht | nein |

Die Regeln gibt es nur einmal, in C: `skript.c`, `daten.c` und `pruefung.c` in `Nativ/abenteuer/`. `pruefen.mjs` enthält keine eigenen Regeln. Es startet das Spiel als WebAssembly in Node, ohne Fenster, mit der Umgebungsvariablen `DSA_PRUEFEN`. **DOSBox ist nicht nötig**, auch kein Browser. Damit lädt das Spiel das Abenteuer, gibt Fehler und Hinweise aus und endet. So können Werkzeug und Spiel nie verschieden urteilen.

Ohne Ordner prüft das Werkzeug alle Abenteuer.

| Voraussetzung | Wozu |
|---|---|
| Node | führt das Werkzeug aus |
| Testbau: `python test/abenteuer/bauen.py`, einmal und nach jeder Änderung am C-Code | das Spiel als WebAssembly. Dafür braucht es Python und Emscripten, siehe [bauen-und-testen.md](docs/bauen-und-testen.md) |
| eigene Kopie des Spiels | nur ihre Dateien, zum Beispiel `SCHICK.DAT` für Kampfplätze und Stadtpläne. Liegt sie nicht am üblichen Platz von GOG, den Ordner in `DSA_GAME_DIR` angeben |

### Fehler

| Bereich | Was geprüft wird |
|---|---|
| Dateien | `start.abt` und alle genannten Dateien sind da, keine doppelt, überall dieselbe Fassung |
| Sprache | Schreibweise, Einrückung, unbekannte Namen, Zahl der Angaben, Texte zu lang, unbekannte Zeichen |
| Feste Angaben | Held 0 bis 6, Text statt Zahl und umgekehrt, Platz einer Liste, Teilen durch 0, Platzhalter und Werte bei `format` |
| JSON | Schlüssel, Werte, Maße der Pläne, Grenzen wie 44 Türen |
| Stadt | Gebäude an einer Straße, Wegweiser aus `weg` im Stadtplan, `stelle` und `beginn` auf einer Straße. Gilt auch für Stadtpläne des Originals |
| Dungeon | Eingang, `stelle` und Treppenziel sind begehbar, `truhe` steht auf einer Truhe, Ebene vorhanden |
| Kampf | niemand steht im Hindernis, auf einem anderen oder neben dem Brett |
| Aufrufe | `kampf`, `dungeon_betreten`, `versetze`, `versetze_stadt`, `auf_karte` und `kartenfeld` mit festen Zahlen zeigen auf etwas Vorhandenes |

### Hinweise

- Erreichbarkeit: Die Prüfung läuft die Karte vom Eingang aus in Gedanken ab, Feld für Feld und über Treppen. Was sie so nicht erreicht, meldet sie: Tür, Treppe, Truhe, `stelle`, Kampf. Türen und öffnende Wände (`G`) gelten als offen. Es bleibt ein Hinweis, weil das Skript die Gruppe auch mit `versetze` dorthin bringen kann.
- Ort ohne Verbindung zum Beginn, Kreuzung mit nur einem Weg, Wegweiser ohne Weg, Gebäude ohne Straße zum Wegweiser.
- Truhe ohne Eintrag im Skript, Kampf, den niemand beginnt, Kampf aus dem Original.
- Gebäude `sonder` ohne `bei sondergebäude`, Abenteuer ohne Beginn.
- Funktion, Merker oder Datei wird nicht benutzt, Zeile wird nie erreicht.
- Zwei Felder lange Tiere (Hund, Wolf, Tiger, Löwe) mit dem hinteren Feld im Hindernis.

### Was sie nicht findet

- Angaben, die erst beim Spielen entstehen, zum Beispiel `schaden held, 1` mit `held = -1`. Dann endet nur das laufende Ereignis, mit einer Meldung.
- Rätsel ohne Lösung, Endlosschleifen, zu schwere Kämpfe. Dafür gibt es den [Lösungsweg](docs/dsa-script/abenteuer-bauen.md#testen), der das Abenteuer automatisch durchspielt.
- Nummern von `bild`, `gesicht` und `klang`, die es nicht gibt.
- Mehrere Fehler im Skript auf einmal: Nach dem ersten Schreibfehler hört die Prüfung auf. Fehler im Zusammenspiel kommen dagegen alle zusammen.

## Für die Arbeit an der Sprache

- **Wo was steht:** `Nativ/abenteuer/skript.c` übersetzt und führt aus, `daten.c` liest JSON, `pruefung.c` prüft das Zusammenspiel, `befehle.txt` nennt alle Befehle. Aus `befehle.txt` entstehen `skript_tabellen.c`, `befehle.md`, `namen.md` und das Ende von `intern.md` mit `python Nativ/tools/skript_tabellen.py`.
- **Öffentliche Schnittstelle:** so wenig wie möglich, nur was ein neues Abenteuer braucht. Anderes mit `!` kennzeichnen, es steht dann nur in [intern.md](docs/dsa-script/intern.md). Vor jeder Änderung [versionen.md](docs/dsa-script/versionen.md) und „Die Schnittstelle ändern“ in `intern.md` lesen.
- **So früh wie möglich prüfen:** Was beim Laden feststeht, gehört in die Prüfung beim Laden, nicht erst in den Ablauf. Sicher falsch ist ein Fehler, nur verdächtig ist ein Hinweis.
- **Jede neue Regel** bekommt einen Fall in `test/abenteuer/pruefung.mjs` und darf in der Schicksalsklinge keinen Fehler melden. Meldet sie dort einen, ist meist die Regel falsch.
- **Karten** liest `pruefung.c` so, wie das Spiel sie sieht. Deshalb gilt dieselbe Regel für eigene und für Originalkarten.
- **Quelle/** bleibt unberührt, wenn es anders geht. Das Werkzeug schaltet die Prüfung deshalb mit der Umgebungsvariablen `DSA_PRUEFEN` ein und nicht mit einem neuen Schalter im Spiel.

Tests nach einer Änderung, alle müssen BESTANDEN melden:

```
python test/abenteuer/bauen.py
node test/abenteuer/pruefe.mjs --sprache
node test/abenteuer/pruefe.mjs --daten
node test/abenteuer/pruefe.mjs --pruefung
node abenteuer/pruefen.mjs
```

## Was wir gelernt haben

- **Kampfprüfung kam zu spät:** Das Spiel liest die Liste der Kämpfe erst beim ersten Kampf. Eine Prüfung an dieser Stelle merkt beim Start nichts. Jetzt läuft sie gleich nach dem Laden.
- **Wer sicher gehen will, baut den Fehler ein:** Aufgefallen ist das nur, weil ein absichtlich falsch gesetzter Gegner keine Meldung auslöste.
- **Erreichbarkeit ist nur ein Hinweis:** Das Original versetzt die Gruppe oft aus dem Skript. In der Schicksalsklinge meldet die Prüfung deshalb 33 Truhen, zu denen zu Fuß kein Weg führt. Das ist eine Auskunft, kein Fehler, und hält das Spiel nicht auf.
- **Truhen und Säulen betritt man nicht:** Das Spiel lässt die Gruppe davor stehen. Eine `stelle` dort läuft nie.
- **Hinweise finden auch Fehler des Originals:** „die Funktion … wird nie aufgerufen“ führte zu zwei Ereignissen, die im Original nie vorkommen (Fehler 464 und 465 in [docs/originalfehler.md](docs/originalfehler.md)). Seitdem ruft das Skript beide auf, `bei reiseereignis 146` ist der Kräuterplatz am Hjaldorval.
- **Ein Testabbruch nach harmloser Änderung kann ein alter Speicherfehler sein:** Mehr Speicher beim Laden ließ 251 Kampftests abbrechen. Ursache war ein Byte hinter dem Bildschirm im Port. Vorgehen: [docs/bauen-und-testen.md](docs/bauen-und-testen.md#speicherfehler-finden).
- **Bilder haben feste Farbbereiche:** Die 256 Farbnummern sind zwischen Szene, Porträts, Gegenständen, Kampf, 3D-Ansicht und Oberfläche aufgeteilt. Ein Bild mit Nummern außerhalb seines Bereichs zeigt falsche Farben. Gemessen wurde das an allen Bildern in `SCHICK.DAT`, nicht nur aus dem Code gelesen. Liste: [bilder.md](docs/dsa-script/bilder.md).
- **Feste Puffer statt geprüfter Größen:** Mehrere Bilddateien müssen genau so groß oder kleiner sein als im Original, das Spiel merkt einen Überlauf nicht. Darum soll die Prüfung bei PNG jede Abweichung als Fehler melden.
- **Zwei Arten von Richtungen:** Im Kampf zählt das Spiel anders als auf der Karte. In JSON stehen deshalb überall die Wörter `nord`, `ost`, `süd`, `west`.

## Geprüft und ungeprüft

Geprüft am 15.12.2026: jede Regel oben mit einem falschen Abenteuer (61 Fälle), alle drei Abenteuer ohne Fehler.

Ungeprüft: das Werkzeug unter Linux und macOS, die Prüfung im Windows- und Linux-Bau des Spiels.
