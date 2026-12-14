# Ein eigenes Abenteuer bauen

Ein Abenteuer ist ein Ordner mit Skripten und Dateien. Kein C, kein Neubau des Spiels. Vorbild: [abenteuer/sonnenkoenig/](../../abenteuer/sonnenkoenig/) (ein Dungeon, zwei Ebenen, drei Kämpfe, ein Rätsel).

## Aufbau des Ordners

| Datei | Inhalt |
|---|---|
| `*.abt` | Ereignisse, Gespräche, Truhen und alle Texte, siehe [sprache.md](sprache.md) |
| `quelle/dungeon*.toml` | Karten, Türen, Treppen, Kämpfe in lesbarer Form |
| `quelle/bilder.py` | freiwillig: malt eigene Wandbilder |
| `F061.DNG`, `.DDT`, `.DTX`, `KAEMPFE.LST`, `MARBLESL.NVF` | daraus erzeugt, nicht von Hand ändern |

```
python Nativ/tools/paket_bauen.py abenteuer/sonnenkoenig
```

Danach liegt alles im Format des Spiels neben den Skripten. Fehler auf der Karte (Treppe ohne Ziel, Kampf in der Wand) meldet das Werkzeug.

**Dateivorrang:** Jede Datei im Ordner, die heißt wie eine Datei in `SCHICK.DAT`, ersetzt sie. So lassen sich auch Stadtkarten, Gesichter oder Musik austauschen (nur Dungeon, Kämpfe und Wandbilder sind ausprobiert). `KAEMPFE.LST` ersetzt einzelne Kämpfe.

## Eigenständig oder Ergänzung

Jedes Abenteuer nennt einmal die Fassung der Schnittstelle: `dsa_script 1.0`, siehe [versionen.md](versionen.md).

Mit der Zeile `abenteuer "Titel"` im Skript ist das Abenteuer eigenständig:

- Die Handlung der Schicksalsklinge ist abgeschaltet.
- Beim Start fragt das Spiel „Neu beginnen“ oder „Spielstand laden“. Neu beginnt die Gruppe aus `START___.GAM`, dann läuft `bei neues_spiel`.
- Spielstände liegen getrennt in `SPIELSTAND/<Ordnername>` im Spielordner.
- `merker name` legt eigene Merker an, die im Spielstand stehen.

Einzelne Teile der Schicksalsklinge lassen sich auch ändern, statt ein neues Abenteuer zu bauen: [intern.md](intern.md).

## Starten

| Wo | Wie |
|---|---|
| Browser | Auswahl „Abenteuer“ auf der Startseite. `web/bauen_web.py` nimmt jeden Ordner aus `abenteuer/` mit |
| Windows, Linux | `--abenteuer ORDNER`, sonst Umgebungsvariable `DSA_ABENTEUER`, sonst `ABENTEUER` im Spielordner, sonst `abenteuer/schicksalsklinge` im Spielordner oder beim Programm |

## Testen

```
node test/abenteuer/pruefe.mjs --loesung --abenteuer abenteuer/sonnenkoenig
```

Spielt den Lösungsweg aus `test/abenteuer/loesung.mjs` durch: läuft, öffnet Türen und Truhen, antwortet, speichert und lädt. Neues Abenteuer: dort einen Weg ergänzen.

## Stolperstellen

- Ein Text passt bis 420 Zeichen in ein Fenster, mehr meldet das Spiel beim Laden als Fehler.
- Die Schrift hat nur Großbuchstaben. Klein geschriebene Texte wandelt das Spiel selbst um, „ und “ werden zu seinen Anführungszeichen.
- Eigene Merker und `inhalt` haben zusammen 349 Bytes Platz (Merker 2 je Wert, Inhalt 1 je Gegenstand). Ändern sich Namen, Zahl oder Reihenfolge, beginnen sie beim Laden alter Spielstände wieder mit den Anfangswerten.
- **Plätze:** Das Spiel hat 15 Dungeons (1 bis 15) und 52 Orte (1 bis 52) mit festen Dateinamen. Ein Abenteuer belegt diese Plätze mit eigenen Dateien, mehr gibt es nicht. Ausprobiert ist das nur für Dungeon 4, für Orte noch nicht.
- Dateinamen der Dungeonplätze: 1 = `SHIP`, 2 = `F046`, 3 = `F051`, 4 = `F061`, 5 = `F076`, 6 = `F094`, 7 = `F100`, 8 = `F108`, 9 = `F126`, 10 = `F129`, 11 = `F131`, 12 = `OBER`, 13 = `PREM`, 14 = `THORWAL`, 15 = `FINAL`. Dungeon 4 besteht also aus `F061.DNG`, `F061.DDT` und `F061.DTX`.
- Wandbilder: 58 Stück in den Maßen des ersetzten Satzes (`bilder.py`, Liste `MASSE`). Sie dürfen größer sein als die des Spiels.
- Die Startgruppe hat schon Ausrüstung dabei, zum Beispiel volle Wasserschläuche.
