/*
 * schicksalsklinge.c - die Schicksalsklinge als Abenteuer
 *
 * Verbindet die Schnittstelle (abenteuer.h) mit den Originalmodulen 068-073, 077-091, 109-118. Die Funktionen hier
 * standen frueher im Basissystem (seg025, seg030, seg066, seg076, seg092, seg097); der Borland-Zweig in Quelle/ hat sie noch.
 */
#include <stdio.h>
#include <string.h>

#include "v302de.h"
#include "sk.h"
#include "seg002.h"
#include "seg003.h"
#include "seg004.h"
#include "seg007.h"
#include "seg024.h"
#include "seg025.h"
#include "seg026.h"
#include "seg027.h"
#include "seg028.h"
#include "seg029.h"
#include "seg030.h"
#include "seg031.h"
#include "seg032.h"
#include "seg047.h"
#include "seg066.h"
#include "seg068.h"
#include "seg069.h"
#include "seg070.h"
#include "seg071.h"
#include "seg072.h"
#include "seg073.h"
#include "seg074.h"
#include "seg075.h"
#include "seg077.h"
#include "seg078.h"
#include "seg079.h"
#include "seg080.h"
#include "seg081.h"
#include "seg082.h"
#include "seg083.h"
#include "seg084.h"
#include "seg085.h"
#include "seg086.h"
#include "seg087.h"
#include "seg088.h"
#include "seg089.h"
#include "seg090.h"
#include "seg091.h"
#include "seg092.h"
#include "seg095.h"
#include "seg096.h"
#include "seg097.h"
#include "seg103.h"
#include "seg105.h"
#include "seg109.h"
#include "seg113.h"
#include "seg116.h"
#include "seg117.h"

/* ---------- Dungeon ---------- */
static signed int (*const dungeon_handler[15])(void) = {
	DNG01_handler, DNG02_handler, DNG03_handler, DNG04_handler, DNG05_handler,
	DNG06_handler, DNG07_handler, DNG08_handler, DNG09_handler, DNG10_handler,
	DNG11_handler, DNG12_handler, DNG13_handler, DNG14_handler, DNG15_handler
};

static void sk_dungeon_schritt(void)
{
	dungeon_handler[gs_dungeon_id - 1]();
}

/* keine besonderen Truhen in der Goblinhoehle (5) */
static struct struct_chest *sk_truhen(int dungeon)
{
	static struct struct_chest *const truhen[15] = {
		g_dng01_specialchests, g_dng02_specialchests, g_dng03_specialchests, g_dng04_specialchests, NULL,
		g_dng06_specialchests, g_dng07_specialchests, g_dng08_specialchests, g_dng09_specialchests, g_dng10_specialchests,
		g_dng11_specialchests, g_dng12_specialchests, g_dng13_specialchests, g_dng14_specialchests, g_dng15_specialchests
	};
	return truhen[dungeon - 1];
}

static void sk_kampf_einleitung(int fight_id)
{
	switch (gs_dungeon_id) {
		case DUNGEON_ID_VERFALLENE_HERBERGE:		DNG02_fight_intro(fight_id); break;
		case DUNGEON_ID_GOBLINHOEHLE:			DNG05_fight_intro(fight_id); break;
		case DUNGEON_ID_DASPOTASCHATZ:			DNG06_fight_intro(fight_id); break;
		case DUNGEON_ID_KULTSTAETTE_DES_NAMENLOSEN:	DNG09_fight_intro(fight_id); break;
		case DUNGEON_ID_PIRATENHOEHLE:			DNG11_fight_intro(fight_id); break;
		case DUNGEON_ID_ZWERGENFESTE:			DNG12_fight_intro(fight_id); break;
		case DUNGEON_ID_VERLASSENE_MINE:		DNG13_fight_intro(fight_id); break;
		case DUNGEON_ID_ZWINGFESTE:			DNG14_fight_intro(fight_id); break;
	}
}

/* ---------- Orte ---------- */
static uint8_t* g_daspota_locloot_index[18] = {
	gs_daspota_location01_loot,
	gs_daspota_location02_loot,
	gs_daspota_location03_loot,
	gs_daspota_location04_loot,
	gs_daspota_location05_loot,
	gs_daspota_location06_loot,
	gs_daspota_location07_loot,
	gs_daspota_location08_loot,
	NULL,
	gs_daspota_location10_loot,
	NULL,
	gs_daspota_location12_loot,
	gs_daspota_location13_loot,
	gs_daspota_location14_loot,
	NULL,
	gs_daspota_location16_loot,
	NULL,
	gs_daspota_location18_loot
};

/* Daspota: jedes Haus ist ein Gespraech, meist mit Kampf, danach Beute */
signed int enter_location_daspota(void)
{
	signed int map_pos;
	signed int tile_type;
	struct location *locations_tab_ptr;

	if (g_game_state == GAME_STATE_FIGQUIT) {
		return 1;
	}

	map_pos = 256 * gs_x + gs_y;
	locations_tab_ptr = &g_locations_tab[0];
	g_location_market_flag = 0;

	do {

		if (locations_tab_ptr->pos == map_pos) {

			gs_town_typeindex = locations_tab_ptr->typeindex;

			if (locations_tab_ptr->loctype != LOCTYPE_SIGNPOST) {

				GUI_print_loc_line(get_tx(locations_tab_ptr->locdata));

				if (!gs_daspota_fightflags[locations_tab_ptr->locdata]) {

					do_talk(locations_tab_ptr->loctype, locations_tab_ptr->typeindex - 1);

					if (!gs_daspota_fightflags[locations_tab_ptr->locdata]) {

						leave_location();
						return 1;
					}
				}

				draw_main_screen();
				disable_ani();

				load_ani(10);
				GUI_print_loc_line(get_tx(locations_tab_ptr->locdata));
				init_ani(0);

				if (g_daspota_locloot_index[locations_tab_ptr->locdata - 1]) {

					loot_multi_chest(g_daspota_locloot_index[locations_tab_ptr->locdata - 1], get_tx(21)); /* "IN DIESEM HAUS FINDET IHR:" */

				} else {

					do {
						handle_gui_input();

					} while (g_action_id == 0 && g_mouse1_event2 == 0);

					g_mouse1_event2 = 0;
				}

				disable_ani();

				if (locations_tab_ptr->locdata == 6) {
					do_fight(FIGHT_ID_DASP6B);
				} else if (locations_tab_ptr->locdata == 12) {
					do_fight(FIGHT_ID_DASP12B);
				}

				leave_location();

			} else {
				gs_town_loc_type_bak = LOCTYPE_NONE;
				gs_town_loc_type = locations_tab_ptr->loctype;
				gs_town_locdata = locations_tab_ptr->locdata;
			}

			return 1;
		}

		locations_tab_ptr++;

	} while (locations_tab_ptr->pos != -1);

	update_visual_squares();

	/* unprototyped call, see enter_location() */
	if ((tile_type = get_town_tile_type(g_visual_square_vals[1])) >= 2 && tile_type <= 5) {

		gs_town_loc_type_bak = LOCTYPE_NONE;
		gs_town_loc_type = LOCTYPE_CITIZEN;
		gs_town_locdata = 19;
		return 1;
	}

	return 0;
}

static int sk_ort_betreten(int stadt)
{
	return stadt == TOWN_ID_DASPOTA ? enter_location_daspota() : -1;
}

/* Thorwal, Phexcaer und der Einsiedlersee */
static void sk_sondergebaeude(void)
{
	const signed int typeindex = gs_town_typeindex;

	if (gs_town_id == TOWN_ID_THORWAL) {

		load_tx2(typeindex < 41 ? ARCHIVE_FILE_THORWAL1_LTX : ARCHIVE_FILE_THORWAL2_LTX);
		g_textbox_width = 9;

		if (typeindex == 28) {
			THO_hetmann();
		} else if (typeindex == 29) {
			THO_windriders();
		} else if (typeindex == 30) {
			THO_stormchildren();
		} else if (typeindex == 31) {
			THO_garaldsson();
		} else if (typeindex == 32) {
			THO_eisenhof();
		} else if (typeindex == 33) {
			THO_imman();
		} else if (typeindex == 34) {
			THO_botschaft();
		} else if (typeindex == 35) {
			GUI_output(get_tx2(70)); /* "UM ZUM HJALDINGARD-TURM ZU GELANGEN, MÜSSTET IHR EINE NATÜRLICHE BR..." */
		} else if (typeindex == 36) {
			GUI_output(get_tx2(71)); /* "IHR STEHT VOR DER BOTSCHAFT DES ALTEN REICHES, EINEM PRUNKVOLLEN BA..." */
		} else if (typeindex == 37) {
			THO_bank();
		} else if (typeindex == 38) {
			GUI_output(get_tx2(82)); /* "DIES IST DIE STATION DER BEILUNKER REITER. VON HIER AUS KÖNNTET IHR..." */
		} else if (typeindex == 39) {
			GUI_output(get_tx2(83)); /* "IHR STEHT VOR EINEM ETWA DREI STOCKWERKE HOHEN TURM, DER GANZ AUS@D..." */
		} else if (typeindex == 40) {
			GUI_output(get_tx2(84)); /* "DIES IST DER EINGANG ZUR WERFT VON ANSIR ARILSSON, DEM GRÖSSTEN THO..." */
		} else if (typeindex == 41) {
			THO_arsenal();
		} else if (typeindex == 42) {
			THO_magistracy();
		} else if (typeindex == 43) {
			THO_mueller();
		} else if (typeindex == 44) {
			THO_black_finger();
		} else if (typeindex == 45) {
			THO_ugdalf();
		} else if (typeindex == 46) {
			THO_academy();
		} else if (typeindex == 11 || typeindex == 14 || typeindex == 17 || typeindex == 21) {
			THO_tav_inn_combi();
		}

	} else if (gs_town_id == TOWN_ID_PHEXCAER) {

		load_tx2(typeindex <= 3 ? ARCHIVE_FILE_PHEX2_LTX : ARCHIVE_FILE_PHEX1_LTX);
		g_textbox_width = 9;

		if (typeindex == 1) {
			PHX_phextempel();
		} else if (typeindex == 3) {
			PHX_drogentempel();
		} else if (typeindex == 18) {
			PHX_apotheke();
		} else if (typeindex == 20) {
			PHX_healer();
		} else if (typeindex == 23) {
			PHX_bordell();
		} else if (typeindex == 24) {
			PHX_villa_gremob();
		} else if (typeindex == 25) {
			PHX_spielhaus();
		} else if (typeindex == 26) {
			PHX_fuhrhaus();
		} else if (typeindex == 27) {
			PHX_stadthaus();
		}


	} else if (gs_town_id == TOWN_ID_EINSIEDLERSEE) {
		/*  HERMITS LAKE / EINSIEDLERSEE */

		if (typeindex == 1) {
			load_ani(8);
			init_ani(1);
			do_talk(18, 0);
			disable_ani();
		}
	}
}

/* Person ab 0 (INFORMER_ID_*) -> Gespraechsdatei und Gespraechspartner */
static void sk_auskunft(int person)
{
	static const signed char gespraech[INFORMER_ID__END][2] = {
		[INFORMER_ID_JURGE] = { 6, 0 },
		[INFORMER_ID_HJORE] = { 6, 1 },
		[INFORMER_ID_YASMA] = { 7, 0 },
		[INFORMER_ID_UMBRIK] = { 7, 1 },
		[INFORMER_ID_ISLEIF] = { 7, 2 },
		[INFORMER_ID_RAGNA] = { 8, 0 },
		[INFORMER_ID_BEORN] = { 8, 1 },
		[INFORMER_ID_ASGRIMM] = { 10, 1 },
		[INFORMER_ID_ELIANE] = { 9, 0 },
		[INFORMER_ID_OLVIR] = { 10, 0 },
		[INFORMER_ID_SWAFNILD] = { 12, 0 },
		[INFORMER_ID_TREBORN] = { 11, 0 },
		[INFORMER_ID_UNICORN] = { 11, 2 },
		[INFORMER_ID_ALGRID] = { 8, 2 },
		[INFORMER_ID_TIOMAR] = { 9, 1 },
	};

	if (person >= 0 && person < INFORMER_ID__END) {
		do_talk(gespraech[person][0], gespraech[person][1]);
	}
}

/* ---------- Gespraeche ---------- */
char* get_random_known_informer_name(const int informer_id_plus_1)
{
	signed int i;
	signed int counter;

	for (i = counter = 0; i < INFORMER_ID__END; i++) {

		if ((gs_informer_flags[i] != 0) && (informer_id_plus_1 - 1 != i)
			&& (i != INFORMER_ID_OLVIR) && (i != INFORMER_ID_TREBORN) && (i != INFORMER_ID_UNICORN)) {

			counter++;
		}
	}

	if (counter == 0) {
		return get_random_unknown_informer_name(informer_id_plus_1);
	} else {

		do {
			i = random_schick(INFORMER_ID__END);
			/* TODO: i is in {1, 15} but {0, 14} would be more readable */

		} while ((i == (INFORMER_ID_OLVIR+1)) || (i == (INFORMER_ID_TREBORN+1)) || (i == (INFORMER_ID_UNICORN+1))
				|| !gs_informer_flags[i - 1] || (i == informer_id_plus_1));

		return get_ttx(656 + 1 + i);
	}
}

char* get_random_unknown_informer_name(const int informer_id_plus_1)
{
	signed int i;
	signed int counter;

	for (i = counter = 0; i < INFORMER_ID__END; i++) {

		if (!gs_informer_flags[i] && (informer_id_plus_1 - 1 != i)
			&& (i != INFORMER_ID_OLVIR) && (i != INFORMER_ID_TREBORN) && (i != INFORMER_ID_UNICORN)) {

			counter++;
		}
	}

	if (counter == 0) {
		return get_random_known_informer_name(informer_id_plus_1);
	} else {

		do {
			i = random_schick(INFORMER_ID__END);
			/* TODO: i is in {1, 15} but {0, 14} would be more readable */

		} while ((i == (INFORMER_ID_OLVIR+1)) || (i == (INFORMER_ID_TREBORN+1)) || (i == (INFORMER_ID_UNICORN+1))
			       || gs_informer_flags[i - 1] || i == informer_id_plus_1);

		gs_informer_flags[i - 1] = 1;

		return get_ttx(656 + 1 + i);
	}
}

/* Platzhalter in den Gespraechstexten fuellen */
static int sk_gespraech_text(char *dst, char *fmt, int gespraech, int person, int txt_id)
{
	struct struct_hero *hero;

	if (g_tlk_id == 11) {
		if (g_dialog_informer == 2) {

			if (txt_id == 12 || txt_id == 16 || txt_id == 17 ||
				txt_id == 18 || txt_id == 20 || txt_id == 21 ||
				txt_id == 22 || txt_id == 25 || txt_id == 26 ||
				txt_id == 27 || txt_id == 28)
			{
				sprintf(dst, fmt,
					((struct struct_hero*)gs_unicorn_hero_ptr)->alias,
					GUI_get_personal_pronoun(((struct struct_hero*)gs_unicorn_hero_ptr)->sex, GRAMMAR_CASE_1ST),
					GUI_get_personal_pronoun(((struct struct_hero*)gs_unicorn_hero_ptr)->sex, GRAMMAR_CASE_2ND));

			} else if (txt_id == 19) {

				sprintf(dst, fmt,
					((struct struct_hero*)gs_unicorn_hero_ptr)->alias,
					((struct struct_hero*)gs_unicorn_hero_ptr)->alias);

			} else if (txt_id == 23) {

				/* Fehler im Original: der Text hat drei Platzhalter, das mittlere Fuerwort im ersten Fall fehlte */
				sprintf(dst, fmt,
					((struct struct_hero*)gs_unicorn_hero_ptr)->alias,
					GUI_get_personal_pronoun(((struct struct_hero*)gs_unicorn_hero_ptr)->sex, GRAMMAR_CASE_1ST),
					GUI_get_personal_pronoun(((struct struct_hero*)gs_unicorn_hero_ptr)->sex, GRAMMAR_CASE_4TH));
			} else if (txt_id == 29) {

				sprintf(dst, fmt,
					((struct struct_hero*)gs_unicorn_hero_ptr)->alias,
					GUI_get_definite_article(((struct struct_hero*)gs_unicorn_hero_ptr)->sex, GRAMMAR_CASE_1ST),
					GUI_get_personal_pronoun(((struct struct_hero*)gs_unicorn_hero_ptr)->sex, GRAMMAR_CASE_2ND),
					GUI_get_personal_pronoun(((struct struct_hero*)gs_unicorn_hero_ptr)->sex, GRAMMAR_CASE_4TH));

			} else if (txt_id == 30) {

				sprintf(dst, fmt,
					((struct struct_hero*)gs_unicorn_hero_ptr)->alias,
					GUI_get_personal_pronoun(((struct struct_hero*)gs_unicorn_hero_ptr)->sex, GRAMMAR_CASE_2ND),
					GUI_get_personal_pronoun(((struct struct_hero*)gs_unicorn_hero_ptr)->sex, GRAMMAR_CASE_4TH));

			} else if (txt_id == 31) {

				sprintf(dst, fmt,
					GUI_get_personal_pronoun(((struct struct_hero*)gs_unicorn_hero_ptr)->sex, GRAMMAR_CASE_3RD));

			} else if (txt_id == 32) {

				sprintf(dst, fmt,
					((struct struct_hero*)gs_unicorn_hero_ptr)->alias,
					GUI_get_personal_pronoun(((struct struct_hero*)gs_unicorn_hero_ptr)->sex, GRAMMAR_CASE_1ST),
					((struct struct_hero*)gs_unicorn_hero_ptr)->alias);

			} else {
				strcpy(dst, fmt);
			}
		} else {
			strcpy(dst, fmt);
		}
	} else {

		if (g_tlk_id == 9 && g_dialog_informer == 1) {

			if (txt_id == 21) {

				sprintf(dst, fmt, get_ttx(658)); /* "VIELLEICHT FRAGT IHR MAL BEI JURGE TORFFINSSON IN SKJAL NACH, DAS I..." */

			} else if (txt_id == 22) {

				sprintf(dst, fmt, get_ttx(662)); /* "ISLEIF OLGARDSSON, DER IST EIN GROSSENKEL VOM GUTEN ALTEN HYGGELIK,..." */

			} else if (txt_id == 23) {

				sprintf(dst, fmt, get_ttx(661)); /* "IN ORVIL GIBT ES EINEN DRUIDEN, UMBRIK SIEBENSTEIN. DER KENNT JEDE..." */

			} else if (txt_id == 29) {

				hero = get_hero(gs_tiomar_drinkmate);

				sprintf(dst, fmt, hero->alias, GUI_get_personal_pronoun(hero->sex, GRAMMAR_CASE_1ST));

			} else {

				strcpy(dst, fmt);

			}
		} else if (g_tlk_id == 7 && g_dialog_informer == 2) {

			if (txt_id == 19) {

				sprintf(dst, fmt, get_random_known_informer_name(INFORMER_ID_ISLEIF+1));

			} else if (txt_id == 20) {

				sprintf(dst, fmt, get_random_unknown_informer_name(INFORMER_ID_ISLEIF+1));

			} else {

				strcpy(dst, fmt);

			}

		} else if (g_tlk_id == 6 && g_dialog_informer == 0) {

			if (txt_id == 35 || txt_id == 36) {

				sprintf(dst, fmt, get_random_unknown_informer_name(INFORMER_ID_JURGE+1));

			} else if (txt_id == 34) {

				sprintf(dst, fmt, get_random_known_informer_name(INFORMER_ID_JURGE+1));

			} else {

				strcpy(dst, fmt);
			}

		} else if (g_tlk_id == 12) {

			if (g_dialog_informer == 0) {

				hero = get_first_hero_available_in_group();

				if (!txt_id || txt_id == 18) {

					sprintf(dst, fmt, hero->alias);

				} else if (txt_id == 28) {

					sprintf(dst, fmt, get_ttx(663)); /* "FRAGT MAL BEI RAGNA FIRUNJASDOTTER IN VIDSAND NACH. IHR ONKEL WAR E..." */

				} else if (txt_id == 29) {

					sprintf(dst, fmt, get_ttx(664)); /* "ES GIBT EINEN GROSSENKEL VON HYGGELIK, DER WOHNT IN ANGBODIRTAL, WI..." */

				} else if (txt_id == 30) {

					sprintf(dst, fmt, get_ttx(672)); /* "IN BRENDHIL GIBT ES EINEN, DER HEISST TIOMAR SWAFNILDSSON, ICH GLAU..." */

				} else if (txt_id == 38) {

					sprintf(dst, fmt, get_ttx(235 + gs_swafnild_tp4)); /* TEXT.LTX 236..287: Ortsname */

				} else if (txt_id == 49) {

					sprintf(dst, fmt, get_ttx(235 + gs_swafnild_tp4)); /* TEXT.LTX 236..287: Ortsname */

					gs_town_id = gs_swafnild_tp4;

					gs_x_bak = (gs_swafnild_tp4 == 35 ? 10 : (gs_swafnild_tp4 == 32 ? 2 : 7));
					gs_y_bak = (gs_swafnild_tp4 == 35 ? 2 : (gs_swafnild_tp4 == 32 ? 14 : 3));

				} else if (txt_id == 52) {

					sprintf(dst, fmt,
						get_ttx(235 + gs_swafnild_tp1), /* TEXT.LTX 236..287: Ortsname */
						get_ttx(235 + gs_swafnild_tp2), /* TEXT.LTX 236..287: Ortsname */
						get_ttx(235 + gs_swafnild_tp3)); /* TEXT.LTX 236..287: Ortsname */

				} else if (txt_id == 59) {

					sprintf(dst, fmt, get_ttx(235 + ( /* TEXT.LTX 236..287: Ortsname */
					    gs_swafnild_destination == 1 ? gs_swafnild_tp1 :
					    (gs_swafnild_destination == 2 ? gs_swafnild_tp2 : gs_swafnild_tp3))));

				} else {
					strcpy(dst, fmt);
				}

			} else if (g_dialog_informer == 1) {

				if (!txt_id || txt_id == 3 || txt_id == 4) {

					sprintf(dst, fmt,
						((struct struct_hero*)gs_unicorn_hero_ptr)->alias,
						(GUI_get_personal_pronoun(((struct struct_hero*)gs_unicorn_hero_ptr)->sex, GRAMMAR_CASE_1ST)));

				} else if (txt_id == 5) {

					sprintf(dst, fmt,
						(GUI_get_personal_pronoun(((struct struct_hero*)gs_unicorn_hero_ptr)->sex, GRAMMAR_CASE_1ST)),
						((struct struct_hero*)gs_unicorn_hero_ptr)->alias);

				} else if (txt_id == 6) {

					sprintf(dst, fmt,
						((struct struct_hero*)gs_unicorn_hero_ptr)->alias,
						GUI_get_personal_pronoun(((struct struct_hero*)gs_unicorn_hero_ptr)->sex, GRAMMAR_CASE_2ND),
						((struct struct_hero*)gs_unicorn_hero_ptr)->alias);

				} else if (txt_id == 8) {

					sprintf(dst, fmt,
						((struct struct_hero*)gs_unicorn_hero_ptr)->alias,
						((struct struct_hero*)gs_unicorn_hero_ptr)->alias);

				} else {
					strcpy(dst, fmt);
				}

			}
		} else if (g_tlk_id == 10 && g_dialog_informer == 0) {

			if (txt_id == 18) {

				sprintf(dst, fmt, get_random_unknown_informer_name(INFORMER_ID_OLVIR+1));

			} else if (txt_id == 29) {

				sprintf(dst, fmt, get_random_known_informer_name(INFORMER_ID_OLVIR+1));

			} else {

				strcpy(dst, fmt);
			}

		} else if (g_tlk_id == 17) {


			hero = get_first_hero_available_in_group();

			if (!txt_id || txt_id == 2 || txt_id == 25 || txt_id == 31 ||
				txt_id == 32 || txt_id == 60 || txt_id == 78 || txt_id == 87)
			{
				sprintf(dst, fmt, hero->alias);

			} else if (txt_id == 13 || txt_id == 19 || txt_id == 88 || txt_id == 24) {

				sprintf(dst, fmt, hero->alias,
					GUI_get_personal_pronoun(hero->sex, GRAMMAR_CASE_1ST),
					GUI_get_personal_pronoun(hero->sex, GRAMMAR_CASE_1ST));

			} else if (txt_id == 14 || txt_id == 15 || txt_id == 76) {

				sprintf(dst, fmt, gs_ruin_hero->alias,
					GUI_get_personal_pronoun(gs_ruin_hero->sex, GRAMMAR_CASE_1ST));

			} else if (txt_id == 26 || txt_id == 65) {

				sprintf(dst, fmt, hero->alias,
					GUI_get_personal_pronoun(hero->sex, GRAMMAR_CASE_1ST),
					GUI_get_personal_pronoun(hero->sex, GRAMMAR_CASE_4TH),
					GUI_get_personal_pronoun(hero->sex, GRAMMAR_CASE_2ND));

			} else {

				strcpy(dst, fmt);

			}

		} else if (g_tlk_id == 0) {

			if (txt_id == 40 || txt_id == 41 || txt_id == 43) {
#if !defined(__BORLANDC__)
				gs_random_tlk_hero = get_hero(get_random_hero());
#endif

				sprintf(dst, fmt, gs_random_tlk_hero->alias,
					GUI_get_personal_pronoun(gs_random_tlk_hero->sex, GRAMMAR_CASE_1ST),
					GUI_get_personal_pronoun(gs_random_tlk_hero->sex, GRAMMAR_CASE_4TH));
			} else {

				strcpy(dst, fmt);
			}
		} else {
			strcpy(dst, fmt);
		}
	}
	return 1;
}

void TLK_eremit(const signed int state)
{
	if (!state) {

		g_dialog_next_state = (gs_hermit_visited ? 1 : 2);

	} else if (state == 6) {

		signed int i;
		struct struct_hero *hero = get_hero(0);

		/* REMARK: all hero slots, without checking type or group */
		for (i = 0 ; i <= 6; i++, hero++) {

			/* remove hunger and thirst */
			hero->hunger = hero->thirst = 0;

			/* heal all wounds */
			add_hero_le(hero, hero->le_max);
		}

	} else if (state == 10) {

		/* group learns about two places to rest */
		gs_tevent137_flag = gs_tevent134_flag = 1;

	} else if (state == 13) {

		gs_hermit_visited = 1;

	} else if (state == 14) {

		timewarp(MINUTES(30));
	}
}

/* Daspota: Person -> Haus. Der Kampf beginnt in bestimmten Zustaenden des Gespraechs und nur, bis er gewonnen ist. */
static const struct { signed char gespraech, person, zustand[3], haus; signed short kampf; } daspota_kaempfe[] = {
	{ 3, 1, { 1, -1, -1 }, 2, FIGHT_ID_DASP2 },
	{ 3, 2, { 4, 6, -1 }, 3, FIGHT_ID_DASP3 },
	{ 3, 3, { 4, -1, -1 }, 4, FIGHT_ID_DASP4 },
	{ 3, 4, { 1, 4, 7 }, 5, FIGHT_ID_DASP5 },
	{ 3, 5, { 4, 5, -1 }, 6, FIGHT_ID_DASP6A },
	{ 3, 6, { 1, 4, 7 }, 7, FIGHT_ID_DASP7 },
	{ 4, 0, { 4, -1, -1 }, 8, FIGHT_ID_DASP8 },
	{ 4, 1, { 1, -1, -1 }, 9, FIGHT_ID_DASP9 },
	{ 4, 2, { 1, -1, -1 }, 10, FIGHT_ID_DASP10 },
	{ 4, 3, { 4, -1, -1 }, 11, FIGHT_ID_DASP11 },
	{ 4, 4, { 1, -1, -1 }, 12, FIGHT_ID_DASP12A },
	{ 4, 5, { 5, -1, -1 }, 13, FIGHT_ID_DASP13 },
	{ 4, 6, { 1, -1, -1 }, 14, FIGHT_ID_DASP14 },
	{ 5, 0, { 4, 6, -1 }, 16, FIGHT_ID_DASP16 },
	{ 5, 1, { 4, 5, 6 }, 17, FIGHT_ID_DASP17 },
	{ 5, 2, { 6, 7, -1 }, 18, FIGHT_ID_DASP18 },
};

static void daspota_gespraech(int gespraech, int person, int zustand)
{
	unsigned int i, k;

	/* Haus 1: erst ein Scharmuetzel vor der Tuer, dann auf Wunsch der Kampf im Haus */
	if (gespraech == 3 && person == 0) {
		if (zustand >= 1 && zustand <= 3 && !gs_daspota_fightflags[1]) {
			g_fig_discard = 1;
			if (!do_fight(FIGHT_ID_DASP1A) && GUI_bool(get_tx(22))) {
				g_fig_discard = 0;
				if (!do_fight(FIGHT_ID_DASP1B)) {
					gs_daspota_fightflags[1] = 1;
				}
			}
			g_fig_discard = 0;
		}
		return;
	}
	for (i = 0; i < sizeof(daspota_kaempfe) / sizeof(daspota_kaempfe[0]); i++) {
		if (daspota_kaempfe[i].gespraech != gespraech || daspota_kaempfe[i].person != person) continue;
		for (k = 0; k < 3; k++) {
			if (daspota_kaempfe[i].zustand[k] == zustand && !gs_daspota_fightflags[daspota_kaempfe[i].haus]) {
				if (!do_fight(daspota_kaempfe[i].kampf)) {
					gs_daspota_fightflags[daspota_kaempfe[i].haus] = 1;
				}
				return;
			}
		}
	}
}

static void sk_gespraech_schritt(int gespraech, int person, int zustand)
{
	switch (gespraech) {
		case 0:  TLK_old_woman(zustand); break;				/* F092.TLK */
		case 3:
		case 4:
		case 5:  daspota_gespraech(gespraech, person, zustand); break;	/* DASPOTA1-3.TLK */
		case 6:  INF_jurge_hjore(person, zustand); break;		/* INFO1-7.TLK */
		case 7:  INF_yasma_umbrik_isleif(person, zustand); break;
		case 8:  INF_ragna_beorn_algrid(person, zustand); break;
		case 9:  INF_eliane_tiomar(person, zustand); break;
		case 10: INF_olvir_asgrimm(person, zustand); break;
		case 11: INF_treborn_unicorn(person, zustand); break;
		case 12: INF_swafnild_unicorn(person, zustand); break;
		case 17: TLK_way_to_ruin(zustand); break;			/* F115.TLK */
		case 18: TLK_eremit(zustand); break;				/* EREMIT.TLK */
	}
}

/* ---------- Reise ---------- */
static void sk_reiseereignis(int nummer)
{
#if FIX_0464
	if (nummer == 146) { gs_travel_route_ptr = &g_land_routes[LROUTE_ID_OBERORKE_FELSTEYN - 1]; nummer = 71; }	/* Kraeuterplatz als eigene Nummer, wie im Skript. Auf dem Weg selbst prueft tevent_071 (seg112.c) */
#endif
	TRV_event(nummer);
}
static void sk_reise_begegnung(int landweg) { journey_random_encounter(landweg); }

static void sk_seeereignis(int art)
{
	if (art == SEE_KRAKE) {
		octopus_attack();
	} else if (art == SEE_PIRATEN) {
		pirates_attack();
	}
}

/* Traviatempel in Thorwal, 17. Praios 15 Hal, 8 Uhr */
static const struct spielbeginn beginn = { TOWN_ID_THORWAL, LOCTYPE_TEMPLE, 1, 9, 8, 9, 9, NORTH, 8, 4, 17, 1, 15 };

const struct abenteuer abenteuer_schicksalsklinge = {
	.name = "Die Schicksalsklinge",
	.dungeon_schritt = sk_dungeon_schritt,
	.truhen = sk_truhen,
	.kampf_einleitung = sk_kampf_einleitung,
	.ort_betreten = sk_ort_betreten,
	.sondergebaeude = sk_sondergebaeude,
	.auskunft = sk_auskunft,
	.gespraech_schritt = sk_gespraech_schritt,
	.gespraech_text = sk_gespraech_text,
	.kneipe_geruecht = get_tavern_gossip,
	.kneipe_zechkumpan = get_drinkmate,
	.kneipe_auftrag = tavern_quest_infos,
	.kneipe_folgen = tavern_follow_informer,
	.reiseereignis = sk_reiseereignis,
	.reise_begegnung = sk_reise_begegnung,
	.reise_kampf = do_wild8_fight,
	.seeereignis = sk_seeereignis,
	.beginn = &beginn,
	.wegweiser = sk_wegweiser,
	.haefen = sk_haefen,
	.schatzkarte = show_treasure_map,
	.zeit_tick = sk_zeit_tick,
	.zeit_5min = sk_zeit_5min,
	.zeit_stunde = sk_zeit_stunde,
	.zeit_tag = sk_zeit_tag,
	.zeit_monat = sk_zeit_monat,
	.kampf_merkmale = sk_kampf_merkmale,
	.lagerkampf = sk_lagerkampf,
	.kampf_ausfall = sk_kampf_ausfall,
	.kampf_runde = sk_kampf_runde,
	.kampf_gegner_neu = sk_kampf_gegner_neu,
	.kampf_gegnerzug = sk_kampf_gegnerzug,
	.kampf_gegner_tot = sk_kampf_gegner_tot,
	.kampf_vorteil = sk_kampf_vorteil,
	.kampf_waffenbonus = sk_kampf_waffenbonus,
	.gegner_harmlos = sk_gegner_harmlos,
	.nsc_kampfzug = sk_nsc_kampfzug,
	.stadt_merkmale = sk_stadt_merkmale,
	.feldart = sk_feldart,
	.wunder_bonus = sk_wunder_bonus,
	.schmied_anfang = sk_schmied_anfang,
	.schmied_schritt = sk_schmied_schritt,
	.schmied_zu = sk_schmied_zu,
	.feilschen_bonus = sk_feilschen_bonus,
	.nsc_treffen = sk_nsc_treffen,
	.nsc_abschied = sk_nsc_abschied,
	.dungeon = sk_dungeon,
	.dungeon_betreten = sk_dungeon_betreten,
	.dungeon_verlassen = sk_dungeon_verlassen,
	.dungeon_untergang = sk_dungeon_untergang,
	.tuer = sk_tuer,
	.gruppen_vereinen = sk_gruppen_vereinen,
	.hebel_da = sk_hebel_da,
	.hebel = sk_hebel,
	.gegenstand_abgelegt = sk_gegenstand_abgelegt,
	.gegenstand_benutzt = sk_gegenstand_benutzt,
	.weg_gesperrt = sk_weg_gesperrt,
	.weg_vorstrecke = sk_weg_vorstrecke,
	.weg_umkehr = sk_weg_umkehr,
	.weg_abzweig = sk_weg_abzweig,
	.reise_tag = sk_reise_tag,
	.reise_treffen = sk_reise_treffen,
	.hafen_nummer = sk_hafen_nummer,
	.hafen_betreten = sk_hafen_betreten,
	.seereise_beginn = sk_seereise_beginn,
	.seereise_treffen = sk_seereise_treffen,
};
