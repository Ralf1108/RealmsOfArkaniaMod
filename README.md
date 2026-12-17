# Schreib dein eigenes Abenteuer für die Schicksalsklinge

**[▶ Im Browser spielen und Abenteuer bearbeiten](https://ralf1108.github.io/RealmsOfArkaniaMod/)**: das Spiel samt Editor, ohne Installation. Die Spieldateien deiner eigenen Schicksalsklinge wählst du dort einmal aus, sie bleiben in deinem Browser. Die Seite zählt Besuche anonym und ohne Cookies mit [GoatCounter](https://www.goatcounter.com).

![Links VS Code mit dem Skript eines Abenteuers, rechts das laufende Spiel mit einem selbst gemachten Gegenstand im Gepäck](docs/dsa-script/Example%20-%20Develop%20own%20adventures.png)

*Links das Skript, rechts das Spiel. Speichern genügt, und die neue Pistole ist im Spiel.*

**Das Schwarze Auge: Die Schicksalsklinge** (1992) ist hier in zwei Teile getrennt:

- **Das Basisspiel:** Regeln, Kampf, Magie, Helden, Reisen, Oberfläche.
- **Das Abenteuer:** ein Ordner mit Text, Karten und Bildern. Das Basisspiel lädt ihn beim Start.

Die Schicksalsklinge selbst ist jetzt nur noch eines dieser Abenteuer. **Deins kann das nächste sein.** Du schreibst es in **DSA Script**, einer einfachen deutschen Skriptsprache. Programmieren in C oder ein Neubau des Spiels ist dafür nicht nötig.

> **Du brauchst das Originalspiel.** Bilder, Musik und Daten der Schicksalsklinge sind nicht in diesem Repo. Nötig ist die deutsche Fassung V3.02, wie sie GOG verkauft. Wenn du sie nicht hast: [Realms of Arkania 1+2 bei GOG](https://www.gog.com/game/realms_of_arkania_1_2), darin ist die Schicksalsklinge von 1992. Die Neuauflage von 2013 passt nicht.

## So sieht das aus

```
dsa_script 0.9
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

| | |
|---|---|
| **Orte und Reisen** | eigene Landkarte, Dörfer, Städte, Wege mit Ereignissen, Überfällen und Rastplätzen |
| **Dungeons** | mehrere Ebenen, Türen, Truhen, Fallen, Geheimgänge, Rätsel, eigene Wände |
| **Geschichten** | Gespräche mit Antworten, Talent- und Zauberproben, Aufträge, Fristen, mehrere Enden |
| **Figuren und Dinge** | eigene Gegenstände mit Bild, Begleiter, Monster |
| **Bilder** | Ortsbilder, Porträts, Gegenstände, Wände und Landkarte als PNG |
| **Sprachen** | alle Texte in `texte_de.json`, Übersetzungen daneben, Umschalten im Spiel |
| **Fortsetzungen** | Helden samt Gepäck ins nächste Abenteuer mitnehmen |

Was noch nicht geht: [Grenzen](docs/dsa-script/grenzen.md).

## Schnellstart (Windows)

**Du brauchst:** das Spiel ([GOG](https://www.gog.com/game/realms_of_arkania_1_2)), [VS Code](https://code.visualstudio.com/), Git, Python, Node und zwei Compiler. Woher und wohin: [Installieren](docs/installieren.md).

**1. Holen und einmal bauen**

```powershell
git clone https://github.com/Ralf1108/RealmsOfArkaniaMod
cd RealmsOfArkaniaMod
python Nativ/bauen_port.py alles              # das Spiel
python test/abenteuer/bauen.py                # die Prüfung für Abenteuer
python editor/vscode/packen.py --einbauen     # die Erweiterung für VS Code
```

**2. Ausprobieren**

1. In VS Code den Ordner `abenteuer/muehle` öffnen. Liegt das Spiel nicht im Ordner von GOG, fragt VS Code nach ihm.
2. `start.abt` öffnen und **F5** drücken oder oben rechts auf **▶** klicken. Das Spiel startet im Fenster.
3. Einen Text ändern und speichern. Das Spiel lädt neu, deine Gruppe bleibt, wo sie ist.

**3. Dein eigenes Abenteuer:** in VS Code Strg+Umschalt+P drücken, `Neues Abenteuer` tippen und einen Titel eingeben. Es ist sofort spielbar, umgebaut wird es Schritt für Schritt in [Erste Schritte](docs/dsa-script/erste-schritte.md).

## Hilfen beim Schreiben

- **VS Code** färbt das Skript, schlägt Befehle und Namen vor und markiert Fehler beim Speichern.
- **Hilfe unter der Maus** zu jedem Befehl, meist mit Beispiel, und zu jedem Namen des Spiels: bei `gegenstände.schwert` Bild, Schaden und Gewicht, bei `zauber.…` Probe, Kosten und Wirkung, bei `gesichter.…` das Porträt. Die Werte kommen aus deinem Spiel.
- **Umbenennen und Verweise:** F2 benennt einen Text oder ein Bild in allen Dateien um, Umschalt+F12 zeigt, wo er benutzt wird.
- **Die Prüfung** findet Tippfehler, fehlende Bilder, unerreichbare Truhen und vieles mehr, ohne dass jemand spielt.
- **Das automatische Durchspielen** zeigt, ob dein Abenteuer lösbar ist.
- **Im Browser** geht es auch ohne Installation von VS Code: Spiel und Editor nebeneinander, Bilder per Ziehen hochladen, Ergebnis als ZIP.
- **Eine KI kann mitschreiben:** Die Mühle entstand aus einer Geschichte von einer Seite, siehe [Mit KI schreiben](docs/dsa-script/mit-ki.md).

## Abenteuer zum Anschauen

| Ordner | Was es zeigt |
|---|---|
| [vorlage](abenteuer/vorlage/) | das kleinste vollständige Abenteuer, zum Kopieren |
| [muehle](abenteuer/muehle/) | Dorf, Weg und Dungeon, mehrere Lösungen |
| [sonnenkoenig](abenteuer/sonnenkoenig/) | ein Dungeon mit Rätsel und eigenen Wänden aus PNG |
| [suedweg](abenteuer/suedweg/) | eine eigene Stadt und ein neuer Weg ab Thorwal |
| [schicksalsklinge](abenteuer/schicksalsklinge/) | das ganze Originalspiel als Skript |

## Weiterlesen

- **Abenteuer schreiben:** [Anleitung zu DSA Script](docs/dsa-script/README.md)
- **Einrichten:** [Installieren](docs/installieren.md), auch für die Browser-Fassung
- **Die Erweiterung für VS Code:** [was sie kann](editor/vscode/README.md)
- **Am Spiel selbst arbeiten:** [Übersicht für Entwickler](docs/README.md)

## Herkunft und Rechte

- Dieses Repo ist ein Fork von [MeowMuhMuhCow/schicksalsklinge](https://github.com/MeowMuhMuhCow/schicksalsklinge), dem rekonstruierten Quelltext des Spiels. Ohne diese Arbeit und das Projekt Bright-Eyes, auf dem sie aufbaut, gäbe es das hier nicht. Dank und Einzelheiten: [README des Hauptprojekts](README_HAUPTPROJEKT.md).
- **Spieldaten sind nicht enthalten.** Du brauchst eine eigene Kopie des Spiels, etwa [von GOG](https://www.gog.com/game/realms_of_arkania_1_2).
- Lizenz: [LICENSE](LICENSE), Rechte Dritter: [RECHTE.md](RECHTE.md).
