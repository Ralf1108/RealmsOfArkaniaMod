/*
 * pruefung.h - prueft ein Abenteuer als Ganzes. Beschreibung fuer Autoren: dsa-script.md
 */
#ifndef PRUEFUNG_H
#define PRUEFUNG_H

#include "skript.h"

void pruefung(const char *ordner);						/* nach dem Laden. Fehler: Meldungen und Ende. Umgebungsvariable DSA_PRUEFEN: danach immer Ende */
void pruefung_hinweis(struct skript_quelle q, const char *muster, ...);	/* verdaechtig, aber kein Fehler. Sichtbar nur mit DSA_PRUEFEN */

#endif
