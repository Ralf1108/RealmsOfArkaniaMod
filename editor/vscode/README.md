# DSA Script für VS Code

Abenteuer für die Schicksalsklinge schreiben, während das Spiel daneben läuft. Speichern genügt, und das Spiel zeigt die Änderung.

## Loslegen

1. **Einbauen:** im Repo `python editor/vscode/packen.py --einbauen`, dann VS Code neu starten.
2. **Spielordner:** Liegt die Schicksalsklinge nicht im Ordner von GOG, fragt die Erweiterung beim Start danach. Später ändern: Strg+Umschalt+P, „DSA Script: Spielordner wählen“.
3. **Abenteuer öffnen:** Datei, Ordner öffnen, zum Beispiel `abenteuer/muehle`.
4. **Spielen:** `start.abt` öffnen, oben rechts **▶**. Das Spielfenster neben VS Code schieben (Windows-Taste + Pfeil).
5. **Ändern und speichern:** Steht die Gruppe in einem Ort oder Dungeon, lädt das Spiel neu und behält Merker, Gepäck und Lage. Im Spiel steht kurz „NEU GELADEN.“. In Gebäuden und auf Reisen wartet es, bis die Gruppe wieder draußen ist.

Hat das Skript einen Fehler, ist er im Text rot unterstrichen, und das Spiel läuft mit der alten Fassung weiter.

## Was sie kann

| | |
|---|---|
| **Farben** | Befehle, Stichwörter, Texte, Kommentare und Namen wie `gegenstände.seil` |
| **Vorschläge** (Strg+Leertaste) | Befehle mit ihren Angaben, Merker, eigene Namen. Nach `gegenstände.` die Gegenstände, nach `texte.` die eigenen Texte, nach `bei ` die Ereignisse. Nur was die Fassung des Abenteuers (`dsa_script 0.9`) kennt |
| **Hilfe unter der Maus** | zu jedem Befehl, Merker und Ereignis, dazu die Angaben beim Tippen von `(` und `,` |
| **Hilfe zu Namen des Spiels** | `talente.klettern`: Probe und Einsatz im Spiel. `zauber.ignifaxius_flammenstrahl`: Probe, Kosten, Wirkung. `gegenstände.schwert`: Bild, Art, Schaden, BF, Gewicht, Preis. `monster.oger`: alle Abläufe aus dem Kampf nebeneinander (drehen, gehen, Angriff, Parade, Fernkampf, zaubern, vom Zauber getroffen, Tod), Kampfwerte, Eigenschaften, Zauber, Kämpfe der Schicksalsklinge samt Beute. `kämpfe.thor8`: Gegner und Beute des Kampfes. `gesichter.…`: das Porträt. `bilder.tempel`: das Ortsbild. `götter.boron`: das Zeichen im Tempel. Kampftalente wie `talente.schwerter`: alle Waffen dieser Art mit Bild, Waffen nennen umgekehrt ihr Talent. Ebenso Eigenschaften, Krankheiten, Heldentypen |
| **Eigene Texte, Namen, Bilder** | über `texte.x` der Text samt Übersetzungen, über `ressourcen.x` das Bild |
| **Gehe zu** (F12) | eigene Funktionen, Merker, Orte, `lade "datei"`, Einträge in `texte_de.json`, `namen.json`, `ressourcen.json` |
| **Alle Verweise** (Umschalt+F12) | wo ein Text, Name oder Bild benutzt wird. Über jedem Eintrag in den JSON-Dateien steht die Zahl |
| **Umbenennen** (F2) | `texte.`, `namen.`, `ressourcen.` in allen Skripten und JSON-Dateien, samt Übersetzungen |
| **JSON-Dateien** | Vorschläge für feste Werte (Blickrichtung, Gebäudeart, Gott, Monster, Gegenstand), Hilfe, Gehe zu |
| **Bausteine** | fertige Blöcke für `abenteuer`, `ort`, `dungeon`, `stelle`, `truhe`, `gebäude`, `funktion`, `frage`, `dialog`, `gegenstand`, `weg` … |
| **Prüfung beim Speichern** | Fehler rot, Hinweise gelb, das Ergebnis unten in der Leiste. Ein Klick darauf prüft neu |
| **Spiel starten** | ▶ oder „DSA Script: Spiel mit diesem Abenteuer starten“. Die Ausgabe steht unter Ausgabe, „DSA Script“ |
| **Schicksalsklinge** | über `text2(14)` der Originaltext aus deinem Spiel |

Werte, Bilder und Originaltexte liest die Erweiterung aus deinem Spielordner (`SCHICK.DAT`, `SCHICKM.EXE`). Sie gehören zum Originalspiel und stehen nicht im Repo. Die Beschreibungen sind selbst geschrieben, nach dem Quelltext des Spiels.

## Befehle (Strg+Umschalt+P)

| Befehl | |
|---|---|
| DSA Script: Spiel mit diesem Abenteuer starten | wie ▶ |
| DSA Script: Spiel beenden | wie ■ |
| DSA Script: Abenteuer prüfen | Prüfung von Hand |
| DSA Script: Spielordner wählen | Ordner mit `SCHICK.DAT` und `SCHICKM.EXE` |

## Einstellungen

Unter Datei, Einstellungen, „DSA Script“, oder direkt in `settings.json`, zum Beispiel `"dsaScript.spielordner": "D:/Spiele/Schicksalsklinge"`.

| Einstellung | Bedeutung | Leer heißt |
|---|---|---|
| `dsaScript.spielordner` | Ordner der Schicksalsklinge, deutsche Fassung 3.02 | `DSA_GAME_DIR`, sonst der Ordner von GOG |
| `dsaScript.repo` | Ordner von RealmsOfArkaniaMod | das Repo, aus dem gepackt wurde |
| `dsaScript.programm` | das gebaute Spiel `SCHICK_PORT.EXE` | `Nativ/build/SCHICK_PORT.EXE` im Repo |
| `dsaScript.spielstaende` | Ordner für Spielstände | das Spiel wählt selbst |
| `dsaScript.fenster` | Spiel im Fenster | ja |
| `dsaScript.pruefenBeimSpeichern` | Prüfung nach jedem Speichern | ja |

**Voraussetzungen:** einmal `python test/abenteuer/bauen.py` (die Prüfung) und `python Nativ/bauen_port.py alles` (das Spiel), siehe [Installieren](../../docs/installieren.md). Node bringt VS Code selbst mit.

Mehr: [Im Editor schreiben](../../docs/dsa-script/editor.md), Technik des Neuladens: [live-skript.md](../../docs/live-skript.md).

## Entwickeln

| Was | Wie |
|---|---|
| Befehlsliste und Hilfe neu | `python Nativ/tools/skript_tabellen.py` schreibt `befehle.json` aus `befehle.txt` und `hilfe/*.json` |
| Test ohne VS Code | `node editor/vscode/test/kern_test.js` |
| Test in VS Code | `node editor/vscode/test/vscode_test.js`, mit `DSA_PROGRAMM=<SCHICK_PORT.EXE>` auch Spiel starten und beenden. Eigenes, leeres Profil |
| Packen und einbauen | `python editor/vscode/packen.py --einbauen`, dann „Developer: Reload Window“ |
| Ohne Einbauen ausprobieren | diesen Ordner öffnen und F5, oder `code --extensionDevelopmentPath=editor/vscode abenteuer/muehle` |

**Aufbau:**
- `kern.js` enthält alles ohne VS Code: Vorschläge, Hilfe, eigene Namen, Verweise, Umbenennen, Meldungen der Prüfung. Den Kern nutzt auch der Editor im Browser (`web/seite/editor.js`).
- `extension.js` verbindet ihn mit VS Code und startet Prüfung und Spiel.
- Keine fremden Pakete, nichts zu übersetzen.

**Hilfe zu Namen des Spiels:**
- `hilfe/*.json` enthält je Gruppe die Felder `text`, `wirkung` oder `im_spiel`, `nutzen`, `unsicher` und `code` (Fundstelle im Quelltext). Die Texte sind selbst geschrieben, nichts aus dem Handbuch.
- Zahlen und Bilder liest `kern.js` zur Laufzeit: Tabellen aus `SCHICKM.EXE`, `ITEMS.DAT`, `MONSTER.DAT`, `FIGHT.LST`, `GGSTS.NVF`, `IN_HEADS.NVF`, `ANIS` (Ortsbilder), `TEMPICON` und den Kampffiguren (`MONSTER`, `MFIGS`, `WFIGS`) aus `SCHICK.DAT`. Die drehende Figur ist ein GIF aus den vier Blickrichtungen, gebaut in `kern.js`. Die Adressen stehen in [gelerntes.md](../../docs/gelerntes.md).
- Die Bilder legt die Erweiterung vergrößert in `%TEMP%/dsa-script-hilfe/` ab.

**Icons:** `icon.py` schneidet sie beim Packen aus den Spieldaten: die Kugel aus dem Logo „Das Schwarze Auge“ (`DSALOGO.DAT` in `DSAGEN.DAT`) und den Schriftzug aus dem Intro (`TLOGO.ULI`). Sie stehen nur in der `.vsix`, nie im Repo.
