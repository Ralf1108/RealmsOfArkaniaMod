/*
 * welt.h - Orte, Kreuzungen und Wege, die ein Abenteuer selbst mitbringt
 *
 * Ohne eigene Orte im Skript tut hier nichts etwas, dann gelten die Tabellen der Spieldatei.
 */
#ifndef WELT_H
#define WELT_H

#include <stdint.h>

int welt_da(void);				/* 1 = das Abenteuer hat eigene Orte */
void welt_aufbauen(void);			/* nach dem Laden der Skripte: Tabellen der Reise fuellen */
int welt_kreuzung(int ort);			/* 1 = Kreuzung: kein Stadtplan, nach der Ankunft geht es auf der Karte weiter */
int welt_breit(int ort);			/* 1 = Stadtplan 32 Felder breit */
int welt_haustext(int ort, int sonst);		/* Text eines gewoehnlichen Hauses: Nummer in der Textdatei des Orts */
int welt_geruecht(void);			/* Nummer eines Geruechts im Ort */
int welt_stadtbild(int index);			/* 1 = gehoert zu den Bildern einer Stadt */
const char *welt_stadtbilder(void);		/* Unterordner mit den Bildern der aktuellen Stadt, NULL = die des Spiels */
const char *welt_dateiname(int index);		/* Datei im Ordner des Abenteuers statt der mit dieser Nummer in SCHICK.DAT */
int welt_dateinummer(int index);		/* Nummer in SCHICK.DAT, falls der Ordner sie nicht hat */
int16_t *welt_verlauf(int weg);			/* Punkte eines Wegs, beginnt und endet mit -1, -1; NULL = aus der Spieldatei */
void welt_texte(int datei);			/* nach load_tx(): Ortsnamen einsetzen */
void welt_karte(uint8_t *karte);		/* nach dem Laden der Landkarte: Orte einzeichnen */

#endif
