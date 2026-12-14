# DSA Script

DSA Script ist die Skriptsprache für Abenteuer. Damit sind die Schicksalsklinge (`abenteuer/schicksalsklinge/`) und das Wüstengrab (`abenteuer/sonnenkoenig/`) geschrieben. Ein neues Abenteuer braucht kein C und keinen Neubau des Spiels.

## Was steht wo?

| Datei | Wofür |
|---|---|
| [sprache.md](sprache.md) | Aufbau der Sprache: Blöcke, Bedingungen, Schleifen, Variablen, Funktionen, Truhen. **Hier anfangen** |
| [ereignisse.md](ereignisse.md) | Extension Points: wann das Spiel das Skript fragt und welche Antwort es erwartet |
| [befehle.md](befehle.md) | Nachschlagen: alle Befehle, Merker und festen Namen |
| [abenteuer-bauen.md](abenteuer-bauen.md) | Ordner, Karten, Starten, Testen |

## Kleines Beispiel

```
ergänzt "schicksalsklinge"            # ändert nur Teile der Schicksalsklinge

variable gewarnt = 0                  # gilt, bis das Spiel beendet wird

funktion stolperfalle(held)           # eigener Befehl
  wenn eigenschaftsprobe(held, eigenschaft.ge, 2) <= 0
    ausgabe format("%s stolpert!", name(held))
    schaden held, 1W6

dungeon 4                             # Wolfshöhle
  eingang 0,7,14, nord
  schritt                             # läuft nach jedem Schritt
    hier = feld(ebene, x, y)
    wenn hier = feld(0,7,12) und hier != feld_davor
      wiederhole                      # fragen, bis eine Antwort kommt
        antwort = frage("Ein Seil spannt sich über den Gang.", "Darübersteigen", "Weiterlaufen")
      bis antwort != -1
      wenn antwort = 2
        stolperfalle erster_held()
    feld_davor = hier

bei zeit_tag                          # Extension Point: jeden Tag nach Mitternacht
  wenn nicht gewarnt
    ausgabe "Ein neuer Tag beginnt."
    gewarnt = 1
```

Ablauf: Das Spiel übersetzt beim Start alle `.abt`-Dateien des Ordners. Ein Schreibfehler beendet es mit Datei und Zeile.
