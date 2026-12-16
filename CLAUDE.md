# Realms of Arkania Mod

Fork des rekonstruierten Quelltexts von „Das Schwarze Auge 1: Die Schicksalsklinge“ (Upstream: MeowMuhMuhCow/schicksalsklinge).

**Ziel:** Das Spiel in ein schlankes Basissystem (Regeln, Kampf, Magie, Helden, Oberfläche) und ein Abenteuermodul trennen. Die Schicksalsklinge wird das erste Modul, später folgen eigene Abenteuer.

## Lesen

| Thema | Datei |
|---|---|
| Analyse: Module, Extension Points, Stufenplan | [docs/modularisierung.md](docs/modularisierung.md) |
| Startseite für Anfänger: kurz halten, Einzelheiten in die Unterseiten | [README.md](README.md), [docs/installieren.md](docs/installieren.md), [docs/dsa-script/erste-schritte.md](docs/dsa-script/erste-schritte.md) |
| Übersicht für Entwickler | [docs/README.md](docs/README.md) |
| README des Hauptprojekts, unverändert | [README_HAUPTPROJEKT.md](README_HAUPTPROJEKT.md) |
| Bauen, Testen, Pfade | [docs/bauen-und-testen.md](docs/bauen-und-testen.md) |
| Idee, Prototyp, Paketformat, Skriptsprache | [docs/dsa-extensions.md](docs/dsa-extensions.md) |
| Eigene Welt statt Thorwal: Stand, offen ist die eigene Landkarte | [docs/welt.md](docs/welt.md) |
| **DSA Script**: Anleitung für Autoren, Übersicht aller Seiten | [docs/dsa-script/README.md](docs/dsa-script/README.md) |
| An der Sprache arbeiten: Regeln und Tests | [dsa-script.md](dsa-script.md) |
| Gelerntes, geprüft und ungeprüft. Neues dort festhalten, nicht hier | [docs/gelerntes.md](docs/gelerntes.md) |
| Alle Bilder des Originals: Format, Größe, Palette, Durchsichtigkeit, Puffer | [docs/bilder-original.md](docs/bilder-original.md) |
| Gefundene Fehler des Originals, für den Upstream | [docs/originalfehler.md](docs/originalfehler.md) |
| Automatische Tests | [test/README.md](test/README.md) |
| Browser-Fassung | [web/CLAUDE.md](web/CLAUDE.md) |
| Plan: Abenteuer bearbeiten, während das Spiel läuft (Neuladen, Erweiterung für VS Code) | [docs/live-skript.md](docs/live-skript.md) |
| Erweiterung für VS Code: Bedienung, Tests (`node editor/vscode/test/kern_test.js`, `vscode_test.js`), Packen | [editor/vscode/README.md](editor/vscode/README.md) |

## Aufbau

- `Quelle/`: der Spielcode, einzige Stelle für Änderungen.
- `Nativ/src/`: daraus erzeugt, **nie von Hand ändern**. `Nativ/platform/`: SDL2-Schicht, von Hand gepflegt.
- `Nativ/abenteuer/`: Schnittstelle zum Abenteuer und die Schicksalsklinge dahinter, von Hand gepflegt. Neue Sonderfälle nie ins Basissystem, sondern als Frage in `abenteuer.h`.
- `abenteuer/schicksalsklinge/*.abt`: die Schicksalsklinge als Skript. Der Standardbau (Stufe 2) enthält ihren C-Code nicht mehr, Stufe 0 und 1 nutzen nur ihn. Liste: `Nativ/tools/module.py`.
- `abenteuer/sonnenkoenig/`: eigenständiges Abenteuer, ein Dungeon.
- `abenteuer/vorlage/`: kleinstes vollständiges Abenteuer zum Kopieren, steht auch in `docs/dsa-script/abenteuer-bauen.md` (gleich halten). `docs/dsa-script/erste-schritte.md` baut darauf auf: nach Änderungen an der Vorlage nachspielen. Ihre `versionen.json` wird beim Kopieren nicht mitgenommen.
- `abenteuer/muehle/`: Beispielabenteuer „Die Mühle am Schwarzbach“, Dorf bis Dungeon, vier Enden. Entwurf von einer KI.
- `abenteuer/suedweg/`: Testabenteuer für die eigene Welt: Thorwal, neuer Weg, eigene Stadt Flomersheim.
- DSA Script, Dateiformate und Schnittstelle: vor jeder Änderung [dsa-script.md](dsa-script.md) lesen.
- `web/`: Browser-Fassung mit Emscripten.

## Regeln

- Arbeit nur im Branch `modularisierung`. `main` bleibt gleich dem Upstream, weil ein Pull Request möglich sein soll: kleine, thematische Commits. Seit 15.12.2026 liegt `modularisierung` auf `origin` (Ralf1108/RealmsOfArkaniaMod) und ist dort Standardbranch, seit 16.12. ist das README unsere Startseite, das des Hauptprojekts liegt in `README_HAUPTPROJEKT.md`. Pushen weiter nur mit Freigabe.
- Spielcode in `Quelle/` hinter `#if !defined(__BORLANDC__)` ändern, danach `python Nativ/tools/quellen_neu.py`. Der Borland-Build muss bytegleich bleiben.
- Nach jeder Änderung am Spielcode: `python test/abenteuer/bauen.py` und `node test/abenteuer/pruefe.mjs`, muss BESTANDEN melden. Ebenso ohne Abenteuer: `pruefe.mjs --leer`. Änderbare Teile: `pruefe.mjs --ergaenzung`. Gegen den C-Code des Originals: `bauen.py --mit-c --ziel c`, dann `pruefe.mjs --gegen c`. Die Sprache: `pruefe.mjs --sprache`, die JSON-Dateien: `pruefe.mjs --daten`, das Prüfwerkzeug: `pruefe.mjs --pruefung`, alte Spielstände in neuer Version: `pruefe.mjs --umstellung`, neu laden im laufenden Spiel: `pruefe.mjs --neuladen`, alle Abenteuer: `node abenteuer/pruefen.mjs`. Und das Wüstengrab: `pruefe.mjs --loesung --abenteuer abenteuer/sonnenkoenig`, ebenso `abenteuer/muehle`, `abenteuer/suedweg`, `abenteuer/vorlage`, `test/abenteuer/bausteine` und `test/abenteuer/uebergabe` (Übergabe der Gruppe, Truhen mit eigenen Gegenständen, Spielstand über 64 KB). Je Abenteuer stehen die kürzeste Lösung in `loesung.json` und weitere Tests in `test.json`. `versionen.json` schreibt nur `pruefen.mjs --version-festhalten`, bei einer herausgegebenen Version. `nutzung.json` schreibt `pruefen.mjs --nutzung`, nach Änderungen an Proben neu schreiben.
- Nach jedem größeren Schritt: Browser-Build, Rauchtest in PC- und Handygröße. WebAssembly bricht bei falschem Funktionstyp ab, Windows nicht.
- Fortschritt der Trennung messen: `python Nativ/tools/kopplung.py`, Ziel ist überall 0.
- Neue Fehler des Originals: Schalter `FIX_nnnn` in `Quelle/s_fix.h` wie im Hauptprojekt, Eintrag in `docs/originalfehler.md`.
- Keine Originaldaten einchecken. Nicht pushen oder veröffentlichen ohne Freigabe.
- Alles Gelernte hier oder in `docs/` festhalten, dabei Geprüftes von Vermutetem trennen.

## Stand 15.12.2026

Fünf Schritte und ihr Stand: [docs/modularisierung.md, Abschnitt 7](docs/modularisierung.md#7-fünf-schritte). Alle fünf fertig: Das Basissystem baut ohne Abenteuercode und lädt die Schicksalsklinge wie jedes andere Abenteuer. Windows-Bau mit MinGW geht seit 16.12. (startet, nicht durchgespielt), siehe [docs/bauen-und-testen.md](docs/bauen-und-testen.md). Ungeprüft: Linux- und Borland-Bau, Stufe 0 und 1.

DSA Script, Stand 15.12.: Bausteine für Gruppe, Geld und Zeit, eigene Spielstände mit Version und `umstellung`, `versionen.json`, automatisches Durchspielen mit `loesung.json` und `test.json`, ein KI-Versuch (Mühle). Neu am 15.12.: eigene Gegenstände (`gegenstand`, Nummern ab 254) und Begleiter (`begleiter`, `begleiter_kommt`) und Monster (`monster`, Nummern ab 79), Gelände, Überfälle und Rastplatz am Weg, Befehl `musik`, eigene Landkarte, Ortsbilder und Porträts als PNG (`ressourcen.json`, `abenteuer/bild.py`), Bildersatz je Stadt mit Wechsel im Spiel (`"bilder"` im Stadtplan, Block `bilder` im Ort, `abenteuer/stadtbilder.py`). Fassung 1.0 ist seit 16.12. festgeschrieben (`Nativ/abenteuer/schnittstelle_1.0.txt`), Neues nur noch mit `@1.1`. In 1.1 begonnen (16.12.): `springe` auf jede Dungeonebene, Block `bilder` im Dungeon, `kürzel`, `kennt`, Texte in `texte_de.json` mit Übersetzungen und `sprache` (alle Abenteuer außer der Schicksalsklinge umgestellt, [docs/dsa-script/texte.md](docs/dsa-script/texte.md)) und HELDEN ÜBERNEHMEN: Gegenstände reisen mit Steckbrief (PNG roh) in andere Abenteuer. Eigene Gegenstände auch in Truhen und mit eigenem Bild. Grenzen des heutigen Spiels werden Hinweis und Ersatz, nicht Fehler (erstes Beispiel: `"haus": 5`), alle stehen in `docs/dsa-script/grenzen.md`. Der Spielstand nimmt seit 16.12. Dateien über 64 KB auf (`datei_kopieren()` in `seg026.c`), damit haben Merker und Gegenstandsbilder keine feste Obergrenze mehr. Erprobt mit einem privaten Abenteuer aus einem gekauften Heft, das nur lokal liegt und nie eingecheckt wird. Die Schicksalsklinge bleibt nicht eigenständig und speichert wie das Original. Einzelheiten: [dsa-script.md](dsa-script.md).
