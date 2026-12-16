# Skriptsprache

Ein Abenteuer besteht aus Textdateien mit der Endung `.abt` (UTF-8). Es beginnt immer in `start.abt`. Weitere Dateien lädt `start.abt` mit `lade "name"`. Fehler meldet das Spiel mit Datei und Zeile. Alle Befehle und Merker: [befehle.md](befehle.md). Alle Stellen, an denen das Spiel das Skript fragt: [ereignisse.md](ereignisse.md). Vollständiges Beispiel: [start.abt](../../abenteuer/sonnenkoenig/start.abt) des Wüstengrabs.

```
dsa_script 1.0
abenteuer "Der Silberhelm"

merker helm_weg

bei neues_spiel
  dungeon_betreten grab

dungeon grab "grab"                   # Karte in grab.json
  eingang 0,7,14, nord
  stelle 0,5,11                       # Ebene, x, y: jedes Mal, wenn die Gruppe das Feld betritt
    wenn nicht helm_weg und janein("Im Staub liegt ein Helm. Mitnehmen?")
      helm_weg = gib(gegenstände.silberhelm)
  stelle 0,7,9 einmal                 # nur beim ersten Mal, das Spiel merkt es sich
    ausgabe "Es riecht nach Harz."
```

## Regeln

- Blöcke entstehen durch Einrücken mit Leerzeichen, wie in Python. `#` beginnt einen Kommentar.
- Werte sind ganze Zahlen oder Texte. Ein Held ist eine Zahl: sein Platz 0 bis 6, -1 = keiner. Wahr ist alles außer 0.
- Texte stehen in `"..."`, `\n` trennt Zeilen. Wörtliche Rede steht in `„...“`. Die Schrift kennt nur Großbuchstaben, das Spiel wandelt beim Laden um. Höchstens 420 Zeichen. Möglich sind Zeichen, die das Spiel kennt, also auch Umlaute.
- Werte kommen nur mit `format` in einen Text: `ausgabe format("%s hat %d Dukaten.", name(held), 5)`. `%s` nimmt einen Text, `%d` eine Zahl.
- In Namen sind `ä` und `ae`, `ö` und `oe`, `ü` und `ue`, `ß` und `ss` gleich: `würfle` = `wuerfle`.
- `2W6` würfelt. `=` vergleicht in Bedingungen, am Zeilenanfang setzt es.
- Befehle stehen ohne Klammern am Zeilenanfang (`schaden held, 2`) oder mit Klammern in Ausdrücken (`gib(gegenstände.seil)`).
- Eine Zahl beginnt nicht mit 0, also `7` statt `07`.
- Feste Namen des Spiels stehen in Gruppen, und die Gruppe steht in der Mehrzahl: `talente.klettern`, `gegenstände.seil`, `gesichter.ritter`. So heißt der Befehl `gesicht` nie wie die Gruppe. Bei `zauber` und `monster` sind Einzahl und Mehrzahl gleich. Alle Gruppen: [namen.md](namen.md). Die alte Einzahl (`talent.klettern`, bis 15.12.2026) meldet der Übersetzer mit dem neuen Namen.

## Außerhalb von Blöcken

| Zeile | Bedeutung |
|---|---|
| `dsa_script 1.0` | **Pflicht**: mit welcher Fassung der Sprache das Abenteuer arbeitet, siehe [versionen.md](versionen.md) |
| `abenteuer "Titel"` | **Pflicht** für ein neues Abenteuer |
| `kürzel al_anfa` | ab 1.1: Kürzel des Abenteuers, nur Kleinbuchstaben, Ziffern und `_`. Ohne die Zeile kommt es aus dem Titel: „Die Mühle am Schwarzbach“ wird `die_muehle_am_schwarzbach`. Siehe [Gegenstände über Abenteuer hinweg](#gegenstände-über-abenteuer-hinweg) |
| `version 2` | Version des Abenteuers, ohne die Zeile 1. Siehe [Neue Version](abenteuer-bauen.md#neue-version-alte-spielstände) |
| `umstellung 2` | Block: bringt Spielstände der Version 1 auf Version 2 |
| `lade "thorwal"` | lädt `thorwal.abt` aus demselben Ordner |
| `beginn ort, x, y, blick` | Anfang eines neuen Spiels auf einer Straße. Statt `x, y` geht auch eine [Marke](#marken) |
| `beginn ort, x, y, blick, stunde, wochentag, tag, monat, jahr` | dazu die Zeit. Ohne sie 8 Uhr am ersten Tag des Originals |
| `merker harun`, `merker preis = 5`, `merker tür[4] = 1, 2` | eigener Merker: eine Zahl, steht im Spielstand und ist nach dem Laden wieder da. Alles, was die Geschichte sich merken muss. Umbenennen braucht eine [Umstellung](abenteuer-bauen.md#neue-version-alte-spielstände) |
| `variable tür = 0`, `variable liste[4] = 1, 2` | wird **nicht** gespeichert: Nach dem Laden eines Spielstands oder einem Neustart beginnt sie wieder mit ihrem Anfangswert. Für Tabellen und Zwischenstände einer Sitzung. Darf auch Text sein |
| `zahl preis = 20` | fester Wert |
| `merker leben = held.le` | kürzerer Name für einen Merker des Spiels |
| `inhalt kiste = gegenstände.seil, gegenstände.heiltrank` | Inhalt einer Truhe, auch mit eigenen Gegenständen |
| `gegenstand feuerauge "Feuerauge"` | Block: eigener Gegenstand, siehe [Eigene Gegenstände](#eigene-gegenstände) |
| `kennt al_anfa.feuerauge "Feuerauge"` | ab 1.1, Block: Gegenstand eines anderen Abenteuers, siehe [Gegenstände über Abenteuer hinweg](#gegenstände-über-abenteuer-hinweg) |
| `begleiter pokallos "Pokallos"` | Block: eigener Begleiter, siehe [Eigene Begleiter](#eigene-begleiter) |
| `monster gubbruz "Ogerfürst"` | Block: eigenes Monster, siehe [Eigene Monster](#eigene-monster) |
| `funktion name(a, b)` | Block: eigener Befehl, Ergebnis mit `zurück` |
| `ort`, `kreuzung`, `weg` | Blöcke der eigenen Welt, siehe [welt.md](welt.md). Im `ort` dazu `bilder`: welcher Bildersatz gerade gilt, siehe [daten.md](daten.md#bildersatz-einer-stadt) |
| `dungeon grab "grab"` | Block: eigener Dungeon mit Namen und Karte, siehe unten |
| `bei ereignis [nummer] [(angaben)]` | Block: jede andere Stelle, an der das Spiel das Abenteuer fragt |

`nutzt`, `abenteuer`, `kürzel`, `version`, `ergänzt` und `lade` stehen nur in `start.abt` und gelten für alle Dateien. `dsa_script` muss dort stehen. Weitere Dateien dürfen die Zeile wiederholen, dann muss die Fassung gleich sein.

Die Reihenfolge ist egal, auch über Dateien hinweg.

## Dungeon

| Zeile im Block `dungeon` | Bedeutung |
|---|---|
| `eingang ebene,x,y, blick` | **Pflicht.** Hier steht die Gruppe nach `dungeon_betreten` |
| `stelle ebene,x,y` | Block: beim Betreten des Felds, jedes Mal |
| `stelle ebene,x,y einmal` | Block: nur beim ersten Mal |
| `ausgang ebene,x,y` | wer das Feld betritt, verlässt den Dungeon und steht wieder dort, wo er ihn betrat |
| `truhe ebene,x,y` | Block, siehe [Truhen](#truhen) |
| `kampftext (kampf)` | Block: vor jedem Kampf in diesem Dungeon, `kampf` ist seine Nummer |
| `schritt` | Block: nach jedem Schritt, auf jedem Feld. Meist reicht `stelle` |
| `bilder holz`, `marmor`, `stein` | Aussehen der Wände |
| `bilder` als Block | ab 1.1: welcher der drei Sätze gerade gilt, `zurück "marmor"`. Ohne `zurück` gilt die Zeile `bilder`, sonst Stein. Das Spiel fragt bei jedem Schritt, ein Wechsel wirkt sofort |
| `abblenden` | Bild beim Betreten langsam aufblenden |

Treppen und Gruben verbinden benachbarte Ebenen. Ab `dsa_script 1.1` bringt `springe feld(ebene, x, y), blick` die Gruppe auf jedes Feld, auch auf eine ganz andere Ebene. So kann jeder Raum eine eigene Ebene haben, und das Skript entscheidet, wohin eine Tür führt. Mit dem Block `bilder` sieht dann jede Ebene anders aus:

```
dungeon schloss "schloss"
  eingang zelle, nord
  bilder stein
  bilder
    wenn ebene = 1
      zurück "marmor"
```

## Marken

Statt Feldnummern abzuzählen, gibt man dem Feld in der Karte einen Namen ([daten.md](daten.md#marken)) und benutzt ihn im Skript:

| Schreibweise | Wo |
|---|---|
| `stelle harun`, `eingang tor, nord`, `truhe kiste` | im Block des eigenen Dungeons oder Orts |
| `beginn dorf, platz, nord` | Marke des genannten Orts |
| `grab.harun` | überall, als Zahl: so viel wie `feld(0,3,7)`. In einem Ort so viel wie `x * 256 + y` |

## Ereignisse

Angaben und Ergebnis jedes Ereignisses stehen in [ereignisse.md](ereignisse.md). Steht eine Nummer dabei, gilt der Block nur dafür. Ohne Nummer gilt er für alle übrigen und bekommt die Nummer als erste Angabe.

Dasselbe Ereignis darf mehrere Blöcke haben, zum Beispiel `bei zeit_tag` in zwei Dateien. Sie laufen der Reihe nach. Erwartet das Spiel ein Ergebnis, gilt der erste Block, der etwas anderes liefert als „Ohne Block“. `stelle`, `truhe`, `gebäude`, `schritt` und `kampftext` gibt es je Platz nur einmal.

## In Blöcken

| Anweisung | Bedeutung |
|---|---|
| `wenn` … `sonst wenn` … `sonst` | Bedingung |
| `für jeden held` | Schleife über alle lebenden Helden der Gruppe. Der Name ist frei wählbar |
| `für i von 0 bis 6` | Schleife, beide Grenzen gehören dazu |
| `solange bedingung` | prüft vor jedem Durchlauf |
| `wiederhole` … `bis bedingung` | prüft nach jedem Durchlauf |
| `abbruch`, `weiter` | Schleife verlassen, nächster Durchlauf |
| `name = wert` | setzt einen Merker oder legt einen Wert an, der bis zum Ende des Blocks `stelle`, `funktion` usw. gilt, auch nach der Schleife oder dem `wenn`, in dem er entstand |
| `zurück wert` | beendet die Funktion oder den ganzen Block, auch mitten in einer Schleife. Ohne Wert ist das Ergebnis 0 |
| `nichts` | tut nichts, für leere Blöcke |

Rechnen: `+ - * / %`, Vergleiche `= != < > <= >=`, Verknüpfung `und oder nicht`. `(name := wert)` setzt mitten in einer Bedingung. `wahl(bedingung, dann, sonst)` wählt einen Wert, nur der passende Teil wird berechnet.

Vertippt man sich links vom `=`, entsteht ein neuer Wert, den niemand liest. Das Prüfwerkzeug meldet das als Hinweis. Einige Merker des Spiels lassen sich nur lesen, zum Beispiel `x`. Zum Ändern gibt es Befehle, die Meldung nennt sie.

## Geld, Zeit und Gruppe

Hier verrechnet man sich leicht, und keine Prüfung merkt es. Deshalb diese Befehle benutzen:

| Aufgabe | So |
|---|---|
| 15 Dukaten geben | `gib_geld dukaten(15)`. 1 Dukat = 10 Silber = 100 Heller, ohne `dukaten()` oder `silber()` zählt das Spiel in Hellern |
| 5 Silber verlangen | `wenn bezahle(silber(5))` … `sonst` zu wenig Geld |
| Gegenstand abgeben | `wenn nimm_gruppe(gegenstände.weinflasche)` … `sonst` niemand hat einen |
| Irgendein Held schafft es | `held = gruppenprobe(talente.sinnesschaerfe, 0)`, dann `wenn held >= 0` |
| Jeder Held muss es schaffen | `für jeden held` und darin `wenn talentprobe(held, talente.klettern, 2) <= 0` |
| Der Beste versucht es | `talentprobe(bester_held(talente.feilschen), talente.feilschen, 0)` |
| Nachts | `wenn stunde() >= 20 oder stunde() < 6` |
| Frist von 7 Tagen | beim Auftrag `auftrag_tag = heute()`, dann `bei zeit_tag` prüfen: `wenn auftrag_tag und heute() - auftrag_tag > 7` |
| Zeit vergeht | `zeit stunden(2)` |
| Unterwegs umkehren | `umkehren` in der `stelle` eines Wegs |

## Eigene Gegenstände

```
gegenstand feuerauge "Feuerauge"       # Name im Skript, Name im Spiel (höchstens 25 Zeichen)
  wie gegenstände.kristall             # Pflicht: Bild, Art und Werte kommen von diesem Gegenstand des Spiels
  gewicht 3                            # Unzen, ohne die Zeile wie beim Vorbild
  preis 9000                           # Heller, ebenso
  artikel das                          # der, die oder das, ebenso
  benutzbar                            # Benutzen fragt das Skript

bei neues_spiel
  gib gegenstände.feuerauge

bei gegenstand_benutzt gegenstände.feuerauge
  ausgabe "Das Feuerauge glüht in der Hand."
```

Im Skript heißt er dann `gegenstände.feuerauge`, wie die des Spiels: `gib`, `nimm`, `besitzer`, `bei gegenstand_benutzt` und alle anderen Befehle mit Gegenständen.

- **Vom Vorbild** kommen Bild, Art und Werte: Wie eine Waffe trifft, wie eine Rüstung schützt, ob er sich stapeln lässt. Ein Schwert als Vorbild gibt eine Waffe mit eigenem Namen.
- **Benutzen:** Ohne `benutzbar` sagt das Spiel „… kann nicht benutzt werden“, auch wenn das Vorbild eine Wirkung hat. Mit `benutzbar` läuft der Block `bei gegenstand_benutzt`. Kräuter und Tränke als Vorbild wirken wie dieses.
- **Händler** führen eigene Gegenstände nicht. Verkaufen kann man sie zum Preis aus dem Skript.
- **Truhen:** Eigene Gegenstände gehen in `inhalt` wie die des Spiels. Mehr als 20 Dinge in einer Truhe zeigt das Spiel seitenweise.
- **Bild:** Ein eigenes Bild, 16 × 16 Bildpunkte als PNG, steht in `ressourcen.json` unter `"gegenstände"`, siehe [daten.md](daten.md#eigene-bilder-und-porträts). Ohne Eintrag das Bild des Vorbilds.
- **Voller Name:** Jeder eigene Gegenstand heißt auch `gegenstände.<kürzel>.<name>`, etwa `gegenstände.al_anfa.feuerauge`. Unter diesem Namen kennen ihn andere Abenteuer.
- **Nummern** vergibt das Spiel beim Laden. Im Spielstand steht zu jedem eigenen Gegenstand ein Steckbrief mit dem vollen Namen, darüber findet das Laden ihn wieder. Umsortieren und Entfernen schadet alten Spielständen also nicht: Ein entfernter Gegenstand bleibt bei den Helden, so wie er war.

## Gegenstände über Abenteuer hinweg

Ab 1.1. Endet ein Abenteuer mit `abenteuer_ende`, legt das Spiel die Gruppe ab. Ein anderes Abenteuer kann sie beim Start mit **HELDEN ÜBERNEHMEN** aufnehmen, mit allem, was sie trägt. Die Wahl erscheint nur, wenn es abgelegte Gruppen gibt. Begleiter bleiben im alten Abenteuer.

Zu jedem eigenen Gegenstand reist ein **Steckbrief** mit: voller Name, Vorbild, Gewicht, Preis, Name im Spiel und das Bild als die PNG-Datei selbst, nicht umgewandelt. So zeigt das neue Abenteuer ihn richtig, auch ohne das alte. Was **Benutzen** bewirkt, reist nicht mit, denn das hängt an Merkern des alten Abenteuers. Ohne Weiteres ist ein fremder Gegenstand darum ein gewöhnlicher nach seinem Vorbild.

Soll er im neuen Abenteuer etwas können, nennt es ihn mit `kennt`:

```
dsa_script 1.1
abenteuer "Die Mühle am Schwarzbach"

kennt al_anfa.feuerauge "Feuerauge"   # voller Name: Kürzel des anderen Abenteuers und Name
  wie gegenstände.kristall            # Pflicht: so sieht er aus, wenn er ohne Steckbrief kommt
  benutzbar

bei gegenstand_benutzt gegenstände.al_anfa.feuerauge
  ausgabe "Das Feuerauge zeigt euch den Weg."
```

- Bringt die Gruppe ihn mit, gelten Aussehen und Werte aus dem Steckbrief, `benutzbar` und der Block aus diesem Abenteuer.
- Kommt er nicht mit, ist er ein Gegenstand wie aus `gegenstand`: `gib gegenstände.al_anfa.feuerauge` geht auch so.
- Das eigene Kürzel geht nach `kennt` nicht, dafür gibt es `gegenstand`.
- Im Test: Schritt `übernimm`, siehe [abenteuer-bauen.md](abenteuer-bauen.md#durchspielen).

## Eigene Begleiter

```
begleiter pokallos "Pokallos"          # Name im Skript, Name im Spiel (höchstens 15 Zeichen, unten in der Leiste passen 7)
  wie vorlagen.thorwaler               # Pflicht: Werte, Talente, Zauber und Ausrüstung kommen von dieser Vorlage
  gesicht gesichter.zwerg              # Pflicht: Porträt, auch ein eigenes aus ressourcen.json
  geschlecht männlich                  # ohne die folgenden Zeilen wie die Vorlage
  stufe 4
  le 32
  ae 0
  mu 13
  kk 16                                # ebenso kl, ch, ff, ge, in

bei zeit_tag
  wenn nicht begleiter_da(begleiter.pokallos)
    wenn begleiter_kommt(begleiter.pokallos)
      ausgabe "Pokallos schließt sich euch an."
```

| Befehl | Bedeutung |
|---|---|
| `begleiter_kommt(begleiter.pokallos)` | er schließt sich an, auf Platz 7 der Gruppe. 0 = der Platz ist schon besetzt |
| `begleiter_geht "Lebt wohl!"` | der eigene Begleiter geht, mit diesem Abschied. Ohne Text geht er still |
| `begleiter_da(begleiter.pokallos)` | 1 = er ist dabei |

- **Vorlagen** sind die sechs Begleiter des Spiels: `vorlagen.jägerin`, `vorlagen.streunerin`, `vorlagen.magier`, `vorlagen.kriegerin`, `vorlagen.thorwaler`, `vorlagen.streuner`. Von ihr kommen alles, was das Skript nicht nennt, und die Ausrüstung. Zwei eigene Begleiter mit derselben Vorlage gehen nicht gleichzeitig, es gibt ohnehin nur Platz 7.
- **Im Kampf** handelt ein Begleiter selbst, wie im Original. Seinen Namen kann der Spieler nicht ändern.
- **Er bleibt**, bis das Skript ihn gehen lässt, auch über Monate. Geht er und kommt später wieder, ist er so, wie er ging: mit Wunden, Ausrüstung und Stufe.
- **Stufe** setzt die Abenteuerpunkte passend, sonst stiege er gleich auf.
- Den Platz 7 liest das Skript mit `held.le[6]`, `held.stufe[6]` und den anderen Merkern der Helden, den Namen mit `name(6)`.

## Eigene Monster

```
monster gubbruz "Ogerfürst"            # Name im Skript, Name im Spiel (höchstens 20 Zeichen)
  wie monster.oger                     # Pflicht: Figur, Angriffe, Zauber und alles Übrige von diesem Monster des Spiels
  le 3W20+40                           # Würfel wie im Spiel: W3, W4, W6, W20, dazu + oder - eine Zahl, oder nur eine Zahl
  ae 0
  mr 2W6
  at 14                                # Attacke, Parade, Rüstungsschutz, Bewegungspunkte: feste Zahlen
  pa 8
  rs 4
  bp 6
  tp 3W6+4                             # Trefferpunkte eines Schlags
  ap 60                                # Abenteuerpunkte beim ersten Sieg über diese Art
  artikel der                          # für die Sätze im Kampf, sonst wie das Vorbild
```

Im Kampf steht es wie die Monster des Spiels, ohne `monster.`: in der Liste `kämpfe` eines Dungeons oder in `kaempfe.json`, zum Beispiel `"gegner": ["gubbruz", "oger"]`. Eigene Gegenstände gehen dort auch als `beute`.

- **Ohne Zeile** gilt der Wert des Vorbilds.
- **Abenteuerpunkte:** Das Spiel merkt sich, welche Arten die Gruppe schon besiegt hat, und gibt beim zweiten Mal nur ein Zehntel. Ein eigenes Monster zählt dabei als sein Vorbild.
- **Nicht möglich:** eigene Figuren und eigene Zauber. Sie kommen vom Vorbild.

## Truhen

```
dsa_script 1.0
abenteuer "Die Kiste"

inhalt kiste = gegenstände.seil, gegenstände.heiltrank

bei neues_spiel
  dungeon_betreten keller

dungeon keller "keller"
  eingang 0,3,14, nord
  truhe 1,6,1
    schloss 3
    öffnen dietrich
    falle gift
    inhalt kiste
    geld 500
```

Alle Angaben sind freiwillig: `schloss` (Erschwernis -100 bis 100 oder `schlüssel.*`), `ap`, `geld` in Hellern, `proviant`, `inhalt`. `öffnen` und `falle` nehmen ein fertiges Teil (Liste am Ende von [befehle.md](befehle.md)) oder einen eigenen Block. `beute` ist ein eigener Block statt `inhalt`.
