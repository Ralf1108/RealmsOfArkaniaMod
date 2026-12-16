/*
 * pruefung.h - prueft ein Abenteuer als Ganzes. Beschreibung fuer Autoren: docs/dsa-script/testen.md
 */
#ifndef PRUEFUNG_H
#define PRUEFUNG_H

#include <stddef.h>
#include "skript.h"

void pruefung(const char *ordner);						/* nach dem Laden. Fehler: Meldungen und Ende. Umgebungsvariable DSA_PRUEFEN: danach immer Ende */
int pruefung_versuch(const char *ordner, char *fehler, size_t platz);	/* ebenso, aber ohne Ende: Zahl der Fehler, der erste in fehler. Zum Neuladen im laufenden Spiel */
void pruefung_hinweis(struct skript_quelle q, const char *muster, ...);	/* verdaechtig, aber kein Fehler. Sichtbar nur mit DSA_PRUEFEN */

#endif
