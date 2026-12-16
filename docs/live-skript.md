# Plan: Abenteuer bearbeiten, während das Spiel läuft

Stand 16.12.2026. Nichts davon ist gebaut. Was hier über den Code steht, stammt aus dem Lesen von `Nativ/abenteuer/skript.c`, `skript.h`, `abenteuer.c`, `abenteuer/pruefen.mjs` und `web/seite/start.js`, nicht aus Versuchen.

## Ziel

Das Spiel läuft, daneben ist der Ordner des Abenteuers im Editor offen. Nach dem Speichern lädt das Spiel das Skript neu, die Gruppe bleibt, wo sie ist, und die Merker behalten ihre Werte. Fehler zeigt der Editor schon beim Speichern an der richtigen Zeile.

Heute heißt jede Änderung: Spiel beenden, prüfen, neu starten, Spielstand laden, zur Stelle laufen. Mit Neuladen fällt das weg, und man kann eine Szene ändern und gleich wieder ausprobieren.

## Was es schon gibt

| Baustein | Wo | Nutzen für das Neuladen |
|---|---|---|
| Skripte werden beim Start übersetzt und dann gedeutet, nicht in das Spiel gebaut | `skript.c` | Neuladen braucht keinen neuen Bau |
| Laden ganz oder gar nicht: bei einem Fehler gelten alle Dateien nicht, die Zähler werden zurückgesetzt | `lade_alle()` in `skript.c` | Die Zähler sind genau die Stellen, die ein Zurücksetzen braucht |
| Merker als Text sichern und zurücklesen, unbekannte Namen stören nicht, fehlende behalten ihren Startwert | `skript_sichern()`, `skript_lesen()` | Die Merker überleben das Neuladen |
| Fehlermeldung mit Datei und Zeile | `skript_meldung()` | Der Editor kann die Zeile markieren |
| Prüfung ohne Fenster, dieselbe wie beim Start des Spiels | `node abenteuer/pruefen.mjs <ordner>` (WebAssembly mit `DSA_PRUEFEN`) | Fehler im Editor, ohne das Spiel zu stören |
| Alle Befehle und Merker mit Angaben und Beschreibung | `Nativ/abenteuer/befehle.txt`, `Nativ/tools/skript_tabellen.py` | Grundlage für Vorschläge und Hilfe im Editor |
| Windows-Bau | `Nativ/build/SCHICK_PORT.EXE --abenteuer <ordner>` | Das Spiel läuft in einem eigenen Fenster neben dem Editor |

Eigene Gegenstände und Monster haben Nummern ab 254 und 79. Ändert sich ihre Reihenfolge beim Neuladen, verschieben sich die Nummern im Gepäck. Das löst der [Plan: Gegenstände über Abenteuer hinweg](../dsa-script.md#plan-gegenstände-über-abenteuer-hinweg), Punkt 2 (Nummern beim Laden neu vergeben). Bis dahin gilt: eigene Gegenstände beim Arbeiten nur hinten anfügen.

## Entscheidung: Visual Studio Code statt Browser

| | Erweiterung für VS Code | Browser: Spiel links, Editor rechts |
|---|---|---|
| Wo die Dateien liegen | im Ordner des Abenteuers auf der Platte, mit Git | im Speicher des Browsers (IndexedDB). Heute holt `start.js` das Abenteuer per `fetch` vom Server und schreibt es in den Speicher des Spiels. Zurück auf die Platte nur über Herunterladen oder die Dateizugriffs-Schnittstelle (nur Chrome und Edge) |
| Bilder, Karten, JSON | wie jede andere Datei im Ordner | Hochladen und Verwalten selbst bauen |
| Farben für die Sprache | eine Grammatikdatei (JSON) | Monaco einbauen, Sprache dort anmelden |
| Vorschläge und Hilfe | eine kleine Erweiterung liest eine aus `befehle.txt` erzeugte Liste | gleich viel Arbeit wie bei VS Code |
| Fehler beim Speichern | `pruefen.mjs` aufrufen, Zeilen „Datei, Zeile n“ in Markierungen umsetzen | dieselbe Prüfung im Hintergrund der Seite laufen lassen |
| Dateibaum, Suchen, Git, mehrere Dateien | hat VS Code | selbst bauen oder fehlt |
| Spiel und Editor verbinden | das Spiel beobachtet den Ordner oder lädt per Taste neu | beides auf einer Seite, direkt |
| Aufwand (geschätzt) | klein | deutlich größer |

VS Code ist kostenlos und hat schon alles außer der Sprache. Zu bauen ist nur, was DSA Script betrifft. Der Browser lohnt sich erst, wenn jemand ohne Installation Abenteuer schreiben soll. Er bleibt ein späterer Schritt und nutzt dann dieselbe Grammatik und dieselbe Liste der Befehle.

## Stufen

### Stufe 1: Neuladen im Spiel

1. **Taste und Beobachten.** Eine Taste lädt neu (welche, ist noch offen: frei sein muss sie im Spiel und im Browser). Dazu ein Schalter, mit dem das Spiel den Ordner beobachtet und nach jedem Speichern selbst neu lädt.
2. **Nur an einem ruhigen Punkt.** Ein laufendes Ereignis, das auf eine Antwort wartet, steckt mitten im Programmablauf, im Browser unter Asyncify. Die Taste setzt deshalb nur einen Wunsch, die Hauptschleife führt ihn aus, wenn kein Ereignis läuft.
3. **Neu laden.**
   - Merker mit `skript_sichern()` in einen Puffer schreiben.
   - Alle Skripttabellen auf den Stand nach dem Basisabenteuer (`ergänzt`) zurücksetzen. Die Zähler aus `lade_alle()` merken sich dafür nach dem Basisabenteuer ihren Stand. Dazu kommen, was `daten.c`, `ressourcen.c` und `welt.c` aus dem Abenteuer aufgebaut haben.
   - `skript_lade_ordner()` wie beim Start.
   - Merker mit `skript_lesen()` zurück.
4. **Bei einem Fehler weiterspielen.** Schlägt das Laden fehl, zeigt das Spiel die Meldung mit Datei und Zeile und läuft mit der alten Fassung weiter. Dazu das Neue erst mit der Prüfung ansehen und nur bei Erfolg tauschen, oder die alten Texte im Speicher halten und bei einem Fehler wieder laden. Was einfacher ist, zeigt der Code.
5. **Ort neu betreten.** Karten, Stadtpläne, Kämpfe und Ortsbilder baut `daten.c` beim Betreten. Damit Änderungen daran zu sehen sind, betritt das Spiel den aktuellen Ort neu, ohne dessen Ereignisse beim Betreten noch einmal auszulösen (offen: geht das überall?).
6. **Test.** Ein neuer Fall in `pruefe.mjs`: Abenteuer laden, Merker setzen, ein geändertes Skript neu laden, Merker und Lage vergleichen. Dazu ein Fall mit einem Fehler im neuen Skript.

### Stufe 2: Erweiterung für VS Code

Eigener Ordner im Repo, etwa `editor/vscode/`.

- **Farben:** Grammatik für `.abt` (Schlüsselwörter, Texte, Zahlen, Kommentare, `bei …`-Blöcke).
- **Vorschläge und Hilfe:** `skript_tabellen.py` schreibt zusätzlich eine JSON-Liste aller Befehle und Merker mit Angaben, Beschreibung und Fassung (`@1.1`). Die Erweiterung schlägt daraus vor und zeigt die Beschreibung, wenn die Maus über einem Wort steht. Eigene Namen aus dem Abenteuer (Orte, Merker, Funktionen) kommen später dazu.
- **Fehler:** Beim Speichern `node abenteuer/pruefen.mjs <ordner>` aufrufen, die Zeilen „Fehler: Datei, Zeile n: …“ und „Hinweis: …“ als Markierungen zeigen. Die Prüfung braucht den Bau aus `test/abenteuer/bauen.py` und die Spieldaten in `DSA_GAME_DIR`.
- **Spiel starten:** ein Befehl in VS Code, der `SCHICK_PORT.EXE --abenteuer <ordner>` mit Beobachten startet.
- **Vorlagen:** Bausteine für häufige Blöcke, etwa Ort, Ereignis, Frage, Truhe.

Erst wenn das trägt, lohnt ein Sprachserver (LSP), etwa für „Gehe zu Definition“ bei eigenen Funktionen und Merkern.

### Stufe 3: Komfort (Ideen)

- Aus dem Editor an eine Stelle springen: Ort, Dungeonebene, Feld (`versetze`, seit 1.1 auch `springe` auf jede Dungeonebene). Der Editor schreibt den Wunsch in eine Datei, die das Spiel beobachtet.
- Merker live ansehen und ändern.
- Klick auf eine Fehlermeldung im Spiel öffnet die Zeile im Editor.

## Offene Punkte und Risiken

- Hält das Spiel irgendwo Zeiger auf Texte oder Tabellen des alten Skripts, etwa in einem offenen Menü? Vor Stufe 1 durchsuchen.
- Merker, die beim Bearbeiten umbenannt werden, verlieren ihren Wert. Wie bei einer neuen Version, nur ohne `umstellung`.
- Die Grenze `GESPEICHERT` für gesicherte Merker gilt auch beim Neuladen.
- Was ändert sich am Weltzustand, wenn Orte, Wege oder die Landkarte wegfallen, auf denen die Gruppe gerade steht? Dann an einen sicheren Ort setzen und melden.
- Wie lange `pruefen.mjs` für ein Abenteuer braucht, ist nicht gemessen. Bei mehr als etwa einer Sekunde nur beim Speichern prüfen, nicht beim Tippen.

## Arbeitsweise

Im Repo arbeiten mehrere Sessions gleichzeitig. Diese Arbeit läuft deshalb in einem eigenen Worktree auf einem eigenen Branch, der von `modularisierung` abzweigt und nach jeder Stufe dorthin zurückgeführt wird. Für Stufe 1 gelten die Tests aus [CLAUDE.md](../CLAUDE.md), dazu der Rauchtest im Browser.
