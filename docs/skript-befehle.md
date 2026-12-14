# Befehle und Merker der Skriptsprache

Erzeugt von `Nativ/tools/skript_tabellen.py` aus `Nativ/abenteuer/befehle.txt`, nicht von Hand ändern. Einführung: [skriptsprache.md](skriptsprache.md).


## Text und Fragen

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `text(nummer)` | Text | Text aus der geladenen Ortsdatei |
| `text2(nummer)` | Text | Text aus der zweiten geladenen Datei |
| `spieltext(nummer)` | Text | Text aus TEXT.LTX |
| `format(vorlage, werte ...)` | Text | setzt Werte der Reihe nach in %s und %d ein |
| `verbinde(texte ...)` | Text | hängt Texte aneinander |
| `gleich(a, b)` | Zahl | 1 = beide Texte sind gleich |
| `eingabe_text()` | Text | der zuletzt eingetippte Text |
| `ausgabe(text)` |  | Textfenster, wartet auf eine Taste |
| `meldung_held(vorlage)` |  | Textfenster, setzt den ersten handlungsfähigen Helden für %s ein |
| `ortszeile(text)` |  | Text in die Zeile unter dem Bild |
| `janein(frage)` | Zahl | Frage mit Ja und Nein, 1 = ja |
| `eingabe(frage, stellen)` | Zahl | fragt nach einer Zahl oder einem Text, Ergebnis -1 = abgebrochen |
| `frage(frage, antworten ...)` | Zahl | Auswahl, Ergebnis ab 1, -1 = abgebrochen |
| `frage_n(frage, anzahl, antworten ...)` | Zahl | wie frage, zeigt nur die ersten antworten |
| `gesicht(nummer)` |  | lädt ein Porträt für den nächsten Dialog |
| `dialog(bild, name, text, antworten ...)` | Zahl | Gespräch mit Porträt und Antworten, ohne Antworten nur Text. bild 1 = geladenes Gesicht, 0 = ohne |
| `dialog_n(bild, name, text, anzahl, antworten ...)` | Zahl | wie dialog, zeigt nur die ersten antworten |
| `dialog_kurz(gesicht, text)` |  | ein Satz mit Porträt ohne Antworten |
| `gespräch(datei, person)` |  | startet ein Gespräch |
| `fürwort(geschlecht, fall)` | Text | ER, SIE, IHN ... |
| `artikel(geschlecht, fall)` | Text | DER, DIE, DAS ... |
| `beugung(form, nummer, art)` | Text | Name eines Gegenstands mit Artikel |
| `beugung_fürwort(form, nummer, art)` | Text | passendes Fürwort zu einem Gegenstand |
| `lade_text(datei)` |  | lädt eine Textdatei für text() |
| `lade_text2(datei)` |  | lädt eine Textdatei für text2() |
| `lade_gespräch(datei)` |  | lädt eine Gesprächsdatei |
| `lade_auskunft(datei)` |  | lädt eine Auskunftsdatei |
| `gesprächstitel()` | Text | Titel des laufenden Gesprächs |
| `gesprächstitel_setze(titel)` |  | Titel des laufenden Gesprächs ändern |
| `gesicht_von(held)` |  | nimmt das Porträt eines Helden für den nächsten Dialog |
| `ohne_anfang(text, anfang)` | Text | schneidet den Anfang ab, wenn der Text so beginnt |
| `gesprächspartner_gesicht(person, gesicht)` |  | ändert das Porträt eines Gesprächspartners |

## Bild und Ton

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
| `klang(datei)` |  | spielt ein Geräusch |
| `warte(bilder)` |  | wartet oder bis eine Taste kommt |
| `warte_bild()` |  | wartet ein Bild |
| `maus_aus()` |  | Mauszeiger verstecken |
| `maus_an()` |  | Mauszeiger zeigen |
| `bedienung()` |  | wartet auf eine Bedienung, Ergebnis in aktion |
| `statusfenster(held)` |  | öffnet das Heldenfenster |
| `abspann_einleitung()` |  | Bildfolge vor dem Endkampf |
| `hyggelik()` |  | Bildfolge am Ende |

## Zufall und Proben

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `zufall(hoch)` | Zahl | 1 bis hoch |
| `zufall_von(niedrig, hoch)` | Zahl | niedrig bis hoch |
| `würfle(anzahl, seiten)` | Zahl | Summe mehrerer Würfel, kurz 2W6 |
| `würfle_plus(anzahl, seiten, zuschlag)` | Zahl | Summe mehrerer Würfel plus Zuschlag |
| `talentprobe(held, talent, erschwernis)` | Zahl | über 0 = gelungen, -99 = Patzer |
| `eigenschaftsprobe(held, eigenschaft, erschwernis)` | Zahl | über 0 = gelungen, -99 = Patzer |
| `zauberprobe(held, zauber, erschwernis)` | Zahl | über 0 = gelungen, -99 = Patzer |
| `zauberprobe_gruppe(zauber, erschwernis)` | Zahl | wie zauberprobe, aber irgendein Held |
| `zauberkosten(zauber, halb)` | Zahl | Astralpunkte |
| `probenlog(art, held, werte ...)` |  | schreibt eine Zeile in das Probenlog |
| `gunstlog(gott, vorher, grund)` |  | schreibt eine geänderte Göttergunst in das Probenlog |

## Helden

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `erster_held()` | Held | erster handlungsfähiger Held |
| `zweiter_held()` | Held | zweiter handlungsfähiger Held |
| `zufallsheld()` | Zahl | irgendein lebender Held der Gruppe |
| `schwerster_held()` | Held | Held mit dem größten Gewicht samt Gepäck |
| `gewicht(held)` | Zahl | Gewicht samt Gepäck |
| `wähle_held(frage)` | Zahl | der Spieler wählt, -1 = abgebrochen |
| `wähle_held_fest(frage)` | Zahl | der Spieler muss wählen |
| `name(held)` | Text | Name des Helden |
| `handlungsfähig(held)` | Zahl | 1 = lebt, schläft nicht, nicht versteinert ... |
| `in_gruppe(held)` | Zahl | 1 = handlungsfähig und in der aktiven Gruppe |
| `helden_zahl()` | Zahl | lebende Helden der Gruppe |
| `helden_handlungsfähig()` | Zahl | handlungsfähige Helden der Gruppe |
| `beste_charisma()` | Zahl | Held mit der höchsten CH |
| `beste_körperkraft()` | Zahl | Held mit der höchsten KK |
| `schaden(held, punkte)` |  | Held verliert Lebenspunkte |
| `schaden_gruppe(punkte)` |  | jeder Held der Gruppe verliert Lebenspunkte |
| `heilung(held, punkte)` |  | Held erhält Lebenspunkte |
| `heilung_gruppe(punkte)` |  | jeder Held der Gruppe erhält Lebenspunkte |
| `astral_verlust(held, punkte)` |  | Held verliert Astralpunkte |
| `ap(held, punkte)` |  | Abenteuerpunkte für einen Helden |
| `ap_jeder(punkte)` |  | jeder Held erhält so viele Abenteuerpunkte |
| `ap_verteilt(punkte)` |  | Abenteuerpunkte werden auf die Gruppe verteilt |
| `ap_verlust(punkte)` |  | jeder Held verliert Abenteuerpunkte |
| `krankheit(held, krankheit, prozent)` |  | Held wird vielleicht krank |
| `betrinken(held)` |  | Held ist betrunken |
| `trinken(menge)` |  | Gruppe stillt Durst |
| `verschwinden(held, platz, rückkehr)` |  | Held verschwindet |
| `eigenschaft_ändern(held, eigenschaft, änderung, dauer)` |  | verändert eine Eigenschaft auf Zeit |
| `hat_dietrich(held)` | Zahl | Platz der Dietriche, -1 = keine, -2 = zerbrochen |
| `kletterzeug()` | Zahl | 1 = Gruppe hat Seil und Haken |
| `begleiter_dazu(nummer)` |  | ein Begleiter schließt sich an |
| `begleiter_weg(gesicht, tage, nummer, name, text)` |  | ein Begleiter geht |
| `gruppe_prüfen()` |  | prüft, ob noch jemand lebt |

## Gegenstände, Geld, Truhen

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `gib(gegenstand, anzahl)` | Zahl | Gruppe erhält einen Gegenstand, 1 = angenommen |
| `gib_held(held, gegenstand, anzahl)` | Zahl | Held erhält einen Gegenstand |
| `nimm(held, platz, anzahl)` | Zahl | entfernt einen Gegenstand aus dem Gepäck |
| `platz_von(held, gegenstand)` | Zahl | Platz im Gepäck, -1 = nicht dabei, auch wenn der Held -1 ist |
| `besitzer(gegenstand)` | Zahl | erster Held mit dem Gegenstand, -1 = keiner |
| `anzahl_held(held, gegenstand)` | Zahl | wie viele der Held hat |
| `anzahl_gruppe(gegenstand)` | Zahl | wie viele die Gruppe hat |
| `verlieren(held, prozent, meldung)` |  | Held verliert vielleicht etwas |
| `tauschen(von, nach, held)` |  | verschiebt Gepäck |
| `gegenstandsname(gegenstand)` | Text |  |
| `gefällt_ingerimm(gegenstand)` | Zahl | 1 = Waffe, die Ingerimm gefällt |
| `geld()` | Zahl | Geld der Gruppe in Hellern |
| `setze_geld(heller)` |  |  |
| `gib_geld(heller)` |  | Geld der Gruppe erhöhen oder senken |
| `vorräte(erschwernis, versuche)` | Zahl | Jagd und Wasser |
| `kräuter(held, stunden, erschwernis)` | Zahl | Kräutersuche |
| `beute(inhalt)` |  | Truhe mit diesem Inhalt zeigen |
| `beute_text(inhalt, text, text_leer)` |  | wie beute mit eigenem Text |
| `at_waffe(held)` | Zahl | Attacke mit der Waffe in der Hand |
| `pa_waffe(held)` | Zahl | Parade mit der Waffe in der Hand |
| `beute_menge(inhalt, text)` |  | Inhalt mit Stückzahlen |
| `leiche(text, merker)` |  | Leiche durchsuchen: Frage, Boron zürnt vielleicht, danach truhe_beute |
| `truhe_wähle(dungeon, feld)` |  | macht eine Truhe zur laufenden, auch außerhalb von Dungeons |
| `truhe_hat_falle()` | Zahl | 1 = die laufende Truhe hat eine Falle |
| `truhe_hier(davor)` |  | öffnet die Truhe auf dem eigenen Feld oder davor |
| `truhe_beute()` |  | Beute der laufenden Truhe zeigen |
| `truhe_falle()` |  | Falle der laufenden Truhe auslösen |
| `truhe_schloss()` |  | Dietriche an der laufenden Truhe versuchen |
| `truhe_schlüssel()` |  | Schlüssel an der laufenden Truhe versuchen |
| `falle_verschlossen()` |  | Meldung: verschlossen |
| `falle_gift()` |  | Giftfalle |
| `falle_stein()` |  | Versteinerung |

## Kampf

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `kampf(nummer)` | Zahl | 0 = gewonnen, 1 = verloren, 2 = geflohen |
| `gegner_zahl()` | Zahl | kämpfende Gegner |
| `helden_im_kampf(art)` | Zahl |  |
| `waffe_fernkampf(held)` | Zahl | Bildnummer der Fernwaffe, -1 = keine |

## Dungeon

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `position_neu()` |  | nach eigener Änderung von x, y, blick |
| `ebene_tiefer()` |  | eine Ebene hinab |
| `ebene_höher()` |  | eine Ebene hinauf |
| `dungeon_verlassen()` |  | die Gruppe verlässt den Dungeon |
| `dungeon_betreten(dungeon)` |  |  |
| `grube(schaden)` |  | Fallgrube, bleibt auf der Karte |
| `grubensturz(schaden)` | Zahl | Fallgrube |
| `weg_zeichnen(weg, punkte, rückwärts, löschen)` |  | zeichnet die ersten Punkte eines Landwegs auf die Reisekarte |
| `grubensturz_seil()` |  | Fallgrube, in die die Gruppe bei Dunkelheit mit dem Seil hinabsteigt |
| `wasserfass(merker)` |  | Wasserfass |
| `nahfelder()` |  | berechnet die sichtbaren Felder neu |
| `kartenart(wert aus karte[])` | Zahl | Art eines Kartenfelds, karte.* |
| `karte_merken(x, y)` |  | trägt ein Feld in die Karte ein |
| `gruppe_ort_merken(gruppe)` |  |  |
| `gruppe_wechseln(art)` |  |  |
| `gruppen_vereinen()` |  |  |

## Orte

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
| `reiseereignis(nummer)` | Zahl | startet den Block bei reiseereignis mit dieser Nummer, 0 = gibt es nicht |
| `stadtfeld(wert)` | Zahl | Art eines Stadtfelds |

## Zeit und Reise

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `zeit(dauer)` |  | lässt Zeit vergehen, siehe stunden() |
| `zeit_bis(uhrzeit)` |  | bis zu dieser Tageszeit |
| `zeit_bis_mitternacht()` |  |  |
| `tagesuhr(dauer)` | Zahl | 1 = Tageszeit ist durch die Dauer teilbar |
| `jahreszeit()` | Zahl | jahreszeit.* |
| `reise(weg, rückwärts)` |  | reist auf einem Landweg |
| `zähler_spiel(schritte)` |  | Spielzähler weiterstellen |
| `zähler_wirkung(schritte)` |  | Wirkungen weiterstellen |
| `zähler_stab(minuten)` |  |  |
| `zähler_licht(viertelstunden)` |  | Lichtquellen weiterstellen |
| `auskunft_bekannt(person)` |  | eine Auskunftsperson ist ab jetzt bekannt |
| `auskunft_hier()` | Zahl | Auskunftsperson dieses Orts, -1 = keine |

## Rechnen

| Befehl | Ergebnis | Wirkung |
|---|---|---|
| `betrag(zahl)` | Zahl | ohne Vorzeichen |
| `stunden(zahl)` | Zahl | Dauer in Zeitschritten |
| `minuten(zahl)` | Zahl |  |
| `tage(zahl)` | Zahl |  |
| `feld(ebene, x, y, blick)` | Zahl | Feldnummer im Dungeon |
| `stadtort(x, y)` | Zahl | Feldnummer in der Stadt |
| `und_bits(a, b)` | Zahl |  |
| `oder_bits(a, b)` | Zahl |  |
| `xor_bits(a, b)` | Zahl |  |

## Merker

Lesen und setzen wie eine Variable. Dazu kommen alle gespeicherten Merker des Spiels unter ihrem Namen `gs_...` (`Nativ/src/datseg_status.h`).

| Merker | Bedeutung |
|---|---|
| `x` | Feld der Gruppe |
| `y` | (gs_y) |
| `ebene` | Dungeonebene ab 0 |
| `blick` | 0 Nord, 1 Ost, 2 Süd, 3 West |
| `dungeon_nr` | 0 = in keinem Dungeon |
| `ort` | 0 = in keinem Ort |
| `ortsart` | ortsart.* |
| `ortsnummer` | Nummer des Gebäudes |
| `ortstext` | Textnummer des Gebäudes |
| `gruppe` | aktive Gruppe |
| `uhr` | Tageszeit in Zeitschritten |
| `feld_davor` | Feld des letzten Schritts |
| `karte[i]` | Dungeonkarte der Ebene, Platz y * 16 + x |
| `karte_gruppe[i]` | (g_dng_map_ptr[i]) |
| `sicht[i]` | sichtbare Felder, 1 = direkt davor |
| `textbreite` | Breite der Textfenster |
| `bild_x` | (g_basepos_x) |
| `bild_y` | (g_basepos_y) |
| `neu_zeichnen` | (g_request_refresh) |
| `überblenden` | (g_fading_state) |
| `ereignisbild` | (g_event_ani_busy) |
| `sonderbild` | (g_special_screen) |
| `bild_nummer` | (g_current_ani) |
| `combo` | (g_combo_mode) |
| `gebiet_bereit` | (g_area_prepared) |
| `fluchtfeld[i]` | wohin die Gruppe nach einer Flucht kommt, je Himmelsrichtung |
| `kampf_ohne_beute` | (g_fig_discard) |
| `kampf_vorrang` | wer beginnt |
| `kampf_höchstens` | Zahl der Gegner, 0 = alle |
| `kampf_nummer` | (g_current_fight_id) |
| `kampf_läuft` | (g_in_fight) |
| `kampfrunde` | (g_fight_round) |
| `kampf_tumult` | (g_finalfight_tumult) |
| `gesprächspartner.gesicht[i]` | Porträt der Personen im laufenden Gespräch |
| `gesprächsschritt` | nächster Schritt des Gesprächs |
| `gesprächsdatei` | (g_tlk_id) |
| `gesprächsperson` | (g_dialog_informer) |
| `gespräch_fertig` | (g_dialog_done) |
| `dialog_sperre` | (g_dialogbox_lock) |
| `textdatei` | (g_tx_file_index) |
| `reise_ereignis` | (g_travel_event_active) |
| `reise_abzweig` | (g_journey_crosslink_status) |
| `reise_x` | (g_pp20_index) |
| `uhr_läuft` | (g_wallclock_update) |
| `spielzustand` | (g_game_state) |
| `schlafgüte` | (g_wildcamp_sleep_quality) |
| `guter_lagerplatz` | (g_good_camp_place) |
| `vorräte_zuschlag` | (g_replenish_stocks_mod) |
| `kräuter_zuschlag` | (g_gather_herbs_mod) |
| `kräuter_besonders` | (g_gather_herbs_special) |
| `lager_vorräte[i]` | (g_wildcamp_replstatus[i]) |
| `lager_kräuter[i]` | (g_wildcamp_herbstatus[i]) |
| `lager_magie[i]` | (g_wildcamp_magicstatus[i]) |
| `lager_wache[i]` | (g_wildcamp_guardstatus[i]) |
| `extra_beute` | 1 = Geld und Punkte der Truhe gibt es auch |
| `markt` | (g_location_market_flag) |
| `dungeon_geladen` | (g_dng_loaded_dungeon_id) |
| `dungeon_drehen` | (g_dng_refresh_direction) |
| `gruppe_umsehen` | (g_check_party) |
| `aktion` | letzte Bedienung |
| `mausklick` | (g_mouse1_event2) |
| `nutzer` | Held, der den Gegenstand benutzt |
| `zauberer` | Held, der zaubert |
| `zauberziel` | (g_spelltarget) |
| `haupt_held` | Held, um den es gerade geht |
| `ruinen_held` | (gs_ruin_hero) |
| `einhorn_held` | (gs_unicorn_hero_ptr) |
| `gesprächs_held` | (gs_random_tlk_hero) |
| `begegnungen[i, j]` | (g_trv_journey_random_encounter_stats[i][j]) |
| `ortsliste.feld[i]` | Gebäude des Orts, Ende -1 |
| `ortsliste.art[i]` | (g_locations_tab[i].loctype) |
| `ortsliste.nummer[i]` | (g_locations_tab[i].typeindex) |
| `ortsliste.text[i]` | (g_locations_tab[i].locdata) |
| `held.typ[i]` | 0 = Platz ist leer |
| `held.gruppe[i]` | (get_hero(i)->group_id) |
| `held.geschlecht[i]` | (get_hero(i)->sex) |
| `held.le[i]` | Lebenspunkte |
| `held.le_max[i]` | (get_hero(i)->le_max) |
| `held.ae[i]` | Astralpunkte |
| `held.ae_max[i]` | (get_hero(i)->ae_max) |
| `held.mr[i]` | Magieresistenz |
| `held.hunger[i]` | (get_hero(i)->hunger) |
| `held.durst[i]` | (get_hero(i)->thirst) |
| `held.nsc[i]` | Nummer des Begleiters |
| `held.eigenschaft[i, j]` | [held, eigenschaft.*] |
| `held.eigenschaft_zuschlag[i, j]` | (get_hero(i)->attrib[j].mod) |
| `held.eigenschaft_grund[i, j]` | (get_hero(i)->attrib[j].normal) |
| `held.talent[i, j]` | [held, talent.*] |
| `held.tot[i]` | (get_hero(i)->flags.dead) |
| `held.versteinert[i]` | (get_hero(i)->flags.petrified) |
| `held.verwandelt[i]` | (get_hero(i)->flags.transformed) |
| `held.abtrünnig[i]` | (get_hero(i)->flags.renegade) |
| `held.ermutigt[i]` | (get_hero(i)->flags.encouraged) |
| `held.götter_zürnen[i]` | (get_hero(i)->flags.gods_pissed) |
| `held.sah_phantom[i]` | (get_hero(i)->flags.seen_phantom) |
| `held.rs[i]` | Rüstungsschutz |
| `held.be[i]` | Behinderung |
| `held.waffenart[i]` | (get_hero(i)->weapon_type) |
| `held.at_bonus[i, j]` | (get_hero(i)->at_talent_bonus[j]) |
| `held.pa_bonus[i, j]` | (get_hero(i)->pa_talent_bonus[j]) |
| `held.steigerungen[i]` | (get_hero(i)->saved_talent_increases) |
| `held.stab[i]` | (get_hero(i)->staff_level) |
| `held.belohnung[i]` | (get_hero(i)->start_gear__monolith_reward) |
| `held.aktion[i]` | (get_hero(i)->action_id) |
| `held.gepäck[i, j]` | [held, platz], 0 = leer |
| `held.gepäck_anzahl[i, j]` | (get_hero(i)->inventory[j].quantity) |
| `held.gepäck_zerbrochen[i, j]` | (get_hero(i)->inventory[j].flags.broken) |
| `held.gepäck_leer[i, j]` | (get_hero(i)->inventory[j].flags.empty) |
| `held.gepäck_halbleer[i, j]` | (get_hero(i)->inventory[j].flags.half_empty) |
| `held.gepäck_rs_verlust[i, j]` | (get_hero(i)->inventory[j].rs_lost) |
| `gegner.art[i]` | (g_enemy_sheets[i].monster_id) |
| `gegner.bild[i]` | (g_enemy_sheets[i].actor_sprite_id) |
| `gegner.mr[i]` | (g_enemy_sheets[i].mr) |
| `gegner.bp[i]` | Bewegungspunkte |
| `gegner.furcht[i]` | (g_enemy_sheets[i].flags.scared) |
| `gegner.gefesselt[i]` | (g_enemy_sheets[i].flags.tied) |
| `gegner.tot[i]` | (g_enemy_sheets[i].flags.dead) |
| `ware.preis[i]` | (g_itemsdat[i].price) |
| `ware.einheit[i]` | (g_itemsdat[i].price_unit) |
| `ware.werte[i]` | (g_itemsdat[i].item_type_stats_id) |
| `rüstung.rs[i]` | (g_armor_stats_table[i].rs) |

## Feste Namen

| Vorsatz | Herkunft in `common.h` |
|---|---|
| `gegenstand.` | `ITEM_ID_...` |
| `talent.` | `TA_...` |
| `zauber.` | `SP_...` |
| `eigenschaft.` | `ATTRIB_...` |
| `kampf.` | `FIGHT_ID_...` |
| `ort.` | `TOWN_ID_...` |
| `dungeon.` | `DUNGEON_ID_...` |
| `krankheit.` | `DISEASE_ID_...` |
| `gott.` | `GOD_ID_...` |
| `person.` | `INFORMER_ID_...` |
| `typ.` | `HERO_TYPE_...` |
| `platz.` | `HERO_INVENTORY_SLOT_...` |
| `datei.` | `ARCHIVE_FILE_...` |
| `ortsart.` | `LOCTYPE_...` |
| `monster.` | `MONSTER_ID_...` |
| `figur.` | `ACTOR_SPRITE_ID_...` |
| `begleiter.` | `NPC_...` |
| `fall.` | `GRAMMAR_CASE_...` |
| `beugung.` | `INFLECT_...` |
| `karte.` | `DNG_TILE_...` |
| `geheimtür.` | `DNG_SECRET_DOOR_STATUS_...` |
| `stadtfeld.` | `TOWN_TILE_...` |
| `landweg.` | `LROUTE_ID_...` |
| `abzweig.` | `CROSSLINK_STATUS_...` |
| `richtung.` | `JOURNEY_DIRECTION_...` |
| `zustand.` | `GAME_STATE_...` |
| `jahreszeit.` | `SEASON_...` |
| `gebiet.` | `AREA_TYPE_...` |
| `händler.` | `MERCHANT_TYPEINDEX_...` |
| `waffenbild.` | `WEAPON_GFX_ID_...` |
| `kampfaktion.` | `FIG_ACTION_...` |
| `see.` | `SEE_...` |
| `tür.` | `TUER_...` |

Dazu `nord`, `ost`, `süd`, `west`.

## Fertige Truhenteile

`dietrich`, `schlüssel`, `gesichert`, `schwer_gesichert`, `sehr_schwer_gesichert`, `verschlossen`, `verflucht`, `fulminictus`, `gift_leicht`, `gift`, `gift_stark`, `versteinert`, `ignifax`, `ignifax_stark`, `ignifax_sehr_stark`, `bolzen`
