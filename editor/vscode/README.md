# DSA Script für VS Code

Abenteuer für die Schicksalsklinge (RealmsOfArkaniaMod) schreiben, während das Spiel daneben läuft.

## Was sie kann

- **Farben** für `.abt`-Dateien: Befehle, Stichwörter, Texte, Kommentare, Namen wie `gegenstände.seil`.
- **Vorschläge** beim Tippen (Strg+Leertaste): alle Befehle mit ihren Angaben, Merker, Stichwörter und die eigenen Namen des Abenteuers (Merker, Funktionen, Orte, Dungeons, Gegenstände). Nach `gegenstände.` die Gegenstände, nach `bei ` die Ereignisse. Was es erst in einer neueren Fassung gibt (`dsa_script 1.1`) oder nur mit `nutzt intern`, fehlt.
- **Hilfe**, wenn die Maus über einem Wort steht, und die **Angaben** eines Befehls beim Tippen von `(` und `,`.
- **Feste Namen des Spiels:** Über `talente.klettern`, `zauber.balsam_salabunde`, `gegenstände.schwert`, `monster.oger`, `gesichter.…` und den anderen Gruppen steht eine Hilfe. Die Beschreibungen sind selbst geschrieben, nach dem Quelltext (`hilfe/*.json`, `skript_tabellen.py` nimmt sie als `inhalt` in `befehle.json` auf). Werte und Bilder kommen aus dem Spielordner: Proben, Herkunft, AsP und Ziel der Zauber, Waffen- und Rüstungswerte aus `SCHICKM.EXE`, Gewicht, Preis, Art und Bild der Gegenstände aus `ITEMS.DAT` und `GGSTS.NVF`, Kampfwerte aus `MONSTER.DAT`, Gesichter aus `IN_HEADS.NVF`. Diese Werte gehören zum Originalspiel und stehen nirgends im Repo; die Bilder legt die Erweiterung vergrößert in `%TEMP%/dsa-script-hilfe/` ab, der Browser als data:-Adresse.
- **Texte, Namen und Bilder:** Nach `texte.`, `namen.` und `ressourcen.` alle Einträge aus `texte_de.json`, `namen.json` und `ressourcen.json`, über dem Verweis der Text samt Übersetzungen oder das Bild, F12 springt in die Datei, Umschalt+F12 zeigt alle Stellen, F2 benennt in allen Dateien um (Skripte, JSON-Dateien, der Eintrag und jede Übersetzung). Über jedem Eintrag in diesen Dateien steht, wie oft er benutzt wird. Das alles auch in den JSON-Dateien des Abenteuers, dort dazu Vorschläge für feste Werte (Blickrichtung, Gebäudeart, Gott, Monster, Gegenstand). In der Schicksalsklinge zeigt die Maus über `text2(14)` den Text aus der `SCHICK.DAT` des Spielordners (Einstellung `dsaScript.spielordner`, sonst `DSA_GAME_DIR`, sonst der Ordner von GOG).
- **Gehe zu Definition** (F12) bei eigenen Funktionen, Merkern, Orten und bei `lade "datei"`.
- **Bausteine** für häufige Blöcke: `abenteuer`, `ort`, `dungeon`, `stelle`, `truhe`, `gebäude`, `funktion`, `frage`, `dialog`, `gegenstand`, `weg`, …
- **Prüfung beim Speichern:** `abenteuer/pruefen.mjs` läuft im Hintergrund, Fehler sind rot unterstrichen, Hinweise gelb. Unten in der Leiste steht das Ergebnis, ein Klick prüft neu.
- **Spiel starten:** der Knopf ▶ oben rechts im Editor oder „DSA Script: Spiel mit diesem Abenteuer starten“. Das Spiel läuft im Fenster und lädt das Abenteuer neu, sobald eine Datei gespeichert ist. Die Ausgabe des Spiels steht im Bereich „Ausgabe“ unter „DSA Script“.

## Arbeiten

1. Den Ordner des Abenteuers in VS Code öffnen (Datei, Ordner öffnen), zum Beispiel `abenteuer/muehle`.
2. ▶ drücken. Das Spielfenster neben VS Code schieben (Windows-Taste + Pfeil).
3. Im Spiel eine Gruppe wählen und loslaufen. In VS Code ändern und speichern: Steht die Gruppe in einem Ort oder Dungeon, lädt das Spiel neu und behält Merker, Gepäck und Lage. In Gebäuden und auf Reisen wartet es, bis die Gruppe wieder draußen ist. F9 im Spiel lädt von Hand.
4. Hat das Skript einen Fehler, zeigt ihn VS Code im Text und das Spiel im Fenster. Das Spiel läuft mit der alten Fassung weiter.

Mehr: `docs/dsa-script/editor.md` und `docs/live-skript.md`.

## Einstellungen

| Einstellung | Bedeutung |
|---|---|
| `dsaScript.repo` | Ordner von RealmsOfArkaniaMod. Vorgabe beim Packen: das Repo, aus dem gepackt wurde |
| `dsaScript.spielordner` | Ordner der Schicksalsklinge mit `SCHICK.DAT` und `SCHICKM.EXE`, sonst `DSA_GAME_DIR`, sonst der Ordner von GOG. Setzen mit dem Befehl „DSA Script: Spielordner wählen“ (Strg+Umschalt+P) oder in `settings.json`: `"dsaScript.spielordner": "D:/Spiele/Schicksalsklinge"`. Fehlt der Ordner, meldet sich die Erweiterung beim Start mit einem Knopf zum Wählen |
| `dsaScript.spielstaende` | Ordner für Spielstände, sonst wählt das Spiel selbst |
| `dsaScript.programm` | `SCHICK_PORT.EXE`, sonst `Nativ/build/SCHICK_PORT.EXE` im Repo |
| `dsaScript.fenster` | Spiel im Fenster, Vorgabe ja |
| `dsaScript.pruefenBeimSpeichern` | Prüfung nach jedem Speichern, Vorgabe ja |

## Voraussetzungen

- Für die Prüfung einmal `python test/abenteuer/bauen.py` im Repo (Emscripten), für das Spiel `python Nativ/bauen_port.py alles`.
- Node bringt VS Code mit, eine eigene Installation ist nicht nötig.

## Entwickeln

| Was | Wie |
|---|---|
| Befehlsliste neu | `python Nativ/tools/skript_tabellen.py` schreibt `befehle.json` mit |
| Test ohne VS Code | `node editor/vscode/test/kern_test.js` |
| Test in VS Code | `node editor/vscode/test/vscode_test.js`, mit `DSA_PROGRAMM=<SCHICK_PORT.EXE>` auch Spiel starten und beenden. Startet VS Code mit eigenem, leerem Profil |
| Packen und installieren | `python editor/vscode/packen.py --einbauen`, danach in VS Code „Developer: Reload Window“ |
| Icons | `icon.py` schneidet sie beim Packen aus den Spieldaten (`DSA_GAME_DIR`, sonst Ordner von GOG): die Kugel aus dem Logo „Das Schwarze Auge“ (`DSALOGO.DAT` in `DSAGEN.DAT`) und den roten Schriftzug „Die Schicksalsklinge“ aus dem Intro (`TLOGO.ULI`). Für `.abt`-Dateien nur die Kugel. Sie sind geschützt und stehen nur in der `.vsix`, nie im Repo |
| Ausprobieren ohne Installation | in VS Code diesen Ordner öffnen und F5 („Run Extension“), oder `code --extensionDevelopmentPath=editor/vscode abenteuer/muehle` |

Aufbau: `kern.js` enthält alles ohne VS Code (Vorschläge, Hilfe, eigene Namen, Meldungen der Prüfung), `extension.js` verbindet es mit dem Editor und startet Prüfung und Spiel. Ohne fremde Pakete, ohne Übersetzen.
