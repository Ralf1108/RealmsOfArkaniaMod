/* Einstiege ins Abenteuer. Jede Art wird erst eingerichtet (vorbereiten=1, ohne Protokoll), dann ausgefuehrt.
 * Rueckgabe 0 beim Vorbereiten: diesen Fall gibt es nicht. Neue Einstiege hinten anfuegen, Nummern stehen in pruefe.mjs. */
enum { E_FELD, E_TRUHE, E_REISE, E_GEBAEUDE, E_AUSKUNFT, E_GESPRAECH, E_DASPOTA, E_KAMPFTEXT, E_GEGENSTAND, E_STUNDEN, E_KNEIPE, E_NSC, E_BETRETEN, E_BEGEGNUNG, E_SONDER };

typedef signed int (*feld_func)(void);
static const feld_func feld_funktionen[15] = { DNG01_handler, DNG02_handler, DNG03_handler, DNG04_handler, DNG05_handler, DNG06_handler, DNG07_handler,
	DNG08_handler, DNG09_handler, DNG10_handler, DNG11_handler, DNG12_handler, DNG13_handler, DNG14_handler, DNG15_handler };

static void im_dungeon(int dungeon, int pos)
{
	gs_town_id = gs_town_loc_type = 0; gs_dungeon_id = dungeon; gs_dungeon_level = pos >> 8;
	gs_x = pos & 15; gs_y = (pos >> 4) & 15; gs_viewdir = wuerfel(4); gs_dng_pos_bak = wuerfel(8) ? -1 : DNG_POS(gs_dungeon_level, gs_x, gs_y);
	gs_travel_destination_town_id = 1; gs_journey_destination_town_id = 5; gs_travel_destination_x = 3; gs_travel_destination_y = 4;
	load_area_description(1); load_dungeon_ddt();
	update_visual_squares();
	load_tx(ARCHIVE_FILE_DNGS_DTX + dungeon);
	g_dng_loaded_dungeon_id = dungeon; g_area_prepared = AREA_TYPE_DUNGEON;
}
static void in_ort(int ort)
{
	gs_dungeon_id = 0; gs_dungeon_level = 0; gs_town_id = ort; gs_town_loc_type = 0; gs_viewdir = wuerfel(4);
	load_area_description(1); load_tx(ARCHIVE_FILE_CITY_LTX + ort);
	g_town_loaded_town_id = ort; g_area_prepared = AREA_TYPE_TOWN;
}
static int truhe_auf(int dungeon, int pos)
{
	static struct struct_chest *const tab[15] = { g_dng01_specialchests, g_dng02_specialchests, g_dng03_specialchests, g_dng04_specialchests, NULL, g_dng06_specialchests,
		g_dng07_specialchests, g_dng08_specialchests, g_dng09_specialchests, g_dng10_specialchests, g_dng11_specialchests, g_dng12_specialchests, g_dng13_specialchests, g_dng14_specialchests, g_dng15_specialchests };
	struct struct_chest *c = tab[dungeon - 1];
	if (c) for (; c->pos != -1; c++) if (c->pos == pos) return 1;
	return 0;
}
typedef void (*sonder_func)(void);
static const sonder_func sonder[] = { octopus_attack, pirates_attack, do_wild8_fight, hunt_karen, hunt_wildboar, hunt_cavebear, hunt_viper, hunt_bison, hunt_rhino, search_ruin1, DNG15_riddle };
static int einstieg(int art, int a, int b, int vorbereiten)
{
	switch (art) {
	case E_FELD: if (vorbereiten) { im_dungeon(a, b); return (g_dng_map[b & 255] >> 4) != DNG_TILE_WALL; } else feld_funktionen[a - 1](); break;
	case E_TRUHE: /* jede zweite Saat: Truhe ist schon offen, dann zaehlt nur der Inhalt */
		if (vorbereiten) { im_dungeon(a, b); if (!truhe_auf(a, DNG_POS(gs_dungeon_level, gs_x, gs_y))) return 0; if (wuerfel(2)) g_dng_map[b & 255] |= 2; else g_dng_map[b & 255] &= ~2; }
		else loot_special_chest(0);
		break;
	case E_REISE: if (vorbereiten) { in_ort(1); gs_town_id = 0; gs_show_travel_map = 1; } else TRV_event(a); break;
	case E_GEBAEUDE: if (vorbereiten) { in_ort(a); gs_town_loc_type = LOCTYPE_SPECIAL; gs_town_typeindex = b; } else do_special_buildings(); break;
	case E_AUSKUNFT: if (vorbereiten) { in_ort(1); gs_town_loc_type = LOCTYPE_INFORMER; gs_town_typeindex = a; } else do_informer(); break;
	case E_GESPRAECH: if (vorbereiten) in_ort(1); else do_talk(a, b); break;
	case E_DASPOTA:
		if (vorbereiten) { in_ort(TOWN_ID_DASPOTA); if (a >= 150 || g_locations_tab[a].pos == -1) return 0; gs_x = (g_locations_tab[a].pos >> 8) & 255; gs_y = g_locations_tab[a].pos & 255; }
		else enter_location_daspota();
		break;
	case E_KAMPFTEXT: if (vorbereiten) im_dungeon(a, 0); else GUI_print_fight_intro_msg(b); break;
	case E_GEGENSTAND:
		if (vorbereiten) { if (b) im_dungeon(b, 0); else in_ort(1); memset(&get_hero(0)->inventory[7], 0, sizeof(struct inventory)); get_hero(0)->inventory[7].item_id = a; get_hero(0)->inventory[7].quantity = 2; }
		else use_item(7, 0);
		break;
	case E_STUNDEN: if (vorbereiten) im_dungeon(a, 0); else timewarp(HOURS(b)); break;
	case E_KNEIPE: if (vorbereiten) { in_ort(a); gs_town_loc_type = LOCTYPE_TAVERN; gs_town_typeindex = b; } else talk_tavern(); break;
	case E_NSC: if (vorbereiten) in_ort(a); else npc_meetings(b); break;
	case E_BETRETEN: if (vorbereiten) in_ort(1); else DNG_enter_dungeon(a); break;
	case E_BEGEGNUNG: if (vorbereiten) { in_ort(1); gs_town_id = 0; } else journey_random_encounter(a); break;
	case E_SONDER:
		if (vorbereiten) { if (sonder[a] == DNG15_riddle) im_dungeon(15, 256 + 16 * (b ? 5 : 1) + 8); else { in_ort(1); gs_town_id = 0; TRV_load_textfile(1); } }
		else sonder[a]();
		break;
	default: return 0;
	}
	return 1;
}
