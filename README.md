# Schreib dein eigenes Abenteuer für die Schicksalsklinge

![Links VS Code mit dem Skript eines Abenteuers, rechts das laufende Spiel mit einem selbst gemachten Gegenstand im Gepäck](docs/dsa-script/Example%20-%20Develop%20own%20adventures.png)

*Links das Skript, rechts das Spiel. Speichern genügt, und die neue Pistole ist im Spiel.*

**Das Schwarze Auge: Die Schicksalsklinge** (1992) ist hier in zwei Teile getrennt:

- **Das Basisspiel:** Regeln, Kampf, Magie, Helden, Reisen, Oberfläche.
- **Das Abenteuer:** ein Ordner mit Text, Karten und Bildern. Das Basisspiel lädt ihn beim Start.

Die Schicksalsklinge selbst ist jetzt nur noch eines dieser Abenteuer. **Deins kann das nächste sein.** Du schreibst es in **DSA Script**, einer einfachen deutschen Skriptsprache. Programmieren in C oder ein Neubau des Spiels ist dafür nicht nötig.

> **Du brauchst das Originalspiel.** Bilder, Musik und Daten der Schicksalsklinge sind nicht in diesem Repo. Nötig ist die deutsche Fassung V3.02, wie sie GOG verkauft. Wenn du sie nicht hast: [Realms of Arkania 1+2 bei GOG](https://www.gog.com/game/realms_of_arkania_1_2), darin ist die Schicksalsklinge von 1992. Die Neuauflage von 2013 passt nicht.

## So sieht das aus

```
dsa_script 1.0
abenteuer "Der Händler am Brunnen"

beginn dorf, platz, nord

merker geholfen                       # merkt sich das Spiel, auch im Spielstand

ort dorf "Birkenau", 200, 150         # Name und Lage auf der Landkarte
  plan "dorf"                         # Stadtplan aus dorf.json
  stelle brunnen                      # wenn die Gruppe zum Brunnen kommt
    wenn nicht geholfen
      wenn janein("„Räuber haben mein Seil gestohlen! Habt ihr eins für mich?“")
        wenn nimm_gruppe(gegenstände.seil)
          geholfen = 1
          gib_geld dukaten(2)
          ausgabe "„Habt Dank!“ Der Händler drückt euch zwei Dukaten in die Hand."
        sonst
          ausgabe "Keiner von euch hat ein Seil."
```

## Was du bauen kannst

- **Orte und Reisen:** eigene Landkarte, Dörfer, Städte und Wege mit Ereignissen und Überfällen
- **Dungeons:** mehrere Ebenen, Türen, Truhen, Fallen, Rätsel
- **Geschichten:** Gespräche mit Antworten, Talentproben, Aufträge, Fristen, mehrere Enden
- **Figuren und Dinge:** eigene Gegenstände, Begleiter und Monster
- **Bilder:** eigene Ortsbilder, Porträts und Gegenstände als PNG
- **Fortsetzungen:** Helden und ihre Gegenstände ins nächste Abenteuer mitnehmen

Was noch nicht geht, steht in [Grenzen](docs/dsa-script/grenzen.md).

## Schnellstart (Windows)

**Du brauchst:** die deutsche Fassung des Spiels ([GOG](https://www.gog.com/game/realms_of_arkania_1_2)), [VS Code](https://code.visualstudio.com/), Git, Python, Node und zwei Compiler. Woher und wohin damit: [Installieren](docs/installieren.md).

**1. Holen und einmal bauen**

```powershell
git clone https://github.com/Ralf1108/RealmsOfArkaniaMod
cd RealmsOfArkaniaMod
python Nativ/bauen_port.py alles              # das Spiel
python test/abenteuer/bauen.py                # die Prüfung für Abenteuer
python editor/vscode/packen.py --einbauen     # die Erweiterung für VS Code
```

**2. Ausprobieren**

1. In VS Code den Ordner `abenteuer/muehle` öffnen.
2. Die Datei `start.abt` öffnen und oben rechts auf **▶** klicken. Das Spiel startet im Fenster.
3. Einen Text ändern und speichern. Das Spiel lädt das Abenteuer neu, deine Gruppe bleibt, wo sie ist.

**3. Dein eigenes Abenteuer**

Kopiere die Vorlage und bau sie um: [Erste Schritte](docs/dsa-script/erste-schritte.md).

## Hilfen beim Schreiben

- **VS Code** zeigt Farben, Vorschläge und Erklärungen und markiert Fehler beim Speichern.
- **Die Prüfung** findet Tippfehler, unerreichbare Truhen und vieles mehr, ohne dass jemand spielt.
- **Das automatische Durchspielen** zeigt, ob dein Abenteuer lösbar ist.
- **Eine KI kann mitschreiben:** Die Mühle entstand aus einer Geschichte von einer Seite, siehe [Mit KI schreiben](docs/dsa-script/mit-ki.md).

## Abenteuer zum Anschauen

| Ordner | Was es zeigt |
|---|---|
| [vorlage](abenteuer/vorlage/) | das kleinste vollständige Abenteuer, zum Kopieren |
| [muehle](abenteuer/muehle/) | Dorf, Weg und Dungeon, mehrere Lösungen |
| [sonnenkoenig](abenteuer/sonnenkoenig/) | ein Dungeon mit Rätsel und eigenen Wänden |
| [suedweg](abenteuer/suedweg/) | eine eigene Stadt und ein neuer Weg ab Thorwal |
| [schicksalsklinge](abenteuer/schicksalsklinge/) | das ganze Originalspiel als Skript |

## Weiterlesen

- **Abenteuer schreiben:** [Anleitung zu DSA Script](docs/dsa-script/README.md)
- **Einrichten:** [Installieren](docs/installieren.md), auch für die Browser-Fassung
- **Am Spiel selbst arbeiten:** [Übersicht für Entwickler](docs/README.md)

## Herkunft und Rechte

- Dieses Repo ist ein Fork von [MeowMuhMuhCow/schicksalsklinge](https://github.com/MeowMuhMuhCow/schicksalsklinge), dem rekonstruierten Quelltext des Spiels. Ohne diese Arbeit und das Projekt Bright-Eyes, auf dem sie aufbaut, gäbe es das hier nicht. Dank und Einzelheiten: [README des Hauptprojekts](README_HAUPTPROJEKT.md).
- **Spieldaten sind nicht enthalten.** Du brauchst eine eigene Kopie des Spiels, etwa [von GOG](https://www.gog.com/game/realms_of_arkania_1_2).
- Lizenz: [LICENSE](LICENSE), Rechte Dritter: [RECHTE.md](RECHTE.md).
