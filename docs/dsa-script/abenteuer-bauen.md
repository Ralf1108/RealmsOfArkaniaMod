# Ein eigenes Abenteuer bauen

Ein Abenteuer ist ein Ordner mit Skripten und Dateien. Kein C, kein Neubau des Spiels. Vorbilder: [abenteuer/muehle/](../../abenteuer/muehle/) (Dorf, Weg, Kreuzung, Dungeon, mehrere Lösungen), [abenteuer/sonnenkoenig/](../../abenteuer/sonnenkoenig/) (ein Dungeon, zwei Ebenen, drei Kämpfe, ein Rätsel) und [abenteuer/suedweg/](../../abenteuer/suedweg/) (eigene Stadt, eigene Wege).

## Aufbau des Ordners

| Datei | Inhalt |
|---|---|
| `start.abt` | **Pflicht**, der Einstieg: Fassung, Titel, Beginn. Kleine Abenteuer stehen ganz darin |
| weitere `*.abt` | Teile größerer Abenteuer. `start.abt` lädt sie mit `lade "name"` |
| `*.json` | Stadtpläne, Dungeonkarten und Kämpfe, siehe [daten.md](daten.md) |
| `*.NVF` | freiwillig: eigene Wandbilder, siehe [daten.md](daten.md#bilder) |
| `ressourcen.json`, `*.png` | freiwillig: eigene Ortsbilder und Porträts, siehe [daten.md](daten.md#eigene-bilder-und-porträts) |
| Unterordner | freiwillig: je einer ist ein Bildersatz für Städte, siehe [daten.md](daten.md#bildersatz-einer-stadt). Ausnahme `quelle/`: Rohmaterial, kommt nicht ins Spiel |
| `versionen.json` | schreibt das Werkzeug: was die Spielstände jeder herausgegebenen Version enthalten, siehe [Neue Version](#neue-version-alte-spielstände). Nicht von Hand ändern |
| `nutzung.json` | schreibt das Werkzeug: wie oft das Abenteuer Talente, Zauber und Eigenschaften nennt, siehe [Talente und Zauber zählen](#talente-und-zauber-zählen). Nicht von Hand ändern |
| `loesung.json`, `test.json` | freiwillig: Lösung und Tests zum automatischen [Durchspielen](#durchspielen). Das Spiel liest sie nicht |

Mehr braucht es nicht, auch keinen Übersetzungsschritt. Das Spiel prüft alles beim Start und nennt Fehler mit Datei und Zeile.

## Vorlage

Ein vollständiges kleines Abenteuer: Dorf, Auftrag, Keller, Kampf, Ende. Die Dateien in einen neuen Ordner unter `abenteuer/` kopieren und umbauen. Es liegt auch in [abenteuer/vorlage/](../../abenteuer/vorlage/) und wird bei jedem Testlauf geprüft und durchgespielt. Dort liegen außerdem `loesung.json` und `test.json` als Beispiel zum Anpassen und `versionen.json`, die beim Kopieren wegbleibt: Sie gehört zur Vorlage, siehe [Version festhalten](#version-festhalten).

`start.abt`, dazu gehören `dorf.json` und `keller.json`:

```
# Der Keller der Witwe: eine Vorlage für eigene Abenteuer. Karten: dorf.json und keller.json
# Lösung: im Haus der Witwe den Auftrag annehmen, im Keller die Spinnen besiegen, den Ring aus der Truhe holen, zurück zur Witwe.
dsa_script 1.0
abenteuer "Der Keller der Witwe"
version 1

beginn dorf, platz, nord

merker auftrag                        # 0 = noch nicht gefragt, 1 = angenommen
merker ring_gefunden

bei neues_spiel
  ausgabe "Euer Weg führt in ein kleines Dorf. In einem Haus am Platz brennt noch Licht."

funktion witwe(satz)
  gesicht gesichter.alte_frau
  dialog mit_gesicht, "Witwe Alruna", satz

ort dorf "Birkenau", 200, 150
  plan "dorf"

  stelle brunnen einmal
    ausgabe "Am Brunnen hört ihr zwei Mägde flüstern: „Bei der Witwe Alruna rumort es nachts im Keller.“"

  gebäude "Haus der Witwe"
    wenn ring_gefunden
      witwe "„Mein Ring! Dass ich den noch einmal sehe.“"
      ap_jeder 20
      abenteuer_ende "Die Witwe bewirtet euch, bis der Morgen graut.\n\nIhr habt das Abenteuer bestanden!"
    wenn nicht auftrag
      gesicht gesichter.alte_frau
      antwort = dialog_pflicht(mit_gesicht, "Witwe Alruna", "„In meinem Keller sind Spinnen, groß wie Hunde. Und irgendwo da unten liegt mein Ehering. Helft ihr mir?“", "„Natürlich.“", "„Ein andermal.“")
      wenn antwort = 2
        zurück 1                      # die Gruppe bleibt draußen
      auftrag = 1
    wenn janein("Die Kellertür steht offen. Hinabsteigen?")
      dungeon_betreten keller
    zurück 1

dungeon keller "keller"
  eingang eingang, nord
  bilder stein
  ausgang treppe                      # zurück vor das Haus

  stelle spuren einmal
    held = erster_held()
    wenn talentprobe(held, talente.faehrtensuchen, 0) > 0
      ausgabe format("%s kniet nieder. Klebrige Fäden, ganz frisch. Sie führen nach Westen.", name(held))
      ap_jeder 2
    sonst
      ausgabe "Es knirscht unter euren Füßen, mehr könnt ihr nicht erkennen."

  kampftext (kampf)
    ausgabe "Aus der Dunkelheit glitzern viele Augen. Die Spinnen greifen an!"

  truhe kiste
    ap 5
    geld 100
    beute
      wenn nicht ring_gefunden
        ring_gefunden = 1
        ausgabe "Zwischen Lumpen und alten Netzen glänzt ein schmaler Goldring."
      sonst
        ausgabe "Hier ist nichts mehr zu holen."
```

Von der Geschichte zum Abenteuer, in dieser Reihenfolge:

1. Orte und Dungeons der Geschichte auflisten, je einen kurzen Namen vergeben.
2. Karten zeichnen (JSON), Felder mit Bedeutung als [Marken](daten.md#marken) benennen.
3. Merker festlegen: Was muss sich das Spiel für später merken? Je Faden der Geschichte einer, mit Stufen 0, 1, 2.
4. Handlung an `stelle`, `gebäude`, `ankunft`, `truhe` und `kampftext` hängen.
5. Ende mit `abenteuer_ende`.
6. Prüfen, Hinweise durchgehen.
7. `loesung.json` (kürzester Weg zum Sieg) und `test.json` (andere Enden, Nebenwege) schreiben und [durchspielen](#durchspielen).

## start.abt

```
dsa_script 1.0
abenteuer "Der Südweg"

lade "thorwal"          # thorwal.abt
lade "flomersheim"      # flomersheim.abt
```

- Fassung, `nutzt`, Titel, `version`, `ergänzt` und `lade` stehen hier und gelten für alle Dateien.
- Andere Dateien dürfen `dsa_script` wiederholen. Eine abweichende Fassung ist ein Fehler, das Abenteuer lädt dann nicht.
- Namen aus einer Datei gelten in allen. Die Reihenfolge ist egal.
- Liegt eine `.abt` im Ordner, die niemand lädt, meldet das Prüfwerkzeug einen Hinweis. Fehlt eine genannte, startet das Spiel nicht.

## Eigenständig oder Ergänzung

Jedes Abenteuer nennt einmal die Fassung der Schnittstelle: `dsa_script 1.0`, siehe [versionen.md](versionen.md).

Mit der Zeile `abenteuer "Titel"` im Skript ist das Abenteuer eigenständig:

- Die Handlung der Schicksalsklinge ist abgeschaltet.
- Beim Start fragt das Spiel „Neu beginnen“ oder „Spielstand laden“. Neu beginnt die Gruppe aus `START___.GAM`, dann läuft `bei neues_spiel`.
- Spielstände liegen getrennt in `SPIELSTAND/<Ordnername>` im Spielordner.
- `merker name` legt eigene Merker an, die im Spielstand stehen.

Einzelne Teile der Schicksalsklinge lassen sich auch ändern, statt ein neues Abenteuer zu bauen: [intern.md](intern.md).

## Neue Version, alte Spielstände

Wer ein Abenteuer ändert, das schon jemand spielt, erhöht seine Version. Im Spielstand stehen das Abenteuer, seine Version und jeder Merker mit Namen und Wert. Beim Laden bringt das Spiel einen alten Stand auf den heutigen:

```
dsa_script 1.0
abenteuer "Der Südweg"
version 3

merker tor_offen                      # hieß bis Version 1 schlüssel
merker ruf

umstellung 2                          # von 1 auf 2
  tor_offen = alter_wert("schlüssel")

umstellung 3                          # von 2 auf 3: ruf ist neu
  wenn tor_offen
    ruf = 5

bei neues_spiel
  ausgabe format("%d %d", tor_offen, ruf)
```

Ein Stand der Version 1 durchläuft `umstellung 2` und `umstellung 3`, einer der Version 2 nur die letzte. In einem Block ist alles erlaubt, auch `ausgabe` und `versetze_stadt`.

| Änderung am Abenteuer | Was zu tun ist |
|---|---|
| neuer Merker | nichts. Er beginnt mit seinem Anfangswert. Nur wenn er vom bisherigen Verlauf abhängt: `umstellung` |
| Merker entfernt | `entfällt "name"` in der Umstellung, sonst meldet die Prüfung den Verlust |
| Merker umbenannt oder anders gezählt | `umstellung` mit `alter_wert("alter_name")` |
| neuer Ort, Weg oder Dungeon, andere Reihenfolge | nichts |
| Ort oder Dungeon umbenannt (der Name im Skript) | vermeiden. Das gilt als entfernt: Wer dort stand, beginnt wieder am Anfang, offene Türen sind zu |
| Karte geändert | nichts. Offene Türen und Erkundetes bleiben, wo sich nichts geändert hat. Steht die Gruppe nun in einer Wand, kommt sie zum Eingang |
| Feld mit `einmal` verschoben | die Stelle läuft noch einmal |
| Kampf geändert | nichts. Wer ihn schon gewonnen hat, muss ihn nicht noch einmal bestreiten |
| nur Texte geändert | nichts, auch die Version kann bleiben |

Fremde Spielstände und solche einer neueren Version lehnt das Spiel mit einer Meldung ab. Erkannt wird das Abenteuer an seinem Ordnernamen.

### Version festhalten

Wird eine Version herausgegeben, also bekommen andere sie zum Spielen:

```
node abenteuer/pruefen.mjs --version-festhalten abenteuer/mein_abenteuer
```

Das schreibt nach `versionen.json`, was ein Spielstand dieser Version enthält. Die Datei gehört ins Abenteuer und wird nicht von Hand geändert. Funktionen, Bausteine, `variable`, `zahl`, Texte und Ereignisse stehen nicht darin: Sie sind Programm, kein Zustand, und passen nach jeder Änderung zu jedem alten Spielstand.

Jeder Eintrag ist dabei, weil der Spielstand ihn **unter seinem Namen oder seiner Nummer** wiederfindet. Ändert sich Name oder Nummer, findet das Laden den alten Zustand nicht mehr oder hängt ihn an das Falsche:

| Eintrag | Was der Spielstand sich merkt | Was ohne Umstellung passiert, wenn Name oder Nummer sich ändern |
|---|---|---|
| `merker` | den Wert, unter dem Namen. Dazu die Zahl der Plätze | Umbenannt: der Wert ist weg, der neue Merker beginnt mit seinem Anfangswert. Auftrag vergessen, Tür wieder zu |
| `inhalt` | was in der Truhe noch liegt | Umbenannt: die Truhe ist wieder voll, die Beute gibt es zweimal |
| `einmal` | dass die Stelle schon lief, unter Ort und Feld, zum Beispiel `muehle.409` (Dungeon `muehle`, Ebene 0, x 4, y 9) oder `strasse.6` (Weg, Meile 6) | Verschoben: sie läuft noch einmal, zum Beispiel eine Falle |
| `ort`, `kreuzung`, `dungeon` | wo die Gruppe steht und was sie an der Karte geändert hat: offene Türen, Erkundetes | Umbenannt oder entfernt: wer dort stand, beginnt am Anfang des Abenteuers, Türen sind wieder zu |
| `kampf` | nach einem Kampf, wer noch steht, unter seiner Nummer. So kommen besiegte Gegner nicht wieder | Entfernt: nichts Schlimmes. Gefährlich ist erst, **die Nummer für einen anderen Kampf wiederzuverwenden**: In alten Spielständen gilt dann die Aufstellung des alten Kampfs für den neuen, Gegner fehlen oder sind schon tot |
| `gegenstand` | eigene Gegenstände tragen die Helden unter ihrer Nummer, die ergibt sich aus der Reihenfolge im Skript | Entfernt oder umgestellt: Helden tragen in alten Spielständen einen anderen Gegenstand. Neue Gegenstände nur hinten anfügen |

Danach vergleicht jede Prüfung das Skript mit der letzten festgehaltenen Version:

| Lage | Meldung |
|---|---|
| gleiche Version, aber etwas davon hat sich geändert | **Fehler**: `version` erhöhen |
| kleinere Version als festgehalten | **Fehler** |
| neue Version, ein Merker fehlt und kein `alter_wert` liest ihn | Hinweis: der Wert geht verloren. Fehlt einer und kam einer dazu: Vorschlag für die Umbenennung |
| neue Version, neuer Merker ohne Zeile in `umstellung` | Hinweis: beginnt in alten Spielständen mit dem Anfangswert |
| neue Version, Merker mit anderer Zahl der Plätze, fehlender Inhalt, Ort, Kreuzung, Dungeon, `einmal` oder Kampf | Hinweis |

Braucht das Abenteuer etwas aus der alten Version nicht mehr, sagt man das in der Umstellung. Dann meldet die Prüfung den Verlust nicht mehr:

```
umstellung 2
  entfällt "schlüssel"                 # Merker aus Version 1, nicht mehr gebraucht
  entfällt "kampf 7"                   # Kampf, den es nicht mehr gibt
```

`entfällt` nimmt den Namen so, wie der Hinweis ihn nennt. Im Spiel tut es nichts.

Bis zum nächsten Festhalten darf man frei ändern. Hinweise sind keine Fehler: Ob ein neuer Merker in alten Ständen 0 sein darf, weiß nur der Autor.

Wer ein Abenteuer kopiert, um ein neues zu bauen, löscht `versionen.json`. Hat die Kopie einen anderen Titel, meldet die Prüfung das als Hinweis.

## Starten

| Wo | Wie |
|---|---|
| Browser | Auswahl „Abenteuer“ auf der Startseite. `web/bauen_web.py` nimmt jeden Ordner aus `abenteuer/` mit |
| Windows, Linux | `--abenteuer ORDNER`, sonst Umgebungsvariable `DSA_ABENTEUER`, sonst `ABENTEUER` im Spielordner, sonst `abenteuer/schicksalsklinge` im Spielordner oder beim Programm |

### Neu laden, während das Spiel läuft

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

Dazu oben `gegenstand pistole "Pistole"` mit `wie gegenstände.armbrust`, das Bild mit `python abenteuer/bild.py gegenstand <Bild> pistole_klein.png` auf 16 x 16 bringen und in `ressourcen.json` unter `"gegenstände"` nennen. Weil die Mühle als Version 1 herausgegeben ist (`versionen.json`) und eine neue `einmal`-Stelle den Aufbau der Spielstände ändert, braucht es `version 2`. Ohne sie meldet die Prüfung einen Fehler, und das Spiel lädt nicht neu, sondern spielt die alte Fassung weiter. Zuerst Bild und `ressourcen.json` speichern, dann das Skript, sonst meldet das Speichern dazwischen ein fehlendes Bild.

Bequemer geht es mit der Erweiterung für VS Code in `editor/vscode/`: Farben, Vorschläge, Hilfe, Fehler beim Speichern und ein Knopf, der das Spiel so startet. Installieren mit `python editor/vscode/packen.py --einbauen`, Bedienung in [ihrer README](../../editor/vscode/README.md).

## Testen

```
node abenteuer/pruefen.mjs abenteuer/sonnenkoenig
```

Prüft Skripte, Karten, Kämpfe und ihr Zusammenspiel, ohne zu spielen. Nach jeder Änderung aufrufen. Was es findet: [dsa-script.md](../../dsa-script.md#die-prüfung).

### Talente und Zauber zählen

```
node abenteuer/pruefen.mjs --nutzung abenteuer/muehle
```

Zählt, an wie vielen Stellen im Skript ein Talent, ein Zauber oder eine Eigenschaft vorkommt, schreibt das nach `nutzung.json` und zeigt eine Übersicht. Wofür: Spieler sollen später sehen, ob sich das Steigern lohnt. Die Heldenseite zeigt das noch nicht.

| Stufe | Stellen |
|---|---|
| nie | 0 |
| selten | 1 bis 3 |
| mittel | 4 bis 15 |
| oft | ab 16 |

Je Eintrag stehen in `nutzung.json` die Zahl, die Stufe, die Befehle (`talentprobe`, `gruppenprobe`, `bester_held` …) und jede Stelle mit Datei und Zeile. Die Übersicht nennt dazu, wofür das Grundspiel selbst es braucht, etwa Feilschen beim Händler oder Schlösser an Türen und Truhen. Diese Liste steht fest in `abenteuer/nutzung.mjs`.

Grenzen:
- Gezählt sind Stellen, nicht wie oft sie beim Spielen laufen. Eine Probe an einem viel besuchten Ort zählt einmal.
- Die Stufen hängen von der Größe des Abenteuers ab. In einem kleinen Abenteuer ist fast alles selten.
- Talente, Zauber, Eigenschaften, Porträts, Bilder, Klänge und alles andere mit Namen als Zahl (`talentprobe(held, 10, 0)`, `gesicht 41`) sind ein Fehler, nur Namen gehen. Ausnahme: die Blickrichtung. Kommt der Wert aus einer Variablen, zählt die Stelle, an der der Name steht, also etwa `t = talente.klettern`.
- Bei den Zaubern weiß die Übersicht aus der Zaubertabelle des Originals nur, ob sie im Kampf, außerhalb oder beides gehen. Ob einer außerhalb des Kampfs etwas bewirkt, ist nur für Foramen (Türen), Flim Flam (Licht) und Sanftmut (Tollwut) geprüft.

Ändert sich das Skript, meldet die Prüfung `nutzung.json` als veraltet.

**Basistalente** braucht jede Gruppe, egal in welchem Abenteuer: beim Wandern über die Karte und in Dungeons. Sie stehen fest in `abenteuer/nutzung.mjs` (`BASIS`), die Übersicht markiert sie mit Ort und wer meist würfelt. „Erster Held“ heißt: Wer das Talent gut kann, gehört an die Spitze der Gruppe. Im Lager wählt der Spieler für Kräuter und Vorräte selbst. Ausgewählt nach der Zählung in der Schicksalsklinge und danach, was das Grundspiel selbst prüft:

| Talent | Wo | Wer würfelt meist | Wofür, Stellen in der Schicksalsklinge |
|---|---|---|---|
| Wildnisleben | Reise | erster Held | Ereignisse unterwegs (44), Jagen und Vorräte im Lager |
| Orientierung | Reise | erster Held | sich nicht verirren (22), Karte in dunklen Dungeons |
| Pflanzenkunde | Reise | erster Held | Kräuter und Pflanzen unterwegs (16), Kräuter suchen im Lager |
| Fährtensuchen | Reise | erster Held | Spuren unterwegs (12), Jagen im Lager |
| Sinnesschärfe | Reise und Dungeon | erster Held | Geheimtüren und Verstecktes im Dungeon (22), Gefahren unterwegs (11), Taschendiebe in der Stadt |
| Klettern | Reise und Dungeon | jeder Held | Felsen, Schluchten, Schächte (16) |
| Schleichen | überall | jeder Held | Dungeon, Reise und Städte (21) |
| Schlösser | Dungeon | erster Held | Türen und Truhen (20) |
| Gefahrensinn | Dungeon | jeder Held | Fallen (7), seltener, aber teuer, wenn es fehlt |
| Heilkunde Wunden | Lager | gewählter Held | nicht im Skript, aber im Lager das wichtigste Heiltalent |

Wer würfelt? In der Schicksalsklinge (gezählt) meist der **erste Held der Gruppe**: Wildnisleben 42 von 44, Orientierung 19 von 22, Pflanzenkunde und Kriegskunst immer, Fährtensuchen 11 von 12, Sinnesschärfe 21 von 33. **Jeder Held** muss bei Klettern (meist), Schleichen (fast immer), Gefahrensinn und Schwimmen (oft) bestehen. Das Grundspiel nimmt an Türen und Truhen ebenfalls den ersten Helden. Im Lager wählt der Spieler, wer Kräuter sucht oder Vorräte auffüllt. Für eigene Abenteuer gibt es dazu `gruppenprobe` (irgendeiner schafft es) und `bester_held`.

Fallen spürt in der Schicksalsklinge meist Gefahrensinn auf. Sinnesschärfe findet im Dungeon vor allem Geheimtüren.

Im Lager (Grundspiel, `Quelle/seg051.c`, nachgelesen):
- **Kräuter suchen:** je Kraut ein W100 gegen seine Chance (Tarnele 45 %, Kairanhalm 1 %), dann eine Probe auf Pflanzenkunde. Erschwernis: Schwierigkeit des Krauts (4 bis 18) minus gesuchte Stunden plus Aufschlag des Orts. Längeres Suchen macht es leichter.
- **Vorräte auffüllen:** Wasser mit Wildnisleben, Jagd mit Fährtensuchen. Efferds und Firuns Segen ersetzen die Probe.
- **Wache:** keine Probe. Ein Überfall kommt ohne Wache in etwa 59 % der Nächte, mit Wache in etwa 9 %, unter Travias Segen nie. Das Spiel prüft nur, ob die erste Wache besetzt ist.
- **Segen:** Wunder im Tempel (`Quelle/seg062.c`). Nötig sind mindestens 100 Ansehen beim Gott, jede Bitte kostet 10, ein gespendetes Silberstück bringt 1. Chance auf irgendein Wunder bei 100 bis 199 Ansehen: Efferd 11 %, davon die Hälfte Wasser finden für 3 Tage. Firun und Ifirn 10 %, davon 8 von 10 Jagdglück für 3 oder 7 Tage. Travia 19 %, aber nur 1 von 17 Wundern ist Schutz in der Nacht für 7 Tage. Die Tage laufen in Spielzeit ab.

### Durchspielen

```
node abenteuer/spielen.mjs abenteuer/mein_abenteuer
```

Die Prüfung sagt nicht, ob sich das Abenteuer lösen lässt. Das zeigt dieser Befehl: Er spielt ohne Fenster die Lösung und alle Tests aus dem Ordner des Abenteuers und nennt am Ende die Skriptzeilen, zu denen keiner kam. Kein Raten, keine KI: Das Werkzeug führt die Angaben genau so aus, wie sie dastehen. **Wer das Abenteuer mit einer KI schreibt, lässt sie beide Dateien gleich mitschreiben.**

| Datei | Inhalt |
|---|---|
| `loesung.json` | der kürzeste Weg zum Sieg, nur Handlungen. Nach dem letzten Schritt muss `abenteuer_ende` gelaufen sein, das prüft das Werkzeug selbst |
| `test.json` | benannte Tests: andere Enden, Nebenwege, Fallen. Dazu, was dabei geschehen muss |

Beide sind freiwillig, das Spiel liest sie nicht, und in die Browser-Fassung kommen sie nicht mit.

```
{
  "schritte": [
    {"stadt": [6, 4]},
    {"hinein": [6, 3], "antworte": {"EHERING": "NATÜRLICH"}},
    {"geh": [0, 2, 1], "truhe": [1, 1]},
    {"geh": [0, 8, 10]},
    {"hinein": [6, 3]}
  ]
}
```

```
{
  "tests": {
    "Auftrag ablehnen": [
      {"stadt": [6, 4]},
      {"hinein": [6, 3], "antworte": {"EHERING": "EIN ANDERMAL"}, "pruefe": {"auftrag": 0, "dungeon_nr": 0}}
    ],
    "zu spät": [
      {"warte": 200, "erwarte": "ZU SPÄT"}
    ]
  }
}
```

Jeder Test und die Lösung beginnen ein neues Spiel. Ein Schritt enthält eine oder mehrere dieser Angaben, in dieser Reihenfolge ausgeführt:

| Angabe | Bedeutung |
|---|---|
| `"proben": "gelingen"` | ab hier gelingt jede Talent- und Eigenschaftsprobe. Sonst `"misslingen"` oder `"würfeln"` (Anfang) |
| `"kampf": "gewonnen"` | ab hier das Ergebnis jedes Kampfs (Anfang). Sonst `"verloren"` oder `"geflohen"` |
| `"warte": 12` | so viele Stunden vergehen |
| `"benutze": "gegenstände.feuerauge"` | der erste Held, der ihn trägt, benutzt den Gegenstand |
| `"geh": [ebene, x, y]` | im Dungeon dorthin laufen, den Weg sucht das Werkzeug. Türen öffnet die Gruppe selbst |
| `"geh": …, "ebene": 1` | auf eine Treppe laufen, die auf Ebene 1 führt, oder auf ein Feld, dessen `stelle` mit `springe` dorthin bringt |
| `"stadt": [x, y]` | in der Stadt dorthin laufen, nur über Straßen |
| `"hinein": [x, y]` | das Haus oder den Wegweiser auf dem Nachbarfeld betreten. Ein Wegweiser führt auf die Reise, sie läuft bis zur Ankunft |
| `"truhe": [x, y]` | die Truhe auf dem Nachbarfeld öffnen und alles nehmen |
| `"übernimm": "../anderes"` | erst ein anderes Abenteuer bis `abenteuer_ende` spielen, nach seiner `loesung.json`, dann hier mit HELDEN ÜBERNEHMEN beginnen. Mit einem Test von dort: `["../anderes", "Name des Tests"]`. Steht als erster Schritt |
| `"antworte": {"Teil der Frage": "Teil der Antwort"}` | gilt für diesen Schritt, alles in Großbuchstaben. Kommt dieselbe Frage mehrmals: `["erste", "zweite"]`. Gilt auch für „Wer feilscht?“ und Eingaben. Ja-Nein-Fragen ohne Angabe bekommen Ja, Heldenwahlen den ersten Helden |
| `"erwarte": "TEXT"` | nur in `test.json`: dieser Text muss in diesem Schritt erscheinen. `A\|B`: einer davon |
| `"pruefe": {"merker": 1}` | nur in `test.json`: danach muss der Merker diesen Wert haben. Auch `ort`, `x`, `y`, `dungeon_nr` |

Versetzt eine `stelle` die Gruppe auf derselben Ebene, endet `geh` dort. Auf dem Zielfeld gilt das immer, auch für das Zurückschieben auf das Feld davor („Die Tür ist verschlossen“). Unterwegs gilt es, wenn die Gruppe woanders steht als vorher. Ein Weg, den nur das Skript kennt, etwa eine Rutsche, ist also ein `geh` auf das Feld, das sie auslöst.

Antworten für alle Schritte stehen einmal unter `"sonst"` neben `"schritte"` oder `"tests"`. Eine Frage, auf die keine Antwort passt, beendet den Lauf mit einer Meldung.

Nach jedem Schritt speichert und lädt das Werkzeug von selbst. Danach müssen Ort, Karte und alle eigenen Merker gleich sein, sonst meldet es einen Fehler. Meldet das Spiel beim Speichern „SPEICHERFEHLER“, bricht es gleich ab.

`--test "Name"` spielt nur einen Test, die Lösung heißt `Lösung`. `--mit` zeigt jeden Text und jede Antwort.

Kämpfe finden dabei nicht statt, sie enden wie unter `kampf` angegeben. Ob sie zu schwer sind, zeigt nur das echte Spiel. `kampftext` läuft deshalb nicht.

## Stolperstellen

- Ein Text passt bis 420 Zeichen in ein Fenster, mehr meldet das Spiel beim Laden als Fehler.
- Die Schrift hat nur Großbuchstaben. Klein geschriebene Texte wandelt das Spiel selbst um, „ und “ werden zu seinen Anführungszeichen.
- Eigene Merker, `inhalt` und `einmal` haben keine feste Obergrenze, der Spielstand wächst mit (siehe [grenzen.md](grenzen.md#der-spielstand-keine-grenze-mehr-bei-64-kb)). Ein Merker ist eine ganze Zahl, kein Text.
- Höchstens 15 Dungeons und 52 Orte, alle mit eigenen Namen, siehe [welt.md](welt.md).
- Wandbilder: 58 Stück in den Maßen des ersetzten Satzes (`bilder.py`, Liste `MASSE`). Sie dürfen größer sein als die des Spiels.
- Die Startgruppe hat schon Ausrüstung dabei, zum Beispiel volle Wasserschläuche.
