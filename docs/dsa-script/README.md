# DSA Script

DSA Script ist die Skriptsprache für Abenteuer. Stand: Fassung 1.0 ist am 16.12.2026 festgeschrieben (`Nativ/abenteuer/schnittstelle_1.0.txt`, 899 Zusagen). Damit sind die Schicksalsklinge (`abenteuer/schicksalsklinge/`) und das Wüstengrab (`abenteuer/sonnenkoenig/`) geschrieben. Ein neues Abenteuer braucht kein C und keinen Neubau des Spiels.

## Was steht wo?

| Datei | Wofür |
|---|---|
| [sprache.md](sprache.md) | Aufbau der Sprache: Blöcke, Bedingungen, Schleifen, Variablen, Funktionen, Truhen. **Hier anfangen** |
| [welt.md](welt.md) | Eigene Welt: Orte, Wege, Kreuzungen |
| [daten.md](daten.md) | Alle Dateien eines Abenteuers: Stadtpläne, Dungeonkarten und Kämpfe in JSON, eigene Bilder und Porträts (`ressourcen.json`), Bildersatz einer Stadt |
| [bilder.md](bilder.md) | Bilder: Größen, Farbbereiche, Durchsichtigkeit, Grenzen, was als PNG geht |
| [ereignisse.md](ereignisse.md) | Extension Points: wann das Spiel das Skript fragt und welche Antwort es erwartet |
| [befehle.md](befehle.md) | Nachschlagen: alle Befehle und Merker |
| [namen.md](namen.md) | Nachschlagen: feste Namen für Nummern des Spiels, zum Beispiel `gegenstände.seil` statt 121 |
| [dsa-script.md](../../dsa-script.md) | Arbeitsweise, Prüfwerkzeug, Gelerntes |
| [abenteuer-bauen.md](abenteuer-bauen.md) | Ordner, **Vorlage zum Kopieren**, Starten, Testen, neue Versionen und alte Spielstände |
| [Erweiterung für VS Code](../../editor/vscode/README.md) | im Editor schreiben, während das Spiel daneben läuft und nach jedem Speichern neu lädt |
| [versionen.md](versionen.md) | Fassung der Schnittstelle: was zugesagt ist und wie sie sich ändern darf |
| [grenzen.md](grenzen.md) | Grenzen des heutigen Spiels: welche Zahlen es noch begrenzt und woher das kommt |

## Immer prüfen

```
node abenteuer/pruefen.mjs abenteuer/mein_abenteuer
```

Nach jeder Änderung laufen lassen, vor allem wenn eine KI das Abenteuer geschrieben hat. Das Werkzeug findet Fehler in Skripten, Karten, Wegen und Kämpfen, ohne dass jemand spielt, und nennt Datei und Zeile. Was es findet und was nicht: [dsa-script.md](../../dsa-script.md#die-prüfung).

Danach durchspielen lassen, das zeigt, ob es lösbar ist und die Tests in `test.json` bestehen: `node abenteuer/spielen.mjs abenteuer/mein_abenteuer`, siehe [Durchspielen](abenteuer-bauen.md#durchspielen).

## Kleines Beispiel

```
dsa_script 1.0                        # mit dieser Fassung arbeitet das Abenteuer
abenteuer "Die Probe"                 # eigenes Abenteuer mit eigenen Spielständen

merker gewarnt                        # steht im Spielstand, beginnt mit 0

funktion stolperfalle(held)           # eigener Befehl
  wenn eigenschaftsprobe(held, eigenschaften.ge, 2) <= 0
    ausgabe format("%s stolpert!", name(held))
    schaden held, 1W6

bei neues_spiel                       # hier beginnt die Geschichte
  dungeon_betreten grab

dungeon grab "grab"                   # Karte in grab.json
  eingang 0,7,14, nord
  ausgang 0,7,15
  stelle 0,7,12                       # beim Betreten dieses Felds
    antwort = frage_pflicht("Ein Seil spannt sich über den Gang.", "Darübersteigen", "Weiterlaufen")
    wenn antwort = 2
      stolperfalle erster_held()

bei zeit_tag                          # Extension Point: jeden Tag nach Mitternacht
  wenn nicht gewarnt
    ausgabe "Ein neuer Tag beginnt."
    gewarnt = 1
```

Für neue Abenteuer reichen diese Dateien. Wer am Spiel selbst oder an der Schicksalsklinge arbeitet, findet den Rest in [intern.md](intern.md).

Ablauf: Das Spiel beginnt mit `start.abt` und übersetzt es und alle Dateien, die dort mit `lade "name"` stehen. Ein Schreibfehler beendet es mit Datei und Zeile.
