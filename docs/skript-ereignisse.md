# Ereignisse: wo das Spiel das Abenteuer fragt

Das sind die Extension Points. An jeder dieser Stellen ruft das Basissystem den passenden Block im Skript auf. Fehlt der Block, gilt das Grundverhalten in der letzten Spalte.

```
bei stadt_merkmale ort.thorwal        # gilt nur für Thorwal
  zurück 1

bei weg_gesperrt (landweg)            # gilt für alle übrigen, die Nummer ist die erste Angabe
  zurück nicht jahreszeit() und landweg = landweg.ottarje_orvil

bei gespräch_schritt 6 (person, zustand)
  wenn zustand = 3
    gib gegenstand.seil
```

- **Nummer:** danach sucht sich das Spiel den Block aus. „–“ heißt, es gibt nur einen Block ohne Nummer.
- **Angaben:** stehen in Klammern in dieser Reihenfolge, die Namen sind frei wählbar. Fehlt im Block die Nummer, kommt sie als erste Angabe davor.
- **Ergebnis:** mit `zurück`. Wo „–“ steht, erwartet das Spiel keins.
- Umlaute im Namen sind erlaubt: `gespräch_schritt` = `gespraech_schritt`.

Maßgeblich ist `Nativ/abenteuer/abenteuer.h`. Sprache: [skriptsprache.md](skriptsprache.md), Befehle: [skript-befehle.md](skript-befehle.md).

## Zeit und Spielbeginn

| Ereignis | Nummer | Angaben | Wann, Ergebnis | Ohne Block |
|---|---|---|---|---|
| `neues_spiel` | – | – | neues Spiel eines eigenständigen Abenteuers, die Gruppe steht bereit | nichts |
| `zeit_tick` | – | – | jeder Zeitschritt, kurz halten | nichts |
| `zeit_5min` | – | anzahl | je 5 Minuten, `anzahl` auf einmal | nichts |
| `zeit_stunde` | – | – | jede Stunde | nichts |
| `zeit_tag` | – | – | nach Mitternacht, das Datum ist schon weitergestellt | nichts |
| `zeit_monat` | – | – | Monatswechsel | nichts |

## Dungeon

Schritte, Truhen und Kampftexte stehen im Block `dungeon`, siehe [skriptsprache.md](skriptsprache.md).

| Ereignis | Nummer | Angaben | Wann, Ergebnis | Ohne Block |
|---|---|---|---|---|
| `dungeon_betreten` | Dungeon | – | beim Betreten | nichts |
| `dungeon_verlassen` | – | – | beim Verlassen | nichts |
| `dungeon_untergang` | – | – | je Schritt, 1 = der Dungeon begräbt die Gruppe | 0 |
| `hebel_da` | – | – | 1 = auf diesem Feld gibt es ein Hebelsymbol | 0 |
| `hebel` | – | – | Hebelsymbol angeklickt | nichts |
| `tuer` | – | x, y | vor dem Öffnen und Schließen: 0 = frei, 1 = gesperrt, 2 = das Skript hat alles erledigt | 0 |
| `gruppen_vereinen` | – | – | 1 = statt der üblichen Vereinigung geschah etwas anderes | 0 |
| `gegenstand_abgelegt` | Gegenstand | – | ein Gegenstand wurde abgelegt | nichts |
| `gegenstand_benutzt` | Gegenstand | – | Schriftstücke und Sonderstücke ohne allgemeine Regel | nichts |

## Kampf

| Ereignis | Nummer | Angaben | Wann, Ergebnis | Ohne Block |
|---|---|---|---|---|
| `kampf_merkmale` | Kampf | – | Summe aus 1 = Zweikampf des Haupthelden, 2 = Lagerüberfall Wildnis, 4 = Lagerüberfall Dungeon | 0 |
| `kampf_ausfall` | Kampf | – | -1 = der Kampf findet statt, sonst sein Ergebnis | -1 |
| `lagerkampf` | 0 Wildnis, 1 Dungeon | – | Nummer des Kampfs beim Überfall auf das Lager, 0 = keiner | 0 |
| `kampf_runde` | – | – | nach jeder Runde | nichts |
| `kampf_gegner_neu` | – | gegner | ein Gegner wurde aufgestellt | nichts |
| `kampf_gegnerzug` | – | gegner | bevor ein Gegner zieht | nichts |
| `kampf_gegner_tot` | – | gegner | ein Gegner ist gefallen | nichts |
| `kampf_vorteil` | – | held, gegner | Zuschlag auf AT, PA und TP | 0 |
| `kampf_waffenbonus` | – | held | Zuschlag in der Anzeige der TP | 0 |
| `gegner_harmlos` | Monster | – | 1 = seine Treffer richten keinen Schaden an | 0 |
| `nsc_kampfzug` | – | held, platz | Zug eines Begleiters | nichts |

## Orte und Begleiter

| Ereignis | Nummer | Angaben | Wann, Ergebnis | Ohne Block |
|---|---|---|---|---|
| `ort_betreten` | Stadt | – | Ortsfeld betreten: 0 oder 1 = das Skript hat es behandelt, -1 = wie üblich | -1 |
| `sondergebaeude` | – | – | Sondergebäude betreten | nichts |
| `auskunft` | Person ab 0 | – | Haus eines Informanten | nichts |
| `stadt_merkmale` | Stadt | – | Summe aus 1 = Stadtgarde, 2 = Karte 32 Felder breit | 0 |
| `feldart` | Stadt | x, y | Farbe auf der Stadtkarte, -1 = nach Ortsliste | -1 |
| `wunder_bonus` | Gott | – | Zuschlag auf Wunder im Tempel | 0 |
| `schmied_zu` | Schmied | – | 1 = geschlossen | 0 |
| `schmied_anfang` | Schmied | – | erster Gesprächszustand, -1 = üblich | -1 |
| `schmied_schritt` | Zustand | – | Schritt im Gespräch mit dem Schmied | nichts |
| `feilschen_bonus` | – | – | Zuschlag beim Feilschen | 0 |
| `schatzkarte` | – | – | Optionen: Karte ansehen | nichts |
| `nsc_treffen` | – | kneipe | 1 = in dieser Kneipe sprach ein möglicher Begleiter | 0 |
| `nsc_abschied` | Begleiter | – | täglich: will er gehen? | nichts |

## Gespräche und Kneipe

| Ereignis | Nummer | Angaben | Wann, Ergebnis | Ohne Block |
|---|---|---|---|---|
| `gespraech_schritt` | Gespräch | person, zustand | bei jedem Zustand eines Gesprächs | nichts |
| `gespraech_text` | Gespräch | person, text, vorlage | fertiger Text, 0 = Vorlage unverändert | Vorlage |
| `kneipe_geruecht` | – | – | Nummer des Gerüchts | 0 |
| `kneipe_zechkumpan` | – | – | Name eines Zechkumpans | leerer Text |
| `kneipe_auftrag` | – | – | 1 = der Wirt hat etwas zur Handlung erzählt | 0 |
| `kneipe_folgen` | – | – | die Gruppe folgt einem Informanten | nichts |

## Reise

| Ereignis | Nummer | Angaben | Wann, Ergebnis | Ohne Block |
|---|---|---|---|---|
| `weg_gesperrt` | Landweg | – | 1 = gesperrt, zum Beispiel im Winter | 0 |
| `weg_vorstrecke` | – | landweg, löschen | zusätzliche Strecke auf die Karte zeichnen | nichts |
| `weg_umkehr` | Landweg | – | 1 = Umkehren möglich | 1 |
| `weg_abzweig` | – | – | nach der Landreise: weiter auf einem abzweigenden Weg | nichts |
| `reise_tag` | – | – | morgens: was passiert heute | nichts |
| `reise_treffen` | – | – | 1 = ein Treffen fand statt | 0 |
| `reiseereignis` | Ereignis | – | Ereignis auf dem Weg. Gibt es einen Block ohne Nummer, läuft immer nur der und startet das einzelne mit dem Befehl `reiseereignis` | nichts |
| `reise_begegnung` | Landweg | – | zufällige Begegnung | nichts |
| `reise_kampf` | – | – | zufälliger Kampf mit Wild | nichts |
| `hafen_nummer` | – | von, nach | Ankunftshafen, wenn er in der Liste fehlt, 0 = keiner | 0 |
| `hafen_betreten` | – | – | 1 = die Gruppe ist schon abgereist | 0 |
| `seereise_beginn` | – | seeweg | Abfahrt | nichts |
| `seereise_treffen` | – | – | 1 = ein Treffen fand statt | 0 |
| `seeereignis` | 0 Krake, 1 Piraten | – | Ereignis auf See | nichts |
