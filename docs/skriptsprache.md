# Skriptsprache

Ein Abenteuer besteht aus Textdateien mit der Endung `.abt` (UTF-8). Das Spiel lädt beim Start alle aus einem Ordner und übersetzt sie. Fehler meldet es mit Datei und Zeile. Alle Befehle und Merker: [skript-befehle.md](skript-befehle.md). Alle Stellen, an denen das Spiel das Skript fragt: [skript-ereignisse.md](skript-ereignisse.md). Vollständiges Beispiel: [dng04_wolfshoehle.abt](../abenteuer/schicksalsklinge/dng04_wolfshoehle.abt).

```
merker helm_weg = gs_dng04_helmet_flag

dungeon 4
  schritt
    wenn feld(ebene, x, y) = feld(0,5,11) und nicht helm_weg
      wenn janein(text(7)) und gib(gegenstand.silberhelm)
        helm_weg = 1
```

Nach jedem Schritt im Dungeon 4 läuft `schritt`. Auf Feld 5,11 der Ebene 0 fragt das Spiel mit Text 7 aus der Ortsdatei, ob die Gruppe den Helm nimmt.

## Regeln

- Blöcke entstehen durch Einrücken, wie in Python. `#` beginnt einen Kommentar.
- Werte sind ganze Zahlen oder Texte. Ein Held ist eine Zahl: sein Platz 0 bis 6, -1 = keiner. Wahr ist alles außer 0.
- Texte stehen in `"..."`, `\n` trennt Zeilen. Die Schrift kennt nur Großbuchstaben, das Spiel wandelt beim Laden um. Höchstens 420 Zeichen. Möglich sind Zeichen, die das Spiel kennt, also auch Umlaute.
- `2W6` würfelt. `=` vergleicht in Bedingungen, am Zeilenanfang setzt es.
- Befehle stehen ohne Klammern am Zeilenanfang (`schaden held, 2`) oder mit Klammern in Ausdrücken (`gib(5)`).

## Außerhalb von Blöcken

| Zeile | Bedeutung |
|---|---|
| `merker helm = gs_...` | eigener Name für einen gespeicherten Merker des Spiels |
| `abenteuer "Titel"` | macht das Abenteuer eigenständig, siehe [abenteuer-bauen.md](abenteuer-bauen.md) |
| `ergänzt "schicksalsklinge"` | lädt zuerst dieses Abenteuer. Gleiche Ereignisse, Truhen und Dungeons ersetzen dort die alten |
| `beginn stadt, ortsart, nummer, x, y, x_davor, y_davor, blick, stunde, wochentag, tag, monat, jahr` | Anfangslage eines neuen Spiels |
| `wegweiser ort.prem, 3 [, wege]`, `hafen ort.prem, 4 [, wege]` | Nummer im Ort und Nummern der Wege. Ohne Wege gilt die nächste Liste der Spieldatei, deshalb dann alle in der Reihenfolge des Originals. `wegweiser` oder `hafen` im Skript ersetzen die ganze Liste |
| `merker harun`, `merker tuer[4] = 1, 2` | eigener Merker, steht im Spielstand (nur eigenständige Abenteuer, -32768 bis 32767) |
| `zahl preis = 20` | fester Wert |
| `variable tuer = 0`, `variable liste[4] = 1, 2` | eigene Variable, gilt bis zum Beenden des Spiels, wird **nicht** gespeichert |
| `inhalt kiste = gegenstand.seil, 5` | Inhalt einer eigenen Truhe |
| `funktion name(a, b)` | eigener Befehl, Ergebnis mit `zurück` |
| `dungeon 4` | Block mit `eingang ebene,x,y, blick`, `bilder holz/marmor/stein`, `abblenden`, `schritt`, `kampftext (kampf)` und `truhe ebene,x,y` |
| `bei ereignis [nummer] [(angaben)]` | jede andere Stelle, an der das Spiel das Abenteuer fragt |

Die Reihenfolge ist egal, auch über Dateien hinweg. Die Ereignisse für `bei` stehen mit Angaben und Ergebnis in [skript-ereignisse.md](skript-ereignisse.md). Umlaute sind erlaubt (`bei gespräch_schritt 6 (person, zustand)`). Steht eine Nummer dabei, gilt der Block nur dafür. Ohne Nummer gilt er für alle übrigen und bekommt die Nummer als erste Angabe.

## In Blöcken

| Anweisung | Bedeutung |
|---|---|
| `wenn` … `sonst wenn` … `sonst` | Bedingung |
| `für i von 0 bis 6` | Schleife, beide Grenzen gehören dazu |
| `solange bedingung` | prüft vor jedem Durchlauf |
| `wiederhole` … `bis bedingung` | prüft nach jedem Durchlauf |
| `abbruch`, `weiter` | Schleife verlassen, nächster Durchlauf |
| `name = wert` | setzt einen Merker oder legt einen Wert an, der bis zum Ende des Blocks `schritt`, `funktion` usw. gilt |
| `zurück wert` | beendet den Block |
| `nichts` | tut nichts, für leere Blöcke |

Rechnen: `+ - * / %`, Vergleiche `= != < > <= >=`, Verknüpfung `und oder nicht`. `(name := wert)` setzt mitten in einer Bedingung. `wahl(bedingung, dann, sonst)` wählt einen Wert, nur der passende Teil wird berechnet.

## Truhen

```
  truhe 1,5,8
    schloss 3
    öffnen dietrich
    falle gift
    inhalt gs_dng01_chest1_content
    geld 500
```

Alle Angaben sind freiwillig: `schloss` (Erschwernis oder Schlüssel), `ap`, `geld`, `proviant`, `inhalt`. `öffnen` und `falle` nehmen ein fertiges Teil (Liste am Ende von [skript-befehle.md](skript-befehle.md)) oder einen eigenen Block. `beute` ist ein eigener Block statt `inhalt`.

## Technik

- `skript.c` übersetzt in einfache Anweisungen für einen Stapelrechner. Das Laden dauert Millisekunden.
- Neuer Befehl: eine Zeile in `Nativ/abenteuer/befehle.txt`, dann `python Nativ/tools/skript_tabellen.py`. Das erzeugt Tabelle und Beschreibung.
- Ordner: `--abenteuer ORDNER`, sonst Umgebungsvariable `DSA_ABENTEUER`, sonst `ABENTEUER` im Spielordner, sonst `abenteuer/schicksalsklinge`. Was im Skript fehlt, beantwortet bei `ergänzt` das untere Abenteuer, sonst das Grundverhalten.
- Ein Fehler beim Laden beendet das Spiel mit einer Meldung. Ein Fehler im Lauf beendet nur das laufende Ereignis.
