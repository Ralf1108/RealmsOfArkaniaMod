# Bauen und testen

## Spieldaten

GOG-Fassung, deutsch, V3.02: `C:\Program Files\GOG Galaxy\Games\Realms of Arkania`. Geprüft am 14.12.2026: `SCHICKM.EXE` hat die verlangte Prüfsumme `4ce035f95ead01a8b2553b4487544e5d`. Nie ins Repo kopieren.

## Browser-Fassung

Emscripten 7.0.5 liegt in `D:\Projects\DSA1\src\emsdk`. `bauen_web.py` sucht sonst neben dem Repo, deshalb `EMSDK` setzen:

```powershell
$env:EMSDK = 'D:/Projects/DSA1/src/emsdk'
python web/bauen_web.py
python -m http.server 8085 --bind 127.0.0.1 -d web/dist
```

Im Browser `http://127.0.0.1:8085/` öffnen, Spielordner wählen, starten. Port 8080 war am Rechner schon belegt. Einzelheiten: [web/CLAUDE.md](../web/CLAUDE.md).

## Rauchtest (PC und Handygröße)

```powershell
npm install --prefix web/test playwright-core      # einmalig
$env:CHROME = "$env:LOCALAPPDATA/ms-playwright/chromium-1234/chrome-win64/chrome.exe"
node web/test/rauchtest.js
node web/test/rauchtest.js handy
node web/test/rauchtest.js quer      # dazu abenteuer=sonnenkoenig für das Wüstengrab
```

Lädt die Originaldateien, startet das Spiel bis in den Travia-Tempel, Bilder in `web/test/bilder/`. Server muss laufen.

## Desktop-Bau

`Nativ/bauen_port.py` und `Nativ/CMakeLists.txt` lassen auf Stufe 2 den Abenteuercode weg und legen `abenteuer/` neben das Programm. Ohne diesen Ordner startet das Spiel nicht. Hier ungeprüft, kein Compiler vorhanden.

## Spielcode ändern

1. In `Quelle/` ändern, hinter `#if !defined(__BORLANDC__)`. Dateien sind Latin-1 oder CP437, mit Python und `encoding='latin-1', newline=''` bearbeiten.
2. `python Nativ/tools/quellen_neu.py` erzeugt `Nativ/src/` neu. Nicht `prepare_sources.py` direkt aufrufen, das ändert unter Windows alle Zeilenenden.
3. Bauen, Rauchtest, `python Nativ/tools/kopplung.py`.

## Weitere Fundstellen

- `D:\Projects\DSA1\LLM-Wiki\`: Regeln, Formate, Daten als JSON, alle Dungeons, Handlung. Nicht veröffentlichen.
- `D:\Projects\DSA1\src\schicksalsklinge`, Branch `wuestendungeon`: Prototyp mit eigenem Dungeon (`probe/`).
