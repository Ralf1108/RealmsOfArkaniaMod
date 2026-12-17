# An der Erweiterung arbeiten

Bedienung: [README.md](README.md). Wie das Neuladen im Spiel funktioniert: [live-skript.md](../../docs/live-skript.md).

| Was | Wie |
|---|---|
| Befehlsliste und Hilfe neu | `python Nativ/tools/skript_tabellen.py` schreibt `befehle.json` aus `befehle.txt`, `hilfe/*.json` und `hilfe/beispiele.txt` |
| Test ohne VS Code | `node editor/vscode/test/kern_test.js` |
| Test in VS Code | `node editor/vscode/test/vscode_test.js`, mit `DSA_PROGRAMM=<SCHICK_PORT.EXE>` auch Spiel starten und beenden. Eigenes, leeres Profil |
| Packen und einbauen | `python editor/vscode/packen.py --einbauen`, dann „Developer: Reload Window“ |
| Ohne Einbauen ausprobieren | diesen Ordner öffnen und F5, oder `code --extensionDevelopmentPath=editor/vscode abenteuer/muehle` |

**Aufbau:**
- `kern.js` enthält alles ohne VS Code: Vorschläge, Hilfe, eigene Namen, Verweise, Umbenennen, Meldungen der Prüfung. Den Kern nutzt auch der Editor im Browser (`web/seite/editor.js`).
- `extension.js` verbindet ihn mit VS Code und startet Prüfung und Spiel.
- `anlegen.js` kopiert `abenteuer/vorlage` für den Befehl „Neues Abenteuer anlegen“.
- `einfuehrung/*.md` sind die Seiten der Einführung in VS Code. Ihre Schritte stehen in `package.json` unter `walkthroughs`.
- Keine fremden Pakete, nichts zu übersetzen.

**Beispiele in der Hilfe:** `hilfe/beispiele.txt`, ein Abschnitt je Befehl, Stichwort oder Ereignis. Danach `python Nativ/tools/skript_tabellen.py`. Der Test `node test/abenteuer/pruefe.mjs --sprache` übersetzt jedes Beispiel und jeden Baustein mit dem Übersetzer des Spiels.

**README und Links:** Diese README erscheint in VS Code unter „Erweiterungen“. Dort führen Verweise wie `../../docs/` ins Leere, darum macht `packen.py` daraus Adressen auf GitHub (Branch `modularisierung`). Sie zeigen also den zuletzt gepushten Stand. Neues für Nutzer gehört dazu in [CHANGELOG.md](CHANGELOG.md), mit neuer Nummer in `package.json`.

**Hilfe zu Namen des Spiels:**
- `hilfe/*.json` enthält je Gruppe die Felder `text`, `wirkung` oder `im_spiel`, `nutzen`, `unsicher` und `code` (Fundstelle im Quelltext). Die Texte sind selbst geschrieben, nichts aus dem Handbuch.
- Zahlen und Bilder liest `kern.js` zur Laufzeit: Tabellen aus `SCHICKM.EXE`, `ITEMS.DAT`, `MONSTER.DAT`, `FIGHT.LST`, `GGSTS.NVF`, `IN_HEADS.NVF`, `ANIS` (Ortsbilder), `TEMPICON` und den Kampffiguren (`MONSTER`, `MFIGS`, `WFIGS`) aus `SCHICK.DAT`. Die drehende Figur ist ein GIF aus den vier Blickrichtungen, gebaut in `kern.js`. Die Adressen stehen in [gelerntes.md](../../docs/gelerntes.md).
- Die Bilder legt die Erweiterung vergrößert in `%TEMP%/dsa-script-hilfe/` ab.

**Icons:** `icon.py` schneidet sie beim Packen aus den Spieldaten: die Kugel aus dem Logo „Das Schwarze Auge“ (`DSALOGO.DAT` in `DSAGEN.DAT`) und den Schriftzug aus dem Intro (`TLOGO.ULI`). Sie stehen nur in der `.vsix`, nie im Repo.

**Häkchen „Automatische Aktualisierung“:** Nach jedem `packen.py --einbauen` ist es aus. Das macht VS Code selbst (gelesen im Programmcode von 1.151): Wer eine `.vsix` einbaut, legt damit diese Version fest (`pinned` in `~/.vscode/extensions/extensions.json`). Ohne Folgen, weil die Erweiterung nicht im Marketplace steht und es dort nichts zu aktualisieren gibt.
