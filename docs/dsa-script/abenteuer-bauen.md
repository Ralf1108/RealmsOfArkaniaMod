# Ein eigenes Abenteuer bauen

Ein Abenteuer ist ein Ordner mit Skripten, Karten und Bildern. Hier steht, was hineingehört und wie aus einer Geschichte ein Abenteuer wird. Zum ersten Ausprobieren besser: [Erste Schritte](erste-schritte.md).

Vorbilder: [abenteuer/muehle/](../../abenteuer/muehle/) (Dorf, Weg, Kreuzung, Dungeon, mehrere Lösungen), [abenteuer/sonnenkoenig/](../../abenteuer/sonnenkoenig/) (ein Dungeon, zwei Ebenen, drei Kämpfe, ein Rätsel) und [abenteuer/suedweg/](../../abenteuer/suedweg/) (eigene Stadt, eigene Wege).

## Aufbau des Ordners

| Datei | Inhalt |
|---|---|
| `start.abt` | **Pflicht**, der Einstieg: Fassung, Titel, Beginn. Kleine Abenteuer stehen ganz darin |
| weitere `*.abt` | Teile größerer Abenteuer. `start.abt` lädt sie mit `lade "name"` |
| `*.json` | Stadtpläne, Dungeonkarten und Kämpfe, siehe [daten.md](daten.md) |
| `texte_de.json`, `texte_en.json` … | freiwillig: alle Texte mit Namen, je Sprache eine Datei, siehe [Texte und Sprachen](texte.md) |
| `namen.json` | freiwillig: Namen von Orten, Gebäuden, Personen und Gegenständen, ohne Übersetzung, siehe [Texte und Sprachen](texte.md) |
| `bilder/wand/` mit `wand_00.png` … | freiwillig: eigene Wandbilder eines Dungeons, `bilder marmor ressourcen.wand`, siehe [bilder-technik.md](bilder-technik.md#wandbilder-der-dungeons) |
| `ressourcen.json`, `bilder/` | freiwillig: Namen für eigene Bilder in `bilder/`, im Skript `ressourcen.name` bei Ortsbild, Porträt, Gegenstand (`icon`), Landkarte (`karte`) und Wänden, siehe [bilder.md](bilder.md#eigene-bilder-und-porträts) |
| andere Unterordner | freiwillig: je einer ist ein Bildersatz für Städte, siehe [bilder.md](bilder.md#bildersatz-einer-stadt). Ausnahme `quelle/`: Rohmaterial, kommt nicht ins Spiel |
| `versionen.json` | schreibt das Werkzeug: was die Spielstände jeder herausgegebenen Version enthalten, siehe [Neue Version](spielstaende.md). Nicht von Hand ändern |
| `nutzung.json` | schreibt das Werkzeug: wie oft das Abenteuer Talente, Zauber und Eigenschaften nennt, siehe [Talente und Zauber zählen](talente.md). Nicht von Hand ändern |
| `loesung.json`, `test.json` | freiwillig: Lösung und Tests zum automatischen [Durchspielen](testen.md#durchspielen). Das Spiel liest sie nicht |

Mehr braucht es nicht, auch keinen Übersetzungsschritt. Das Spiel prüft alles beim Start und nennt Fehler mit Datei und Zeile.

## Von der Geschichte zum Abenteuer

In dieser Reihenfolge:

1. Orte und Dungeons der Geschichte auflisten, je einen kurzen Namen vergeben.
2. Karten zeichnen (JSON), Felder mit Bedeutung als [Marken](daten.md#marken) benennen.
3. Merker festlegen: Was muss sich das Spiel für später merken? Je Faden der Geschichte einer, mit Stufen 0, 1, 2.
4. Handlung an `stelle`, `gebäude`, `ankunft`, `truhe` und `kampftext` hängen.
5. Ende mit `abenteuer_ende`.
6. Prüfen, Hinweise durchgehen.
7. `loesung.json` (kürzester Weg zum Sieg) und `test.json` (andere Enden, Nebenwege) schreiben und [durchspielen](testen.md#durchspielen).

## Vorlage

Ein vollständiges kleines Abenteuer: Dorf, Auftrag, Keller, Kampf, Ende. Die Dateien in einen neuen Ordner unter `abenteuer/` kopieren und umbauen. Es liegt auch in [abenteuer/vorlage/](../../abenteuer/vorlage/) und wird bei jedem Testlauf geprüft und durchgespielt. Dort liegen außerdem `loesung.json` und `test.json` als Beispiel zum Anpassen und `versionen.json`, die beim Kopieren wegbleibt: Sie gehört zur Vorlage, siehe [Version festhalten](spielstaende.md#version-festhalten). Dazu kommt `hilfe_ansehen.abt`: nur Kommentare mit Namen von Monstern, Zaubern, Talenten und anderem, über die man im Editor die Maus hält. Das Spiel liest sie nicht, beim Kopieren kann sie weg.

`start.abt`, dazu gehören `dorf.json` und `keller.json`. Die Texte stehen in `texte_de.json`, im Skript heißen sie `texte.name`, die Namen in `namen.json`, siehe [Texte und Sprachen](texte.md):

```
# Der Keller der Witwe: eine Vorlage für eigene Abenteuer. Karten: dorf.json und keller.json
# Lösung: im Haus der Witwe den Auftrag annehmen, im Keller die Spinnen besiegen, den Ring aus der Truhe holen, zurück zur Witwe.
dsa_script 0.9
abenteuer "Der Keller der Witwe"
version 1

beginn dorf, platz, nord

merker auftrag                        # 0 = noch nicht gefragt, 1 = angenommen
merker ring_gefunden

bei neues_spiel
  ausgabe texte.ankunft

funktion witwe(satz)
  gesicht gesichter.alte_frau
  dialog mit_gesicht, namen.witwe_alruna, satz

ort dorf namen.birkenau, 200, 150
  plan "dorf"

  stelle brunnen einmal
    ausgabe texte.brunnen_geruecht

  gebäude namen.haus_der_witwe
    wenn ring_gefunden
      witwe texte.witwe_dank
      ap_jeder 20
      abenteuer_ende texte.ende
    wenn nicht auftrag
      gesicht gesichter.alte_frau
      antwort = dialog_pflicht(mit_gesicht, namen.witwe_alruna, texte.witwe_bitte, texte.natuerlich, texte.ein_andermal)
      wenn antwort = 2
        zurück 1                      # die Gruppe bleibt draußen
      auftrag = 1
    wenn janein(texte.kellertuer)
      dungeon_betreten keller
    zurück 1

dungeon keller "keller"
  eingang eingang, nord
  bilder stein
  ausgang treppe                      # zurück vor das Haus

  stelle spuren einmal
    held = erster_held()
    wenn talentprobe(held, talente.faehrtensuchen, 0) > 0
      ausgabe format(texte.spuren_gefunden, name(held))
      ap_jeder 2
    sonst
      ausgabe texte.spuren_nichts

  kampftext (kampf)
    ausgabe texte.spinnen_greifen_an

  truhe kiste
    ap 5
    geld 100
    beute
      wenn nicht ring_gefunden
        ring_gefunden = 1
        ausgabe texte.ring_in_der_truhe
      sonst
        ausgabe texte.truhe_leer
```

`texte_de.json`:

```json
{
 "notiz": "Alle Texte des Abenteuers, im Skript texte.name. Übersetzungen: texte_en.json und so weiter, was dort fehlt, bleibt deutsch.",
 "ankunft": "Euer Weg führt in ein kleines Dorf. In einem Haus am Platz brennt noch Licht.",
 "brunnen_geruecht": "Am Brunnen hört ihr zwei Mägde flüstern: „Bei der Witwe Alruna rumort es nachts im Keller.“",
 "witwe_dank": "„Mein Ring! Dass ich den noch einmal sehe.“",
 "ende": "Die Witwe bewirtet euch, bis der Morgen graut.\n\nIhr habt das Abenteuer bestanden!",
 "witwe_bitte": "„In meinem Keller sind Spinnen, groß wie Hunde. Und irgendwo da unten liegt mein Ehering. Helft ihr mir?“",
 "natuerlich": "„Natürlich.“",
 "ein_andermal": "„Ein andermal.“",
 "kellertuer": "Die Kellertür steht offen. Hinabsteigen?",
 "spuren_gefunden": "%s kniet nieder. Klebrige Fäden, ganz frisch. Sie führen nach Westen.",
 "spuren_nichts": "Es knirscht unter euren Füßen, mehr könnt ihr nicht erkennen.",
 "spinnen_greifen_an": "Aus der Dunkelheit glitzern viele Augen. Die Spinnen greifen an!",
 "ring_in_der_truhe": "Zwischen Lumpen und alten Netzen glänzt ein schmaler Goldring.",
 "truhe_leer": "Hier ist nichts mehr zu holen.",
 "haustuer_da": "Wir kaufen nichts!",
 "haustuer_niemand": "Niemand öffnet.",
 "geruecht_1": "Die Witwe Alruna hat ihren Ehering verloren.",
 "geruecht_2": "Spinnen im Keller? Da hilft nur Feuer, sag ich."
}
```

Die Vorlage bringt dazu `texte_en.json` mit, dieselben Namen auf Englisch. Im Browser erscheint deshalb auf der Startseite die Auswahl „Sprache“. Was in einer Übersetzung fehlt, bleibt deutsch. Wer nur Deutsch braucht, löscht die Datei.

Namen, die das Spiel zeigt (Ort, Gebäude, Personen), stehen in `namen.json` und heißen `namen.name`. Auch `dorf.json` und `keller.json` nennen sie so, ebenso die Texte an der Haustür und die Gerüchte:

```json
{
 "notiz": "Namen, die das Spiel zeigt: Orte, Gebäude, Personen, Gegenstände. Im Skript und in den JSON-Dateien namen.name, ohne Übersetzung.",
 "witwe_alruna": "Witwe Alruna",
 "birkenau": "Birkenau",
 "haus_der_witwe": "Haus der Witwe",
 "zur_alten_birke": "Zur alten Birke",
 "kraemerladen": "Krämerladen",
 "zum_trockenen_krug": "Zum trockenen Krug",
 "der_keller_der_witwe": "Der Keller der Witwe"
}
```

## Mehrere Dateien

Wird `start.abt` zu lang, teilst du sie auf:

```
dsa_script 0.9
abenteuer "Der Südweg"

lade "thorwal"          # thorwal.abt
lade "flomersheim"      # flomersheim.abt
```

- Fassung, `nutzt`, Titel, `version`, `ergänzt` und `lade` stehen hier und gelten für alle Dateien.
- Andere Dateien dürfen `dsa_script` wiederholen. Eine abweichende Fassung ist ein Fehler, das Abenteuer lädt dann nicht.
- Namen aus einer Datei gelten in allen. Die Reihenfolge ist egal.
- Liegt eine `.abt` im Ordner, die niemand lädt, meldet das Prüfwerkzeug einen Hinweis. Fehlt eine genannte, startet das Spiel nicht.

## Eigenständig oder Ergänzung

Jedes Abenteuer nennt einmal die Fassung der Schnittstelle: `dsa_script 0.9`, siehe [versionen.md](versionen.md).

Mit der Zeile `abenteuer "Titel"` im Skript ist das Abenteuer eigenständig:

- Die Handlung der Schicksalsklinge ist abgeschaltet.
- Beim Start fragt das Spiel „Neu beginnen“ oder „Spielstand laden“. Neu beginnt die Gruppe aus `START___.GAM`, dann läuft `bei neues_spiel`.
- Spielstände liegen getrennt in `SPIELSTAND/<Ordnername>` im Spielordner.
- `merker name` legt eigene Merker an, die im Spielstand stehen.

Einzelne Teile der Schicksalsklinge lassen sich auch ändern, statt ein neues Abenteuer zu bauen: [intern.md](intern.md).

## Starten

| Wo | Wie |
|---|---|
| Browser | Auswahl „Abenteuer“ auf der Startseite. `web/bauen_web.py` nimmt jeden Ordner aus `abenteuer/` mit |
| Windows, Linux | `--abenteuer ORDNER`, sonst Umgebungsvariable `DSA_ABENTEUER`, sonst `ABENTEUER` im Spielordner, sonst `abenteuer/schicksalsklinge` im Spielordner oder beim Programm |

## Stolperstellen

- Ein Text passt bis 420 Zeichen in ein Fenster, mehr meldet das Spiel beim Laden als Fehler.
- Die Schrift hat nur Großbuchstaben. Klein geschriebene Texte wandelt das Spiel selbst um, „ und “ werden zu seinen Anführungszeichen.
- Eigene Merker, `inhalt` und `einmal` haben keine feste Obergrenze, der Spielstand wächst mit (siehe [grenzen.md](grenzen.md#der-spielstand-keine-grenze-mehr-bei-64-kb)). Ein Merker ist eine ganze Zahl, kein Text.
- Höchstens 15 Dungeons und 52 Orte, siehe [grenzen.md](grenzen.md).
- Wandbilder als PNG: 58 Stück (bei `stein` 61) genau in den Maßen des gewählten Satzes, zusammen höchstens 63 Farben.
- Die Startgruppe hat schon Ausrüstung dabei, zum Beispiel volle Wasserschläuche.
