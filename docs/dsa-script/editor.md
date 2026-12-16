# Im Editor, während das Spiel läuft

Links VS Code, rechts das Spiel im Fenster. Du speicherst, und das Spiel zeigt die Änderung sofort.

1. Den Ordner deines Abenteuers in VS Code öffnen und auf **▶** klicken.
2. Das Spielfenster neben VS Code schieben (Windows-Taste und Pfeil).
3. Ändern und speichern. Im Spiel zur Stelle laufen und ansehen.

Die Erweiterung zeigt Farben, Vorschläge und Hilfe und markiert Fehler beim Speichern. Alles dazu in [ihrer README](../../editor/vscode/README.md), Einbau in [Installieren](../installieren.md).

## Regeln beim Neuladen

Das Spiel im Fenster starten, daneben den Ordner im Editor öffnen:

```powershell
$env:DSA_GAME_DIR = "C:\Program Files\GOG Galaxy\Games\Realms of Arkania"
$env:DSA_SAVE_DIR = "D:\Spielstaende"
$env:DSA_BEOBACHTEN = "1"
Nativ\build\SCHICK_PORT.EXE --abenteuer abenteuer\muehle --fenstermodus
```

- **F9** lädt das Abenteuer neu. Mit `DSA_BEOBACHTEN=1` geschieht das auch von selbst, sobald eine Datei im Ordner gespeichert ist und eine Sekunde lang gleich bleibt.
- Neu geladen wird erst an einer ruhigen Stelle: in einem Ort oder Dungeon, ohne Kampf und ohne laufendes Ereignis. In einem Gebäude oder unterwegs auf der Karte wartet das Spiel, bis die Gruppe wieder auf der Straße oder im Dungeon steht.
- Danach ist alles so wie nach Speichern und Laden mit der neuen Fassung: Merker, Gegenstände und Lage bleiben, Orte und Dungeons finden ihren Platz über den Namen, Karten kommen aus den heutigen Dateien, darauf was der Spieler verändert hat. Steht die Gruppe auf einem Feld, das es nicht mehr gibt, kommt sie an den Eingang. Wer `version` erhöht, bekommt die Blöcke `umstellung`.
- Hat das Skript einen Fehler, zeigt das Spiel ihn mit Datei und Zeile, und die alte Fassung läuft weiter.
- Ein umbenannter Merker verliert beim Neuladen seinen Wert, wie bei einer neuen Version ohne `umstellung`.
- Im Fenster der Eingabeaufforderung steht nach jedem Neuladen eine Zeile „Neu geladen“ mit der Dauer.

**Beispiel:** In der Mühle soll die Gruppe am Ende der Gasse in Schwarzbach etwas finden. Der Platz `p` im Stadtplan `dorf.json` liegt bei x 8, y 4, die Gasse endet bei x 12, y 4. Unter `plan "dorf"` im Block `ort dorf`:

```
  stelle 12,4 einmal
    ausgabe "Am Ende der Gasse liegt etwas im Dreck. Ihr findet eine Pistole!"
    gib gegenstände.pistole
```

Dazu oben `gegenstand pistole "Pistole"` mit `wie gegenstände.armbrust`, das Bild mit `python abenteuer/bild.py gegenstand <Bild> bilder/pistole_klein.png` auf 16 x 16 bringen, in `ressourcen.json` einen Namen geben (`"pistole": "bilder/pistole_klein.png"`) und im Gegenstand `icon ressourcen.pistole` schreiben. Weil die Mühle als Version 1 herausgegeben ist (`versionen.json`) und eine neue `einmal`-Stelle den Aufbau der Spielstände ändert, braucht es `version 2`. Ohne sie meldet die Prüfung einen Fehler, und das Spiel lädt nicht neu, sondern spielt die alte Fassung weiter. Zuerst Bild und `ressourcen.json` speichern, dann das Skript, sonst meldet das Speichern dazwischen ein fehlendes Bild.

Bequemer geht es mit der Erweiterung für VS Code in `editor/vscode/`: Farben, Vorschläge, Hilfe, Fehler beim Speichern und ein Knopf, der das Spiel so startet. Installieren mit `python editor/vscode/packen.py --einbauen`, Bedienung in [ihrer README](../../editor/vscode/README.md).
