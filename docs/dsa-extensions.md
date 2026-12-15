# DSA-Extensions: Basisspiel plus eigene Abenteuer

> **Historisch.** So fing es an, Formate und Schreibweisen hier gelten nicht mehr. Maßgeblich ist [dsa-script.md](../dsa-script.md) mit [docs/dsa-script/](dsa-script/README.md).

Übergabe für eine neue Session, Stand 14.12.2026. Fasst die Idee, die bisherigen Befunde und die nötigen Arbeiten zusammen.

**Kennzeichnung:** *geprüft* = im Code gelesen oder im Browser gelaufen. *Vorschlag* = noch nicht entschieden. *Annahme* = nicht geprüft.

## 1. Idee in Kürze

- **Basisspiel:** Die Schicksalsklinge (CD 3.02 DE) liefert Regeln, Kampf, Magie, Inventar, Oberfläche, Figuren, Gegner und Geräusche. Der Spieler bringt seine eigenen Originaldateien mit.
- **Erweiterung:** Ein Abenteuer ist ein Paket aus eigenen Daten und Skripten: Karten, Texte, Gespräche, Kämpfe, Bilder, Landkarte, Geschichte.
- **Engine:** Der quelloffene Nachbau bekommt zwei neue Fähigkeiten: Dateien aus dem Paket haben Vorrang, und eine kleine Skriptsprache ersetzt die fest programmierte Handlung.
- **Ergebnis:** Eigenständiges Spiel auf eigener Webseite. Die Heldengruppe startet woanders, mit anderer Karte und anderer Hauptgeschichte. Kein Einbau in Thorwal, das Original bleibt unverändert spielbar.

```
Originaldateien des Spielers      Abenteuerpaket (mitgeliefert, hat Vorrang)
SCHICK.DAT, SCHICKM.EXE, ...      Karten, Texte, Bilder, Skripte
              |                              |
              +--------------+---------------+
                             |
          Engine (Bright-Eyes-Nachbau, C, WebAssembly)
          Regeln + Kampf + Oberfläche + Skriptinterpreter
```

## 2. Wo alles liegt

| Was | Ort |
|---|---|
| Wiki mit Regeln, Formaten, Daten | `LLM-Wiki/`, Einstieg `LLM-Wiki/README.md`, Formate in `LLM-Wiki/technik/` |
| Engine (eigener Fork, eigenes Git-Repo) | `src/schicksalsklinge`, Spielcode in `Nativ/src/`, Plattform in `Nativ/platform/` |
| Browser-Fassung | dort `web/`, Anleitung `web/CLAUDE.md` |
| **Prototyp: Wüstendungeon** | dort Branch `wuestendungeon`, Ordner `probe/`, Anleitung `probe/CLAUDE.md` |
| Emscripten | `src/emsdk` |
| Ältere Studie (A5 als eigener Teil) | `docs/studie-al-anfa.md` |
| Abenteuerhefte als PDF (Basis-Spiel, A5 „Verschollen in Al'Anfa“) | `Abenteuer/`, nur lokal, nicht in Git, **noch nicht gelesen** |

Bauen und starten, im Ordner `src/schicksalsklinge`:

```
python web/bauen_web.py
python -m http.server 8080 --bind 127.0.0.1 -d web/dist
```

## 3. Was der Prototyp gezeigt hat

Der Dungeon „Das Grab des Sonnenkönigs“ ist die Idee im Kleinen: eigene Karte (zwei Ebenen), Texte, drei Kampfaufstellungen, 58 selbst gemalte Wandbilder, Gespräch, Rätsel, Fallen und Truhen.

| Befund | Status |
|---|---|
| Eigene Dateien lassen sich den Originaldateien vorziehen | geprüft |
| Eigene Wandbilder und Farben erscheinen richtig in der 3D-Ansicht | geprüft |
| Start mit fertiger Gruppe direkt im Abenteuer | geprüft |
| Truhe, Falle, Gespräch mit Porträt und Auswahl, Türen | geprüft |
| Eigener Kampf bis zum Sieg, mit Abenteuerpunkten | geprüft |
| Rätsel, zweite Ebene, Endgegner, Ausgang, Speichern im Dungeon | **ungeprüft**, Test auf Wunsch beendet |
| Handygröße mit dem neuen Startknopf | **ungeprüft** |

Nebenbefund: Die Browser-Fassung stürzte im ersten Kampf ab, wegen eines in WebAssembly verbotenen Funktionsaufrufs in `seg032.c`. Behoben, die Korrektur steht in `probe/einhaengen.py` und fehlt auf dem Branch `web`. Alle Spielmodule wurden auf dieses Muster durchsucht, es gab nur diese eine Stelle. Andere Absturzursachen sind damit nicht ausgeschlossen: Magie, Reise und die meisten Kämpfe liefen im Browser noch nie.

Was am Prototyp **nicht** trägt: Die Ereignisse stehen als C-Code in `probe.c`, der Dungeon belegt fest den Platz der Wolfshöhle (Nr. 4) und benutzt deren Merker. Genau das sollen Skriptsprache und Paketformat ablösen.

## 4. Was das Basisspiel beisteuert

| Bereich | Quelle | Im Abenteuer |
|---|---|---|
| Eigenschaften, Talente, Zauber, Stufen, Proben | Code | unverändert übernehmen |
| Kampf mit Wegsuche, Animation, Computerkampf | Code (`seg032`–`seg045`) | unverändert |
| Inventar, Händler, Heiler, Schmied, Tempel, Taverne | Code | Abläufe übernehmen, Daten ersetzen |
| Figuren, Gegnerbilder, Waffen, Porträts, Oberfläche | `SCHICK.DAT` | übernehmen, einzeln ersetzbar |
| Gegenstände und Gegnerwerte | `ITEMS.DAT`, `MONSTER.DAT` | übernehmen, später ergänzen |
| Kampfplätze | `SCENARIO.LST` | übernehmen, später eigene |
| Feste Tabellen | `SCHICKM.EXE` | einlesen, danach überschreiben |
| Geräusche, Musik | `SCHICK.DAT`, `MUSIC/` | übernehmen |
| Startgruppe | `START___.GAM` | nur Übergang, besser eigene Gruppe |

Pflichtdateien: `SCHICK.DAT`, `SCHICKM.EXE`, `GAMES.NAM`. Die EXE wird per Prüfsumme kontrolliert, es geht nur die deutsche GOG-Fassung 3.02 (geprüft). Die Generierung braucht zusätzlich `DSAGEN.DAT`.

## 5. Was eine Erweiterung enthält

Vorschlag für den Aufbau, alles in lesbaren Textdateien:

```
abenteuer/sonnenkoenig/
  abenteuer.json     Name, Version, Autor, Startort, Startgruppe, benötigte Engine-Version
  dungeons/          Karten als Textraster, dazu Türen, Treppen, Truhen
  staedte/           Karten, Gebäude, Händler, Wirte
  reise/             Landkarte, Orte, Wege
  texte/             Texte und Gespräche
  kaempfe/           Aufstellungen, Beute
  skripte/           Ereignisse und Handlung
  grafik/            PNG oder Malprogramm
```

Ein Python-Werkzeug übersetzt das in die Spielformate und packt **eine Datei** (etwa `sonnenkoenig.dsax`), die mit der Webseite ausgeliefert wird. Vorlage: `probe/abenteuer.py` und `probe/grafik.py`. Die Gegenrichtung (Originalformate lesen) gibt es in `tools/`.

## 6. Skriptsprache

Die Handlung des Originals steckt in C: 15 Dungeonprogramme (`seg077`–`seg091`), 145 Reiseereignisse (`seg109`–`seg118`), Sondergebäude (`seg068`–`seg071`) und Informanten (`seg072`). Die Skriptsprache muss leisten, was diese Programme tun.

### So könnte es aussehen (Vorschlag)

```
dungeon grab
  bei betreten (0, 13, 2) wenn nicht raetsel_geloest
    frage "Wer bin ich?"
      "Der König", "Der Sand":
        text "Glühender Sand rieselt herab!"
        schaden gruppe 1W4
      "Der Schatten":
        setze raetsel_geloest
        feld (0, 3, 3) = gang
        text "Im Westen knirscht Stein auf Stein."
        ap gruppe 10
```

### Nötiger Umfang

| Gruppe | Befehle |
|---|---|
| Auslöser | Feld betreten, Truhe öffnen, Tür, Gespräch, Kampfbeginn, Sieg, Niederlage, Tageszeit, Reiseabschnitt |
| Ausgabe | Text, Auswahl, Gespräch mit Porträt, Geräusch, Bild |
| Bedingungen | Merker, Zahlen, Gegenstand vorhanden, Talentprobe, Eigenschaftsprobe, Zufall, Zeit |
| Wirkung auf Helden | Schaden, Heilung, Gegenstand geben oder nehmen, Geld, Abenteuerpunkte, Krankheit, Gift |
| Wirkung auf die Welt | Feld ändern, Kampf starten, versetzen, Zeit vergehen lassen, Ort wechseln, Abenteuer beenden |

### Technik (Vorschlag)

- **Eigene kleine Sprache**, vom Werkzeug in kompakten Bytecode übersetzt, Interpreter in C. Überschlagen einige hundert Zeilen, weil jeder Befehl nur eine vorhandene Funktion aufruft.
- Vorteile: Fehler fallen beim Übersetzen auf, kein fremder Code, klare Grenzen für fremde Abenteuer.
- **Alternative Lua:** fertig und mächtig, aber größer, muss abgeschottet werden und das Zusammenspiel mit Asyncify ist ungeprüft.
- Warten auf Eingaben ist kein Problem: `GUI_radio()` und Co. blockieren, Asyncify gibt die Kontrolle an den Browser ab (geprüft).

Fertige Funktionen, auf die die Befehle zeigen (alle in `probe.c` verwendet): `GUI_output`, `GUI_radio`, `GUI_dialogbox` mit `load_in_head`, `test_attrib`, `sub_hero_le`, `sub_group_le`, `add_hero_ap_all`, `give_new_item_to_group`, `loot_chest`, `timewarp`, `leave_dungeon`, `DNG_enter_dungeon`. Dazu `do_fight`, `test_talent`, `GUI_bool`.

## 7. Was am Code zu ändern ist

Pfade relativ zu `Nativ/src/`. „Prototyp“ heißt: Einhängepunkt steht schon in `probe/einhaengen.py`.

| Thema | Stelle | Änderung | Stand |
|---|---|---|---|
| Dateivorrang | `seg002.c`, `open_and_seek_dat()` | zuerst im Paket suchen, dann in `SCHICK.DAT` | Prototyp, nur 3 Dateien |
| Tabellen aus der EXE | `seg002.c`, `schick_load_tables_from_exe()` | danach Werte aus dem Paket darüberlegen | neu |
| Start | `seg002.c`, `main()`; `seg026.c`, `load_game_state()` | Abenteuer wählen, Startgruppe, Startort | Prototyp |
| Dungeon-Ereignisse | `seg076.c`, `g_dng_handlers[]` | Skript statt C-Funktion | Prototyp ruft C |
| Truhen | `seg092.c`, `g_dng_specialchest_index[]` | Tabelle aus dem Paket | Prototyp, in C |
| Kampfeinleitung | `seg097.c`, `GUI_print_fight_intro_msg()` | Auslöser im Skript | Prototyp, in C |
| Dungeon-Eingang | `seg075.c`, `DNG_enter_dungeon()` | Startfeld je Dungeon aus dem Paket | neu |
| Wandbilder, Palette | `seg028.c`, `seg075.c`, `seg003.c` | Bildersatz je Dungeon | Prototyp |
| Kämpfe | `seg027.c`, `read_fight_lst()` und Nachbarn | eigene Kampfliste | Prototyp, überschreibt 3 Einträge |
| Städte | `seg066.c`, `seg025.c`, `seg068`–`seg071` | Karte aus Daten, Sondergebäude per Skript | neu |
| Händler, Wirte | Tabellen in `datseg.c`, `seg055`, `seg059` | aus dem Paket | neu |
| Gespräche | `seg030`–`seg031`, `seg072`–`seg073` | Dialoge und Zustände aus dem Paket, Folgen per Skript | neu |
| Reise | `seg093`, `seg094`, `seg109`–`seg118`, See: `seg063` | eigene Karte, Wege, Ereignisse | neu, größter Brocken |
| Hauptgeschichte, Ende | `seg065.c`, Zeitablauf und Abspann in `seg002.c` (`GAME_STATE_TIMEUP`, `GAME_STATE_OUTRO`) | abschalten, Abenteuer bestimmt das Ende | neu |
| Spielstand | `seg026.c`, `datseg_status.h` | Kennung des Abenteuers und eigene Merker | neu |

`Nativ/src/` wird von einem Werkzeug erzeugt und soll nicht von Hand geändert werden. Für den Prototyp setzt `einhaengen.py` deshalb Änderungen in Kopien. Für den großen Umbau ist zu entscheiden, ob es dabei bleibt oder ob der Fork eigene Quellen pflegt.

## 8. Feste Grenzen und Stolperstellen

- **Plätze:** 52 Orte, 15 Dungeons, 258 Kämpfe, 286 Dateien im Archiv. Neu belegen ist einfach, Erweitern trifft Tabellen und Spielstand.
- **Karten:** Dungeon 16×16 Felder je Ebene, Stadt 16×16 oder 32×16.
- **Spielstand:** fester Block von 5952 Byte, dann Dateitabelle, dann Helden bis zum Dateiende. Einfach etwas anhängen geht nicht, weil der Rest als Held gelesen wird. Möglich: ungenutzte Merker der alten Handlung oder eine Begleitdatei.
- **Grafik:** 320×200, Wandbilder mit 64 eigenen Farben, Bilder in festen Größen. Der Platz im Speicher reicht für größere Bildersätze nicht, der Prototyp legt sie getrennt ab.
- **Türen** brauchen einen Eintrag in der Türliste, sonst gehen sie nicht auf.
- **Texte:** Zeichensatz CP437, Großbuchstaben, begrenzte Puffer (Prototyp: höchstens 420 Zeichen).
- **WebAssembly:** Aufrufe mit falschem Funktionstyp brechen ab. Das bleibt unter Windows unbemerkt, also immer im Browser testen.
- **Probe-Spielstände** getrennt halten. Der Prototyp nutzt einen eigenen Ordner.

## 9. Rechte und Regeln

- Keine Originaldaten ausliefern. Der Spieler wählt seinen Ordner, die Dateien bleiben in seinem Browser.
- Der Engine-Code steht unter der GPL, die eigene Fassung muss offen bleiben.
- Selbst erdachte Texte, Karten und Bilder dürfen ins Paket. Offizielle Abenteuer („Verschollen in Al'Anfa“) brauchen eine Erlaubnis von Ulisses.
- Auch der Name DSA und die Welt Aventurien sind geschützt. Für eine Veröffentlichung neutrale Namen wählen oder vorher fragen. Keine Rechtsberatung.
- Nichts pushen oder veröffentlichen ohne ausdrückliche Freigabe.

## 10. Vorgehen in Stufen

| Stufe | Ziel | Fertig, wenn |
|---|---|---|
| 1 Paket | Paketformat, Werkzeug, allgemeiner Dateivorrang | das Wüstengrab aus einem Paket lädt |
| 2 Skript | Interpreter mit den Befehlen, die das Wüstengrab braucht | `probe.c` keine Handlung mehr enthält und der Dungeon von Anfang bis Ende gespielt ist |
| 3 Spielstand | Abenteuerkennung, eigene Merker, eigene Startgruppe | Speichern und Laden mitten im Abenteuer geht |
| 4 Stadt | eigene Stadt mit Händler, Wirt, Gespräch | Dungeon und Stadt hängen zusammen |
| 5 Reise | eigene Landkarte mit Wegen und Ereignissen | zwei Orte lassen sich bereisen |
| 6 Ausbau | zweites Abenteuer, Auswahl auf der Startseite | es ohne C-Änderung entsteht |

Stufe 1 bis 3 grob ein paar Tage, 4 und 5 je mehrere Tage, 5 am unsichersten. Schätzungen, kein Messwert.

Gute Probe für die Sprache: einen Originaldungeon nachschreiben (die Wolfshöhle in `seg080.c` ist klein) und mit dem Original vergleichen.

## 11. Offene Entscheidungen

1. **Skriptsprache:** eigene kleine Sprache (Empfehlung) oder Lua?
2. **Schreibweise:** deutsche oder englische Befehle?
3. **Basis:** eigener Fork (Empfehlung, dort liegt der Prototyp) oder MobileEyes mit besserer Handybedienung? Ein lokaler Versuch mit Originalansicht am PC liegt uncommittet in `src/mobile-eyes`.
4. **Quellen:** weiter Einhängepunkte oder eigene gepflegte Quellen?
5. **Startgruppe:** feste Helden, Generator oder beides?
6. **Inhalt:** eigene Welt oder Anfrage bei Ulisses?

## 12. Einstieg für die neue Session

> Lies `docs/dsa-extensions.md` und `src/schicksalsklinge/probe/CLAUDE.md`. Wir bauen Stufe 1 und 2: Paketformat und Skriptsprache, mit dem Wüstengrab als erstem Abenteuer. Klär zuerst mit mir die offenen Entscheidungen aus Abschnitt 11.
