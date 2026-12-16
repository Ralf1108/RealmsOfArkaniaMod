# Erste Schritte: dein erstes Abenteuer

In etwa sechs kleinen Schritten wird aus der Vorlage dein eigenes Abenteuer. Vorher einmal [installieren](../installieren.md). Befehle immer im Ordner des Repos eingeben.

## 1. Die Vorlage kopieren

```powershell
Copy-Item -Recurse abenteuer\vorlage abenteuer\mein_abenteuer
Remove-Item abenteuer\mein_abenteuer\versionen.json, abenteuer\mein_abenteuer\nutzung.json
```

Die beiden gelöschten Dateien gehören zur Vorlage. Übrig bleiben:

| Datei | Inhalt |
|---|---|
| `start.abt` | die Geschichte, als Skript |
| `dorf.json` | der Plan des Dorfs |
| `keller.json` | die Karte des Kellers mit einem Kampf |
| `loesung.json`, `test.json` | zum automatischen Durchspielen |

## 2. Starten

1. Den Ordner `abenteuer/mein_abenteuer` in VS Code öffnen.
2. `start.abt` öffnen und oben den Titel ändern:
   ```
   abenteuer "Mein erstes Abenteuer"
   ```
3. Speichern und auf **▶** klicken.
4. Im Spiel „Neu beginnen“ wählen. Du stehst im Dorf Birkenau.

Das Spiel bleibt ab jetzt offen. Nach jedem Speichern lädt es dein Abenteuer neu.

## 3. Etwas finden lassen

Ein Feld im Dorf soll ein Geheimnis haben. Im Block `ort dorf`, unter die Stelle am Brunnen:

```
  stelle 10,5 einmal
    ausgabe "Im Gras blinkt etwas. Ihr findet ein altes Hufeisen!"
    gib gegenstände.glücksbringer
```

- `stelle 10,5` ist das Feld in Spalte 10, Zeile 5 von `dorf.json`. Gezählt wird ab 0.
- `einmal`: nur beim ersten Betreten.
- **Die Einrückung zählt:** Was weiter rechts steht, gehört zur Zeile darüber.

Das Hufeisen gibt es im Spiel noch nicht. Deshalb kommt es weiter oben dazu, unter die Zeilen mit `merker`:

```
gegenstand glücksbringer "Altes Hufeisen"
  wie gegenstände.kristall
  gewicht 20
  preis 50
  artikel das
```

`wie` nennt ein Vorbild aus dem Spiel. Von ihm kommt alles, was du nicht selbst angibst. Speichern, im Spiel zum Feld laufen, fertig.

## 4. Ein Haus mit einer Figur

**Im Plan:** In `dorf.json` steht in Zeile 5 ein Wohnhaus `a`. Mach daraus ein `M`:

```
    ",,,......p.M,,,,",
```

Darunter, bei `"gebäude"`, erklärst du das `M`:

```
    "M": {"art": "sonder", "nummer": 2, "name": "Haus des Müllers"},
```

**Im Skript:** Oben einen neuen Merker anlegen:

```
merker mehl_bekommen
```

Und im Block `ort dorf` das Gespräch:

```
  gebäude "Haus des Müllers"
    wenn mehl_bekommen
      ausgabe "„Mehr kann ich euch nicht geben“, brummt der Müller."
      zurück 1
    antwort = frage("Der Müller mustert euch. „Was wollt ihr?“", "Um Essen bitten", "Wieder gehen")
    wenn antwort = 1
      held = bester_held(talente.feilschen)
      wenn talentprobe(held, talente.feilschen, 0) > 0
        mehl_bekommen = 1
        gib gegenstände.proviantpaket
        ausgabe format("%s findet die richtigen Worte. Der Müller gibt euch ein Proviantpaket.", name(held))
      sonst
        ausgabe "„Bettler habe ich genug“, knurrt der Müller."
    zurück 1
```

- Ein `merker` merkt sich eine Zahl, auch im Spielstand. Er beginnt mit 0, also „nein“.
- `frage` zeigt Antworten und liefert die Nummer der gewählten.
- `talentprobe` würfelt. Größer als 0 heißt gelungen.
- `zurück 1` beendet den Besuch, die Gruppe steht wieder vor dem Haus.

## 5. Prüfen

VS Code prüft bei jedem Speichern. In der Konsole geht es so:

```powershell
node abenteuer/pruefen.mjs abenteuer/mein_abenteuer
```

Die Prüfung nennt Datei und Zeile und oft gleich die Lösung:

```
Fehler: start.abt, Zeile 43: unbekannt: talente.feilshen. Meinst du talente.feilschen?
```

- **Fehler** musst du beheben, sonst startet das Abenteuer nicht.
- **Hinweise** sind nur verdächtig. Lies sie und entscheide selbst.

## 6. Automatisch durchspielen

Lass den Rechner testen. Ersetze den Inhalt von `test.json`:

```json
{
  "tests": {
    "Müller und Hufeisen": [
      {"stadt": [10, 5], "erwarte": "HUFEISEN"},
      {"proben": "gelingen", "hinein": [11, 5], "antworte": {"WAS WOLLT IHR": "ESSEN"}, "erwarte": "PROVIANTPAKET"}
    ]
  }
}
```

```powershell
node abenteuer/spielen.mjs abenteuer/mein_abenteuer
```

Am Ende steht „BESTANDEN“. `loesung.json` spielt dabei die Geschichte der Vorlage bis zum Schluss. Baust du sie um, passe auch die Lösung an.

## Wie weiter?

| Du willst | Lies |
|---|---|
| deine Geschichte planen | [Ein Abenteuer bauen](abenteuer-bauen.md) |
| die Sprache richtig verstehen | [Die Sprache](sprache.md) |
| Karten zeichnen und Kämpfe aufstellen | [Karten und Kämpfe](daten.md) |
| eigene Bilder | [Bilder](bilder.md) |
| ein größeres Beispiel lesen | [Die Mühle am Schwarzbach](../../abenteuer/muehle/start.abt) |
