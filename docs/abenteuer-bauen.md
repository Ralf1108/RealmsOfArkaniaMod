# Ein eigenes Abenteuer bauen

Ein Abenteuer ist ein Ordner mit Skripten und Dateien. Kein C, kein Neubau des Spiels. Vorbild: [abenteuer/sonnenkoenig/](../abenteuer/sonnenkoenig/) (ein Dungeon, zwei Ebenen, drei Kämpfe, ein Rätsel).

## Aufbau des Ordners

| Datei | Inhalt |
|---|---|
| `*.abt` | Ereignisse, Gespräche, Truhen und alle Texte, siehe [skriptsprache.md](skriptsprache.md) |
| `quelle/dungeon*.toml` | Karten, Türen, Treppen, Kämpfe in lesbarer Form |
| `quelle/bilder.py` | freiwillig: malt eigene Wandbilder |
| `F061.DNG`, `.DDT`, `.DTX`, `KAEMPFE.LST`, `MARBLESL.NVF` | daraus erzeugt, nicht von Hand ändern |

```
python Nativ/tools/paket_bauen.py abenteuer/sonnenkoenig
```

Danach liegt alles im Format des Spiels neben den Skripten. Fehler auf der Karte (Treppe ohne Ziel, Kampf in der Wand) meldet das Werkzeug.

**Dateivorrang:** Jede Datei im Ordner, die heißt wie eine Datei in `SCHICK.DAT`, ersetzt sie. So lassen sich auch Stadtkarten, Gesichter oder Musik austauschen (nur Dungeon, Kämpfe und Wandbilder sind ausprobiert). `KAEMPFE.LST` ersetzt einzelne Kämpfe.

## Eigenständig oder Ergänzung

Mit der Zeile `abenteuer "Titel"` im Skript ist das Abenteuer eigenständig:

- Die Handlung der Schicksalsklinge ist abgeschaltet.
- Beim Start fragt das Spiel „Neu beginnen“ oder „Spielstand laden“. Neu beginnt die Gruppe aus `START___.GAM`, dann läuft `bei neues_spiel`.
- Spielstände liegen getrennt in `SPIELSTAND/<Ordnername>` im Spielordner.
- `merker name` legt eigene Merker an, die im Spielstand stehen.

Mit der Zeile `ergänzt "schicksalsklinge"` ändert der Ordner nur einzelne Teile der Schicksalsklinge. Sie wird zuerst geladen und muss im Nachbarordner, im Spielordner oder beim Programm unter `abenteuer/` liegen. Beispiel: `test/abenteuer/ergaenzung/`.

Ohne beide Zeilen läuft der Ordner als Hauptspiel mit den normalen Spielständen. Das nutzt nur die Schicksalsklinge selbst.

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
- Dateinummer und Dungeonnummer hängen zusammen: `F061` ist Dungeon 4. Die Zuordnung steht in `g_fnames_v302de`.
- Wandbilder: 58 Stück in den Maßen des ersetzten Satzes (`bilder.py`, Liste `MASSE`). Sie dürfen größer sein als die des Spiels.
- Die Startgruppe hat schon Ausrüstung dabei, zum Beispiel volle Wasserschläuche.
