/*
 * daten.h - Staedte, Dungeons und Kaempfe eines Abenteuers aus JSON-Dateien. Beschreibung fuer Autoren: docs/dsa-script/daten.md
 */
#ifndef DATEN_H
#define DATEN_H

#include <stdint.h>

void daten_laden(const char *ordner);			/* alle Dateien, die das Skript nennt, dazu kaempfe.json. Fehler: Meldung und Ende */
int daten_datei(const char *name, uint32_t *laenge);	/* lesbar geoeffnet im Format des Spiels, zum Beispiel "grab.DNG", oder -1 */
const uint8_t *daten_kampf(int i, int *nummer);		/* i ab 0: struct fight, NULL = Ende */
void daten_kampf_pruefen(int i, const int8_t *brett);	/* steht jemand auf einem Hindernis? Fehler: Meldung und Ende */

#ifdef SKRIPT_PRUEFUNG
const char *daten_probe(const char *art, const char *json);	/* Tests: "stadt", "dungeon" oder "kaempfe" uebersetzen, "" = in Ordnung */
#endif
#endif
