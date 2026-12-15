# Eigene Welt: Orte, Wege, Städte

Nur in eigenständigen Abenteuern. Sobald ein Abenteuer einen `ort` hat, gelten nur noch seine eigenen Orte und Wege, die der Schicksalsklinge sind weg. Vorbild: [abenteuer/suedweg/](../../abenteuer/suedweg/).

Jeder Ort, jede Kreuzung, jeder Weg und jeder Dungeon bekommt einen Namen. Er gilt überall im Skript, egal in welcher Datei und Reihenfolge.

```
dsa_script 1.0
abenteuer "Der Salzpfad"

beginn flomersheim, 8, 4, nord              # Ort, Feld x, y und Blickrichtung

ort flomersheim "Flomersheim", 226, 172         # Name, Aufschrift, Lage auf der Landkarte
  plan "flomersheim"                        # Stadtplan, siehe unten
  stelle 8,4                            # beim Betreten dieses Felds, jedes Mal
    ausgabe "Am Brunnen steht ein Händler."
  stelle 8,5 einmal                     # nur beim ersten Mal
    ausgabe "Flomersheim riecht nach frischem Brot."
  gebäude "Rehkeule"                    # beim Betreten, Name wie im Stadtplan
    ausgabe "Alle Gespräche verstummen."

kreuzung galgenberg "Galgenberg", 238, 185
  ankunft                               # danach wählt der Spieler den nächsten Weg
    wenn janein("Hier liegt ein altes Grab. Hineingehen?")
      dungeon_betreten grab

weg salzpfad
  von flomersheim 2 nach galgenberg         # 2 = Wegweiser Nummer 2 in Flomersheim, ohne Zahl Nummer 1
  länge 20                              # Meilen
  über 230,178, 236,180                 # freiwillig: Punkte auf der Karte, sonst gerade Linie
  tempo -20                             # freiwillig: Prozent, hier langsamer
  begegnungen 10                        # freiwillig: Prozent je Tag
  stelle 12                             # nach 12 Meilen, vom ersten Ort aus gezählt, auf Hin- und Rückweg
    ausgabe "Ein Wagen liegt im Graben."

dungeon grab "grab"                     # Karte in grab.json
  eingang 0,7,14, nord
  ausgang 0,7,15                        # zurück an die Kreuzung
  stelle 0,7,12                         # Ebene, x, y
    ausgabe "Der Boden knirscht."

bei weg_gesperrt salzpfad
  wenn jahreszeit() = jahreszeiten.winter
    ausgabe "Der Pfad ist verschneit."
    zurück 1
```

- `stelle` gilt bei jedem Betreten, mit `einmal` nur beim ersten Mal. Das geht im Ort, am Weg und im Dungeon.
- Felder im Ort lassen sich in der Karte benennen: `stelle brunnen`, siehe [Marken](sprache.md#marken).
- `gebäude` läuft, bevor sich das Haus öffnet. Danach geht es wie üblich weiter. Mit `zurück 1` bleibt die Gruppe stattdessen draußen. Für ein Gebäude der Art `sonder` ist das die einzige Handlung.
- In einen Dungeon kommt die Gruppe mit `dungeon_betreten` aus einem `gebäude`, einer `stelle` oder einer `ankunft`. `ausgang` und `dungeon_verlassen` bringen sie zurück: vor das Haus, an die Kreuzung oder, wenn es unterwegs war, ans Ziel der Reise. An der Kreuzung läuft `ankunft` dann noch einmal. Was dort nur einmal geschehen soll, braucht einen Merker.
- `auf_karte galgenberg` stellt die Gruppe an eine Kreuzung.
- `bilder` im Ort sagt, welcher Bildersatz gerade gilt, zum Beispiel nach einem Brand. Siehe [Bildersatz einer Stadt](daten.md#bildersatz-einer-stadt).
- Die Landkarte (320 x 200 Punkte) ist die des Spiels oder eine eigene als PNG, eingetragen in `ressourcen.json`, siehe [daten.md](daten.md#eigene-bilder-und-porträts). Eigene Orte werden als rote Punkte eingezeichnet. Auf der Karte des Spiels bleiben die aufgemalten alten Orte sichtbar, haben aber keine Wirkung.

## Stadtplan

Der Plan einer Stadt ist eine JSON-Datei, hier `flomersheim.json`: 16 Zeilen mit 16 Zeichen, dazu die Gebäude als Bausteine. Beschreibung und Beispiel: [daten.md](daten.md#stadt).

Wohin ein Wegweiser führt, steht nur beim Weg: Jeder Weg, der an diesem Wegweiser beginnt oder endet, erscheint dort zur Auswahl.

## Grenzen

52 Orte und Kreuzungen zusammen, 59 Wege, 5 Wege je Wegweiser, 15 Stellen je Weg und 150 insgesamt, 255 Meilen je Weg, 15 Dungeons, 149 Gebäudefelder je Stadt. Seewege gibt es für eigene Orte noch nicht.

Geprüft durch automatisches Durchspielen: Reise, Stellen am Weg, in der Stadt und im Dungeon, `einmal`, Marken, Kreuzung, Umkehren, Speichern und Laden, Herberge und Krämer betreten, `gebäude` mit `sonder`, Dungeon aus der Stadt betreten und über `ausgang` verlassen. Noch nicht ausprobiert: Dungeon von einer Kreuzung oder vom Weg aus, `auf_karte`, `tempo`, `begegnungen`, Einkaufen und Übernachten in eigenen Städten.
