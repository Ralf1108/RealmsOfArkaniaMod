/*
 * abenteuer.h - Schnittstelle zwischen Basissystem und Abenteuer
 *
 * Das Basissystem (Regeln, Kampf, Magie, Helden, Oberflaeche) kennt keine Orte, Personen und Ereignisse.
 * Es fragt an festen Stellen das geladene Abenteuer: g_abenteuer.<punkt>(...). Das erste Abenteuer ist die
 * Schicksalsklinge (schicksalsklinge.c, benutzt die Module 068-073, 077-091, 109-118).
 *
 * Neuer Punkt: hier eintragen, Grundverhalten in abenteuer.c (abenteuer_leer) angeben, im Abenteuer umsetzen.
 * Nicht belegte Punkte bekommen beim Setzen das Grundverhalten; das Basissystem ruft ohne Pruefung auf.
 */
#ifndef ABENTEUER_H
#define ABENTEUER_H

#include "common.h"
#include "datseg.h"

enum { SEE_KRAKE, SEE_PIRATEN };

struct abenteuer {
	const char *name;

	/* --- Dungeon --- */
	void (*dungeon_schritt)(void);				/* nach jedem Schritt: gs_dungeon_id, gs_dungeon_level, gs_x, gs_y */
	struct struct_chest *(*truhen)(int dungeon);		/* Truhentabelle, Ende pos == -1; NULL = keine */
	void (*hebel)(void);					/* Hebelsymbol angeklickt */
	void (*kampf_einleitung)(int kampf);			/* Text vor einem Kampf im Dungeon */

	/* --- Orte --- */
	int (*ort_betreten)(int stadt);				/* eigene Behandlung des Ortsfelds: 0/1 = Ergebnis von enter_location(), -1 = wie ueblich */
	void (*sondergebaeude)(void);				/* LOCTYPE_SPECIAL: gs_town_id, gs_town_typeindex */
	void (*auskunft)(int person);				/* LOCTYPE_INFORMER, person ab 0 */

	/* --- Gespraeche --- */
	void (*gespraech_schritt)(int gespraech, int person, int zustand);
	int (*gespraech_text)(char *ziel, char *vorlage, int gespraech, int person, int text);	/* 1 = ziel gefuellt, 0 = Vorlage unveraendert nehmen */

	/* --- Kneipe --- */
	int (*kneipe_geruecht)(void);				/* Nummer des Geruechts */
	char *(*kneipe_zechkumpan)(void);			/* Name eines Zechkumpans */
	int (*kneipe_auftrag)(void);				/* 1 = der Wirt hat etwas zur Handlung erzaehlt */
	void (*kneipe_folgen)(void);				/* die Gruppe folgt einem Informanten */

	/* --- Reise --- */
	void (*reiseereignis)(int nummer);
	void (*reise_begegnung)(int landweg);			/* zufaellige Begegnung */
	void (*reise_kampf)(void);				/* zufaelliger Kampf mit Wild */
	void (*seeereignis)(int art);				/* SEE_* */
};

extern struct abenteuer g_abenteuer;
void abenteuer_start(void);			/* beim Programmstart: das eingebaute Abenteuer */
void abenteuer_setzen(const struct abenteuer *a);

extern const struct abenteuer abenteuer_leer;
extern const struct abenteuer abenteuer_schicksalsklinge;

#endif
