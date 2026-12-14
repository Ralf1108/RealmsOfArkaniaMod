# Skriptsprache

Ein Abenteuer besteht aus Textdateien mit der Endung `.abt` (UTF-8). Es beginnt immer in `start.abt`. Weitere Dateien lädt `start.abt` mit `lade "name"`. Fehler meldet das Spiel mit Datei und Zeile. Alle Befehle und Merker: [befehle.md](befehle.md). Alle Stellen, an denen das Spiel das Skript fragt: [ereignisse.md](ereignisse.md). Vollständiges Beispiel: [start.abt](../../abenteuer/sonnenkoenig/start.abt) des Wüstengrabs.

```
dsa_script 1.0
abenteuer "Der Silberhelm"

merker helm_weg

dungeon 4
  schritt
    wenn feld(ebene, x, y) = feld(0,5,11) und nicht helm_weg
      wenn janein("Im Staub liegt ein Helm. Mitnehmen?") und gib(gegenstand.silberhelm)
        helm_weg = 1
```

Nach jedem Schritt im Dungeon 4 läuft `schritt`. Auf Feld 5,11 der Ebene 0 fragt das Spiel, ob die Gruppe den Helm nimmt.

## Regeln

- Blöcke entstehen durch Einrücken, wie in Python. `#` beginnt einen Kommentar.
- Werte sind ganze Zahlen oder Texte. Ein Held ist eine Zahl: sein Platz 0 bis 6, -1 = keiner. Wahr ist alles außer 0.
- Texte stehen in `"..."`, `\n` trennt Zeilen. Die Schrift kennt nur Großbuchstaben, das Spiel wandelt beim Laden um. Höchstens 420 Zeichen. Möglich sind Zeichen, die das Spiel kennt, also auch Umlaute.
- In Namen sind `ä` und `ae`, `ö` und `oe`, `ü` und `ue`, `ß` und `ss` gleich: `würfle` = `wuerfle`.
- `2W6` würfelt. `=` vergleicht in Bedingungen, am Zeilenanfang setzt es.
- Befehle stehen ohne Klammern am Zeilenanfang (`schaden held, 2`) oder mit Klammern in Ausdrücken (`gib(5)`).

## Außerhalb von Blöcken

| Zeile | Bedeutung |
|---|---|
| `dsa_script 1.0` | **Pflicht**, einmal je Abenteuer: mit welcher Fassung der Schnittstelle es arbeitet, siehe [versionen.md](versionen.md) |
| `lade "thorwal"` | lädt `thorwal.abt` aus demselben Ordner |
| `merker leben = held.le` | kürzerer Name für einen Merker des Spiels |
| `abenteuer "Titel"` | macht das Abenteuer eigenständig, siehe [abenteuer-bauen.md](abenteuer-bauen.md) |
| `ort`, `kreuzung`, `weg` | eigene Welt, siehe [welt.md](welt.md) |
| `beginn ort, x, y, blick` | kurze Form: auf der Straße, mit Datum und Uhrzeit des Originals |
| `beginn stadt, ortsart, nummer, x, y, x_davor, y_davor, blick, stunde, wochentag, tag, monat, jahr` | Anfangslage eines neuen Spiels |
| `wegweiser ort.prem, 3 [, wege]`, `hafen ort.prem, 4 [, wege]` | Nummer im Ort und Nummern der Wege. Ohne Wege gilt die nächste Liste der Spieldatei, deshalb dann alle in der Reihenfolge des Originals. `wegweiser` oder `hafen` im Skript ersetzen die ganze Liste |
| `merker harun`, `merker tuer[4] = 1, 2` | eigener Merker, steht im Spielstand (nur eigenständige Abenteuer, -32768 bis 32767) |
| `zahl preis = 20` | fester Wert |
| `variable tuer = 0`, `variable liste[4] = 1, 2` | eigene Variable, gilt bis zum Beenden des Spiels, wird **nicht** gespeichert |
| `inhalt kiste = gegenstand.seil, 5` | Inhalt einer eigenen Truhe |
| `funktion name(a, b)` | eigener Befehl, Ergebnis mit `zurück` |
| `dungeon grab "grab"` | eigener Dungeon mit Namen und Dateiname. Block mit `eingang ebene,x,y, blick`, `bilder holz/marmor/stein`, `abblenden`, `schritt`, `kampftext (kampf)` `truhe ebene,x,y` und `stelle ebene,x,y` |
| `bei ereignis [nummer] [(angaben)]` | jede andere Stelle, an der das Spiel das Abenteuer fragt |

`nutzt`, `abenteuer`, `ergänzt` und `lade` stehen nur in `start.abt` und gelten für alle Dateien. `dsa_script` muss dort stehen. Weitere Dateien dürfen die Zeile wiederholen, dann muss die Fassung gleich sein.

Die Reihenfolge ist egal, auch über Dateien hinweg. Die Ereignisse für `bei` stehen mit Angaben und Ergebnis in [ereignisse.md](ereignisse.md). Steht eine Nummer dabei, gilt der Block nur dafür. Ohne Nummer gilt er für alle übrigen und bekommt die Nummer als erste Angabe.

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
dsa_script 1.0
abenteuer "Die Kiste"

inhalt kiste = gegenstand.seil, gegenstand.heiltrank

dungeon 4
  truhe 1,5,8
    schloss 3
    öffnen dietrich
    falle gift
    inhalt kiste
    geld 500
```

Alle Angaben sind freiwillig: `schloss` (Erschwernis oder Schlüssel), `ap`, `geld`, `proviant`, `inhalt`. `öffnen` und `falle` nehmen ein fertiges Teil (Liste am Ende von [befehle.md](befehle.md)) oder einen eigenen Block. `beute` ist ein eigener Block statt `inhalt`.
