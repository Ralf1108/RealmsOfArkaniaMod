# Browser-Fassung (Machbarkeitstest)

Übersetzt `Nativ/` mit Emscripten nach WebAssembly. Statische Dateien, keine Spieldaten im Ergebnis.

## Bauen und starten

```
python web/bauen_web.py              # Ergebnis: web/dist/ (Emscripten aus ../emsdk oder EMSDK=...)
python -m http.server 8080 --bind 127.0.0.1 -d web/dist
```

`--stufe 0|1|2` wählt die Fehlerkorrekturen (Original, wichtig, alle; Standard 2). Stufe 2 lädt die Schicksalsklinge als Skript, 0 und 1 enthalten ihren C-Code. `--debug` schaltet Prüfungen ein. Nach geänderten Schaltern `web/build/` löschen.

## Aufbau

- `bauen_web.py`: Übersetzen und Linken. `-fpack-struct=1` nur für die Spielmodule, nicht für die Plattformdateien.
- `seite/`: Startseite. Sucht im gewählten Ordner die nötigen Dateien und legt sie im Browser ab (IDBFS, `/spiel`).
- `Nativ/platform/dsa_platform_sdl2.cpp`, Abschnitte `__EMSCRIPTEN__`: Kontrolle an den Browser abgeben (Asyncify), keine Signalbehandlung, Touch-Knöpfe, Sichern nach dem Speichern.

- `bauen_web.py` kopiert jeden Ordner aus `abenteuer/` nach `dist/abenteuer/` und schreibt `liste.json`. Die Startseite zeigt sie als Auswahl, übergeben wird `--abenteuer` (Umgebungsvariablen wirken nach dem Laden nicht mehr).
- `node web/test/rauchtest.js [handy] [quer] abenteuer=sonnenkoenig` prüft ein eigenes Abenteuer, `kaputt` die Meldung bei einem Skriptfehler.
- `-sEXIT_RUNTIME=1` ist nötig, sonst erfährt die Startseite nie vom Ende des Spiels und bleibt schwarz.

Pflichtdateien: `SCHICK.DAT`, `SCHICKM.EXE` (Tabellen), `GAMES.NAM`. Optional: `DSAGEN.DAT`, Intro-Dateien, `MUSIC/`.

## Regeln

- Keine Spieldaten einchecken. Nicht pushen oder veröffentlichen ohne Freigabe.
- `Nativ/src/` wird von `Nativ/tools/prepare_sources.py` erzeugt, dort nichts von Hand ändern. Neu erzeugen mit `Nativ/tools/quellen_neu.py`.
- Funktionen ohne Deklaration müssen `int` liefern: WebAssembly bricht bei falscher Signatur ab.
- Oberfläche immer auch in Handygröße prüfen (hoch und quer).

Rauchtest und Pfade auf diesem Rechner: [docs/bauen-und-testen.md](../docs/bauen-und-testen.md).

## Stand 14.12.2026

Geprüft in Edge (ohne Fenster): Start, Laden, Speichern über Neuladen hinweg, Stadt, Generator (Anfang), Tonausgabe, Touch in simulierter Handygröße, 30 Bilder/s. Kampf: Absturz beim Tod großer Gegner (fremder Funktionstyp, `Quelle/seg032.c`) behoben. Nachgestellt mit erzwungenem Wolfskampf F122: vorher Absturz in Runde 0, danach vier volle Runden ohne Fehler, nicht bis zum Sieg gespielt. Ungeprüft: Intro, Dungeon, Reise, lange Partien, Safari, Firefox, echte Handys.

Es gibt bereits Browser-Fassungen: MobileEyes (Kerygma83/mobile-eyes, GPL v3, mobile Oberfläche) und die des Upstream-Projekts (Branch `gh-pages`).
