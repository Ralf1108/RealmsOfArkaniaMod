# Realms of Arkania Mod

Fork des rekonstruierten Quelltexts von „Das Schwarze Auge 1: Die Schicksalsklinge“ (Upstream: MeowMuhMuhCow/schicksalsklinge).

**Ziel:** Das Spiel in ein schlankes Basissystem (Regeln, Kampf, Magie, Helden, Oberfläche) und ein Abenteuermodul trennen. Die Schicksalsklinge wird das erste Modul, später folgen eigene Abenteuer.

## Lesen

| Thema | Datei |
|---|---|
| Analyse: Module, Extension Points, Stufenplan | [docs/modularisierung.md](docs/modularisierung.md) |
| Bauen, Testen, Pfade | [docs/bauen-und-testen.md](docs/bauen-und-testen.md) |
| Idee, Prototyp, Paketformat, Skriptsprache | [docs/dsa-extensions.md](docs/dsa-extensions.md) |
| Eigene Welt statt Thorwal: Stand, offen ist die eigene Landkarte | [docs/welt.md](docs/welt.md) |
| DSA Script: Sprache, Befehle, Ereignisse, Abenteuer bauen | [docs/dsa-script/](docs/dsa-script/README.md) |
| Gefundene Fehler des Originals, für den Upstream | [docs/originalfehler.md](docs/originalfehler.md) |
| Automatische Tests | [test/README.md](test/README.md) |
| Browser-Fassung | [web/CLAUDE.md](web/CLAUDE.md) |

## Aufbau

- `Quelle/`: der Spielcode, einzige Stelle für Änderungen.
- `Nativ/src/`: daraus erzeugt, **nie von Hand ändern**. `Nativ/platform/`: SDL2-Schicht, von Hand gepflegt.
- `Nativ/abenteuer/`: Schnittstelle zum Abenteuer und die Schicksalsklinge dahinter, von Hand gepflegt. Neue Sonderfälle nie ins Basissystem, sondern als Frage in `abenteuer.h`.
- `abenteuer/schicksalsklinge/*.abt`: die Schicksalsklinge als Skript. Der Standardbau (Stufe 2) enthält ihren C-Code nicht mehr, Stufe 0 und 1 nutzen nur ihn. Liste: `Nativ/tools/module.py`.
- `abenteuer/sonnenkoenig/`: eigenständiges Abenteuer, ein Dungeon.
- `abenteuer/suedweg/`: Testabenteuer für die eigene Welt: Thorwal, neuer Weg, eigene Stadt Flomersheim.
- Dateien eines Abenteuers: `start.abt` (Pflicht, lädt weitere `.abt` mit `lade "name"`), `.json` (Karten, Kämpfe) und Bilder, beschrieben in [daten.md](docs/dsa-script/daten.md). `Nativ/abenteuer/daten.c` baut daraus im Speicher die Formate des Originals. Keine weiteren Text- oder Binärformate einführen.
- `Nativ/abenteuer/skript_tabellen.c` und in `docs/dsa-script/` `befehle.md`, `namen.md`, `intern.md` entstehen aus `befehle.txt` mit `python Nativ/tools/skript_tabellen.py`.
- DSA Script ist eine öffentliche Schnittstelle mit Fassungen (`dsa_script 1.0`). Vor jeder Änderung an Befehlen [versionen.md](docs/dsa-script/versionen.md) und „Die Schnittstelle ändern“ in [intern.md](docs/dsa-script/intern.md) lesen. Öffentlich so wenig wie möglich: nur was ein neues Abenteuer braucht. Alles andere mit `!` als intern kennzeichnen und nur in `intern.md` beschreiben.
- `web/`: Browser-Fassung mit Emscripten.

## Regeln

- Arbeit nur im Branch `modularisierung`. `main` bleibt gleich dem Upstream, weil ein Pull Request möglich sein soll: kleine, thematische Commits.
- Spielcode in `Quelle/` hinter `#if !defined(__BORLANDC__)` ändern, danach `python Nativ/tools/quellen_neu.py`. Der Borland-Build muss bytegleich bleiben.
- Nach jeder Änderung am Spielcode: `python test/abenteuer/bauen.py` und `node test/abenteuer/pruefe.mjs`, muss BESTANDEN melden. Ebenso ohne Abenteuer: `pruefe.mjs --leer`. Änderbare Teile: `pruefe.mjs --ergaenzung`. Gegen den C-Code des Originals: `bauen.py --mit-c --ziel c`, dann `pruefe.mjs --gegen c`. Die Sprache: `pruefe.mjs --sprache`, die JSON-Dateien: `pruefe.mjs --daten`, der Einstieg: `pruefe.mjs --einstieg`. Und das Wüstengrab: `pruefe.mjs --loesung --abenteuer abenteuer/sonnenkoenig`, ebenso `abenteuer/suedweg`.
- Nach jedem größeren Schritt: Browser-Build, Rauchtest in PC- und Handygröße. WebAssembly bricht bei falschem Funktionstyp ab, Windows nicht.
- Fortschritt der Trennung messen: `python Nativ/tools/kopplung.py`, Ziel ist überall 0.
- Neue Fehler des Originals: Schalter `FIX_nnnn` in `Quelle/s_fix.h` wie im Hauptprojekt, Eintrag in `docs/originalfehler.md`.
- Keine Originaldaten einchecken. Nicht pushen oder veröffentlichen ohne Freigabe.
- Alles Gelernte hier oder in `docs/` festhalten, dabei Geprüftes von Vermutetem trennen.

## Stand 14.12.2026

Fünf Schritte und ihr Stand: [docs/modularisierung.md, Abschnitt 7](docs/modularisierung.md#7-fünf-schritte). Alle fünf fertig: Das Basissystem baut ohne Abenteuercode und lädt die Schicksalsklinge wie jedes andere Abenteuer. Ungeprüft: Windows-, Linux- und Borland-Bau, Stufe 0 und 1.
