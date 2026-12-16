# Texte und Sprachen

Ab `dsa_script 1.1` können alle Texte eines Abenteuers in einer eigenen Datei stehen statt im Skript. Das hält das Skript kurz, macht Korrekturlesen leichter und erlaubt Übersetzungen.

## texte_de.json

Im Ordner des Abenteuers, ein Name je Text:

```json
{
 "notiz": "Alle Texte des Abenteuers",
 "ankunft": "Euer Weg führt in ein kleines Dorf. In einem Haus am Platz brennt noch Licht.",
 "spuren_gefunden": "%s kniet nieder. Klebrige Fäden, ganz frisch.",
 "ende": "Die Witwe bewirtet euch.\n\nIhr habt das Abenteuer bestanden!"
}
```

Im Skript steht dann `texte.` und der Name, überall wo ein Text hingehört:

```
bei neues_spiel
  ausgabe texte.ankunft

  ausgabe format(texte.spuren_gefunden, name(held))
```

- `\n` ist ein Zeilenwechsel im Textfenster, `%s` und `%d` füllt `format` aus, wie im Skript.
- `"notiz"` ist ein Kommentar, JSON kennt sonst keine.
- Texte direkt im Skript (`ausgabe "…"`) gehen weiter. Beides darf gemischt sein.
- Die Prüfung beim Laden meldet einen Fehler, wenn ein `texte.name` in `texte_de.json` fehlt, und einen Hinweis, wenn ein Text nirgends benutzt wird.
- Namen von Orten, Gebäuden, Gegenständen, Begleitern und Monstern (`ort dorf "Birkenau"`) stehen weiter im Skript. Sie lassen sich noch nicht übersetzen.

Alle Abenteuer in `abenteuer/` außer der Schicksalsklinge sind so gebaut. Die Schicksalsklinge liest ihre Texte aus den Dateien des Originalspiels, siehe [intern.md](intern.md).

## Andere Sprachen

Eine Übersetzung ist eine weitere Datei mit denselben Namen, zum Beispiel `texte_en.json`:

```json
{
 "ankunft": "Your path leads into a small village. A light is still burning in a house on the square."
}
```

- Was in der Übersetzung fehlt, bleibt deutsch. So lässt sich nach und nach übersetzen.
- Ein Name, den es in `texte_de.json` nicht gibt, ist ein Fehler.
- Das Kürzel ist frei, üblich sind die zwei Buchstaben der Sprache: `en`, `fr`, `nl`.

Welche Sprache gilt:

| Wie | Wirkung |
|---|---|
| Umgebungsvariable `DSA_SPRACHE=en` vor dem Start | gilt vom Laden an |
| `sprache "en"` im Skript | wechselt sofort, zum Beispiel nach einer Frage zu Beginn. `sprache "de"` schaltet zurück |
| `sprache_jetzt()` | das Kürzel der gewählten Sprache, groß geschrieben wie alle Texte: `DE`, `EN` |

Beispiel, eine Frage beim Start:

```
bei neues_spiel
  wenn frage_pflicht("Sprache / Language", "Deutsch", "English") = 2
    sprache "en"
  ausgabe texte.ankunft
```

Der Spielstand merkt sich die Sprache nicht: Beim nächsten Start gilt wieder `DSA_SPRACHE` oder Deutsch. Das Neuladen im laufenden Spiel behält die zuletzt gewählte.

Geprüft mit `test/abenteuer/bausteine` (Test „Sprache“: umschalten, Übersetzung, fehlender Text bleibt deutsch) und den Fällen in `pruefe.mjs --pruefung`.

## Im Editor

Die Erweiterung für VS Code und der Editor im Browser schlagen nach `texte.` alle Namen aus `texte_de.json` vor und zeigen den Text, wenn die Maus über dem Namen steht.
