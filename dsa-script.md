# DSA Script: Wissen und Arbeitsweise

Einstieg für alle, die mit DSA Script arbeiten, ob Mensch oder KI. Hier steht, was wir beim Bau gelernt und entschieden haben. Die Sprache selbst beschreibt [docs/dsa-script/](docs/dsa-script/README.md).

## Alle Dateien der Anleitung

Diese Datei ist der Einstieg, die Einzelthemen liegen in `docs/dsa-script/`:

| Datei | Thema |
|---|---|
| [README.md](docs/dsa-script/README.md) | Überblick und kleines Beispiel |
| [sprache.md](docs/dsa-script/sprache.md) | die Sprache: Blöcke, Bedingungen, Geld, Zeit, Truhen |
| [welt.md](docs/dsa-script/welt.md) | Orte, Wege, Kreuzungen |
| [daten.md](docs/dsa-script/daten.md) | Stadtpläne, Dungeonkarten und Kämpfe in JSON |
| [abenteuer-bauen.md](docs/dsa-script/abenteuer-bauen.md) | Ordner, Vorlage, neue Versionen, Prüfen, Durchspielen |
| [ereignisse.md](docs/dsa-script/ereignisse.md) | wann das Spiel das Skript fragt |
| [befehle.md](docs/dsa-script/befehle.md), [namen.md](docs/dsa-script/namen.md) | Nachschlagen: Befehle, Merker, feste Namen |
| [bilder.md](docs/dsa-script/bilder.md) | Bilder: Größen, Farben, Grenzen |
| [versionen.md](docs/dsa-script/versionen.md) | Fassungen der Schnittstelle |
| [grenzen.md](docs/dsa-script/grenzen.md) | Grenzen des heutigen Spiels und woher sie kommen. Die 64 KB des Spielstands sind aufgehoben |
| [intern.md](docs/dsa-script/intern.md) | nur für Arbeit am Spiel und an der Schicksalsklinge |

## Ein Abenteuer schreiben

1. Lesen: [sprache.md](docs/dsa-script/sprache.md), [welt.md](docs/dsa-script/welt.md), [daten.md](docs/dsa-script/daten.md). Nachschlagen: [befehle.md](docs/dsa-script/befehle.md), [ereignisse.md](docs/dsa-script/ereignisse.md), [namen.md](docs/dsa-script/namen.md).
2. Ordner in `abenteuer/` anlegen, Einstieg ist `start.abt`. Am schnellsten mit der [Vorlage](docs/dsa-script/abenteuer-bauen.md#vorlage) `abenteuer/vorlage/`. Vorbilder: `abenteuer/muehle/` (Dorf, Weg, Kreuzung, Dungeon, mehrere Lösungen, Frist), `abenteuer/sonnenkoenig/` (Dungeon), `abenteuer/suedweg/` (Stadt und Wege).
3. Prüfen, bis keine Fehler mehr kommen:
   ```
   node abenteuer/pruefen.mjs abenteuer/mein_abenteuer
   ```
4. Hinweise durchgehen: Jeder ist entweder ein Versehen oder gewollt.
5. `loesung.json` (kürzester Weg zum Sieg) und `test.json` (andere Enden, Nebenwege, was dabei geschehen muss) schreiben und [durchspielen lassen](docs/dsa-script/abenteuer-bauen.md#durchspielen):
   ```
   node abenteuer/spielen.mjs abenteuer/mein_abenteuer
   ```
6. Spielen, im Browser oder mit `--abenteuer ORDNER`. Bequemer: in VS Code mit der Erweiterung aus [`editor/vscode/`](editor/vscode/README.md). Sie prüft beim Speichern, und das Spiel daneben lädt das Abenteuer neu, ohne die Gruppe zu verlieren.

Eine KI soll nur Befehle und Namen aus den genannten Dateien verwenden. Erfundene meldet die Prüfung als `unbekannt` und nennt den ähnlichsten echten Namen.

## Dateien eines Abenteuers

| Datei | Inhalt |
|---|---|
| `start.abt` | Pflicht. Fassung, Titel, Beginn. Lädt weitere Skripte mit `lade "name"` |
| weitere `*.abt` | Teile der Handlung. Dürfen `dsa_script` wiederholen, dann muss die Fassung gleich sein |
| `*.json` | Stadtpläne, Dungeonkarten, Kämpfe |
| `loesung.json`, `test.json` | Lösung und Tests für `spielen.mjs`. Das Spiel liest sie nicht |
| `versionen.json` | schreibt `pruefen.mjs --version-festhalten`: Aufbau der Spielstände jeder herausgegebenen Version |
| `nutzung.json` | schreibt `pruefen.mjs --nutzung`: wie oft Talente, Zauber und Eigenschaften vorkommen |
| `*.NVF` | eigene Bilder, freiwillig. Regeln: [bilder.md](docs/dsa-script/bilder.md) |
| `ressourcen.json`, `*.png` | eigene Ortsbilder und Porträts zusätzlich zu denen des Spiels: [daten.md](docs/dsa-script/daten.md#eigene-bilder-und-porträts) |
| Unterordner | Bildersatz einer Stadt, außer `quelle/` (Rohmaterial, nicht im Spiel): [daten.md](docs/dsa-script/daten.md#bildersatz-einer-stadt) |

Keine weiteren Text- oder Binärformate einführen. Binär sind nur Bilder, eigene am besten als PNG. Die Formate des Originals (DAT, LTX, DNG, DDT, DTX, FIGHT.LST) baut das Spiel selbst im Speicher, in `Nativ/abenteuer/daten.c`.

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
| Sprache | Schreibweise, Einrückung, unbekannte Namen mit Vorschlag, Zahl der Angaben, Texte zu lang, unbekannte Zeichen, Merker, die sich nur lesen lassen |
| Feste Angaben | Held 0 bis 6, Nummern von Gesicht, Bild, Klang, Gegenstand, Talent und so weiter, falscher Vorsatz (`talente.` statt `gegenstände.`), eine Zahl, wo es Namen gibt (Talent, Zauber, Porträt, Bild, Klang …), außer bei der Blickrichtung, Text statt Zahl und umgekehrt, Platz einer Liste, Teilen durch 0, Platzhalter und Werte bei `format` |
| JSON | Schlüssel, Werte, Maße der Pläne, Grenzen wie 44 Türen |
| Stadt | `gebäude` im Skript steht im Stadtplan, Gebäude an einer Straße, Wegweiser aus `weg` im Stadtplan, `stelle` und `beginn` auf einer Straße. Gilt auch für Stadtpläne des Originals |
| Dungeon | Eingang, `stelle` und Treppenziel sind begehbar, `truhe` steht auf einer Truhe, Ebene vorhanden |
| Kampf | der Kampfplatz ist bekannt oder die Plätze sind genannt, niemand steht im Hindernis, auf einem anderen oder neben dem Brett |
| Aufrufe | `kampf`, `dungeon_betreten`, `versetze`, `versetze_stadt`, `auf_karte` und `kartenfeld` mit festen Zahlen zeigen auf etwas Vorhandenes |

### Hinweise

- Erreichbarkeit: Die Prüfung läuft die Karte vom Eingang aus in Gedanken ab, Feld für Feld und über Treppen. Was sie so nicht erreicht, meldet sie: Tür, Treppe, Truhe, `stelle`, Kampf. Türen und öffnende Wände (`G`) gelten als offen. Es bleibt ein Hinweis, weil das Skript die Gruppe auch mit `versetze` dorthin bringen kann.
- Ort ohne Verbindung zum Beginn, Kreuzung mit nur einem Weg, Wegweiser ohne Weg, Gebäude ohne Straße zum Wegweiser.
- Truhe ohne Eintrag im Skript, Kampf, den niemand beginnt, Kampf aus dem Original.
- Gebäude `sonder` ohne Block `gebäude`, Abenteuer ohne Beginn.
- Neue Version gegenüber `versionen.json`: Merker, deren Wert verloren geht, neue Merker ohne Umstellung, fehlende Orte und Dungeons. Bei gleicher Version und anderem Spielstand ist es ein Fehler, siehe [Version festhalten](docs/dsa-script/abenteuer-bauen.md#version-festhalten).
- Funktion, Merker oder Datei wird nicht benutzt, Zeile wird nie erreicht.
- `nutzung.json` veraltet.
- Ein Wert wird gesetzt, aber nie gelesen (meist ein Tippfehler), ein Merker wird nie gesetzt.
- `%s` oder `%d` in einem Text ohne `format`.
- Zwei Felder lange Tiere (Hund, Wolf, Tiger, Löwe) mit dem hinteren Feld im Hindernis.

### Was sie nicht findet

- Angaben, die erst beim Spielen entstehen, zum Beispiel `schaden held, 1` mit `held = -1`. Dann endet nur das laufende Ereignis, mit einer Meldung.
- Rätsel ohne Lösung, zu schwere Kämpfe. Dafür gibt es den [Lösungsweg](docs/dsa-script/abenteuer-bauen.md#durchspielen), der das Abenteuer automatisch durchspielt.
- Endlosschleifen. Im Spiel bricht eine nach 30 Millionen Anweisungen ohne Frage an den Spieler ab, mit Meldung.
- Alle Fehler auf einmal, wenn einer außerhalb eines Blocks steht. Fehler in Blöcken nennt sie bis zu 40 zusammen. Fehler im Zusammenspiel kommen erst, wenn die Sprache stimmt.

## Für die Arbeit an der Sprache

- **Wo was steht:** `Nativ/abenteuer/skript.c` übersetzt und führt aus, `daten.c` liest JSON, `pruefung.c` prüft das Zusammenspiel, `befehle.txt` nennt alle Befehle. Aus `befehle.txt` entstehen `skript_tabellen.c`, `befehle.md`, `namen.md` und das Ende von `intern.md` mit `python Nativ/tools/skript_tabellen.py`.
- **Öffentliche Schnittstelle:** so wenig wie möglich, nur was ein neues Abenteuer braucht. Anderes mit `!` kennzeichnen, es steht dann nur in [intern.md](docs/dsa-script/intern.md). Vor jeder Änderung [versionen.md](docs/dsa-script/versionen.md) und „Die Schnittstelle ändern“ in `intern.md` lesen.
- **So früh wie möglich prüfen:** Was beim Laden feststeht, gehört in die Prüfung beim Laden, nicht erst in den Ablauf. Sicher falsch ist ein Fehler, nur verdächtig ist ein Hinweis.
- **Jede neue Regel** bekommt einen Fall in `test/abenteuer/pruefung.mjs` und darf in der Schicksalsklinge keinen Fehler melden. Meldet sie dort einen, ist meist die Regel falsch.
- **Karten** liest `pruefung.c` so, wie das Spiel sie sieht. Deshalb gilt dieselbe Regel für eigene und für Originalkarten.
- **Die Sprache beschreibt das Abenteuer, nicht das Spiel von heute:** Grenzen des alten Codes, etwa vier Hausformen, ein Byte je Gegenstand in Truhen oder 20 Einträge in einer Auswahl, gehören nicht in die Sprache. Das Skript darf mehr verlangen. Kann das Spiel es noch nicht, meldet die Prüfung einen **Hinweis**, und das Spiel nimmt einen Ersatz, zum Beispiel wieder die erste Hausform. Es gibt keinen Fehler und keinen Absturz. Später kann das Spiel aufholen, ohne dass sich ein Abenteuer ändert.
- **Quelle/** bleibt unberührt, wenn es anders geht. Das Werkzeug schaltet die Prüfung deshalb mit der Umgebungsvariablen `DSA_PRUEFEN` ein und nicht mit einem neuen Schalter im Spiel.

Tests nach einer Änderung, alle müssen BESTANDEN melden:

```
python test/abenteuer/bauen.py
node test/abenteuer/pruefe.mjs --sprache
node test/abenteuer/pruefe.mjs --daten
node test/abenteuer/pruefe.mjs --pruefung
node test/abenteuer/pruefe.mjs --umstellung
node abenteuer/spielen.mjs test/abenteuer/bausteine     # ebenso muehle, vorlage, sonnenkoenig, suedweg
node abenteuer/pruefen.mjs
```

## Eignung für KI

Versuch vom 15.12.2026: Ein Sprachmodell (Sonnet) bekam nur diese Anleitung und eine Geschichte von einer Seite (Dorf, Feilschen, Weg mit Fund, Kreuzung, zwei Ebenen, drei Lösungen, Frist, neue Version). Andere Abenteuer und den C-Code durfte es nicht lesen.

| Frage | Ergebnis |
|---|---|
| Übersetzt es sich? | ja, im ersten Anlauf ohne Fehler, rund 170 Zeilen Skript und zwei Karten |
| Ist es lösbar? | ja, automatisch durchgespielt: mit Wein, nachts geschlichen, zu spät gekommen |
| Was war falsch? | ein Fehler in der Handlung: Die alte Frau verriet ihren Hinweis, bevor man bezahlte. So etwas findet kein Werkzeug, nur Lesen oder Spielen |
| Was fehlte? | Probe der Gruppe, Abgeben, Bezahlen, Stunde, Tage zählen. Gibt es jetzt |
| Was musste es raten? | Dukaten in Hellern, Uhrzeit, wie weit `zurück` reicht, ob `ankunft` noch einmal läuft. Steht jetzt in der Anleitung |
| Konnte es sich selbst prüfen? | nur die Form, nicht die Lösbarkeit. Dafür gibt es jetzt `loesung.json` und `test.json` |

Das Abenteuer liegt in `abenteuer/muehle/`, umgestellt auf die neuen Bausteine und in der Handlung korrigiert.

Einschränkung: ein Modell, eine Geschichte, ein Durchlauf. Nicht erprobt sind lange Abenteuer über mehrere Dateien und ein Versuch mit den neuen Bausteinen.

Regeln, die daraus folgen: Einheiten nie als nackte Zahl verlangen (`dukaten(15)` statt 1500). Ein Befehl je Absicht (`bezahle` statt `geld` prüfen und abziehen). Was nur beim Spielen auffällt, muss sich ohne Spieler prüfen lassen.

## Bausteine aus der Schicksalsklinge

Ihre Skripte wurden am 15.12.2026 auf Wiederholungen durchgesehen.

| Muster im Original | Stand |
|---|---|
| Schleife über sieben Plätze mit Prüfung auf lebend und Gruppe | `für jeden held` |
| einer schafft die Probe | `gruppenprobe`, `gruppenprobe_eigenschaft`, `bester_held` |
| Geld prüfen und abziehen (Fähre, Läden) | `bezahle` |
| Gegenstand suchen und wegnehmen | `nimm_gruppe` |
| Kräuterplatz, Jagdplatz | `kräuter_suchen`, `vorräte_suchen` |
| Furt, Fähre, Hindernis: umkehren | `umkehren` |
| „schon gesehen“-Merker je Stelle | `stelle … einmal` |
| Rastplatz am Weg | `rastplatz rastplätze.kräuter`, die Frage stellt das Skript selbst. Herberge am Weg ist offen |
| Begleiter mit eigenen Werten | `begleiter` mit `begleiter_kommt` |
| Wasserfass, Leiche durchsuchen, Grube mit Seil | bleiben innen. `stelle … einmal` mit `beute_text` und `grube` reicht |

Die Skripte der Schicksalsklinge bleiben, wie sie sind: Sie müssen Zufallszahl für Zufallszahl dem Original gleichen.

## Gegenstände über Abenteuer hinweg

**Gebaut am 16.12.2026**, alle fünf Punkte. Beschrieben in [sprache.md](docs/dsa-script/sprache.md#gegenstände-über-abenteuer-hinweg), geprüft mit `test/abenteuer/uebergabe` (Gruppe aus `test/abenteuer/bausteine`) und im Browser mit Al'Anfa und der Mühle. Abweichend vom Plan: Das Kürzel kommt ohne Angabe aus dem Titel, nicht aus dem Ordner, und das Bild reist als PNG-Datei, nicht umgewandelt. Ziel war: Ein Held bringt einen eigenen Gegenstand, etwa das Feuerauge aus Al'Anfa, in ein anderes Abenteuer mit, und dort funktioniert er.

**Grundsatz:** Namen gelten überall, Nummern nur in einem Spielstand. Der Gegenstand reist mit einem Steckbrief. Was er bewirkt, entscheidet das Abenteuer, in dem er gerade ist.

1. **Kürzel und volle Namen.** Jedes eigenständige Abenteuer hat ein Kürzel, ohne Angabe der Name seines Ordners: `kürzel al_anfa`. Ein eigener Gegenstand heißt dann überall `al_anfa.feuerauge`, im eigenen Skript reicht weiter `gegenstände.feuerauge`.
2. **Nummern beim Laden.** Der Spielstand führt eine Tabelle „Nummer = voller Name, Steckbrief“. Beim Laden vergibt das Spiel die Nummern neu und stellt Helden und Truhen um. Damit dürfen eigene Gegenstände im Skript auch umsortiert oder entfernt werden. Truhen eigener Abenteuer speichern Gegenstände nicht mehr als ein Byte, sodass auch eigene hineinpassen. Die Truhen der Schicksalsklinge bleiben, wie sie sind, weil sie im Spielstand des Originals stehen.
3. **Heldenübergabe.** Am Ende eines Abenteuers (`abenteuer_ende`) schreibt das Spiel die Gruppe in eine Datei neben die Spielstände. Darin stehen die Helden und zu jedem eigenen Gegenstand sein Steckbrief: voller Name, Anzeigename, Artikel, Vorbild, Gewicht, Preis und das eigene Bild. Ein anderes Abenteuer bietet beim Start „Helden übernehmen“ an. Das abgebende Abenteuer muss dafür nicht mehr vorhanden sein.
4. **`kennt`.** Ein Abenteuer nennt fremde Gegenstände, auf die es reagiert: `kennt al_anfa.feuerauge`. Danach gehen `gegenstände.al_anfa.feuerauge`, `bei gegenstand_benutzt` und alle Befehle mit Gegenständen. Unbekannte fremde Gegenstände bleiben gewöhnliche Gegenstände nach ihrem Vorbild. Das Skript des abgebenden Abenteuers läuft nie mit, ein Nur-Ressourcen-Laden gibt es bewusst nicht, weil Merker, Orte und Ereignisse zweier Abenteuer kollidieren würden.
5. **Eigene Gegenstandsbilder.** In `ressourcen.json` unter `"gegenstände"`: PNG mit 16×16 Bildpunkten. Das Spiel bildet sie auf die 32 Farben der Gegenstandsbilder ab. Das Bild reist im Steckbrief mit.

Probe: Al'Anfa beginnen, das Feuerauge bekommen, das Abenteuer beenden und mit derselben Gruppe die Mühle beginnen. Das Feuerauge muss im Gepäck liegen und mit seinem Bild zu sehen sein.

## Was wir gelernt haben

- **Lösung und Tests trennen:** `loesung.json` ist nur der kürzeste Weg zum Sieg, ohne Prüfungen, sein Ende prüft das Werkzeug selbst. Was dabei geschehen muss, steht in `test.json`. Speichern und Laden gehört in keine von beiden, das Werkzeug macht es nach jedem Schritt.
- **Der Spielstand findet alles unter Name oder Nummer:** Deshalb hält `versionen.json` genau diese Namen fest, nicht Funktionen oder Texte. Eine wiederverwendete Kampfnummer ist gefährlicher als ein entfernter Kampf.
- **Talente und Zauber zählen:** Der Übersetzer kennt jeden Namen wie `talente.klettern` ohnehin, darum zählt er nebenbei mit (`skript_nutzung()`). In der Schicksalsklinge stimmt die Zählung mit einer Textsuche überein: 20 Talente, 7 Zauber. Wildnisleben (44), Sinnesschärfe (33) und Orientierung (22) kommen am häufigsten vor, 17 Talente nach dieser Zählung nirgends, weder im Abenteuer noch im Grundspiel, darunter Reiten, Tanzen, Lügen und Menschenkenntnis. Ob das Grundspiel sie über Umwege nutzt, ist nicht geprüft. Daraus abgeleitet: zehn Basistalente für Reise, Dungeon und Lager (`BASIS` in `abenteuer/nutzung.mjs`).
- **Gruppen fester Namen in der Mehrzahl:** `talente.klettern`, `gegenstände.seil`, `gesichter.ritter`, auch die inneren (`orte.thorwal`, `kämpfe.…`). Eine Gruppe ist eine Aufzählung, und der Befehl `gesicht` heißt so nicht mehr wie seine Gruppe. Die alte Einzahl meldet der Übersetzer mit dem neuen Namen (Tabelle in `unbekannt()` in `skript.c`). Meldungen zeigen die Gruppe in der Schreibweise ohne Umlaute (`gegenstaende.seil`), weil das Spiel Namen so vergleicht.
- **Ohne Spielstand keine Helden:** Wer im eigenen Abenteuer beim Start im Lademenü „Keinen“ wählt oder abbricht, lief früher mit leerer Gruppe herum. Im Original ist das Absicht, dort stellt man die Gruppe im Tempel zusammen. Jetzt fragt das Spiel erneut (`load_game_state()` in `Quelle/seg026.c`, nur vor Spielbeginn).
- **Musik:** `musik musikstücke.kampf` ruft `set_audio_track()` des Grundspiels, nur für die 12 Musikstücke (`bf_musik` in `skript_befehle.c` lässt andere Nummern aus Variablen still fallen). Das Grundspiel wechselt danach weiter selbst, beim Betreten von Haus, Stadt, Dungeon oder Kampf. Eine eigene Musik je Ort bräuchte eine neue Frage an das Abenteuer an diesen Stellen, eigene Musikdateien den Weg über gleichnamige Dateien im Abenteuerordner. Beides gibt es noch nicht.
- **Ergänzen statt ersetzen:** Eigene Bilder und Porträts bekommen in `ressourcen.json` einen eigenen Namen und Nummern hinter denen des Spiels. Alle 36 Ortsbilder liegen in einer Datei (`ANIS`), Ersetzen über eine gleichnamige Datei hätte alle auf einmal getroffen. Das Spiel lädt ein eigenes Bild an genau den Stellen, wo es sonst seins lädt (`load_ani()` in `Quelle/seg027.c`, `load_in_head()` in `Quelle/seg026.c`), und baut daraus im Speicher dasselbe Format. Der Übersetzer kennt die Namen, weil er `ressourcen.json` vor den Skripten liest (`daten_ressourcen()`). Ausprobiert in Al'Anfa: Tempel des Boron und Porträt von Gubbruz, im Browser in PC- und Handygröße.
- **Bildersatz je Stadt:** Die Stadtbilder lädt das Spiel nur, wenn es eine Stadt neu vorbereitet (`prepare_town_area()` in `Quelle/seg028.c`). Damit ein eigener Satz greift, lädt es jetzt auch neu, wenn die neue Stadt einen anderen Satz hat (`abenteuer_stadtbilder_wechsel()`). Die Farben von Gebäuden und Himmel übernimmt das Original nur tagsüber, und am Morgen blendet es zu `TOWNPAL.DAT`. Diese Datei ist genau die Farbtabelle von `TFLOOR2.NVF` und `TDIVERSE.NVF` (gemessen). Bei einem Wechsel des Satzes schreibt das Spiel deshalb dessen Farben dorthin. Die Dateien finden sich über `welt_dateiname()` im Unterordner. Für den Wechsel mitten in der Stadt fragt `do_town()` (`Quelle/seg066.c`) bei jedem Schritt den Block `bilder` des Orts, nur wenn es ihn gibt. Ändert sich die Antwort, gilt die Stadt als nicht vorbereitet und lädt neu. Ein eigener Befehl wäre einfacher gewesen, hätte aber im Spielstand nicht gehalten: Die Antwort hängt jetzt an Merkern, die ohnehin gespeichert werden.
- **Eigene Landkarte:** Alle Stellen, die die Landkarte zeigen (Reise, Kreuzung, Hafen, Wegweiser), lesen sie über `load_map()` in einen Puffer. Danach ersetzt `welt_karte()` Bild und Farben, wenn `ressourcen.json` eine `karte` nennt. Farbe 28 bleibt das Rot des Spiels, damit Reisespur und Ortspunkte weiter stimmen.
- **Eigene Gegenstände hinter denen des Spiels:** Das Spiel hatte Platz für genau 254 Gegenstände, dazu Tabellen in derselben Größe (Artikel, Marktsaldo). Im neuen Bau ist der Platz 254 + 64 (`ITEM_ID__PLATZ` in `Quelle/common.h`), der Borland-Bau bleibt bei 254. Ein eigener Gegenstand ist eine Kopie seines Vorbilds mit eigenem Namen, Gewicht, Preis und Artikel (`abenteuer_gegenstaende()` in `welt.c`). Benutzen läuft für ihn nie in den Code des Vorbilds, sondern ins Skript (`use_item()`, `seg107.c`). Truhen speichern Gegenstände in einem Byte mit 0xff als Ende, darum gehen eigene dort noch nicht.
- **Eigene Begleiter auf dem Platz einer Vorlage:** Ein Begleiter ist im Spiel ein vollständiger Heldensatz in einer Datei (`ARCHIVE_FILE_NPCS` + 0 bis 5), der Spielstand sichert ihn dorthin zurück (`save_npc()`). Eine neue Nummer hätte auf fremde Dateien geschrieben. Darum lädt `begleiter_kommt` die Vorlage und schreibt beim ersten Mal Name, Porträt und Werte darüber. Ob er schon einmal da war, erkennt es am Namen in der Datei. Ohne passende Abenteuerpunkte stieg er sofort eine Stufe auf, das zeigte erst der Blick in den Browser.
- **Eigene Monster hinter MONSTER.DAT:** Die Werte stehen im Spiel als Satz mit Würfelvorlagen (`n << 12 | art << 8 | fest`, `dice_template()`), das Skript schreibt sie als `3W6+4`. Eigene Monster bekommen die Nummern ab 79, der Speicher dafür liegt außerhalb des Kampfpuffers. Das Geschlecht der Namen lädt das Spiel aus der EXE in eine Tabelle mit 78 Plätzen, die nicht wachsen kann. Darum fragt `seg096.c` für eigene Monster das Abenteuer. `gs_known_monsters` im Spielstand hat ebenso 78 Plätze, ein eigenes Monster zählt dort als sein Vorbild.
- **Textfenster unterwegs mittig:** Auf der Karte verschiebt `g_basepos_x/y` alles für Uhr und Namensschild um bis zu 80 Punkte (`set_town_marker_and_textbox()`). Die Schicksalsklinge setzt sie in `TRV_event()` auf 0. Eigene `stelle` am Weg, `ankunft` an einer Kreuzung und `bei reise_begegnung` taten das nicht: Der Dialog der Alten an der Kreuzung der Mühle stand halb außerhalb des Bilds. Jetzt setzt `skript_abenteuer.c` (`mittig()`) die Lage für diese Blöcke auf 0 und danach zurück.
- **Gelände liegt am Weg, nicht auf der Karte:** Das Spiel liest die Landkarte nie aus. Ein Weg hat Tempo, Begegnungen je Tag und Überfälle je Tag (`struct_land_route`), dazu eine Landschaft 0 bis 7 für die Zufallsbegegnungen der Schicksalsklinge (`g_trv_route_landscape_type_table`, seg117). Die Werte von `gelände` sind die Mittel der Wege des Originals je Landschaft, gelesen aus `g_land_routes` in SCHICKM.EXE. Landschaft 1 sind die Küstenstraßen, 3 Wege durch Wald und Hügel, 4 das Bergland im Norden, 5 die Wege um Phexcaer und den Einsiedlersee, 6 Orkland und die Strecke Rybon–Thoss. Die Namen straße, wald, hügel, gebirge und wildnis sind unsere Deutung dieser Lage, geprüft sind nur die Zahlen. Die Begegnungen selbst (Jagden, Tiere) sind Skript der Schicksalsklinge. Eigene Abenteuer bekommen dort nur `bei reise_begegnung`. Ein Überfall ist der Kampf WILD8 mit 5 bis 10 Gegnern, gezeigt im Testlauf mit `überfälle 85` auf einem langen Weg.
- **Kein Namensraum für das Grundspiel:** `basis.talente.klettern` wäre länger und schützt vor nichts, eigene Namen dürfen feste ohnehin nicht verdecken. Ein Kürzel je Abenteuer (`muehle.dorf`) braucht es erst, wenn Abenteuer eigene Gegenstände bekommen oder eine Fortsetzung auf ein anderes zugreift.
- **`merker` und `variable`:** Merker stehen im Spielstand, Variablen nicht. In der Schicksalsklinge ist `variable g_...` Absicht, weil das Original diese Werte auch nicht speichert.
- **Dungeon ohne feste Kämpfe:** `DNG_fight()` prüft den ersten Eintrag der Kampfliste und schaut erst danach auf das Ende. Ist die Liste leer, liest es, was vorher im Puffer stand. Im Browser begann deshalb beim ersten Schritt in der Drehzelle von Al'Anfa ein fremder Kampf, im Testlauf nicht, weil dort der Puffer leer ist. Jetzt bricht die Funktion bei leerer Liste gleich ab (`seg076.c`). Die Dungeons des Originals haben alle feste Kämpfe, dort ändert sich nichts. Das zeigen der Vollvergleich und der Vergleich mit dem C-Code.
- **`springe` gleich nach `dungeon_betreten`:** Im selben Block ist der Dungeon noch nicht geladen. `springe` wollte trotzdem die Ebene wechseln und zeichnen und brach im Browser mit „memory access out of bounds“ ab. Jetzt setzt es in diesem Fall nur Ebene, Feld und Blick, geladen wird beim ersten Bild. Test „springe gleich beim Betreten“ in `test/abenteuer/bausteine`.
- **Schwarz in eigenen Ortsbildern:** Farbe 0 der Ortsbilder malt das Spiel auch um das Bild herum. Ein eigenes Bild, dessen erste Farbe Weiß war, machte den ganzen Rand weiß. Jetzt ist Farbe 0 immer Schwarz, ein eigenes Bild hat dafür höchstens 31 andere Farben. Gesehen im Browser bei Al'Anfa.
- **Ein Abenteuer aus vielen Räumen:** Al'Anfa Teil 3 legt jeden Gang auf eine eigene Ebene und verbindet sie mit `springe`. Der Block `bilder` im Dungeon gibt jeder Ebene ihr Aussehen. Das Prüfwerkzeug beendet `geh`, sobald eine `stelle` die Gruppe versetzt. So lassen sich auch Rutschen und verschlossene Türen durchspielen.

- **Kürzel aus dem Titel, nicht aus dem Ordner:** Zuerst kam das Kürzel aus dem Namen des Ordners. Im Browser und im Test heißt der aber immer `ABENTEUER`, so bekamen alle Abenteuer dasselbe Kürzel `abenteuer`. Der Titel steht dagegen überall gleich. Er wird erst in `vereinbarungen()` gelesen, die vollen Namen braucht es aber vorher, darum sucht `volle_namen()` die Zeile `abenteuer "…"` selbst.
- **Bild roh speichern:** Im Spielstand und in der Übergabe steht die PNG-Datei unverändert, umgewandelt wird bei jedem Laden. Wie das Spiel Bilder zeigt, darf sich so später ändern.
- **Spielstand über 64 KB:** Das Original kopierte jede Datei aus `TEMP/` mit 16 Bit Länge in einem Zug (`seg026.c`). Der neue Bau kopiert in Stücken mit voller Länge (`datei_kopieren()`), seitdem hat der eigene Spielstand keine feste Grenze mehr. Gebaut im eigenen Worktree, weil im Hauptordner gleichzeitig an etwas anderem gearbeitet wurde. Ein erster Testversuch mit Abschneiden beim Speichern bestand trotzdem: Das Speichern meldete „SPEICHERFEHLER“, das Laden fand keinen Stand, und der Vergleich sah den alten Zustand im Speicher. Jetzt bricht das Durchspielen bei „SPEICHERFEHLER“ ab (`speichern_laden` in `test/abenteuer/loesung.mjs`). Beide Proben, Abschneiden beim Speichern und beim Laden, lassen den Test jetzt fehlschlagen.
- **Farben der Gegenstandsbilder:** Alle Gegenstandsbilder teilen sich 31 feste Farben (`g_palette_unknown4`). Dunkelrot fehlt darin, ein dunkelrotes PNG wird rotbraun. `python abenteuer/bild.py gegenstand` zeigt vorher genau, was das Spiel daraus macht.
- **Die Truhen der Schicksalsklinge:** Beim Umbau auf 2 Bytes je Gegenstand liefen Truhen, deren Inhalt ein Merker des Spiels ist, ins Leere: Der neue Weg kennt nur eigene `inhalt`. Gefunden hat es der Vollvergleich (50 Abweichungen, nur Truhen). Jetzt nimmt `truhe_beute()` für Merker des Spiels wieder den alten Weg mit 1 Byte.
- **Grenzen des Spiels sind Hinweise:** Mehr als vier Hausformen schreibt die Sprache einfach hin (`"haus": 5`). Das Spiel von heute zeigt Form 1, die Prüfung sagt es als Hinweis (`daten_hinweis()`). So muss kein Abenteuer geändert werden, wenn das Spiel mehr kann.
- **`anzahl_gruppe` zählte Stapel, nicht Stücke:** Drei Proviantpakete auf einem Platz galten als eins, so rechnet das Original. Gefunden hat es erst der Test von `nimm_gruppe`. Jetzt zählen `anzahl_held` und `anzahl_gruppe` Stücke, die alte Zählung heißt `stapel_held` und `stapel_gruppe` und ist innen.
- **Kampfprüfung kam zu spät:** Das Spiel liest die Liste der Kämpfe erst beim ersten Kampf. Eine Prüfung an dieser Stelle merkt beim Start nichts. Jetzt läuft sie gleich nach dem Laden.
- **Wer sicher gehen will, baut den Fehler ein:** Aufgefallen ist das nur, weil ein absichtlich falsch gesetzter Gegner keine Meldung auslöste.
- **Erreichbarkeit ist nur ein Hinweis:** Das Original versetzt die Gruppe oft aus dem Skript. In der Schicksalsklinge meldet die Prüfung deshalb 33 Truhen, zu denen zu Fuß kein Weg führt. Das ist eine Auskunft, kein Fehler, und hält das Spiel nicht auf.
- **Truhen und Säulen betritt man nicht:** Das Spiel lässt die Gruppe davor stehen. Eine `stelle` dort läuft nie.
- **Hinweise finden auch Fehler des Originals:** „die Funktion … wird nie aufgerufen“ führte zu zwei Ereignissen, die im Original nie vorkommen (Fehler 464 und 465 in [docs/originalfehler.md](docs/originalfehler.md)). Seitdem ruft das Skript beide auf, `bei reiseereignis 146` ist der Kräuterplatz am Hjaldorval.
- **Ein Testabbruch nach harmloser Änderung kann ein alter Speicherfehler sein:** Mehr Speicher beim Laden ließ 251 Kampftests abbrechen. Ursache war ein Byte hinter dem Bildschirm im Port. Vorgehen: [docs/bauen-und-testen.md](docs/bauen-und-testen.md#speicherfehler-finden).
- **Bilder haben feste Farbbereiche:** Die 256 Farbnummern sind zwischen Szene, Porträts, Gegenständen, Kampf, 3D-Ansicht und Oberfläche aufgeteilt. Ein Bild mit Nummern außerhalb seines Bereichs zeigt falsche Farben. Gemessen wurde das an allen Bildern in `SCHICK.DAT`, nicht nur aus dem Code gelesen. Liste: [bilder.md](docs/dsa-script/bilder.md).
- **Feste Puffer statt geprüfter Größen:** Mehrere Bilddateien müssen genau so groß oder kleiner sein als im Original, das Spiel merkt einen Überlauf nicht. Darum soll die Prüfung bei PNG jede Abweichung als Fehler melden.
- **Stille Fehler sind die schlimmsten:** `schlüssel_da = 1` mit Tippfehler legte früher ohne Meldung einen neuen Wert an. Für eine KI, die nicht selbst spielt, ist das unauffindbar. Deshalb gibt es lieber einen Hinweis zu viel.
- **Nummern altern, Namen nicht:** Orte, Dungeons und Merker stehen im Spielstand mit Namen. Mit Nummern stand die Gruppe nach dem Einfügen eines Orts in der falschen Stadt.
- **Texte sind schon umgewandelt:** Ein Text im Skript liegt im Speicher in der Schrift des Spiels, also groß und mit anderen Umlauten. Wer ihn mit einem Namen vergleicht (`alter_wert`, `gebäude`), muss umrechnen.
- **Zwei Arten von Richtungen:** Im Kampf zählt das Spiel anders als auf der Karte. In JSON stehen deshalb überall die Wörter `nord`, `ost`, `süd`, `west`.

## Geprüft und ungeprüft

Geprüft am 15.12.2026: die Regeln mit absichtlich falschen Abenteuern (125 Fälle) und 128 Sprachfällen, alle Abenteuer ohne Fehler, ein alter Spielstand in einer neuen Version, die Schicksalsklinge unverändert gegen die gespeicherten Vergleichswerte.

Ungeprüft: das Werkzeug unter Linux und macOS, die Prüfung im Windows- und Linux-Bau des Spiels.
