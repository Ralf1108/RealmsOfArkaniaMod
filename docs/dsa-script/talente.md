# Talente: was die Helden brauchen

Die Prüfung kann zählen, welche Talente, Zauber und Eigenschaften dein Abenteuer benutzt. So siehst du, ob sich ein Talent für die Spieler überhaupt lohnt. In VS Code und im Browser entsteht `nutzung.json` beim Speichern von selbst. Die Übersicht in der Konsole braucht [das Repo](../installieren.md#was-nur-mit-dem-repo-geht).

## Talente und Zauber zählen

```
node abenteuer/pruefen.mjs --nutzung abenteuer/muehle
```

Zählt, an wie vielen Stellen im Skript ein Talent, ein Zauber oder eine Eigenschaft im Spiel wirkt: in einer Probe oder einem anderen Befehl, in einem Wert der Helden (`held.talent[held, talente.klettern]`) oder in einer Bedingung. Nicht gezählt wird, was einen Namen nur ablegt: `nenne mein_talent = talente.klettern` zählt erst dort, wo `mein_talent` wirkt, und eine Zuweisung wie `x = talente.klettern` (auch über `wahl`) zählt gar nicht. Wer über eine Variable würfelt, nimmt darum besser `nenne`. Das Werkzeug schreibt das nach `meta/nutzung.json` und zeigt eine Übersicht. Wofür: Spieler sollen später sehen, ob sich das Steigern lohnt. Die Heldenseite zeigt das noch nicht.

Je Eintrag stehen in `meta/nutzung.json` die Zahl der Stellen, die Befehle (`talentprobe`, `gruppenprobe`, `bester_held` …) und jede Stelle mit Datei und Zeile. Die Übersicht nennt dazu, wofür das Grundspiel selbst es braucht, etwa Feilschen beim Händler oder Schlösser an Türen und Truhen. Diese Liste steht fest in `abenteuer/nutzung.mjs`.

Grenzen:
- Gezählt sind Stellen, nicht wie oft sie beim Spielen laufen. Eine Probe an einem viel besuchten Ort zählt einmal.
- Talente, Zauber, Eigenschaften, Porträts, Bilder, Klänge und alles andere mit Namen als Zahl (`talentprobe(held, 10, 0)`, `gesicht 41`) sind ein Fehler, nur Namen gehen. Ausnahme: die Blickrichtung. Kommt der Wert aus einer Variablen, zählt die Stelle, an der der Name steht, also etwa `t = talente.klettern`.
- Bei den Zaubern weiß die Übersicht aus der Zaubertabelle des Originals nur, ob sie im Kampf, außerhalb oder beides gehen. Ob einer außerhalb des Kampfs etwas bewirkt, ist nur für Foramen (Türen), Flim Flam (Licht) und Sanftmut (Tollwut) geprüft.

Der Editor schreibt `meta/nutzung.json` bei jedem Speichern neu, in VS Code und im Browser, und legt sie bei einem neuen Abenteuer an. Mit Strg+Klick auf eine Stelle wie `"reise_110_123.abt:55"` springt er dorthin. Ändert man das Skript ohne Editor, meldet die Prüfung `nutzung.json` als veraltet.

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
