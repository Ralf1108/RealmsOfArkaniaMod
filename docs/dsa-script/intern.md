# Das Innere

Für die Arbeit am Spiel und an der Schicksalsklinge. **Neue Abenteuer brauchen nichts davon.**

**Keine Zusage:** Diese Befehle, Merker, Namen und Ereignisse gibt es nur mit der Zeile `nutzt intern` im Abenteuer, und sie können sich mit jeder Fassung des Spiels ändern. Ohne die Zeile meldet das Spiel beim Laden Datei, Zeile und Namen. Braucht ein neues Abenteuer etwas von hier, wird es öffentlich: in `befehle.txt` das `!` durch eine neue Fassung ersetzen.

## Die Schicksalsklinge ergänzen

Mit der Zeile `ergänzt "schicksalsklinge"` ändert der Ordner nur einzelne Teile der Schicksalsklinge. Wer an Merker ihrer Handlung will (`gs_...`), schreibt dazu `nutzt intern`. Sie wird zuerst geladen und muss im Nachbarordner, im Spielordner oder beim Programm unter `abenteuer/` liegen. Beispiel: `test/abenteuer/ergaenzung/`.

Ohne beide Zeilen läuft der Ordner als Hauptspiel mit den normalen Spielständen. Das nutzt nur die Schicksalsklinge selbst.

## Die Schnittstelle ändern

Alles steht in `Nativ/abenteuer/befehle.txt`:

| Zeile | Bedeutung |
|---|---|
| `name = ...` | gibt es seit 1.0 |
| `name @1.1 = ...` | gibt es ab 1.1 |
| `name @1.0-1.4 = ...` | gibt es nur bis 1.4. Danach darf derselbe Name etwas anderes bedeuten |
| `!name = ...` | gehört zum Inneren |
| `-name = ...` | Merker, den nur `nutzt intern` ändern darf |
| `... > 0` bei einem Ereignis | das Spiel erwartet ein Ergebnis, die Zahl gilt ohne `zurück` |
| `name.x = 5` unter `[nummern]` | Name für eine Nummer, die im C-Code keinen hat, zum Beispiel `gesicht.ork` |

1. Zeile eintragen. Braucht der Befehl mehr als eine Funktion des Spiels, kommt der Code nach `skript_befehle.c`.
2. Neue Fassung in `skript.c` in die Liste `fassungen` eintragen.
3. `python Nativ/tools/skript_tabellen.py` erzeugt Tabellen und Beschreibung. Es bricht ab, wenn sich an einer festgeschriebenen Fassung etwas geändert hat.
4. Vor der Veröffentlichung `python Nativ/tools/skript_tabellen.py --festschreiben 1.1`. Das legt `schnittstelle_1.1.txt` an.

Geprüft sind die Regeln mit zwei Probebefehlen, die es nur in den Tests gibt (`pruefe.mjs --sprache`). Nicht abgedeckt: Änderungen an der Sprache selbst, also an Wörtern wie `wenn` oder `truhe`. Dafür gibt es noch keinen Schalter, `skript.c` müsste dann die Fassung abfragen.

**1.0 ist noch nicht festgeschrieben.** Erst kommen eigene Karten, Orte, Wege und Dungeons dazu ([welt.md](../welt.md)), danach `--festschreiben 1.0`.

## Technik

- `skript.c` übersetzt in einfache Anweisungen für einen Stapelrechner. Das Laden dauert Millisekunden.
- Was sich ohne neue Fassung ändern darf: [versionen.md](versionen.md).
- Ordner: `--abenteuer ORDNER`, sonst Umgebungsvariable `DSA_ABENTEUER`, sonst `ABENTEUER` im Spielordner, sonst `abenteuer/schicksalsklinge`. Was im Skript fehlt, beantwortet bei `ergänzt` das untere Abenteuer, sonst das Grundverhalten.
- Ein Fehler beim Laden beendet das Spiel mit einer Meldung. Ein Fehler im Lauf beendet nur das laufende Ereignis.

Beim Ereignis `reiseereignis` gilt: Gibt es einen Block ohne Nummer, läuft immer nur der und startet das einzelne mit dem Befehl `reiseereignis`.

Zeilen, die es nur mit `nutzt intern` gibt: `wegweiser ort.prem, 3 [, wege]` und `hafen ort.prem, 4 [, wege]` (Nummer im Ort und Nummern der Wege. Ohne Wege gilt die nächste Liste der Spieldatei, deshalb dann alle in der Reihenfolge des Originals), `dungeon 4` ohne Karte, `plan ort.thorwal` (Stadtplan des Originals) und `beginn` mit allen 13 Werten: `stadt, ortsart, nummer, x, y, x_davor, y_davor, blick, stunde, wochentag, tag, monat, jahr`.

## Spielstand

Eigene Merker, Version, veränderte Karten und bestrittene Kämpfe stehen als Textdatei `PHEX2.LTX` im Spielstand, Aufbau: Kommentar in `Nativ/abenteuer/paket.c`. `alter_wert` liest daraus. Beim Laden gilt:

1. `abenteuer_passt()` liest nur den Kopf und lehnt fremde und neuere Stände ab, bevor etwas überschrieben ist.
2. Merker kommen über ihren Namen zurück. `stelle ... einmal` hat einen versteckten Merker `*ort.feld`.
3. Orte und Dungeons sind im Spiel Nummern. Sie werden über den Namen auf die heutige Nummer gebracht.
4. Eigene Karten entstehen neu aus den heutigen Dateien. Darauf kommt, was der Spieler verändert hat (offene Tür, erkundetes Feld), außer die neue Version hat genau dieses Feld geändert.
5. Eigene Kämpfe ebenso: Schon bestrittene bleiben, wie sie sind.
6. Die Blöcke `umstellung` laufen. Steht die Gruppe danach in einer Wand oder an einem Ort, den es nicht mehr gibt, kommt sie zum Eingang des Dungeons oder an den Beginn.

Test: `pruefe.mjs --umstellung`.

Die Schicksalsklinge hat kein `abenteuer "Titel"` und speichert wie das Original im GAM-Spielstand, damit dessen Spielstände weiter passen. Darum gilt dort:

| Zeile | Bedeutung |
|---|---|
| `merker leiche_elf = gs_dng04_corpse2_flag` | kein neuer Merker, nur ein kürzerer Name für den gespeicherten Merker `gs_...` des Originals |
| `variable g_dng05_trash_flag = 0` | ein Wert, den auch das Original nicht speichert (`g_...` statt `gs_...`). Nach dem Laden beginnt er wieder bei 0, genau wie dort |
| eigener `merker name` ohne `= gs_...` | geht nicht, die Prüfung meldet es. Der GAM-Spielstand hat keinen Platz dafür |

Eigene Spielstände, `versionen.json`, `umstellung`, `stelle … einmal` und `loesung.json` gibt es deshalb nur in eigenständigen Abenteuern.

## Innere Ereignisse

Wie in [ereignisse.md](ereignisse.md). Maßgeblich ist `Nativ/abenteuer/abenteuer.h`.

| Ereignis | Nummer | Angaben | Wann, Ergebnis | Ohne Block |
|---|---|---|---|---|
| `zeit_tick` | – | – | jeder Zeitschritt, kurz halten | nichts |
| `zeit_5min` | – | anzahl | je 5 Minuten, `anzahl` auf einmal | nichts |
| `dungeon_untergang` | – | – | je Schritt, 1 = der Dungeon begräbt die Gruppe | 0 |
| `gruppen_vereinen` | – | – | 1 = statt der üblichen Vereinigung geschah etwas anderes | 0 |
| `kampf_merkmale` | Kampf | – | Summe aus `merkmal.zweikampf` (nur der Hauptheld kämpft), `merkmal.lager_wildnis`, `merkmal.lager_dungeon` | 0 |
| `kampf_ausfall` | Kampf | – | -1 = der Kampf findet statt, sonst sein Ergebnis | -1 |
| `lagerkampf` | 0 Wildnis, 1 Dungeon | – | Nummer des Kampfs beim Überfall auf das Lager, 0 = keiner | 0 |
| `kampf_waffenbonus` | – | held | Zuschlag in der Anzeige der TP | 0 |
| `gegner_harmlos` | Monster | – | 1 = seine Treffer richten keinen Schaden an | 0 |
| `nsc_kampfzug` | – | held, platz | Zug eines Begleiters | nichts |
| `auskunft` | Person ab 0 | – | Haus eines Informanten | nichts |
| `stadt_merkmale` | Stadt | – | Summe aus `merkmal.wache` (Stadtgarde), `merkmal.breit` (Karte 32 Felder breit) | 0 |
| `ort_betreten` | Stadt | – | jedes Ortsfeld, vor allem anderen: 0 oder 1 = das Skript hat es behandelt, auch Häuser öffnen sich dann nicht, -1 = wie üblich. Öffentlich: `stelle`, `gebäude` | -1 |
| `sondergebäude` | Nummer im Stadtplan | – | Sondergebäude betreten. Öffentlich: `gebäude` | nichts |
| `reiseereignis` | Ereignis | – | Ereignis auf dem Weg. Öffentlich: `stelle` im `weg` | nichts |
| `feldart` | Stadt | x, y | `stadtfeld.*`, Farbe auf der Stadtkarte, -1 = nach Ortsliste | -1 |
| `wunder_bonus` | Gott | – | Zuschlag auf Wunder im Tempel | 0 |
| `schmied_zu` | Schmied | – | 1 = geschlossen | 0 |
| `schmied_anfang` | Schmied | – | erster Gesprächszustand, -1 = üblich | -1 |
| `schmied_schritt` | Zustand | – | Schritt im Gespräch mit dem Schmied | nichts |
| `feilschen_bonus` | – | – | Zuschlag beim Feilschen | 0 |
| `schatzkarte` | – | – | Optionen: Karte ansehen | nichts |
| `nsc_treffen` | – | kneipe | 1 = in dieser Kneipe sprach ein möglicher Begleiter | 0 |
| `nsc_abschied` | Begleiter | – | täglich: will er gehen? | nichts |
| `gespräch_schritt` | Gespräch | person, zustand | bei jedem Zustand eines Gesprächs | nichts |
| `gespräch_text` | Gespräch | person, text, vorlage | fertiger Text, 0 = Vorlage unverändert | Vorlage |
| `kneipe_gerücht` | – | – | Nummer des Gerüchts | 0 |
| `kneipe_zechkumpan` | – | – | Name eines Zechkumpans | leerer Text |
| `kneipe_auftrag` | – | – | 1 = der Wirt hat etwas zur Handlung erzählt | 0 |
| `kneipe_folgen` | – | – | die Gruppe folgt einem Informanten | nichts |
| `weg_vorstrecke` | – | landweg, löschen | zusätzliche Strecke auf die Karte zeichnen | nichts |
| `weg_umkehr` | Landweg | – | 1 = Umkehren möglich | 1 |
| `weg_abzweig` | – | – | nach der Landreise: weiter auf einem abzweigenden Weg | nichts |
| `reise_treffen` | – | – | 1 = ein Treffen fand statt | 0 |
| `reise_kampf` | – | – | zufälliger Kampf mit Wild | nichts |
| `hafen_nummer` | – | von, nach | Ankunftshafen, wenn er in der Liste fehlt, 0 = keiner | 0 |
| `hafen_betreten` | – | – | 1 = die Gruppe ist schon abgereist | 0 |
| `seereise_beginn` | – | seeweg | Abfahrt | nichts |
| `seereise_treffen` | – | – | 1 = ein Treffen fand statt | 0 |
| `seeereignis` | 0 Krake, 1 Piraten | – | Ereignis auf See | nichts |

<!-- Ab hier erzeugt von Nativ/tools/skript_tabellen.py -->

## Innere Befehle: Text und Fragen

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `text(nummer)` | Text | Text aus der geladenen Ortsdatei |
| `text2(nummer)` | Text | Text aus der zweiten geladenen Datei |
| `spieltext(nummer)` | Text | Text aus TEXT.LTX |
| `meldung_held(vorlage)` |  | Textfenster, setzt den ersten handlungsfähigen Helden für %s ein |
| `ortszeile(text)` |  | Text in die Zeile unter dem Bild |
| `frage_n(frage, anzahl, antworten ...)` | Zahl | wie frage, zeigt nur die ersten antworten |
| `dialog_n(porträt, name, text, anzahl, antworten ...)` | Zahl | wie dialog, zeigt nur die ersten antworten |
| `gespräch(datei, person)` |  | startet ein Gespräch |
| `artikel(geschlecht, fall)` | Text | DER, DIE, DAS ... |
| `beugung(form, nummer, art)` | Text | Name eines Gegenstands mit Artikel |
| `beugung_fürwort(form, nummer, art)` | Text | passendes Fürwort zu einem Gegenstand |
| `lade_text(datei)` |  | lädt eine Textdatei für text() |
| `lade_text2(datei)` |  | lädt eine Textdatei für text2() |
| `lade_gespräch(datei)` |  | lädt eine Gesprächsdatei |
| `lade_auskunft(datei)` |  | lädt eine Auskunftsdatei |
| `gesprächstitel()` | Text | Titel des laufenden Gesprächs |
| `gesprächstitel_setze(titel)` |  | Titel des laufenden Gesprächs ändern |
| `ohne_anfang(text, anfang)` | Text | schneidet den Anfang ab, wenn der Text so beginnt |

## Innere Befehle: Bild und Ton

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `bild_laden(nummer)` |  | lädt das große Bild |
| `bild_zeigen(art)` |  | zeigt das geladene Bild |
| `bild_aus()` |  | beendet die Bewegung im Bild |
| `hauptbild()` |  | zeichnet den Hauptbildschirm neu |
| `statuszeile()` |  | zeichnet die Heldenleiste neu |
| `schatzkarte()` |  | zeigt die Schatzkarte, startet den Block bei schatzkarte |
| `teilebild(datei, sichtbar, x, y, anzahl)` |  | schwarzer Bildschirm, darauf alle Teile aus einer NVF-Datei, deren Platz in sichtbar nicht 0 ist |
| `teilebild_ende()` |  | wartet kurz und stellt den Bildschirm wieder her |
| `maus_aus()` |  | Mauszeiger verstecken |
| `maus_an()` |  | Mauszeiger zeigen |
| `bedienung()` |  | wartet auf eine Bedienung, Ergebnis in aktion |
| `statusfenster(held)` |  | öffnet das Heldenfenster |
| `abspann_einleitung()` |  | Bildfolge vor dem Endkampf |
| `hyggelik()` |  | Bildfolge am Ende |

## Innere Befehle: Zufall und Proben

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `zauberprobe_gruppe(zauber, erschwernis)` | Zahl | wie zauberprobe, aber irgendein Held |
| `probenlog(art, held, werte ...)` |  | schreibt eine Zeile in das Probenlog |
| `gunstlog(gott, vorher, grund)` |  | schreibt eine geänderte Göttergunst in das Probenlog |

## Innere Befehle: Helden

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `zweiter_held()` | Held | zweiter handlungsfähiger Held |
| `schwerster_held()` | Held | Held mit dem größten Gewicht samt Gepäck |
| `gewicht(held)` | Zahl | Gewicht samt Gepäck |
| `in_gruppe(held)` | Zahl | 1 = handlungsfähig und in der aktiven Gruppe |
| `helden_handlungsfähig()` | Zahl | handlungsfähige Helden der Gruppe |
| `beste_charisma()` | Held | Held mit der höchsten CH |
| `beste_körperkraft()` | Held | Held mit der höchsten KK |
| `ap_verlust(punkte)` |  | jeder Held verliert Abenteuerpunkte |
| `betrinken(held)` |  | Held ist betrunken |
| `trinken(menge)` |  | Gruppe stillt Durst |
| `verschwinden(held, platz, rückkehr)` |  | Held verschwindet |
| `dietrich_platz(held)` | Zahl | Platz der Dietriche, -1 = keine, -2 = zerbrochen |
| `begleiter_dazu(nummer)` |  | ein Begleiter schließt sich an |
| `begleiter_weg(gesicht, tage, nummer, name, text)` |  | ein Begleiter geht |
| `gruppe_prüfen()` |  | prüft, ob noch jemand lebt |

## Innere Befehle: Gegenstände, Geld, Truhen

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `stapel_held(held, gegenstand)` | Zahl | auf wie vielen Plätzen im Gepäck der Gegenstand liegt, gleich wie viele Stück |
| `stapel_gruppe(gegenstand)` | Zahl | wie stapel_held für die ganze Gruppe |
| `verlieren(held, prozent, meldung)` |  | Held verliert vielleicht etwas |
| `tauschen(von, nach, held)` |  | verschiebt Gepäck |
| `gefällt_ingerimm(gegenstand)` | Zahl | 1 = Waffe, die Ingerimm gefällt |
| `setze_geld(heller)` |  |  |
| `vorräte(erschwernis, versuche)` | Zahl | Jagd und Wasser |
| `kräuter(held, stunden, erschwernis)` | Zahl | Kräutersuche |
| `at_waffe(held)` | Zahl | Attacke mit der Waffe in der Hand |
| `pa_waffe(held)` | Zahl | Parade mit der Waffe in der Hand |
| `beute_menge(inhalt, text)` |  | Inhalt mit Stückzahlen |
| `leiche(text, merker)` |  | Leiche durchsuchen: Frage, Boron zürnt vielleicht, danach truhe_beute |
| `truhe_wähle(dungeon, feld)` |  | macht eine Truhe zur laufenden, auch außerhalb von Dungeons |
| `truhe_hat_falle()` | Zahl | 1 = die laufende Truhe hat eine Falle |
| `truhe_hier(davor)` |  | öffnet die Truhe auf dem eigenen Feld oder davor |
| `falle_verschlossen()` |  | Meldung: verschlossen |
| `falle_gift()` |  | Giftfalle |
| `falle_stein()` |  | Versteinerung |

## Innere Befehle: Kampf

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `helden_im_kampf(art)` | Zahl |  |
| `waffe_fernkampf(held)` | Zahl | Bildnummer der Fernwaffe, -1 = keine |

## Innere Befehle: Dungeon

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `position_neu()` |  | nach eigener Änderung von x, y, blick |
| `grubensturz(schaden)` | Zahl | Fallgrube |
| `weg_zeichnen(weg, punkte, rückwärts, löschen)` |  | zeichnet die ersten Punkte eines Landwegs auf die Reisekarte |
| `grubensturz_seil()` |  | Fallgrube, in die die Gruppe bei Dunkelheit mit dem Seil hinabsteigt |
| `wasserfass(merker)` |  | Wasserfass |
| `nahfelder()` |  | berechnet die sichtbaren Felder neu |
| `kartenart(wert aus karte[])` | Zahl | Art eines Kartenfelds, kartenart.* |
| `karte_merken(x, y)` |  | trägt ein Feld in die Karte ein |
| `gruppe_ort_merken(gruppe)` |  |  |
| `gruppe_wechseln(art)` |  |  |
| `gruppen_vereinen()` |  |  |

## Innere Befehle: Orte

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `ort_besuchen()` |  | führt den Ort in ortsart, ortsnummer aus |
| `ort_verlassen()` |  |  |
| `händler()` |  |  |
| `händler_gespräch()` |  |  |
| `schmied()` |  |  |
| `tempel()` |  |  |
| `taverne()` |  |  |
| `herberge()` |  |  |
| `heiler()` |  |  |
| `auskunft()` |  |  |
| `zauber_analüs()` | Text | Zauber Analüs auf einen Gegenstand |
| `gebiet_laden(art)` |  |  |
| `dungeon_aus()` |  | verlässt den Dungeon, ohne die Gruppe irgendwohin zu stellen |
| `reiseereignis(nummer)` | Zahl | startet den Block bei reiseereignis mit dieser Nummer, 0 = gibt es nicht |
| `stadtfeld(wert)` | Zahl | Art eines Stadtfelds |

## Innere Befehle: Zeit und Reise

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `zeit_bis_mitternacht()` |  |  |
| `tagesuhr(dauer)` | Zahl | 1 = Tageszeit ist durch die Dauer teilbar |
| `reise(weg, rückwärts)` |  | reist auf einem Landweg |
| `zähler_spiel(schritte)` |  | Spielzähler weiterstellen |
| `zähler_wirkung(schritte)` |  | Wirkungen weiterstellen |
| `zähler_stab(minuten)` |  |  |
| `zähler_licht(viertelstunden)` |  | Lichtquellen weiterstellen |
| `auskunft_bekannt(person)` |  | eine Auskunftsperson ist ab jetzt bekannt |
| `auskunft_hier()` | Zahl | Auskunftsperson dieses Orts, -1 = keine |

## Innere Befehle: Rechnen

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `stadtort(x, y)` | Zahl | Feldnummer in der Stadt |
| `und_bits(a, b)` | Zahl |  |
| `oder_bits(a, b)` | Zahl |  |
| `xor_bits(a, b)` | Zahl |  |

## Innere Merker

Dazu kommen alle 552 gespeicherten Merker des Spiels unter ihrem Namen `gs_...` (`Nativ/src/datseg_status.h`).

| Merker | Bedeutung |
|---|---|
| `ortsart` | ortsart.* |
| `ortsnummer` | Nummer des Gebäudes |
| `ortstext` | Textnummer des Gebäudes |
| `gruppe` | aktive Gruppe |
| `blick_davor` | Blick vor dem letzten Schritt |
| `gruppen_größe[i]` | Helden je Gruppe |
| `karte[i]` | Dungeonkarte der Ebene, Platz y * 16 + x |
| `karte_gruppe[i]` |  |
| `sicht[i]` | sichtbare Felder, 1 = direkt davor |
| `bild_x` |  |
| `bild_y` |  |
| `neu_zeichnen` |  |
| `überblenden` |  |
| `ereignisbild` |  |
| `sonderbild` |  |
| `bild_nummer` |  |
| `combo` |  |
| `gebiet_bereit` |  |
| `fluchtfeld[i]` | wohin die Gruppe nach einer Flucht kommt, je Himmelsrichtung |
| `kampf_ohne_beute` |  |
| `kampf_vorrang` | wer beginnt |
| `kampf_höchstens` | Zahl der Gegner, 0 = alle |
| `kampf_tumult` |  |
| `gesprächspartner.gesicht[i]` | Porträt der Personen im laufenden Gespräch |
| `gesprächsschritt` | nächster Schritt des Gesprächs |
| `gesprächsdatei` |  |
| `gesprächsperson` |  |
| `gespräch_fertig` |  |
| `dialog_sperre` |  |
| `textdatei` |  |
| `reise_ereignis` |  |
| `reise_abzweig` |  |
| `reise_x` |  |
| `uhr_läuft` |  |
| `spielzustand` |  |
| `schlafgüte` |  |
| `guter_lagerplatz` |  |
| `vorräte_zuschlag` |  |
| `kräuter_zuschlag` |  |
| `kräuter_besonders` |  |
| `lager_vorräte[i]` |  |
| `lager_kräuter[i]` |  |
| `lager_magie[i]` |  |
| `lager_wache[i]` |  |
| `markt` |  |
| `dungeon_geladen` |  |
| `dungeon_drehen` |  |
| `gruppe_umsehen` |  |
| `aktion` | letzte Bedienung |
| `mausklick` |  |
| `zauberer` | Held, der zaubert |
| `zauberziel` |  |
| `haupt_held` | Held, um den es gerade geht |
| `ruinen_held` |  |
| `einhorn_held` |  |
| `gesprächs_held` |  |
| `begegnungen[i, j]` |  |
| `ortsliste.feld[i]` | Gebäude des Orts, Ende -1 |
| `ortsliste.art[i]` |  |
| `ortsliste.nummer[i]` |  |
| `ortsliste.text[i]` |  |
| `held.gruppe[i]` |  |
| `held.nsc[i]` | Nummer des Begleiters |
| `held.eigenschaft_zuschlag[i, j]` |  |
| `held.eigenschaft_grund[i, j]` |  |
| `held.versteinert[i]` |  |
| `held.verwandelt[i]` |  |
| `held.abtrünnig[i]` |  |
| `held.ermutigt[i]` |  |
| `held.götter_zürnen[i]` |  |
| `held.sah_phantom[i]` |  |
| `held.waffenart[i]` |  |
| `held.at_bonus[i, j]` |  |
| `held.pa_bonus[i, j]` |  |
| `held.steigerungen[i]` |  |
| `held.stab[i]` |  |
| `held.belohnung[i]` |  |
| `held.aktion[i]` |  |
| `held.gepäck_rs_verlust[i, j]` |  |
| `gegner.bild[i]` |  |
| `ware.preis[i]` |  |
| `ware.einheit[i]` |  |
| `ware.werte[i]` |  |
| `rüstung.rs[i]` |  |

## Innere feste Namen

**begleiter:** `begleiter.kein` 0, `begleiter.nariell` 1, `begleiter.harika` 2, `begleiter.curian` 3, `begleiter.ardora` 4, `begleiter.garsvik` 5, `begleiter.erwo` 6

**figur:** `figur.kein` 0, `figur.gaukler_mann` 1, `figur.jaeger_mann` 2, `figur.krieger_mann` 3, `figur.streuner_mann` 4, `figur.thorwaler_mann` 5, `figur.zwerg_mann` 6, `figur.hexe_mann` 7, `figur.druide_mann` 8, `figur.magier_mann` 9, `figur.elf_mann` 10, `figur.gaukler_frau` 12, `figur.jaeger_frau` 13, `figur.krieger_frau` 14, `figur.streuner_frau` 15, `figur.thorwaler_frau` 16, `figur.zwerg_frau` 17, `figur.hexe_frau` 18, `figur.druide_frau` 19, `figur.magier_frau` 20, `figur.elf_frau` 21, `figur.oger` 23, `figur.ork` 24, `figur.goblin` 25, `figur.heshthot` 26, `figur.tiger` 27, `figur.skelett` 28, `figur.waldschrat` 29, `figur.mumie` 30, `figur.harpyie` 31, `figur.spinne` 32, `figur.kaefer` 33, `figur.zombie` 34, `figur.pirat` 35, `figur.raeuber` 36, `figur.zauberer` 37, `figur.hund` 38, `figur.loewe` 39, `figur.wolf` 40

**kampfaktion:** `kampfaktion.kein` 0, `kampfaktion.move` 1, `kampfaktion.melee_attack` 2, `kampfaktion.guard` 3, `kampfaktion.spell` 4, `kampfaktion.use_item` 5, `kampfaktion.drop_item` 6, `kampfaktion.change_weapon` 7, `kampfaktion.change_item` 8, `kampfaktion.check_values` 9, `kampfaktion.wait` 10, `kampfaktion.computer_fight` 11, `kampfaktion.quit_and_load` 12, `kampfaktion.repeat_option` 13, `kampfaktion.range_attack` 15, `kampfaktion.flee` 16, `kampfaktion.parry` 100, `kampfaktion.use_herb_potion` 102, `kampfaktion.use_other_item` 103

**waffenbild:** `waffenbild.kein` -1, `waffenbild.melee_knife` 0, `waffenbild.melee_blunt` 1, `waffenbild.melee_blade` 2, `waffenbild.ranged_missile` 3, `waffenbild.ranged_throw` 4, `waffenbild.ranged_spear` 5

**ortsart:** `ortsart.kein` 0, `ortsart.tempel` 2, `ortsart.taverne` 3, `ortsart.heiler` 4, `ortsart.händler` 5, `ortsart.wildnislager` 6, `ortsart.herberge` 7, `ortsart.schmied` 8, `ortsart.markt` 9, `ortsart.bürger` 10, `ortsart.hafen` 11, `ortsart.wegweiser` 12, `ortsart.auskunft` 13, `ortsart.dungeoneingang` 14, `ortsart.haus` 16, `ortsart.sondergebäude` 17, `ortsart.dungeonlager` 18

**händler:** `händler.markt` 90, `händler.treborn_kolberg` 91, `händler.thorwal_zeughaus` 92, `händler.straßenhändler` 93

**zustand:** `zustand.main` 0, `zustand.dead` 1, `zustand.unknown` 2, `zustand.quit` 3, `zustand.timeup` 4, `zustand.outro` 5, `zustand.figquit` 7, `zustand.victory` 99

**person:** `person.jurge` 0, `person.hjore` 1, `person.yasma` 2, `person.umbrik` 3, `person.isleif` 4, `person.ragna` 5, `person.beorn` 6, `person.asgrimm` 7, `person.eliane` 8, `person.olvir` 9, `person.swafnild` 10, `person.treborn` 11, `person.unicorn` 12, `person.algrid` 13, `person.tiomar` 14, `person.anzahl` 15

**kampf:** `kampf.zufall1_land` 0, `kampf.land_fight1_1` 1, `kampf.zufall2_land` 2, `kampf.zufall3_land` 3, `kampf.zufall4_land` 4, `kampf.ship3` 5, `kampf.ship4` 6, `kampf.ship5` 7, `kampf.ship6` 8, `kampf.ship8` 9, `kampf.ship9` 10, `kampf.ship12` 11, `kampf.ship14` 12, `kampf.ship15` 13, `kampf.ship17` 14, `kampf.ship18` 15, `kampf.ship19` 16, `kampf.ship21` 17, `kampf.ship22` 18, `kampf.ship23a` 19, `kampf.ship23b` 20, `kampf.ship24` 21, `kampf.ship10` 22, `kampf.f061_2` 23, `kampf.f061_3` 24, `kampf.f061_4b` 25, `kampf.f061_4a` 26, `kampf.f061_5` 27, `kampf.f061_6a` 28, `kampf.f108_1` 29, `kampf.f108_2` 30, `kampf.f108_3a` 31, `kampf.f108_3b` 32, `kampf.f108_3c` 33, `kampf.f108_4` 34, `kampf.f108_6` 35, `kampf.f108_9` 36, `kampf.f108_7` 37, `kampf.f051_05_4` 38, `kampf.f051_05_3` 39, `kampf.f051_05_2` 40, `kampf.f051_05_1` 41, `kampf.f051_07` 42, `kampf.f051_09` 43, `kampf.f051_13` 44, `kampf.f108_15` 45, `kampf.f051_15` 46, `kampf.f051_16` 47, `kampf.f051_16_1` 48, `kampf.f051_03` 49, `kampf.f051_04` 50, `kampf.f051_17` 51, `kampf.f051_18` 52, `kampf.f051_19` 53, `kampf.f051_20_2` 54, `kampf.f051_18_3` 55, `kampf.f046_01` 56, `kampf.f046_04` 57, `kampf.f046_06` 58, `kampf.f046_07` 59, `kampf.f046_10` 60, `kampf.f046_12` 61, `kampf.f046_13` 62, `kampf.f046_15` 63, `kampf.f046_16` 64, `kampf.f046_18` 65, `kampf.f046_22` 66, `kampf.f046_24` 67, `kampf.f046_25` 68, `kampf.f046_26` 69, `kampf.f046_26_5` 70, `kampf.f046_27` 71, `kampf.f046_28` 72, `kampf.f046_31` 73, `kampf.f076_04` 74, `kampf.f076_06` 75, `kampf.f076_07` 76, `kampf.f076_10` 77, `kampf.f076_11` 78, `kampf.f076_13` 79, `kampf.f094_02` 80, `kampf.f094_05` 81, `kampf.f094_10` 82, `kampf.f094_13` 83, `kampf.f094_17` 84, `kampf.f094_19` 85, `kampf.f094_22` 86, `kampf.f100_01` 87, `kampf.f100_03` 88, `kampf.f100_05` 89, `kampf.f100_12` 90, `kampf.f100_13` 91, `kampf.f126_03` 92, `kampf.f126_07` 93, `kampf.f126_08` 94, `kampf.f126_09` 95, `kampf.f126_11` 96, `kampf.f126_12` 97, `kampf.f126_13` 98, `kampf.f126_17` 99, `kampf.f126_18` 100, `kampf.f126_20` 101, `kampf.f126_22` 102, `kampf.f126_23` 103, `kampf.f126_25` 104, `kampf.f126_27` 105, `kampf.f126_28` 106, `kampf.f129_05` 107, `kampf.f129_08` 108, `kampf.f129_09` 109, `kampf.f129_18` 110, `kampf.f129_21` 111, `kampf.f129_23` 112, `kampf.f129_24` 113, `kampf.f129_25` 114, `kampf.f129_27` 115, `kampf.f129_28` 116, `kampf.f129_29` 117, `kampf.f129_30` 118, `kampf.f131_01a` 119, `kampf.f131_01b` 120, `kampf.f131_04` 121, `kampf.f131_05` 122, `kampf.f131_06` 123, `kampf.f131_07` 124, `kampf.f131_08` 125, `kampf.f131_10` 126, `kampf.f131_11_1` 127, `kampf.f131_14a` 128, `kampf.f131_14b` 129, `kampf.f131_16` 130, `kampf.dfin12` 131, `kampf.dfin16` 132, `kampf.dfin18a` 133, `kampf.dfin18b` 134, `kampf.dfin26` 135, `kampf.dfin27a` 136, `kampf.dfin27b` 137, `kampf.dfin28` 138, `kampf.dfin30` 139, `kampf.dpre10_1` 140, `kampf.dobe07` 141, `kampf.dobe09` 142, `kampf.dobe11` 143, `kampf.dobe20` 144, `kampf.dobe19` 145, `kampf.dobe22` 146, `kampf.dtho03` 147, `kampf.dtho05` 148, `kampf.dtho06` 149, `kampf.dtho09` 150, `kampf.dtho10` 151, `kampf.dtho13` 152, `kampf.dtho15` 153, `kampf.dtho16` 154, `kampf.dtho18` 155, `kampf.dtho19` 156, `kampf.dtho20` 157, `kampf.dtho20_1` 158, `kampf.dtho21a` 159, `kampf.dtho21b` 160, `kampf.dtho23` 161, `kampf.dtho25` 162, `kampf.dtho27` 163, `kampf.dtho43` 164, `kampf.dtho48_1` 165, `kampf.dtho49` 166, `kampf.dtho50` 167, `kampf.dtho53` 168, `kampf.dtho55` 169, `kampf.dtho56` 170, `kampf.dtho57` 171, `kampf.dtho57_1` 172, `kampf.dtho58` 173, `kampf.dtho59` 174, `kampf.dtho60` 175, `kampf.dtho61` 176, `kampf.f031` 177, `kampf.f035` 178, `kampf.f046` 179, `kampf.f064` 180, `kampf.f066` 181, `kampf.f074` 182, `kampf.f075_a` 183, `kampf.f075_b` 184, `kampf.f075_c` 185, `kampf.f077` 186, `kampf.f080` 187, `kampf.f084` 188, `kampf.f099` 189, `kampf.f101` 190, `kampf.f122` 191, `kampf.f144` 192, `kampf.dasp1a` 193, `kampf.dasp1b` 194, `kampf.dasp2` 195, `kampf.dasp3` 196, `kampf.dasp4` 197, `kampf.dasp5` 198, `kampf.dasp6a` 199, `kampf.dasp6b` 200, `kampf.dasp7` 201, `kampf.dasp8` 202, `kampf.dasp9` 203, `kampf.dasp10` 204, `kampf.dasp11` 205, `kampf.dasp12a` 206, `kampf.dasp12b` 207, `kampf.dasp13` 208, `kampf.dasp14` 209, `kampf.dasp16` 210, `kampf.dasp17` 211, `kampf.dasp18` 212, `kampf.thor8` 213, `kampf.stadt_1` 214, `kampf.stadt_2` 215, `kampf.stadt_3` 216, `kampf.lager_wildnis_1` 217, `kampf.lager_wildnis_2` 218, `kampf.lager_wildnis_3` 219, `kampf.ship10_1` 220, `kampf.f061_6b` 221, `kampf.f051_16a` 222, `kampf.f051_16b` 223, `kampf.f051_14a` 224, `kampf.f051_14b` 225, `kampf.f051_117` 226, `kampf.f129_124` 227, `kampf.f131_08a` 228, `kampf.f131_08b` 229, `kampf.f031_14a` 230, `kampf.dth021a` 231, `kampf.lager_wildnis_4` 232, `kampf.ship10_2` 233, `kampf.f051_02` 234, `kampf.f051_5` 235, `kampf.phex3` 236, `kampf.phex22` 237, `kampf.phex23` 238, `kampf.phex24` 239, `kampf.f131_01` 240, `kampf.f129_08a` 241, `kampf.dtho14` 242, `kampf.wild1` 243, `kampf.wild2` 244, `kampf.wild3` 245, `kampf.wild4` 246, `kampf.wild5` 247, `kampf.wild6` 248, `kampf.wild7` 249, `kampf.wild8` 250, `kampf.s001` 251, `kampf.f051_14c` 252, `kampf.f129_17` 253, `kampf.lager_dungeon_1` 254, `kampf.lager_dungeon_2` 255, `kampf.lager_dungeon_3` 256, `kampf.lager_dungeon_4` 257

**gebiet:** `gebiet.kein` -1, `gebiet.dungeon` 0, `gebiet.stadt` 1

**ort:** `ort.kein` 0, `ort.thorwal` 1, `ort.serske` 2, `ort.breida` 3, `ort.peilinen` 4, `ort.rovamund` 5, `ort.nordvest` 6, `ort.kravik` 7, `ort.skelellen` 8, `ort.merske` 9, `ort.efferdun` 10, `ort.tjoila` 11, `ort.rukian` 12, `ort.angbodirtal` 13, `ort.auplog` 14, `ort.vilnheim` 15, `ort.bodon` 16, `ort.oberorken` 17, `ort.phexcaer` 18, `ort.groenvelden` 19, `ort.felsteyn` 20, `ort.einsiedlersee` 21, `ort.orkanger` 22, `ort.clanegh` 23, `ort.liskor` 24, `ort.thoss` 25, `ort.tjanset` 26, `ort.ala` 27, `ort.orvil` 28, `ort.overthorn` 29, `ort.rovik` 30, `ort.hjalsingor` 31, `ort.guddasunden` 32, `ort.kord` 33, `ort.treban` 34, `ort.aryn` 35, `ort.runinshaven` 36, `ort.ottarje` 37, `ort.skjal` 38, `ort.prem` 39, `ort.daspota` 40, `ort.rybon` 41, `ort.ljasdahl` 42, `ort.varnheim` 43, `ort.vaermhag` 44, `ort.tyldon` 45, `ort.vidsand` 46, `ort.brendhil` 47, `ort.manrin` 48, `ort.faehrstation_tjoila` 49, `ort.faehre_angbodirtal` 50, `ort.hjallander_hof` 51, `ort.leuchtturm_runin` 52

**stadtfeld:** `stadtfeld.straße` 0, `stadtfeld.tempel` 1, `stadtfeld.haus_1` 2, `stadtfeld.haus_2` 3, `stadtfeld.haus_3` 4, `stadtfeld.haus_4` 5, `stadtfeld.wasser` 6, `stadtfeld.gras` 7, `stadtfeld.wegweiser` 8, `stadtfeld.herberge_taverne` 9, `stadtfeld.händler` 10, `stadtfeld.schmied` 11, `stadtfeld.heiler` 12, `stadtfeld.schwarzer_finger` 13

**dungeon:** `dungeon.kein` 0, `dungeon.totenschiff` 1, `dungeon.verfallene_herberge` 2, `dungeon.spinnenhoehle` 3, `dungeon.wolfshoehle` 4, `dungeon.goblinhoehle` 5, `dungeon.daspotaschatz` 6, `dungeon.ruine_des_schwarzmagiers` 7, `dungeon.orkbehausung` 8, `dungeon.kultstaette_des_namenlosen` 9, `dungeon.drachenhort` 10, `dungeon.piratenhoehle` 11, `dungeon.zwergenfeste` 12, `dungeon.verlassene_mine` 13, `dungeon.zwingfeste` 14, `dungeon.hyggeliks_ruine` 15

**geheimtür:** `geheimtür.hidden` 0, `geheimtür.discovered` 1, `geheimtür.open` 2

**landweg:** `landweg.thorwal_vaermhag` 1, `landweg.vaermhag_varnheim` 2, `landweg.varnheim_daspota` 3, `landweg.thorwal_serske` 4, `landweg.serske_merske` 5, `landweg.merske_efferdun` 6, `landweg.serske_breida` 7, `landweg.f_tjoila_tjoila` 8, `landweg.tjoila_breida` 9, `landweg.breida_peilinen` 10, `landweg.peilinen_rovamund` 11, `landweg.rovamund_nordvest` 12, `landweg.nordvest_kravik` 13, `landweg.kravik_skelelle` 14, `landweg.thorwal_f_tjoila` 15, `landweg.f_tjoila_rukian` 16, `landweg.rukian_f_angbod` 17, `landweg.f_angbod_auplog` 18, `landweg.f_angbod_angbodir` 19, `landweg.auplog_vilnheim` 20, `landweg.vilnheim_bodon` 21, `landweg.vilnheim_phexcaer` 22, `landweg.phexcaer_groenvel` 23, `landweg.phexcaer_einsiedl` 24, `landweg.varnheim_auplog` 25, `landweg.daspota_rybon` 26, `landweg.daspota_ottarje` 27, `landweg.ottarje_skjal` 28, `landweg.skjal_prem` 29, `landweg.prem_kord` 30, `landweg.ottarje_orvil` 31, `landweg.orvil_ala` 32, `landweg.ala_tjanset` 33, `landweg.tjanset_liskor` 34, `landweg.liskor_clanegh` 35, `landweg.ala_thoss` 36, `landweg.thoss_liskor` 37, `landweg.tjanset_thoss` 38, `landweg.vilnheim_oberorke` 39, `landweg.oberorke_felsteyn` 40, `landweg.felsteyn_orkanger` 41, `landweg.orkanger_clanegh` 42, `landweg.clanegh_tyldon` 43, `landweg.tyldon_vidsand` 44, `landweg.oberorke_einsiedl` 45, `landweg.felsteyn_einsiedl` 46, `landweg.rybon_thoss` 47, `landweg.skjal_orvil` 48, `landweg.skelelle_phexcaer` 49, `landweg.merske_rovamund` 50, `landweg.orvil_rovik` 51, `landweg.ljasdahl_circular` 52, `landweg.ljasdahl_hjalla_h` 53, `landweg.runinsha_l_runin_1` 54, `landweg.runinsha_l_runin_middle` 55, `landweg.brendhil_manrin` 56, `landweg.einsiedl_circular` 57, `landweg.l_runin_runinsha_2` 58, `landweg.crosslink` 59

**richtung:** `richtung.change_to_forward` -1, `richtung.forward` 0, `richtung.change_to_backward` 1, `richtung.backward` 2

**abzweig:** `abzweig.kein` 0, `abzweig.from_kravik` 1, `abzweig.from_peilinen` 2, `abzweig.from_skelellen` 3, `abzweig.from_rovamund` 4

**datei:** `datei.playm_uk` 0, `datei.kdback_dat` 1, `datei.kcback_dat` 2, `datei.klback_dat` 3, `datei.ksback_dat` 4, `datei.karte_dat` 5, `datei.bicons` 6, `datei.objects_nvf` 7, `datei.lrout_dat` 8, `datei.srout_dat` 9, `datei.hsrout_dat` 10, `datei.font6` 11, `datei.font8` 12, `datei.ggsts_nvf` 13, `datei.text_ltx` 14, `datei.icons` 15, `datei.monster` 16, `datei.monster_tab` 17, `datei.compass` 18, `datei.maptext_ltx` 19, `datei.zusta_uk` 20, `datei.fighttxt_ltx` 21, `datei.anis` 22, `datei.anis_tab` 23, `datei.mfigs` 24, `datei.mfigs_tab` 25, `datei.city_dat` 26, `datei.city_ltx` 77, `datei.tavern_tlk` 130, `datei.spstar_nvf` 131, `datei.guertel_nvf` 132, `datei.hafen_ltx` 133, `datei.face_nvf` 134, `datei.hygback_nvf` 135, `datei.hyggelik_nvf` 136, `datei.skull_nvf` 137, `datei.outro1_nvf` 138, `datei.outro2_nvf` 139, `datei.outro3_nvf` 140, `datei.townpal_dat` 141, `datei.thorwal_xmi` 142, `datei.summary_xmi` 143, `datei.temple_xmi` 144, `datei.terms_xmi` 145, `datei.smith_xmi` 146, `datei.inn_xmi` 147, `datei.healer_xmi` 148, `datei.camp_xmi` 149, `datei.victory_xmi` 150, `datei.sample_ad` 151, `datei.attic` 152, `datei.popup_dat` 153, `datei.154` 154, `datei.155` 155, `datei.dialogs_tlk` 156, `datei.weapons_nvf` 176, `datei.buch_dat` 177, `datei.spellobj_nvf` 178, `datei.in_heads_nvf` 179, `datei.tempicon` 180, `datei.shipsl_nvf` 181, `datei.stonesl_nvf` 182, `datei.marblesl_nvf` 183, `datei.tfloor1_nvf` 184, `datei.tdiverse_nvf` 185, `datei.house1_nvf` 186, `datei.house2_nvf` 187, `datei.house3_nvf` 188, `datei.house4_nvf` 189, `datei.feature_ltx` 190, `datei.feature1_ltx` 191, `datei.feature2_ltx` 192, `datei.feature3_ltx` 193, `datei.feature4_ltx` 194, `datei.feature5_ltx` 195, `datei.feature6_ltx` 196, `datei.feature7_ltx` 197, `datei.feature8_ltx` 198, `datei.fightobj_nvf` 199, `datei.scenario_lst` 200, `datei.kdlback_dat` 201, `datei.kclback_dat` 202, `datei.kllback_dat` 203, `datei.kslback_dat` 204, `datei.fight_lst` 205, `datei.skarte_nvf` 206, `datei.games_nam` 207, `datei.itemname` 208, `datei.monnames` 209, `datei.thorwal1_ltx` 210, `datei.thorwal2_ltx` 211, `datei.dungeon_xmi` 212, `datei.combat_xmi` 213, `datei.playm_us` 214, `datei.zusta_us` 215, `datei.ani_dat` 216, `datei.weapani_dat` 217, `datei.monster_dat` 218, `datei.bskills_dat` 219, `datei.items_dat` 220, `datei.chartext_ltx` 221, `datei.spelltxt_ltx` 222, `datei.wonder_ltx` 223, `datei.strasse_ltx` 224, `datei.nsc_ltx` 225, `datei.npcs` 226, `datei.finger_nvf` 232, `datei.lturm_nvf` 233, `datei.wfigs` 234, `datei.wfigs_tab` 235, `datei.splashes_dat` 236, `datei.feature9_ltx` 237, `datei.phex1_ltx` 238, `datei.phex2_ltx` 239, `datei.wild_ltx` 240, `datei.waffinfo_ltx` 241, `datei.dngs` 242, `datei.dngs_ddt` 256, `datei.dngs_dtx` 271, `datei.tfloor2_nvf` 287, `datei.story_ltx` 288, `datei.outro_xmi` 307

**beugung:** `beugung.einzahl` 0, `beugung.gegenstand` 0, `beugung.geschlecht_des_worts` 0, `beugung.nominativ` 0, `beugung.unbestimmt` 0, `beugung.genitiv` 1, `beugung.monster` 1, `beugung.akkusativ` 2, `beugung.dativ` 3, `beugung.mehrzahl` 4, `beugung.männlich` 4096, `beugung.weiblich` 8192, `beugung.sächlich` 12288, `beugung.ohne_artikel` 16384, `beugung.bestimmt` 32768

**see:** `see.krake` 0, `see.piraten` 1

**merkmal:** `merkmal.wache` 1, `merkmal.zweikampf` 1, `merkmal.breit` 2, `merkmal.lager_wildnis` 2, `merkmal.lager_dungeon` 4
