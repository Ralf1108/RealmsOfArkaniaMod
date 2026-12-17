## Ein Abenteuer ist ein Ordner

| Datei | Inhalt |
|---|---|
| `start.abt` | die Geschichte, als Skript. Weitere `.abt`-Dateien liegen in `skripte/` |
| `orte/dorf.json` | der Plan des Dorfs |
| `orte/keller.json` | die Karte des Kellers, mit Kämpfen und Truhen |
| `allgemein/texte_de.json` | alles, was das Spiel erzählt |
| `allgemein/namen.json` | Namen von Orten, Häusern und Personen |
| `andere/loesung.json`, `andere/tests.json` | zum automatischen Durchspielen |
| `skripte/spielressourcen.abt` | Namen des Spiels zum Nachschlagen, darf weg |

Weitere Skripte kommen immer nach `skripte/`, Karten nach `orte/`, Texte und Namen nach `allgemein/`. In `meta/` schreiben die Werkzeuge selbst, dort änderst du nichts. Fang mit `start.abt` und `allgemein/texte_de.json` an. Die anderen Dateien kommen später dran.

Wohin der Ordner kommt, wählst du beim Anlegen. Vorgeschlagen wird der Ordner, der gerade in VS Code offen ist. Ein leerer Ordner nimmt das Abenteuer direkt auf, sonst kommt es in einen neuen Ordner darin. Mit „Anderen Ordner wählen …“ geht es überallhin.

Fragt VS Code, ob du den Autoren des Ordners vertraust, sag Ja. Sonst darf die Erweiterung das Spiel nicht starten.
