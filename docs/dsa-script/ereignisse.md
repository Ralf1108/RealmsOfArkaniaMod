# Ereignisse: wo das Spiel das Abenteuer fragt

Das sind die Extension Points. An jeder dieser Stellen ruft das Basissystem den passenden Block im Skript auf. Fehlt der Block, gilt das Grundverhalten in der letzten Spalte.

```
dsa_script 1.0
abenteuer "Der Pass"

zahl passweg = 34                     # Nummer eines Landwegs, Name frei gewählt

bei weg_gesperrt passweg              # gilt nur für diesen Landweg
  zurück 1

bei weg_gesperrt (landweg)            # gilt für alle übrigen, die Nummer ist die erste Angabe
  zurück jahreszeit() = jahreszeit.winter

bei tür (x, y)
  wenn x = 7 und y = 3 und besitzer(gegenstand.goldener_schlüssel) = -1
    ausgabe "Die Tür ist verschlossen."
    zurück tür.erledigt
```

- **Nummer:** danach sucht sich das Spiel den Block aus. „–“ heißt, es gibt nur einen Block ohne Nummer.
- **Angaben:** stehen in Klammern in dieser Reihenfolge, die Namen sind frei wählbar. Fehlt im Block die Nummer, kommt sie als erste Angabe davor.
- **Ergebnis:** mit `zurück`. Wo „–“ steht, erwartet das Spiel keins.
- Zu viele Angaben oder eine Nummer, wo es keine gibt, meldet das Spiel beim Laden.

Fassungen: [versionen.md](versionen.md). Sprache: [sprache.md](sprache.md), Befehle: [befehle.md](befehle.md).

## Zeit und Spielbeginn

| Ereignis | Nummer | Angaben | Wann, Ergebnis | Ohne Block |
|---|---|---|---|---|
| `neues_spiel` | – | – | neues Spiel eines eigenständigen Abenteuers, die Gruppe steht bereit | nichts |
| `zeit_stunde` | – | – | jede Stunde | nichts |
| `zeit_tag` | – | – | nach Mitternacht, das Datum ist schon weitergestellt | nichts |
| `zeit_monat` | – | – | Monatswechsel | nichts |

## Dungeon

Schritte, Truhen und Kampftexte stehen im Block `dungeon`, siehe [sprache.md](sprache.md).

| Ereignis | Nummer | Angaben | Wann, Ergebnis | Ohne Block |
|---|---|---|---|---|
| `dungeon_betreten` | Dungeon | – | beim Betreten | nichts |
| `dungeon_verlassen` | – | – | beim Verlassen | nichts |
| `hebel_da` | – | – | 1 = auf diesem Feld gibt es ein Hebelsymbol | 0 |
| `hebel` | – | – | Hebelsymbol angeklickt | nichts |
| `tür` | – | x, y | vor dem Öffnen und Schließen: `tür.frei`, `tür.gesperrt` oder `tür.erledigt` (das Skript hat geantwortet) | 0 |
| `gegenstand_abgelegt` | Gegenstand | – | ein Gegenstand wurde abgelegt | nichts |
| `gegenstand_benutzt` | Gegenstand | – | Schriftstücke und Sonderstücke ohne allgemeine Regel | nichts |

## Kampf

| Ereignis | Nummer | Angaben | Wann, Ergebnis | Ohne Block |
|---|---|---|---|---|
| `kampf_runde` | – | – | nach jeder Runde | nichts |
| `kampf_gegner_neu` | – | gegner | ein Gegner wurde aufgestellt | nichts |
| `kampf_gegnerzug` | – | gegner | bevor ein Gegner zieht | nichts |
| `kampf_gegner_tot` | – | gegner | ein Gegner ist gefallen | nichts |
| `kampf_vorteil` | – | held, gegner | Zuschlag auf AT, PA und TP | 0 |

## Orte

Felder in der Stadt, Kreuzungen und Stellen am Weg stehen im Block des Orts oder Wegs, siehe [welt.md](welt.md).

| Ereignis | Nummer | Angaben | Wann, Ergebnis | Ohne Block |
|---|---|---|---|---|
| `ort_betreten` | Stadt | – | Ortsfeld betreten: 0 oder 1 = das Skript hat es behandelt, -1 = wie üblich | -1 |
| `sondergebäude` | – | – | Sondergebäude betreten | nichts |

## Reise

| Ereignis | Nummer | Angaben | Wann, Ergebnis | Ohne Block |
|---|---|---|---|---|
| `weg_gesperrt` | Weg | – | 1 = gesperrt. Den Grund nennt das Skript mit `ausgabe` | 0 |
| `reise_tag` | – | – | morgens: was passiert heute | nichts |
| `reiseereignis` | Ereignis | – | Ereignis auf dem Weg | nichts |
| `reise_begegnung` | Landweg | – | zufällige Begegnung | nichts |
