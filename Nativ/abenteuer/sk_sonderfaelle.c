/*
 * sk_sonderfaelle.c - Sonderfaelle der Schicksalsklinge in Zeit, Kampf, Stadt, Dungeon und Reise
 *
 * Im Original standen sie als Abfragen auf feste Orts-, Kampf- und Personennummern mitten in den Regeln
 * (seg002, 025, 028, 032-043, 058-063, 074-076, 093-095, 103-107). Hier antworten sie auf die Fragen aus abenteuer.h.
 */
#include <stdio.h>
#include <string.h>

#include "v302de.h"
#include "sk.h"
#include "seg002.h"
#include "seg106.h"
#include "seg030.h"
#include "seg004.h"
#include "seg007.h"
#include "seg008.h"
#include "seg024.h"
#include "seg025.h"
#include "seg026.h"
#include "seg027.h"
#include "seg028.h"
#include "seg029.h"
#include "seg032.h"
#include "seg033.h"
#include "seg036.h"
#include "seg037.h"
#include "seg038.h"
#include "seg039.h"
#include "seg041.h"
#include "seg047.h"
#include "seg050.h"
#include "seg059.h"
#include "seg061.h"
#include "seg066.h"
#include "seg075.h"
#include "seg076.h"
#include "seg088.h"
#include "seg092.h"
#include "seg093.h"
#include "seg094.h"
#include "seg095.h"
#include "seg096.h"
#include "seg097.h"
#include "seg103.h"
#include "seg105.h"
#include "seg107.h"
#include "seg120.h"

/* ---------- Zeit ---------- */
void sk_zeit_tick(void)
{
	struct struct_hero *held;
	signed int i;

	/* Giftgas in der Ruine des Schwarzmagiers: alle 15 Minuten Schaden, in Ebene 1 W6-1, in Ebene 2 W6+1 */
	if (gs_dng07_poison_timer) {
		gs_dng07_poison_timer -= 1L;
		if (gs_dng07_poison_timer % MINUTES(15) == 0) {
			held = get_hero(0);
			for (i = 0; i <= 6; i++, held++) {
				const int hier = held->group_id == gs_active_group_id && gs_dungeon_id == DUNGEON_ID_RUINE_DES_SCHWARZMAGIERS;
				int ebene;

				if (held->typus == HERO_TYPE_NONE) continue;
				if (!hier && gs_groups_dungeon_id[held->group_id] != DUNGEON_ID_RUINE_DES_SCHWARZMAGIERS) continue;
				ebene = hier ? gs_dungeon_level : gs_groups_dng_level[held->group_id];
				if (ebene == 1 || ebene == 2) {
					sub_hero_le(held, dice_roll(1, 6, ebene == 1 ? -1 : 1));
				}
			}
		}
	}
	if (gs_dng12_watertrap_timer) {
		gs_dng12_watertrap_timer -= 1L;
	}
}

/* Fix 120: die Stollen der Zwergenfeste stuerzen genau einmal je 5 Spielminuten weiter ein */
void sk_zeit_5min(int32_t n)
{
#if FIX_0120
	if (gs_dungeon_id != DUNGEON_ID_ZWERGENFESTE) return;
	if (n > 45) n = 45;
	while (n-- > 0) {
		if (gs_dng12_tunnel1 > 0) --gs_dng12_tunnel1;
		if (gs_dng12_tunnel2 > 0) --gs_dng12_tunnel2;
		if (gs_dng12_tunnel3 > 0) --gs_dng12_tunnel3;
		if (gs_dng12_tunnel4 > 0) --gs_dng12_tunnel4;
	}
#endif
}

void sk_zeit_stunde(void)
{
	/* das Einhorn sucht ein Kartenteil */
	if (gs_unicorn_get_map && gs_unicorn_timer_hours) {
		gs_unicorn_timer_hours--;
	}
	/* Sphaerenriss in der verfallenen Herberge */
	if (gs_dng02_sphaerenriss_timer_hours && !(--gs_dng02_sphaerenriss_timer_hours)) {
		gs_dng02_sphaerenriss_activated = 1;
	}
	/* Faesser mit Orkmist in der Orkbehausung */
	if (gs_dng08_timer1) gs_dng08_timer1--;
	if (gs_dng08_timer2) gs_dng08_timer2--;
}

void sk_zeit_tag(void)
{
#if FIX_0039
	/* Fix 39: Akademie identifiziert und bricht Flueche am naechsten Tag wieder */
	gs_academy_daily_ident = 0;
	gs_academy_daily_curse = 0;
#endif
	/* Droge aus Phexcaer */
	if (gs_drug_timer) {
		gs_drug_timer--;
	}
	/* Frist: am 17. des 10. Monats 17 Hal greifen die Orks an */
	if ((gs_year == 17) && (gs_month >= 10) && (gs_day_of_month >= 17)) {
		g_game_state = GAME_STATE_TIMEUP;
	}
}

void sk_zeit_monat(void)
{
	if (gs_got_main_quest) {
		gs_quested_months++;
	}
}

/* ---------- Kampf ---------- */
int sk_kampf_merkmale(int kampf)
{
	switch (kampf) {
		case FIGHT_ID_F144:
			return KAMPF_ZWEIKAMPF;
		case FIGHT_ID_CAMPFIGHT1: case FIGHT_ID_CAMPFIGHT2: case FIGHT_ID_CAMPFIGHT3: case FIGHT_ID_CAMPFIGHT4:
			return KAMPF_LAGER_WILDNIS;
		case FIGHT_ID_DCAMPFIGHT1: case FIGHT_ID_DCAMPFIGHT2: case FIGHT_ID_DCAMPFIGHT3: case FIGHT_ID_DCAMPFIGHT4:
			return KAMPF_LAGER_DUNGEON;
	}
	return 0;
}

int sk_lagerkampf(int dungeon)
{
	static const signed short kampf[2][4] = {
		{ FIGHT_ID_CAMPFIGHT1, FIGHT_ID_CAMPFIGHT2, FIGHT_ID_CAMPFIGHT3, FIGHT_ID_CAMPFIGHT4 },
		{ FIGHT_ID_DCAMPFIGHT1, FIGHT_ID_DCAMPFIGHT2, FIGHT_ID_DCAMPFIGHT3, FIGHT_ID_DCAMPFIGHT4 }
	};
	return kampf[dungeon != 0][random_schick(4) - 1];
}

/* -1 = der Kampf findet statt, sonst Ergebnis von do_fight() */
int sk_kampf_ausfall(int kampf)
{
#if !FIX_0362
	return gs_dng15_took_cursed_money ? 0 : -1;
#else
	/* Fix 362: der Fluch der Goldmuenzen wirkt nur in Hyggeliks Ruine; dort faellt der Kampf aus */
	return gs_dng15_took_cursed_money && (gs_dungeon_id == DUNGEON_ID_HYGGELIKS_RUINE) ? 3 : -1;
#endif
}

void sk_kampf_runde(void)
{
	/* dieser Kampf in Hyggeliks Ruine endet nach 10 Runden */
	if (g_current_fight_id == FIGHT_ID_DFIN28 && g_fight_round >= 10) {
		g_in_fight = 0;
	}
}

void sk_kampf_gegner_neu(struct enemy_sheet *gegner)
{
	if (g_current_fight_id == FIGHT_ID_F084) {
		gegner->mr = 5;
	} else if (g_current_fight_id == FIGHT_ID_F144 && gegner->monster_id != MONSTER_ID_ORKCHAMPION) {
		gegner->flags.tied = 1;		/* sieht nur zu */
	} else if (g_current_fight_id == FIGHT_ID_F126_08 && gegner->monster_id == MONSTER_ID_KULTIST__LVL_4) {
		gegner->flags.scared = 1;	/* flieht sofort */
	}
}

void sk_kampf_gegnerzug(struct enemy_sheet *gegner)
{
	if (g_current_fight_id == FIGHT_ID_F064) {
		/* Gorah wartet die ersten 5 Runden */
		if (gegner->monster_id == MONSTER_ID_GORAH && g_fight_round < 5) {
			gegner->bp = 0;
		}
	} else if (g_current_fight_id == FIGHT_ID_F099 && random_interval(8, 12) <= g_fight_round) {
		gegner->flags.scared = 1;	/* vier Harpyien: fliehen nach 8 bis 12 Runden */
	} else if (g_current_fight_id == FIGHT_ID_F122 && FIG_count_active_enemies() <= 3) {
		gegner->flags.scared = 1;	/* Wolfsrudel: die letzten drei fliehen */
	} else if (g_current_fight_id == FIGHT_ID_F144 && gegner->flags.tied) {
		gegner->bp = 0;
	}
}

void sk_kampf_gegner_tot(struct enemy_sheet *gegner)
{
	signed int i;

	if (g_current_fight_id == FIGHT_ID_F126_08 && gegner->monster_id == MONSTER_ID_KULTIST__LVL_4) {
		gs_dng09_cultist_flag = 0;
	} else if (g_current_fight_id == FIGHT_ID_F144 && gegner->monster_id == MONSTER_ID_ORKCHAMPION && !g_finalfight_tumult) {
		g_in_fight = 0;
	} else if (g_current_fight_id == FIGHT_ID_F064 && gegner->monster_id == MONSTER_ID_GORAH) {
		/* ohne Gorah fliehen alle bis auf die Heshthot */
		for (i = 0; i < 20; i++) {
			if (g_enemy_sheets[i].actor_sprite_id != ACTOR_SPRITE_ID_HESHTHOT) {
				g_enemy_sheets[i].flags.scared = 1;
			}
		}
	}
}

/* nach der Zerstoerung der Orkstatuette sind Zwerge gegen Orks um 1 besser (AT, PA, TP) */
int sk_kampf_vorteil(const struct struct_hero *held, const struct enemy_sheet *gegner)
{
	return gs_tevent071_orcstatue && held->typus == HERO_TYPE_ZWERG && gegner->actor_sprite_id == ACTOR_SPRITE_ID_ORK;
}

/* Anzeige der TP: Grimring im Endkampf */
int sk_kampf_waffenbonus(const struct struct_hero *held)
{
	return held->inventory[HERO_INVENTORY_SLOT_RIGHT_HAND].item_id == ITEM_ID_DAS_SCHWERT_GRIMRING && g_current_fight_id == FIGHT_ID_F144 ? 5 : 0;
}

int sk_gegner_harmlos(int monster)
{
	return monster == MONSTER_ID_HESHTOT__WEAK;
}

/* Langbogen und Pfeile in die Haende; 0 = nicht moeglich oder nicht die erste Runde */
static int bogen_nehmen(struct struct_hero *held)
{
	if (g_fight_round != 0 || held->inventory[HERO_INVENTORY_SLOT_RIGHT_HAND].item_id == ITEM_ID_LANGBOGEN ||
		inv_slot_of_item(held, ITEM_ID_PFEIL) == -1 || inv_slot_of_item(held, ITEM_ID_LANGBOGEN) == -1)
	{
		return 0;
	}
	move_item(HERO_INVENTORY_SLOT_RIGHT_HAND, inv_slot_of_item(held, ITEM_ID_LANGBOGEN), held);
	if (held->inventory[HERO_INVENTORY_SLOT_LEFT_HAND].item_id != ITEM_ID_PFEIL) {
		move_item(HERO_INVENTORY_SLOT_LEFT_HAND, inv_slot_of_item(held, ITEM_ID_PFEIL), held);
	}
	return 1;
}

/* Eigenheiten der NSCs im Computerzug: wann sie fliehen, wer zum Bogen greift */
void sk_nsc_kampfzug(struct struct_hero *held, int platz)
{
	int flieht = 0;

	switch (held->npc_id) {
		case NPC_NARIELL: bogen_nehmen(held); break;
		case NPC_HARIKA:  flieht = held->le <= 12 && !bogen_nehmen(held) && FIG_weapon_gfx_id_ranged(held) == WEAPON_GFX_ID_NONE; break;
		case NPC_CURIAN:  flieht = held->le < 10 && held->ae < 10; break;
		case NPC_ARDORA:  flieht = held->le < 8; break;
		case NPC_GARSVIK: flieht = !AFIG_count_heroes(platz); break;
		case NPC_ERWO:    flieht = held->le < 15; break;
	}
	if (flieht) {
		held->action_id = FIG_ACTION_FLEE;
	}
}

/* ---------- Stadt ---------- */
int sk_stadt_merkmale(int stadt)
{
	switch (stadt) {
		case TOWN_ID_THORWAL: case TOWN_ID_PREM: case TOWN_ID_PHEXCAER: return STADT_WACHE | STADT_BREIT;
		case TOWN_ID_OBERORKEN: return STADT_WACHE;
	}
	return 0;
}

/* Farbe besonderer Haeuser auf der Stadtkarte, -1 = nach Ortsliste */
int sk_feldart(int stadt, int x, int y)
{
	switch (stadt << 16 | TOWN_POS(x, y)) {
		case TOWN_ID_THORWAL << 16 | TOWN_POS(4, 13):
			return TOWN_TILE_BLACK_FINGER;		/* Schwarzer Finger */
		case TOWN_ID_THORWAL << 16 | TOWN_POS(5, 2):	/* Ausgang nach Vaermhag, steht in einem Haus */
		case TOWN_ID_GUDDASUNDEN << 16 | TOWN_POS(1, 14):	/* Hafen, steht in einem Haus */
			return TOWN_TILE_SIGNPOST;
		case TOWN_ID_THORWAL << 16 | TOWN_POS(5, 1): case TOWN_ID_THORWAL << 16 | TOWN_POS(5, 4):
		case TOWN_ID_THORWAL << 16 | TOWN_POS(3, 6): case TOWN_ID_THORWAL << 16 | TOWN_POS(13, 8):
		case TOWN_ID_THORWAL << 16 | TOWN_POS(20, 11): case TOWN_ID_THORWAL << 16 | TOWN_POS(5, 5):
		case TOWN_ID_THORWAL << 16 | TOWN_POS(3, 10):
		case TOWN_ID_PREM << 16 | TOWN_POS(28, 9):	/* Herberge "Zur Trutz" */
			return TOWN_TILE_INN_OR_TAVERN;
	}
	return -1;
}

int sk_wunder_bonus(int gott)
{
	return gs_town_id == TOWN_ID_CLANEGH ? 2 : 0;
}

/* erster Zustand des Gespraechs, -1 = wie ueblich */
int sk_schmied_anfang(int schmied)
{
	return schmied == 17 ? 27 : (schmied == 1 && gs_dng14_cellarexit_flag ? 28 : -1);
}

/* Gurthag laesst die Gruppe durch seinen Keller in die Zwingfeste */
void sk_schmied_schritt(int zustand)
{
	if (zustand == 30) {
		DNG_enter_dungeon(DUNGEON_ID_ZWINGFESTE);
		gs_dungeon_level = 3;
		gs_x_bak = gs_x = 11;
		gs_y_bak = gs_y = 2;
		gs_viewdir = SOUTH;
	}
}

#if !FIX_0337
int sk_schmied_zu(int schmied) { return schmied == 1 && gs_dng14_cellarexit_flag; }
#else
int sk_schmied_zu(int schmied) { return 0; }	/* Fix 337: Gurthag bleibt nach dem Kellerausgang nutzbar */
#endif

/* Harika hilft beim Feilschen */
int sk_feilschen_bonus(void)
{
#if FIX_0078
	/* Fix 78: Harika hilft nur, wenn sie in der aktiven Gruppe und handlungsfaehig ist */
	return (get_hero(6)->npc_id == NPC_HARIKA) && (get_hero(6)->group_id == gs_active_group_id) && check_hero(get_hero(6)) ? 2 : 0;
#else
	return get_hero(6)->npc_id == NPC_HARIKA ? 2 : 0;
#endif
}

/* ---------- Begleiter (frueher seg095) ---------- */
int sk_nsc_treffen(int kneipe)
{
	static void (*const treffen[])(void) = { NULL, npc_nariell, npc_harika, npc_curian, npc_ardora, npc_garsvik, npc_erwo };
	static const signed char orte[][3] = {
		{ NPC_NARIELL, TOWN_ID_CLANEGH, 48 }, { NPC_HARIKA, TOWN_ID_PHEXCAER, 40 }, { NPC_CURIAN, TOWN_ID_OVERTHORN, 60 },
		{ NPC_ARDORA, TOWN_ID_THORWAL, 6 }, { NPC_GARSVIK, TOWN_ID_PREM, 74 }, { NPC_ERWO, TOWN_ID_MANRIN, 87 }
	};
	unsigned int i;

	for (i = 0; i < sizeof(orte) / sizeof(orte[0]); i++) {
		const int nsc = orte[i][0];

		if (gs_town_id == orte[i][1] && kneipe == orte[i][2] && !(uint8_t)gs_npc_timers[nsc] && (nsc != NPC_ARDORA || gs_dng01_ardora_freed)) {
			treffen[nsc]();
			return 1;
		}
	}
	return 0;
}

/* monatliche Abfrage, ob der Begleiter gehen will; NSC.LTX ist geladen */
void sk_nsc_abschied(int nsc)
{
	struct struct_hero *hero_i;
	signed int i;

	switch (nsc) {

		case NPC_NARIELL: {
			if (gs_npc_months >= 2)
				remove_npc(20, 31, ARCHIVE_FILE_NPCS + 0, get_ttx(753), get_tx(9)); /* "NARIELL" / "<MACHT'S GUT. ICH MUSS MAL WIEDER EIN WENI..." */
			break;
		}
		case NPC_HARIKA: {
			if (gs_npc_months >= 2) {
				if (gs_npc_months >= 99 ||
					gs_town_id == TOWN_ID_THORWAL ||
					gs_town_id == TOWN_ID_PHEXCAER ||
					gs_town_id == TOWN_ID_PREM ||
					gs_town_id == TOWN_ID_OBERORKEN) {

					remove_npc(22, 31, ARCHIVE_FILE_NPCS + 1, get_ttx(754), get_tx(19)); /* "HARIKA" / "<TSCHÜSS, LEUTE! ICH MACH DIE BIEGE. HIER..." */

					hero_i = get_hero(0);
					for (i = 0; i < 6; i++, hero_i++) {
						if ((hero_i->typus) && (hero_i->group_id == gs_active_group_id) && (!hero_i->flags.dead))
						{
							/* Original-Bug 42:
							 * When NPC Harika leaves the party, all non-dead heroes in the same group get up to
							 * three attempts for a talent increase in Schleichen. The idea is probably that the
							 * group members had a chance to learn something from the experienced stray Harika.
							 * However, these "free" attempts are missing at the next level-up.
							 * This does not make sense. */

#if FIX_0255
							/* Fix 255: Steigerungsversuche sichern, inc_talent_novice() zieht sie ab */
							char ta_rise_bak = hero_i->saved_talent_increases;
#endif
							/* All non-dead heroes in the same group get a chance to increase TA_SCHLEICHEN */
#if FIX_0460
							/* Fix 460: Harikas Geschenk hat eigene, je Held auf drei begrenzte Versuche.
							 * Der Stufenanstiegszaehler zeigt sonst auf den wiederverwendeten Grafikpuffer;
							 * alte Fehlversuche brechen zu frueh ab oder laufen bis zum Byte-Ueberlauf. */
							{
								signed int attempt;
								signed int randval;
								for (attempt = 0; attempt < 3 && hero_i->talents[TA_SCHLEICHEN] < 18; attempt++) {
									hero_i->saved_talent_increases--;
#ifndef M302de_FEATURE_MOD
									randval = hero_i->talents[TA_SCHLEICHEN] >= 11 ? random_interval(3, 18) : random_interval(2, 12);
#else
									randval = hero_i->talents[TA_SCHLEICHEN] >= 10 ? dice_roll(3, 6, 0) : dice_roll(2, 6, 0);
#endif
#if FIX_PROBENLOG
									{
										signed int w[5];
										w[0] = 1; w[1] = TA_SCHLEICHEN; w[2] = hero_i->talents[TA_SCHLEICHEN];
										w[3] = randval; w[4] = hero_i->talents[TA_SCHLEICHEN] < randval;
										fix_probenlog(8, hero_i->alias, 5, w);
									}
#endif
									if (hero_i->talents[TA_SCHLEICHEN] < randval) {
										hero_i->talents[TA_SCHLEICHEN]++;
										break;
									}
								}
							}
#else
							inc_talent_novice(hero_i, TA_SCHLEICHEN);
#endif
#if FIX_0255
							/* The unwanted reduction is done within the function inc_talent_novice(). We revert it. */
							hero_i->saved_talent_increases = ta_rise_bak;
#endif
						}
					}
				}
			}
			break;
		}
		case NPC_CURIAN: {
			if (gs_npc_months >= 6)
				remove_npc(25, 64, ARCHIVE_FILE_NPCS + 2, get_ttx(755), get_tx(29)); /* "CURIAN" / "<ICH HABE SCHON ZU LANGE MEINE STUDIEN VER..." */
			break;
		}
		case NPC_ARDORA: {
			if (gs_npc_months >= 1)
				remove_npc(21, 31, ARCHIVE_FILE_NPCS + 3, get_ttx(756), get_tx(43)); /* "ARDORA VON GREIFENFURT" / "<TUT MIR LEID, KAMERADEN, DASS ICH EUCH JE..." */
			break;
		}
		case NPC_GARSVIK: {
			if (gs_npc_months >= 2)
				remove_npc(23, 31, ARCHIVE_FILE_NPCS + 4, get_ttx(757), get_tx(53)); /* "GARSVIK THORFINSSON" / "<BEI SWAFNIR! WAR 'NE TOLLE ZEIT MIT EUCH,..." */
			break;
		}
		case NPC_ERWO: {
			if (gs_npc_months >= 2)
				remove_npc(24, 31, ARCHIVE_FILE_NPCS + 5, get_ttx(758), get_tx(63)); /* "ERWO VON GOLLBRINCK" / "<WIEDERSEH'N, LEUTE. ICH GLAUBE, ICH HAB G..." */
			break;
		}
	}}

void npc_nariell(void)
{
	signed int answer;

	/* load NSC.LTX */
	load_tx(ARCHIVE_FILE_NSC_LTX);

	/* load head */
	load_in_head(20);

	/* show dialog window */
	do {
		answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(753), get_tx(0), /* "NARIELL" / "DREI TISCHE WEITER - ALSO AM ANDEREN ENDE..." */
				3, get_tx(1), get_tx(2), get_tx(3)); /* "<HAU AB ZU DEINEN STINKENDEN..." / "<SEHEN WIR SELBST INKOMPETENT..." / "<ICH HOFFE, IHR HABT WIRKLICH..." */

	} while (answer == -1);

	/* process the answer */
	if (answer == 1) {

		GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(753), get_tx(4), 0); /* "NARIELL" / "<WIE IHR MEINT. ABER SCHLAGT DEMNÄCHST EIN..." */

	} else {
		do {
			answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(753), /* "NARIELL" */
					(answer == 2) ? get_tx(5): get_tx(6), /* "<DAS NICHT, ABER HIER IN DER WILDNIS ZÄHLT..." / "<WILL ICH MEINEN. MEIN NAME IST NARIELL. N..." */
					2, get_tx(7), get_tx(8)); /* "<ACH NEIN, LIEBER NICHT.>" / "<SEI UNS WILLKOMMEN!>" */

		} while (answer == -1);

		/* add nariell */
		if (answer == 2)
			add_npc(ARCHIVE_FILE_NPCS + 0);
	}

	load_tlk(ARCHIVE_FILE_TAVERN_TLK);
}

void npc_harika(void)
{
	signed long money;
	signed int answer;

	/* load NSC.LTX */
	load_tx(ARCHIVE_FILE_NSC_LTX);

	/* load head */
	load_in_head(22);

	/* show dialog window */
	do {
		answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(754), get_tx(10), /* "HARIKA" / "<IHR WOLLT DIESE SCHÖNE STADT SCHON WIEDER..." */
				3, get_tx(11), get_tx(12), get_tx(13)); /* "<MACH DIE BIEGE, MÄDEL. KEINE..." / "<HÖRT SICH GUT AN. ZU GUT. DE..." / "<UND VERSCHWIEGEN WIE EIN BOR..." */

	} while (answer == -1);

	if (answer == 1) {

		GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(754), get_tx(14), 0); /* "HARIKA" / "<PASST AUF, DASS IHR EUCH NICHT IRGENDWANN..." */

	} else if (answer == 2) {

		money = get_party_money();

		answer = (money >= 2000) ? 2 : 1; /* ohne 20 D nur die Antwort "ACH NEIN" */

		do {
			answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(754), get_tx(15), /* "HARIKA" / "<FÜR ZWEIHUNDERT SILBER BIN ICH LOYAL WIE..." */
					answer,	get_tx(17), get_tx(18)); /* "<ACH NEIN, LIEBER NICHT.>" / "<SEI UNS WILLKOMMEN! BIER ODER WEIN?>" */

		} while (answer == -1);

		/* hire her for 20D */
		if (answer == 2) {
			/* subtract 20D */
			money -= 2000;
			set_party_money(money);

			/* add her to the party */
			add_npc(ARCHIVE_FILE_NPCS + 1);
		}
	} else {
		money = get_party_money();

		answer = (money >= 1500) ? 2 : 1; /* ohne 15 D nur die Antwort "ACH NEIN" */

		do {
			answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(754), get_tx(16), /* "HARIKA" / "<LUMPIGE HUNDERTFÜNFZIG IN BESTEM REICHSSI..." */
					answer,	get_tx(17), get_tx(18)); /* "<ACH NEIN, LIEBER NICHT.>" / "<SEI UNS WILLKOMMEN! BIER ODER WEIN?>" */

		} while (answer == -1);

		/* hire her for 15D */
		if (answer == 2) {
			/* subtract 15D */
			money -= 1500;
			set_party_money(money);

			/* add her to the party */
			add_npc(ARCHIVE_FILE_NPCS + 1);
		}
	}

	load_tlk(ARCHIVE_FILE_TAVERN_TLK);
}

void npc_curian(void)
{
	signed int answer;

	/* load NSC.LTX */
	load_tx(ARCHIVE_FILE_NSC_LTX);

	/* load head */
	load_in_head(25);

	/* show dialog window */
	do {
		answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(755), get_tx(20), /* "CURIAN" / "WÄHREND IHR NOCH GRÜBELT, WAS IHR IN DIESE..." */
				3, get_tx(21), get_tx(22), get_tx(23)); /* "<VERPISS DICH, DÄMONENBESCHWÖ..." / "<DA IST DOCH EIN HAKEN DRAN...." / "<WIR KÖNNEN KOMPETENTE MAGIER..." */

	} while (answer == -1);

	if (answer == 1) {

		GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(755), get_tx(24), 0); /* "CURIAN" / "<WIE IHR MEINT. ABER SCHLAGT DEMNÄCHST EIN..." */

	} else {

		do {
			answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(755), /* "CURIAN" */
					(answer == 2) ? get_tx(25): get_tx(26), /* "<KEIN HAKEN, MEINE FREUNDE. UND AUCH KEIN..." / "<DA TREFFT IHR MIT MIR DIE BESTE WAHL. DER..." */
					2, get_tx(27), get_tx(28)); /* "<ACH NEIN, LIEBER NICHT.>" / "<SEI UNS WILLKOMMEN!>" */
		} while (answer == -1);

		/* add NPC */
		if (answer == 2)
			add_npc(ARCHIVE_FILE_NPCS + 2);
	}

	load_tlk(ARCHIVE_FILE_TAVERN_TLK);
}

void npc_ardora(void)
{
	signed int answer;

	/* load NSC.LTX */
	load_tx(ARCHIVE_FILE_NSC_LTX);

	/* load head */
	load_in_head(21);

	/* show dialog window */
	do {
		answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(756), get_tx(30), 3, /* "ARDORA VON GREIFENFURT" / "ALS IHR NOCH ÜBERLEGT, OB IHR EINE WEITERE..." */
					get_tx(31), get_tx(32),	get_tx(33)); /* "<ICH WÜSSTE NICHT, DASS WIR U..." / "<VERDAMMT, IRGENDWOHER KENNE..." / "<ARDORA VON GREIFENFURT! KOMM..." */

	} while (answer == -1);

	if (answer == 1) {
		do {
			answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(756), get_tx(34), 2, /* "ARDORA VON GREIFENFURT" / "<ERINNERT IHR EUCH DENN NICHT? DAS TOTENSC..." */
					get_tx(35), get_tx(36)); /* "<ACH, NATÜRLICH, WIE KONNTEN WIR DAS VERGE..." / "<WIR HABEN SCHON ETWA DREI DUTZEND LEUTE G..." */

		} while (answer == -1);

		if (answer == 2) {

			GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(756), get_tx(37), 0); /* "ARDORA VON GREIFENFURT" / "<WENN IHR MEINT. DANN MUSS ICH MICH WOHL G..." */

		} else {
			do {
				answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(756), get_tx(39), 2, /* "ARDORA VON GREIFENFURT" / "DIE KRIEGERIN SETZT SICH ZU EUCH AN DEN TI..." */
					get_tx(40), get_tx(41)); /* "<GERNE. SCHLIESS DICH UNS AN, WENN DU WILL..." / "<BEDAURE, WIR MÜSSEN ALLEINE WEITERREISEN.>" */

			} while (answer == -1);

			if (answer == 1) {

				add_npc(ARCHIVE_FILE_NPCS + 3);

			} else {

				GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(756), get_tx(42), 0); /* "ARDORA VON GREIFENFURT" / "<WIE IHR MEINT. ABER WENN IHR MICH BRAUCHT..." */
			}
		}
	} else {
		if (answer == 2) {

			GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(756), get_tx(38), 0); /* "ARDORA VON GREIFENFURT" / "<ARDORA VON GREIFENFURT. DAS TOTENSCHIFF...>" */
		}

		do {
			answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(756), get_tx(39), 2, /* "ARDORA VON GREIFENFURT" / "DIE KRIEGERIN SETZT SICH ZU EUCH AN DEN TI..." */
					get_tx(40), get_tx(41)); /* "<GERNE. SCHLIESS DICH UNS AN, WENN DU WILL..." / "<BEDAURE, WIR MÜSSEN ALLEINE WEITERREISEN.>" */

		} while (answer == -1);

		if (answer == 1) {

			add_npc(ARCHIVE_FILE_NPCS + 3);

		} else {
			GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(756), get_tx(42), 0); /* "ARDORA VON GREIFENFURT" / "<WIE IHR MEINT. ABER WENN IHR MICH BRAUCHT..." */
		}
	}

	load_tlk(ARCHIVE_FILE_TAVERN_TLK);
}

void npc_garsvik(void)
{
	signed int answer;

	/* load NSC.LTX */
	load_tx(ARCHIVE_FILE_NSC_LTX);

	/* load head */
	load_in_head(23);

	/* show dialog window */
	do {
		answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(757), get_tx(44), 3, /* "GARSVIK THORFINSSON" / "AN DER THEKE LEHNT EIN THORWALER IM BESTEN..." */
				get_tx(45), get_tx(46),	get_tx(47)); /* "<SAUF WEITER, UND LASS UNS IN..." / "<OHA, OHA! DANN SEID IHR ALSO..." / "<IN DER TAT, IHR SCHEINT MIR..." */

	} while (answer == -1);

	if (answer == 1) {

		GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(757), get_tx(48), 0); /* "GARSVIK THORFINSSON" / "<SELBER SÄUFER. UND PASST AUF, DASS EUCH H..." */

	} else {
		do {
			answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(757), /* "GARSVIK THORFINSSON" */
					(answer == 2) ? get_tx(49) : get_tx(50), /* "<KEINE REDE! GEBT MIR EIN SCHIFF UNTER DIE..." / "<DAS WOHL! ABGEMACHT UND EIN FEUER DRAUF?>" */
					2, get_tx(51), get_tx(52)); /* "<ACH NEIN, LIEBER NICHT.>" / "<SEI UNS WILLKOMMEN! WIRT, EINE RUNDE FEUER!>" */

		} while (answer == -1);

		/* add NPC */
		if (answer == 2)
			add_npc(ARCHIVE_FILE_NPCS + 4);
	}

	load_tlk(ARCHIVE_FILE_TAVERN_TLK);
}

void npc_erwo(void)
{
	signed int answer;

	/* load NSC.LTX */
	load_tx(ARCHIVE_FILE_NSC_LTX);

	/* load head */
	load_in_head(24);

	/* show dialog window */
	do {
		answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(758), get_tx(54), /* "ERWO VON GOLLBRINCK" / "UNVERMITTELT TRITT EIN UNSCHEINBARER MANN..." */
				3, get_tx(55), get_tx(56), get_tx(57)); /* "<SIEH ZU, DASS DU LAND GEWINN..." / "<UND DU VERKAUFST DEINE INFOR..." / "<GEGEN VERSTÄRKUNG HABEN WIR..." */

	} while (answer == -1);

	if (answer == 1) {

		GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(758), get_tx(58), 0); /* "ERWO VON GOLLBRINCK" / "<WIE IHR MEINT. ABER WENN IHR LEUTE BEFRAG..." */

	} else {
		do {
			answer = GUI_dialogbox((uint8_t*)g_dtp2, get_ttx(758), /* "ERWO VON GOLLBRINCK" */
					(answer == 2) ? get_tx(59): get_tx(60), /* "<ABER NEIN! ICH HÄTTE LUST, EIN WENIG MIT..." / "<NA PRIMA, ICH PACK SCHNELL MEINE SACHEN U..." */
					2, get_tx(61), get_tx(62)); /* "<ACH NEIN, LIEBER NICHT.>" / "<SEI UNS WILLKOMMEN!>" */

		} while (answer == -1);

		/* add NPC */
		if (answer == 2)
			add_npc(ARCHIVE_FILE_NPCS + 5);

		}

	load_tlk(ARCHIVE_FILE_TAVERN_TLK);
}

/* ---------- Dungeon ---------- */
static const struct dungeon_daten dungeons[15] = {
	/* x, y, Blick, Ebene, Bilder, Abblenden */
	{ 9, 11, NORTH, 2, DUNGEON_HOLZ },	/* Totenschiff */
	{ 1, 1, SOUTH, 0, DUNGEON_MARMOR },	/* verfallene Herberge */
	{ 1, 8, EAST, 0, DUNGEON_STEIN },	/* Spinnenhoehle */
	{ 7, 14, NORTH, 0, DUNGEON_STEIN },	/* Wolfshoehle */
	{ 6, 14, NORTH, 0, DUNGEON_STEIN },	/* Goblinhoehle */
	{ 13, 14, NORTH, 0, DUNGEON_STEIN },	/* Daspotas Schatz */
	{ 1, 13, NORTH, 0, DUNGEON_MARMOR },	/* Ruine des Schwarzmagiers */
	{ 1, 14, EAST, 0, DUNGEON_STEIN },	/* Orkbehausung */
	{ 7, 14, NORTH, 0, DUNGEON_MARMOR },	/* Kultstaette des Namenlosen */
	{ 1, 3, EAST, 0, DUNGEON_STEIN },	/* Drachenhort */
	{ 7, 14, NORTH, 0, DUNGEON_MARMOR },	/* Piratenhoehle */
	{ 13, 14, NORTH, 0, DUNGEON_MARMOR },	/* Zwergenfeste */
	{ 7, 14, NORTH, 0, DUNGEON_MARMOR },	/* verlassene Mine */
	{ 1, 14, WEST, 0, DUNGEON_MARMOR, 1 },	/* Zwingfeste */
	{ 1, 11, EAST, 0, DUNGEON_MARMOR },	/* Hyggeliks Ruine */
};

const struct dungeon_daten *sk_dungeon(int dungeon)
{
	return &dungeons[dungeon - 1];
}

void sk_dungeon_betreten(int dungeon)
{
	if (dungeon == DUNGEON_ID_VERLASSENE_MINE) {
		gs_dng13_collapsecount = 0;
		gs_dng13_herocount = count_heroes_in_group();
	} else if (dungeon == DUNGEON_ID_ZWINGFESTE) {
		gs_town_loc_type = LOCTYPE_NONE;
	}
}

void sk_dungeon_verlassen(void)
{
	gs_deathtrap = 0;
}

/* Totenschiff sinkt, Spinnenhoehle stuerzt ein: 1 = die Gruppe kommt um */
int sk_dungeon_untergang(void)
{
	if (!gs_deathtrap || --gs_deathtrap_steps) {
		return 0;
	}
	if (gs_deathtrap == 1) {
		load_ani(18);
		init_ani(1);
		GUI_output(get_tx(23)); /* SHIP.DTX: "URPLOETZLICH BEGINNT DAS GESAMTE SCHIFF ZU BEBEN..." */
	}
#if FIX_0084
	gs_deathtrap = 0;
#endif
	return 1;
}

/* Tuer oeffnen oder schliessen */
int sk_tuer(int x, int y)
{
	const signed int pos = DNG_POS(gs_dungeon_level, x, y);

	/* die Tuer mit dem angenagelten Skelett, nur DNG15_riddle() oeffnet sie */
	if (gs_dungeon_id == DUNGEON_ID_HYGGELIKS_RUINE && pos == DNG_POS(1,9,3) && gs_dng15_door_nailed) {
		GUI_output(get_tx(18)); /* FINAL.DTX: "IHR STEHT VOR EINER TUER, AN DIE MIT SCHWEREN KRAMPEN..." */
		return TUER_ERLEDIGT;
	}
	if (gs_dungeon_id == DUNGEON_ID_PIRATENHOEHLE && pos ==
#if FIX_0432
		DNG_POS(0,12,7))	/* Fix 432: die Schatzkammertuer steht laut F131.DDT hier */
#else
		DNG_POS(0,12,8))
#endif
	{
		if (gs_dng11_lever_flag != 4) return TUER_GESPERRT;
		if (get_first_hero_with_item(ITEM_ID_EISENSCHLUESSEL__1) != -1) {
			*(g_dng_map_ptr + MAP_POS(x, y)) |= 0x02;	/* aufgeschlossen */
		}
	}
	if (gs_dungeon_id == DUNGEON_ID_DASPOTASCHATZ && pos == DNG_POS(0,11,1) &&
#if FIX_0354
		(gs_dng06_pitdoor_flag & 0x01))	/* Fix 354: nur solange die Falltuer per Stein gesichert ist */
#else
		gs_dng06_pitdoor_flag)
#endif
	{
		return TUER_GESPERRT;
	}
	if (gs_dungeon_id == DUNGEON_ID_ZWERGENFESTE && gs_dng12_watertrap_water_runs) {
		return TUER_GESPERRT;
	}
	return TUER_FREI;
}

/* die beiden Spiegel in Hyggeliks Ruine: getrennte Gruppen reichen sich die Haende */
static int vor_spiegel(void)
{
	const signed int pos = DNG_POS(gs_dungeon_level, gs_x, gs_y);

	return gs_dungeon_id == DUNGEON_ID_HYGGELIKS_RUINE && (pos == DNG_POS(1,8,1) || pos == DNG_POS(1,8,5));
}

int sk_gruppen_vereinen(void)
{
#if FIX_0088
	if (!vor_spiegel()) return 0;
#else
	if (!vor_spiegel() && DNG_POS(gs_dungeon_level, gs_x, gs_y) != DNG_POS(1,8,5)) return 0;
#endif
	GUI_output(get_tx(33)); /* FINAL.DTX: "IHR KOENNT EUCH DURCH DIE BEIDEN SPIEGEL DIE HAENDE REICHEN..." */
	gs_dng15_reached_hands = 1;
	return 1;
}

int sk_hebel_da(void)
{
	return vor_spiegel() && (!gs_dng15_lever_south || !gs_dng15_lever_north);
}

void sk_hebel(void)
{
	if (!gs_dng15_lever_south || !gs_dng15_lever_north) {
		DNG15_riddle();
	}
}

/* ---------- Gegenstaende ---------- */
void sk_gegenstand_abgelegt(int gegenstand)
{
	/* Opfer fuer Swafnir in der Piratenhoehle auf Manrek */
	if ((gegenstand == ITEM_ID_DREIZACK || gegenstand == ITEM_ID_NETZ) &&
		(gs_dungeon_id == DUNGEON_ID_PIRATENHOEHLE) && (gs_x == 9) && (gs_y == 9))
	{
		gs_dng11_swafnir_sacrifice = 1;
	}
	/* Opfer fuer Ingerimm in der Zwergenfeste */
	if (is_item_pleasing_ingerimm(gegenstand) &&
		(gs_dungeon_id == DUNGEON_ID_ZWERGENFESTE) && (gs_x == 2) && (gs_y == 14) && (gs_dungeon_level == 1))
	{
		gs_dng12_ingerimm_sacrifice = 1;
	}
}

static void schuldbuch_lesen(void)
{
	/* ITEM_ID_SCHULDBUCH, ID 176 */

	if (gs_debtbook_read_flag) {

		/* mark this event (1 = unread, 0 = read) */
		gs_debtbook_read_flag = 0;

		/* 15 AP */
		add_hero_ap_all(15);

		/* mark informer Hjore as known */
		update_informer_cond(INFORMER_ID_HJORE);
	}

	GUI_output(get_ttx(642)); /* "ES SCHEINT SICH UM EIN SCHULDBUCH ZU HANDELN, IN DEM DER VERSTORBEN..." */
}

static void orkdokument_lesen(void)
{
	/* ITEM_ID_ORKDOKUMENT, ID 179 */

	/* Languages + 4, or already read successful */
	if ((test_talent(g_itemuser, TA_SPRACHEN, 4) > 0) || gs_orcdocument_read_flag) {

		if (!gs_orcdocument_read_flag) {

			add_group_ap(20);
			gs_orcdocument_read_flag = 1;
		}

		GUI_output(get_ttx(644)); /* "IHR HALTET OFFENSICHTLICH EINEN AUFMARSCHPLAN DER ORKS IN HÄNDEN!@D..." */
	} else {
		GUI_output(get_ttx(643)); /* "DAS IST WOHL ORKISCHES GEKRAKEL." */
	}
}

static void beutel_oeffnen(void)
{
	/* ITEM_ID_MAGISCHER_BROTBEUTEL, ITEM_ID_BEUTEL; ID 184, 221 */

#ifndef M302de_FEATURE_MOD
	if ((gs_dungeon_id == DUNGEON_ID_RUINE_DES_SCHWARZMAGIERS) && (gs_dungeon_level == 0)) {

		/* set ptr to the map */
		uint8_t *ptr = g_dng_map;

		/* remove the wall there */
		ptr[MAP_POS(10,3)] = DNG_TILE_CORRIDOR + 0x01; /* set flag 0, is there a reason? */
	}

	GUI_output(get_ttx(775)); /* "DER STAUB AUS DEM BEUTEL WIRD DAVONGEWEHT, OBWOHL IHR KEINEN LUFTHA..." */
	/* bag releases a dust cloud, which forms a frame ... */

	/* drop the BAG */
	drop_item(g_itemuser, inv_slot_of_item(g_itemuser, ITEM_ID_BEUTEL), 1);
	/* Beware: The bag is dropped whether or not the wall was removed!
	 * Hence, using it at the wrong place will leave the dungeon "Ruine des Schwarzmagiers"
	 * in a state which cannot be accessed deeper by regular means. */
#else
	/* Feature mod 9:
	 * Avoid the loss of the magic bag if there was no effect,
	 * i.e. when it was used outside the first level of Ruine des Schwarzmagiers.
	 * Moreover, give a better message in this case. */
	if ((gs_dungeon_id == DUNGEON_ID_RUINE_DES_SCHWARZMAGIERS) && (gs_dungeon_level == 0)) {

		/* set ptr to the map */
		uint8_t *ptr = g_dng_map;

		/* remove the wall there */
		ptr[MAP_POS(10,3)] = DNG_TILE_CORRIDOR + 0x01; /* set flag 0, is there a reason? */

		GUI_output(get_ttx(775)); /* "DER STAUB AUS DEM BEUTEL WIRD DAVONGEWEHT, OBWOHL IHR KEINEN LUFTHA..." */
		/* bag releases a dust cloud, which forms a frame ... */

		drop_item(g_itemuser, inv_slot_of_item(g_itemuser, ITEM_ID_BEUTEL), 1);
	} else {
		sprintf(g_dtp2, "DER BEUTEL ENTH\x8e""LT ETWAS STAUB.\x40""%s WARTET EIN WENIG, DOCH NICHTS PASSIERT.",g_itemuser->alias);
		GUI_output(g_dtp2);
	}
#endif
}

void sk_gegenstand_benutzt(int gegenstand)
{
	switch (gegenstand) {
		case ITEM_ID_SCHULDBUCH:  schuldbuch_lesen(); break;
		case ITEM_ID_ORKDOKUMENT: orkdokument_lesen(); break;
		case ITEM_ID_BEUTEL:      beutel_oeffnen(); break;
	}
}

/* ---------- Schatzkarte (frueher seg025) ---------- */
static signed int g_tmap_x[10] = { 0x02, 0x76, 0xc1, 0x03, 0x76, 0xc1, 0x00, 0x76, 0xc1, 0x00 }; // ds:0x4c12
static signed int g_tmap_y[10] = { 0x04, 0x04, 0x04, 0x46, 0x46, 0x46, 0x88, 0x88, 0x88, 0x88 }; // ds:0x4c26

/* zeigt die gefundenen Teile der Schatzkarte (SKARTE.NVF); ab 7 Teilen ist der Weg zu Hyggelik erkennbar */
void show_treasure_map(void)
{
	signed int image_num;	/* REMARK: also reused as handle */
	signed int tw_bak;
	signed int count;	/* #collected treasure map parts */
	signed int width;
	signed int height;
	signed int pp20_index_bak;
	int32_t length;
	struct nvf_extract_desc nvf;

	/* count the collected treasure map parts */
	for (image_num = count = 0; image_num < 9; image_num++) {
		if (gs_treasure_maps[image_num]) {
			count++;
		}
	}

#if !FIX_0418
	if (count == 0) {
#else
	/* Fix 418: Hjores Kartenteil 9 zaehlt bei der Pruefung mit, ob ueberhaupt ein Teil da ist (gezeichnet wird es ja auch) */
	if ((count == 0) && !gs_treasure_maps[9]) {
#endif
		/* no treasure map parts found */
		GUI_output(get_ttx(609)); /* "DU HAST DOCH NOCH GAR KEINE KARTENTEILE GEFUNDEN!" */
	} else {
		g_special_screen = 1;
		pp20_index_bak = g_pp20_index;
		g_pp20_index = -1;
		disable_ani();

		/* load SKARTE.NVF */
		image_num = load_archive_file(ARCHIVE_FILE_SKARTE_NVF);

		read_archive_file(image_num, (uint8_t*)g_buffer9_ptr, 30000);

		length = get_archive_file_length(image_num);

		close(image_num);

		/* clear the screen */
		wait_for_vsync();

		set_palette(g_palette_allblack2, 0, 0x20);

		do_fill_rect(g_vga_memstart, 0, 0, 319, 199, 0);

		call_mouse_bg();

		for (image_num = 0; image_num < 10; image_num++) {

			/* Bild 9 nur, wenn Teil 6 fehlt (vermutlich eine Variante von Teil 6) */
			if (gs_treasure_maps[image_num] && (image_num != 9 || (image_num == 9 && !gs_treasure_maps[6])))
			{
				/* decompress picture */
				nvf.dst = (uint8_t*)(((HugePt)g_buffer9_ptr) + 30000L);
				nvf.src = (uint8_t*)g_buffer9_ptr;
				nvf.image_num = image_num;
				nvf.compression_type = 0;
				nvf.width = &width;
				nvf.height = &height;

				process_nvf_extraction(&nvf);

				/* copy to screen */
				g_pic_copy.x1 = g_tmap_x[image_num];
				g_pic_copy.y1 = g_tmap_y[image_num];
				g_pic_copy.x2 = g_tmap_x[image_num] + width - 1;
				g_pic_copy.y2 = g_tmap_y[image_num] + height - 1;
				g_pic_copy.src = g_buffer9_ptr + 30000L;
				g_pic_copy.dst = g_vga_memstart;
				do_pic_copy(0);
			}
		}

		wait_for_vsync();

		set_palette((uint8_t*)((g_buffer9_ptr + length) -0x60L), 0, 0x20);

		call_mouse();

		if (g_tmap_double1) {

			/* unicorn brought a piece you already have */
			tw_bak = g_textbox_width;
			g_textbox_width = 3;

			GUI_output(get_ttx(808)); /* "EIN SCHLECHTER DIENST, DEN EUCH DAS EINHORN DA ERWIESEN HAT.@EINE K..." */

			g_textbox_width = tw_bak;
			g_tmap_double1 = 0;
		}

		if (g_tmap_double2) {
			/* you got a piece you already have from the unicorn */
			/* (ein gefundenes Teil, von dem das Einhorn schon eine Kopie gebracht hat) */
			tw_bak = g_textbox_width;
			g_textbox_width = 3;

			GUI_output(get_ttx(809)); /* "OH, DAS IST DAS KARTENTEIL, VON DEM DAS EINHORN EUCH SCHON EINE@KOP..." */

			g_textbox_width = tw_bak;
			g_tmap_double2 = 0;
		}

		if (count >= 7 && !gs_find_hyggelik) {

			/* the way can now be found */

			tw_bak = g_textbox_width;
			g_textbox_width = 3;

			sprintf(g_text_output_buf, get_ttx(727), get_hero(get_random_hero())->alias); /* "<JETZT KANN MAN JA SCHON RICHTIG WAS ERKENNEN!> MEINT %s, <VIELLEIC..." */
			GUI_output(g_text_output_buf);

			g_textbox_width = tw_bak;

			gs_find_hyggelik = 1;
		}

		vsync_or_key(1000);

		if (g_renderbuf_in_use_flag) {

			/* copy to screen */
			g_pic_copy.x1 = 0;
			g_pic_copy.y1 = 0;
			g_pic_copy.x2 = 319;
			g_pic_copy.y2 = 199;
			g_pic_copy.src = g_renderbuf_ptr;
			g_pic_copy.dst = g_vga_memstart;

			call_mouse_bg();
			wait_for_vsync();

			set_palette(g_renderbuf_ptr + 64000 + 2, 0, 0x20);

			do_pic_copy(0);

			call_mouse();

			g_renderbuf_in_use_flag = 0;

			g_special_screen = 0;
			g_pp20_index = pp20_index_bak;
		} else {
			g_current_ani = -1;
			g_request_refresh = 1;
			g_area_prepared = AREA_TYPE_NONE;
			g_special_screen = 0;
			draw_main_screen();
		}
	}
}

/* ---------- Reise ---------- */
int sk_weg_gesperrt(int landweg)
{
	return !get_current_season() && (landweg == LROUTE_ID_OTTARJE_ORVIL || landweg == LROUTE_ID_FELSTEYN_ORKANGER ||
		landweg == LROUTE_ID_RYBON_THOSS || landweg == LROUTE_ID_SKJAL_ORVIL || landweg == LROUTE_ID_SKELELLE_PHEXCAER);
}

/* Auf der Querverbindung gehoert die Strecke vom letzten Ort bis zur Abzweigung mit auf die Karte */
void sk_weg_vorstrecke(int landweg, int loeschen)
{
	if (landweg != LROUTE_ID__CROSSLINK) return;
	if (!(g_journey_crosslink_status & 1)) {
		if (gs_town_id == TOWN_ID_PEILINEN) {
			TM_draw_track(LROUTE_ID_PEILINEN_ROVAMUND, 9, 0, loeschen);
		} else {
			TM_draw_track(LROUTE_ID_PEILINEN_ROVAMUND, 17, 1, loeschen);
		}
	} else {
		if (gs_town_id == TOWN_ID_KRAVIK) {
			TM_draw_track(LROUTE_ID_KRAVIK_SKELELLE, 8, 0, loeschen);
		} else {
			TM_draw_track(LROUTE_ID_KRAVIK_SKELELLE, 17, 1, loeschen);
		}
	}
}

int sk_weg_umkehr(int landweg)
{
	return landweg != LROUTE_ID__CROSSLINK;
}

/* Querverbindung zwischen Peilinen-Rovamund und Kravik-Skelellen; Status ungerade = von Kravik oder Skelellen aus */
void sk_weg_abzweig(void)
{
	if (g_journey_crosslink_status) {
		trv_do_journey(LROUTE_ID__CROSSLINK, g_journey_crosslink_status & 1);
	}
}

/* Olvir oder Treborn, ab dem vierten Monat der Queste: auswuerfeln fuer die naechsten 18 Reisestunden */
void sk_reise_tag(void)
{
	gs_journey_olvir_treborn_flag = 0;
	if (gs_quested_months > 3) {
		const signed int wurf = random_schick(100);

		if ((gs_journey_olvir_treborn_flag = wurf <= FIX_TC_OLVIR_TREBORN)) {
			gs_journey_olvir_treborn_position = random_schick(gs_travel_distance_per_18_hours);
		}
#if FIX_PROBENLOG
		{
			signed int w[4] = { 13, wurf, FIX_TC_OLVIR_TREBORN, gs_journey_olvir_treborn_flag };
			fix_probenlog(9, NULL, 4, w);
		}
#endif
	}
}

int sk_reise_treffen(void)
{
	signed int x, y;

	if (!gs_journey_olvir_treborn_flag || gs_travel_distance_per_18_hours < gs_journey_olvir_treborn_position) {
		return 0;
	}
	gs_town_typeindex = (random_schick(100) <= FIX_TC_OLVIR ? INFORMER_ID_OLVIR + 1 : INFORMER_ID_TREBORN + 1);
	x = g_basepos_x;
	y = g_basepos_y;
	g_basepos_x = g_basepos_y = 0;
	do_informer();
	g_basepos_x = x;
	g_basepos_y = y;
#if FIX_0341
	/* Fix 341 (teilweise): die Begegnung nur einmal je Reise */
	gs_journey_olvir_treborn_flag = 0;
#endif
	return 1;
}

/* Fix 139: in der Routenliste des Hafens Hjalsingor fehlt die Route nach Overthorn */
int sk_hafen_nummer(int von, int nach)
{
#if FIX_0139
	if (nach == TOWN_ID_HJALSINGOR && von == TOWN_ID_OVERTHORN) return 1;
#endif
	return 0;
}

/* Swafnild wartet im Hafen: 1 = die Gruppe ist mit ihr gefahren */
int sk_hafen_betreten(void)
{
	if ((gs_quested_months > 2) && !gs_treasure_maps[6] &&
		gs_informer_flags[INFORMER_ID_SWAFNILD] && (random_schick(100) <= gs_quested_months + 4))
	{
		do_talk(12, 0);
		if (g_swafnild_traveled) {
			g_swafnild_traveled = 0;
			return 1;
		}
	}
	return 0;
}

/* Totenschiff: nur auf Hochseerouten */
void sk_seereise_beginn(int seeweg)
{
	gs_passage_deadship_flag = 0;
	if (seeweg <= 6 && gs_quest_deadship && !gs_quest_deadship_done) {
		const signed int wurf = random_schick(100);

		if ((gs_passage_deadship_flag = wurf <= 20)) {
			gs_passage_deadship_position = random_schick(gs_travel_distance_per_18_hours);
		}
#if FIX_PROBENLOG
		{
			signed int w[4] = { 6, wurf, 20, gs_passage_deadship_flag };
			fix_probenlog(9, NULL, 4, w);
		}
#endif
	}
}

int sk_seereise_treffen(void)
{
	if (gs_passage_deadship_flag != 0 && gs_travel_distance_per_18_hours >= gs_passage_deadship_position && !gs_quest_deadship_done) {
		prolog_ghostship();
		gs_passage_deadship_flag = 0;
		return 1;
	}
	return 0;
}

/* das Geisterschiff taucht aus dem Nebel auf; betreten = gs_travel_detour (frueher seg059) */
void prolog_ghostship(void)
{
	signed int answer;
	signed int tw_bak;
	signed int basepos_x_bak;
	signed int basepos_y_bak;

	tw_bak = g_textbox_width;
	basepos_x_bak = g_basepos_x;
	basepos_y_bak = g_basepos_y;
	g_textbox_width = 7;
	g_basepos_x = g_basepos_y = 0;

	load_ani(17);
	draw_main_screen();
	init_ani(1);

	load_tx(ARCHIVE_FILE_DNGS_DTX + 1);

	GUI_output(get_tx(18)); /* "URPLÖTZLICH KÖNNT IHR IN DER FERNE EINE DICHTE NEBELWAND ENTDECKEN,..." */
	GUI_output(get_tx(19)); /* "BINNEN WENIGER MINUTEN ERREICHT SIE EUCH UND HÜLLT DAS GESAMTE SCHI..." */

	do {
		answer = GUI_radio(get_tx(20), 2, get_tx(21), get_tx(22)); /* "AUF EIN MAL TAUCHT AUS DEM WE..." / "DAS UNBEKANNTE SCHIFF BETRETEN?" / "ES PASSIEREN LASSEN?" */

	} while (answer == -1);

	if (answer == 1) {
		g_request_refresh = 0;
		gs_travel_detour = (DUNGEON_ID_TOTENSCHIFF);
	} else {
		g_request_refresh = 1;
	}

	disable_ani();
	g_textbox_width = tw_bak;
	g_basepos_x = basepos_x_bak;
	g_basepos_y = basepos_y_bak;
}
