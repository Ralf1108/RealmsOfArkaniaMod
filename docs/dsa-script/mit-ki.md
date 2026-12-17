# Mit KI schreiben

DSA Script eignet sich gut für eine KI: Die Sprache ist klein, und die Werkzeuge sagen ihr, was falsch ist. So gehst du vor:

1. **Anleitung geben:** die Dateien [sprache.md](sprache.md), [welt.md](welt.md), [daten.md](daten.md), [testen.md](testen.md), [befehle.md](befehle.md), [namen.md](namen.md) und die [Vorlage](../../abenteuer/vorlage/).
2. **Geschichte beschreiben:** Orte, Figuren, Auftrag, mögliche Enden. Eine Seite reicht.
3. **Tests verlangen:** Die KI soll `andere/loesung.json` und `andere/tests.json` gleich mitschreiben.
4. **Prüfen lassen:** `pruefen.mjs` und `spielen.mjs`, bis beide nichts mehr melden. Beide brauchen [das Repo](../installieren.md#was-nur-mit-dem-repo-geht). Nur mit der Erweiterung prüft VS Code beim Speichern, das automatische Durchspielen fehlt dann.
5. **Selbst spielen.** Fehler in der Handlung findet kein Werkzeug.

## Der Versuch

Versuch vom 15.12.2026: Ein Sprachmodell (Sonnet) bekam nur diese Anleitung und eine Geschichte von einer Seite (Dorf, Feilschen, Weg mit Fund, Kreuzung, zwei Ebenen, drei Lösungen, Frist, neue Version). Andere Abenteuer und den C-Code durfte es nicht lesen.

| Frage | Ergebnis |
|---|---|
| Übersetzt es sich? | ja, im ersten Anlauf ohne Fehler, rund 170 Zeilen Skript und zwei Karten |
| Ist es lösbar? | ja, automatisch durchgespielt: mit Wein, nachts geschlichen, zu spät gekommen |
| Was war falsch? | ein Fehler in der Handlung: Die alte Frau verriet ihren Hinweis, bevor man bezahlte. So etwas findet kein Werkzeug, nur Lesen oder Spielen |
| Was fehlte? | Probe der Gruppe, Abgeben, Bezahlen, Stunde, Tage zählen. Gibt es jetzt |
| Was musste es raten? | Dukaten in Hellern, Uhrzeit, wie weit `zurück` reicht, ob `ankunft` noch einmal läuft. Steht jetzt in der Anleitung |
| Konnte es sich selbst prüfen? | nur die Form, nicht die Lösbarkeit. Dafür gibt es jetzt `loesung.json` und `tests.json` |

Das Abenteuer liegt in `abenteuer/muehle/`, umgestellt auf die neuen Bausteine und in der Handlung korrigiert.

Einschränkung: ein Modell, eine Geschichte, ein Durchlauf. Nicht erprobt sind lange Abenteuer über mehrere Dateien und ein Versuch mit den neuen Bausteinen.

Regeln, die daraus folgen: Einheiten nie als nackte Zahl verlangen (`dukaten(15)` statt 1500). Ein Befehl je Absicht (`bezahle` statt `geld` prüfen und abziehen). Was nur beim Spielen auffällt, muss sich ohne Spieler prüfen lassen.
