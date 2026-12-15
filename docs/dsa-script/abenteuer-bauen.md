# Ein eigenes Abenteuer bauen

Ein Abenteuer ist ein Ordner mit Skripten und Dateien. Kein C, kein Neubau des Spiels. Vorbild: [abenteuer/sonnenkoenig/](../../abenteuer/sonnenkoenig/) (ein Dungeon, zwei Ebenen, drei Kämpfe, ein Rätsel) und [abenteuer/suedweg/](../../abenteuer/suedweg/) (eigene Stadt, eigene Wege).

## Aufbau des Ordners

| Datei | Inhalt |
|---|---|
| `start.abt` | **Pflicht**, der Einstieg: Fassung, Titel, Beginn. Kleine Abenteuer stehen ganz darin |
| weitere `*.abt` | Teile größerer Abenteuer. `start.abt` lädt sie mit `lade "name"` |
| `*.json` | Stadtpläne, Dungeonkarten und Kämpfe, siehe [daten.md](daten.md) |
| `*.NVF` | freiwillig: eigene Wandbilder, siehe [daten.md](daten.md#bilder) |

Mehr braucht es nicht, auch keinen Übersetzungsschritt. Das Spiel prüft alles beim Start und nennt Fehler mit Datei und Zeile.

## start.abt

```
dsa_script 1.0
abenteuer "Der Südweg"

lade "thorwal"          # thorwal.abt
lade "flomersheim"      # flomersheim.abt
```

- Fassung, `nutzt`, Titel, `ergänzt` und `lade` stehen hier und gelten für alle Dateien.
- Andere Dateien dürfen `dsa_script` wiederholen. Eine abweichende Fassung ist ein Fehler, das Abenteuer lädt dann nicht.
- Namen aus einer Datei gelten in allen. Die Reihenfolge ist egal.
- Liegt eine `.abt` im Ordner, die niemand lädt, meldet das Prüfwerkzeug einen Hinweis. Fehlt eine genannte, startet das Spiel nicht.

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
node abenteuer/pruefen.mjs abenteuer/sonnenkoenig
```

Prüft Skripte, Karten, Kämpfe und ihr Zusammenspiel, ohne zu spielen. Nach jeder Änderung aufrufen. Was es findet: [dsa-script.md](../../dsa-script.md#die-prüfung).

```
node test/abenteuer/pruefe.mjs --loesung --abenteuer abenteuer/sonnenkoenig
```

Spielt den Lösungsweg aus `test/abenteuer/loesung.mjs` durch: läuft, öffnet Türen und Truhen, antwortet, speichert und lädt. Neues Abenteuer: dort einen Weg ergänzen.

## Stolperstellen

- Ein Text passt bis 420 Zeichen in ein Fenster, mehr meldet das Spiel beim Laden als Fehler.
- Die Schrift hat nur Großbuchstaben. Klein geschriebene Texte wandelt das Spiel selbst um, „ und “ werden zu seinen Anführungszeichen.
- Eigene Merker und `inhalt` haben zusammen 349 Bytes Platz (Merker 2 je Wert, Inhalt 1 je Gegenstand). Ändern sich Namen, Zahl oder Reihenfolge, beginnen sie beim Laden alter Spielstände wieder mit den Anfangswerten.
- Höchstens 15 Dungeons und 52 Orte, alle mit eigenen Namen, siehe [welt.md](welt.md).
- Wandbilder: 58 Stück in den Maßen des ersetzten Satzes (`bilder.py`, Liste `MASSE`). Sie dürfen größer sein als die des Spiels.
- Die Startgruppe hat schon Ausrüstung dabei, zum Beispiel volle Wasserschläuche.
