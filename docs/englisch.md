# Plan: Umstellung auf Englisch

Stand 17.12.2026, noch nicht begonnen. Beschlossen mit dem Nutzer am 17.12.2026.

## Beschluss

- **Die Skriptsprache wird Englisch**, nur Englisch: Befehle, Stichwörter, Merker, Ereignisse, feste Namen (`monsters.ogre` statt `monster.oger`), Feldnamen der JSON-Dateien. Keine deutschen Formen daneben.
- **Editor, Hilfe und Meldungen zweisprachig**, Deutsch und Englisch: Hilfe beim Überfahren, Vorschläge, Beschreibungen der Befehle, Meldungen der Prüfung, Einführung, Oberfläche der Erweiterung und der Webseite. Die Sprache folgt VS Code bzw. dem Browser.
- **Eine Vorlage**: englische Stichwörter und Kommentare, Spieltexte und Namen auf Deutsch und Englisch (`texte_de.json`, `texte_en.json` hat sie schon). Beim Anlegen fragt die Erweiterung nach der Sprache des Abenteuers und behält die passenden Texte, auf Wunsch beide.
- **Alle Abenteuer im Repo werden umgestellt**, mit einem Umstellungsskript, das auch Autoren für eigene Abenteuer bekommen.
- **Doku für Nutzer und Autoren nur Englisch**: README, `docs/installieren.md`, `docs/dsa-script/`, README und Einführung der Erweiterung. Die Befehlsübersicht nennt den alten deutschen Namen in einer Spalte, als Hilfe für Umsteiger.
- **Bleibt Deutsch**: Bezeichner und Kommentare im Code, interne Doku (`CLAUDE.md`, `docs/gelerntes.md`, `docs/modularisierung.md`, dieser Plan), `docs/originalfehler.md` (für den deutschen Upstream), `README_HAUPTPROJEKT.md`, Commit-Nachrichten.

Begründung: eine Form der Sprache ist eindeutig für Autoren, Beispiele und KI und kostet nur einmal. Der deutsche Autor schreibt seine Spieltexte weiter auf Deutsch, nur die rund 400 Stichwörter sind Englisch. DSA hat sein Publikum vor allem in Deutschland, deshalb bleiben Hilfe und Meldungen auch Deutsch.

## Umfang (gemessen 17.12.2026)

| Bereich | Umfang |
|---|---|
| Doku seit dem Fork | 45 `.md`, rund 52.000 Wörter, davon gut 30.000 für Autoren |
| Sprache | 214 Befehle, 131 Merker, 59 Ereignisse, Stichwörter (`ort`, `wenn`, `stelle` …) in `Nativ/abenteuer/befehle.txt` |
| Feste Namen | 1.385 in 39 Gruppen |
| Hilfe im Editor | `editor/vscode/hilfe/*.json`, rund 150 KB |
| Abenteuer | 44 `.abt` mit rund 10.000 Zeilen, dazu Karten, `loesung.json`, `test.json` |

Geschätzt 9 bis 11 Arbeitstage.

## Was beim ersten Plan vergessen war

1. **Feldnamen der JSON-Dateien**: Karten (`plan`, `marken`, `gebäude`, `art`, `nummer` …), `loesung.json` und `test.json` (`schritte`, `geh`, `hinein`, `antworte`, `erwarte` …), `ressourcen.json`, `kaempfe.json`, `versionen.json`.
2. **Zeichen in Karten**: Buchstaben wie `H`, `K`, `T` stehen für deutsche Wörter. Entscheiden: lassen oder englische Buchstaben.
3. **Dateinamen der Abenteuer**: `namen.json`, `ressourcen.json`, `loesung.json`, `kaempfe.json`, `bilder/wand/`. Vorschlag: `names.json`, `resources.json`, `solution.json`, `fights.json`, `images/walls/`. `texte_de.json` wird `texts_de.json`.
4. **Ordner `DSA-Abenteuer`** im Benutzerordner und die Einstellungen der Erweiterung (Schlüssel in `package.json`): umbenennen, alten Ordner weiter finden.
5. **Spielstände und `versionen.json`**: Spielstände der Version 0.6.1 laden nicht mehr. Ist bei 0.9 erlaubt, muss aber im CHANGELOG stehen. `versionen.json` der Abenteuer neu schreiben.
6. **Umstellungsskript für Autoren**: ersetzt Namen in `.abt` und JSON, benennt Dateien um. Gebraucht für das private Abenteuer und für Nutzer von 0.6.1. Teil der Erweiterung („Abenteuer auf neue Sprache umstellen“).
7. **Englische Fassung des Originals** („Realms of Arkania: Blade of Destiny“): ungeprüft, ob das Spiel mit diesen Daten läuft. Viele Spieler außerhalb Deutschlands besitzen nur sie. Prüfen, bevor das Projekt als international angekündigt wird. Ihre Namen für Monster, Zauber und Gegenstände sind die beste Quelle für die festen Namen.
8. **Name der Sprache**: „DSA Script“ und „DSA“ sagen Englischsprachigen wenig (englisch „The Dark Eye“). Entscheiden, ob der Name bleibt.
9. **Erweiterung**: Anzeigename, Beschreibung, Befehlstitel, Snippets (`snippets/dsa-script.json`), Syntax (`syntaxes/dsa-script.tmLanguage.json`), Beispiele (`hilfe/beispiele.txt`), Tests (`kern_test.js`, `vscode_test.js`).
10. **Webseite**: Startseite, Editor im Browser (`web/seite/`), danach Rauchtest in PC- und Handygröße.
11. **Testabenteuer**: `test/abenteuer/bausteine`, `test/abenteuer/uebergabe`, dazu `nutzung.json` neu schreiben (`pruefen.mjs --nutzung`).
12. **Schalter der Werkzeuge** (`--loesung`, `--leer`, `--sprache` …): nur für Entwickler, bleiben vorerst.
13. **Versionsnummer der Sprache**: Bruch in `versionen.md` und CHANGELOG nennen. Vorschlag: 0.10, damit 0.9 eindeutig die deutsche Fassung bleibt.
14. **GitHub**: Beschreibung und Themen des Repos, Text des nächsten Releases (Freigabe nötig).

## Etappen

Jede Etappe endet mit allen Tests aus `CLAUDE.md` (BESTANDEN) und einem Commit.

| # | Etappe | Tage |
|---|---|---|
| 0 | **Namensliste**: Tabelle Deutsch → Englisch für Stichwörter, Befehle, Merker, Ereignisse, feste Namen, JSON-Felder, Dateinamen. Quelle für feste Namen: englisches Original, wo vorhanden. Der Nutzer sieht sie durch, bevor etwas umgestellt wird. Offene Fragen 2, 3, 8, 13 entscheiden. | 1–1,5 |
| 1 | **Sprache umstellen**: `befehle.txt` und `skript_tabellen.py` mit englischen Namen und Beschreibungen in beiden Sprachen, Parser (`skript.c`), Daten (`daten.c`), Prüfung (`pruefung.c`), `pruefe.mjs` (Lösung und Test). | 2 |
| 2 | **Umstellungsskript** und damit alle Abenteuer im Repo umstellen: Schicksalsklinge, Sonnenkönig, Mühle, Südweg, Vorlage, Testabenteuer, Beispiele. Lösungen und Tests müssen danach wieder bestehen. | 1,5 |
| 3 | **Meldungen zweisprachig**: Prüfung (C und JS), Hinweise der Grenzen. Sprache per Schalter bzw. aus VS Code. | 1,5 |
| 4 | **Editor zweisprachig**: `package.nls.json` und `package.nls.de.json`, `vscode.l10n` für Meldungen, Hilfe-JSON mit `en`, Einführung in beiden Sprachen, Anlegen mit Wahl der Sprache, Befehl zum Umstellen alter Abenteuer. Editor im Browser gleich (`kern.js` ist gemeinsam). | 2 |
| 5 | **Doku Englisch**: README, Installieren, `docs/dsa-script/` (Dateinamen englisch, Verweise anpassen), README und CHANGELOG der Erweiterung. | 2 |
| 6 | **Abschluss**: Browser-Bau, Rauchtest PC und Handy, Paket der Erweiterung bauen und ohne Repo erproben, Release vorbereiten (nur mit Freigabe veröffentlichen). | 0,5 |

Etappe 7 (später, offen): englisches Original prüfen (Punkt 7).
