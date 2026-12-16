/* skript_abenteuer.h - ein Abenteuer aus Skriptdateien, siehe skript_abenteuer.c */
#ifndef SKRIPT_ABENTEUER_H
#define SKRIPT_ABENTEUER_H

#include "abenteuer.h"

/* Liest alle *.ABT aus dem Ordner. Was darin steht, hat Vorrang; alles andere beantwortet weiter das Abenteuer basis.
 * Ergebnis: geladene Dateien, 0 = keine (nichts geaendert), -1 = Fehler im Skript (nichts geaendert). */
int abenteuer_skript_laden(const char *ordner, const struct abenteuer *basis);

uint8_t *wege_original(int hafen, int nr);			/* wege_original.c: Liste der Spieldatei, NULL = gibt es nicht */
extern struct struct_chest *skript_truhe_jetzt;				/* die Truhe, die gerade offen ist */
struct struct_chest *skript_truhe_suchen(int dungeon, int feld);	/* NULL = gibt es nicht */
void skript_truhe_leeren(uint16_t *liste, char *voll, char *leer);	/* inhalt eines eigenen Abenteuers zum Nehmen anbieten */

#endif
