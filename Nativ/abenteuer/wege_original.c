/*
 * wege_original.c - die Listen verbundener Land- und Seewege aus der Spieldatei des Spielers, nach Nummer
 */
#include "v302de.h"
#include "abenteuer.h"
#include "skript_abenteuer.h"

extern int8_t g_harbors_linked_sea_routes_01[6];
extern int8_t g_harbors_linked_sea_routes_02[3];
extern int8_t g_harbors_linked_sea_routes_03[4];
extern int8_t g_harbors_linked_sea_routes_04[4];
extern int8_t g_harbors_linked_sea_routes_05[4];
extern int8_t g_harbors_linked_sea_routes_06[4];
extern int8_t g_harbors_linked_sea_routes_07[2];
extern int8_t g_harbors_linked_sea_routes_08[8];
extern int8_t g_harbors_linked_sea_routes_09[5];
extern int8_t g_harbors_linked_sea_routes_10[7];
extern int8_t g_harbors_linked_sea_routes_11[3];
extern int8_t g_harbors_linked_sea_routes_12[5];
extern int8_t g_harbors_linked_sea_routes_13[4];
extern int8_t g_harbors_linked_sea_routes_14[3];
extern int8_t g_harbors_linked_sea_routes_15[7];
extern int8_t g_harbors_linked_sea_routes_16[6];
extern int8_t g_harbors_linked_sea_routes_17[4];
extern int8_t g_harbors_linked_sea_routes_18[9];
extern int8_t g_harbors_linked_sea_routes_19[3];
extern int8_t g_harbors_linked_sea_routes_20[5];
extern int8_t g_harbors_linked_sea_routes_21[3];
extern int8_t g_harbors_linked_sea_routes_22[4];
extern int8_t g_harbors_linked_sea_routes_23[3];
extern int8_t g_harbors_linked_sea_routes_24[6];
extern int8_t g_harbors_linked_sea_routes_25[3];
extern int8_t g_signposts_linked_lroute_001[2];
extern int8_t g_signposts_linked_lroute_002[2];
extern int8_t g_signposts_linked_lroute_003[2];
extern int8_t g_signposts_linked_lroute_004[2];
extern int8_t g_signposts_linked_lroute_005[3];
extern int8_t g_signposts_linked_lroute_006[2];
extern int8_t g_signposts_linked_lroute_007[2];
extern int8_t g_signposts_linked_lroute_008[2];
extern int8_t g_signposts_linked_lroute_009[2];
extern int8_t g_signposts_linked_lroute_010[2];
extern int8_t g_signposts_linked_lroute_011[2];
extern int8_t g_signposts_linked_lroute_012[2];
extern int8_t g_signposts_linked_lroute_013[2];
extern int8_t g_signposts_linked_lroute_014[2];
extern int8_t g_signposts_linked_lroute_015[2];
extern int8_t g_signposts_linked_lroute_016[2];
extern int8_t g_signposts_linked_lroute_017[2];
extern int8_t g_signposts_linked_lroute_018[2];
extern int8_t g_signposts_linked_lroute_019[2];
extern int8_t g_signposts_linked_lroute_020[2];
extern int8_t g_signposts_linked_lroute_021[2];
extern int8_t g_signposts_linked_lroute_022[2];
extern int8_t g_signposts_linked_lroute_023[2];
extern int8_t g_signposts_linked_lroute_024[2];
extern int8_t g_signposts_linked_lroute_025[2];
extern int8_t g_signposts_linked_lroute_026[2];
extern int8_t g_signposts_linked_lroute_027[2];
extern int8_t g_signposts_linked_lroute_028[2];
extern int8_t g_signposts_linked_lroute_029[2];
extern int8_t g_signposts_linked_lroute_030[2];
extern int8_t g_signposts_linked_lroute_031[2];
extern int8_t g_signposts_linked_lroute_032[2];
extern int8_t g_signposts_linked_lroute_033[2];
extern int8_t g_signposts_linked_lroute_034[2];
extern int8_t g_signposts_linked_lroute_035[2];
extern int8_t g_signposts_linked_lroute_036[2];
extern int8_t g_signposts_linked_lroute_037[2];
extern int8_t g_signposts_linked_lroute_038[2];
extern int8_t g_signposts_linked_lroute_039[2];
extern int8_t g_signposts_linked_lroute_040[2];
extern int8_t g_signposts_linked_lroute_041[2];
extern int8_t g_signposts_linked_lroute_042[2];
extern int8_t g_signposts_linked_lroute_043[2];
extern int8_t g_signposts_linked_lroute_044[2];
extern int8_t g_signposts_linked_lroute_045[2];
extern int8_t g_signposts_linked_lroute_046[2];
extern int8_t g_signposts_linked_lroute_047[2];
extern int8_t g_signposts_linked_lroute_048[6];
extern int8_t g_signposts_linked_lroute_049[2];
extern int8_t g_signposts_linked_lroute_050[2];
extern int8_t g_signposts_linked_lroute_051[2];
extern int8_t g_signposts_linked_lroute_052[2];
extern int8_t g_signposts_linked_lroute_053[2];
extern int8_t g_signposts_linked_lroute_054[2];
extern int8_t g_signposts_linked_lroute_055[2];
extern int8_t g_signposts_linked_lroute_056[2];
extern int8_t g_signposts_linked_lroute_057[2];
extern int8_t g_signposts_linked_lroute_058[3];
extern int8_t g_signposts_linked_lroute_059[2];
extern int8_t g_signposts_linked_lroute_060[2];
extern int8_t g_signposts_linked_lroute_061[3];
extern int8_t g_signposts_linked_lroute_062[3];
extern int8_t g_signposts_linked_lroute_063[2];
extern int8_t g_signposts_linked_lroute_064[3];
extern int8_t g_signposts_linked_lroute_065[2];
extern int8_t g_signposts_linked_lroute_066[2];
extern int8_t g_signposts_linked_lroute_067[2];
extern int8_t g_signposts_linked_lroute_068[2];
extern int8_t g_signposts_linked_lroute_069[2];
extern int8_t g_signposts_linked_lroute_070[2];
extern int8_t g_signposts_linked_lroute_071[2];
extern int8_t g_signposts_linked_lroute_072[2];
extern int8_t g_signposts_linked_lroute_073[2];
extern int8_t g_signposts_linked_lroute_074[2];
extern int8_t g_signposts_linked_lroute_075[2];
extern int8_t g_signposts_linked_lroute_076[2];
extern int8_t g_signposts_linked_lroute_077[2];
extern int8_t g_signposts_linked_lroute_078[2];
extern int8_t g_signposts_linked_lroute_079[2];
extern int8_t g_signposts_linked_lroute_080[2];
extern int8_t g_signposts_linked_lroute_081[2];
extern int8_t g_signposts_linked_lroute_082[2];
extern int8_t g_signposts_linked_lroute_083[2];
extern int8_t g_signposts_linked_lroute_084[2];
extern int8_t g_signposts_linked_lroute_085[2];
extern int8_t g_signposts_linked_lroute_086[2];
extern int8_t g_signposts_linked_lroute_087[2];
extern int8_t g_signposts_linked_lroute_088[2];
extern int8_t g_signposts_linked_lroute_089[2];
extern int8_t g_signposts_linked_lroute_090[2];
extern int8_t g_signposts_linked_lroute_091[2];
extern int8_t g_signposts_linked_lroute_092[2];
extern int8_t g_signposts_linked_lroute_093[2];
extern int8_t g_signposts_linked_lroute_094[2];
extern int8_t g_signposts_linked_lroute_095[2];
extern int8_t g_signposts_linked_lroute_096[2];
extern int8_t g_signposts_linked_lroute_097[2];
extern int8_t g_signposts_linked_lroute_098[2];
extern int8_t g_signposts_linked_lroute_099[2];
extern int8_t g_signposts_linked_lroute_100[2];
extern int8_t g_signposts_linked_lroute_101[2];
extern int8_t g_signposts_linked_lroute_102[2];
extern int8_t g_signposts_linked_lroute_103[2];
extern int8_t g_signposts_linked_lroute_104[2];
extern int8_t g_signposts_linked_lroute_105[2];

uint8_t *wege_original(int hafen, int nr)
{
	static int8_t *const haefen[] = {
		g_harbors_linked_sea_routes_01, g_harbors_linked_sea_routes_02, g_harbors_linked_sea_routes_03, g_harbors_linked_sea_routes_04,
		g_harbors_linked_sea_routes_05, g_harbors_linked_sea_routes_06, g_harbors_linked_sea_routes_07, g_harbors_linked_sea_routes_08,
		g_harbors_linked_sea_routes_09, g_harbors_linked_sea_routes_10, g_harbors_linked_sea_routes_11, g_harbors_linked_sea_routes_12,
		g_harbors_linked_sea_routes_13, g_harbors_linked_sea_routes_14, g_harbors_linked_sea_routes_15, g_harbors_linked_sea_routes_16,
		g_harbors_linked_sea_routes_17, g_harbors_linked_sea_routes_18, g_harbors_linked_sea_routes_19, g_harbors_linked_sea_routes_20,
		g_harbors_linked_sea_routes_21, g_harbors_linked_sea_routes_22, g_harbors_linked_sea_routes_23, g_harbors_linked_sea_routes_24,
		g_harbors_linked_sea_routes_25,
	}, *const wegweiser[] = {
		g_signposts_linked_lroute_001, g_signposts_linked_lroute_002, g_signposts_linked_lroute_003, g_signposts_linked_lroute_004,
		g_signposts_linked_lroute_005, g_signposts_linked_lroute_006, g_signposts_linked_lroute_007, g_signposts_linked_lroute_008,
		g_signposts_linked_lroute_009, g_signposts_linked_lroute_010, g_signposts_linked_lroute_011, g_signposts_linked_lroute_012,
		g_signposts_linked_lroute_013, g_signposts_linked_lroute_014, g_signposts_linked_lroute_015, g_signposts_linked_lroute_016,
		g_signposts_linked_lroute_017, g_signposts_linked_lroute_018, g_signposts_linked_lroute_019, g_signposts_linked_lroute_020,
		g_signposts_linked_lroute_021, g_signposts_linked_lroute_022, g_signposts_linked_lroute_023, g_signposts_linked_lroute_024,
		g_signposts_linked_lroute_025, g_signposts_linked_lroute_026, g_signposts_linked_lroute_027, g_signposts_linked_lroute_028,
		g_signposts_linked_lroute_029, g_signposts_linked_lroute_030, g_signposts_linked_lroute_031, g_signposts_linked_lroute_032,
		g_signposts_linked_lroute_033, g_signposts_linked_lroute_034, g_signposts_linked_lroute_035, g_signposts_linked_lroute_036,
		g_signposts_linked_lroute_037, g_signposts_linked_lroute_038, g_signposts_linked_lroute_039, g_signposts_linked_lroute_040,
		g_signposts_linked_lroute_041, g_signposts_linked_lroute_042, g_signposts_linked_lroute_043, g_signposts_linked_lroute_044,
		g_signposts_linked_lroute_045, g_signposts_linked_lroute_046, g_signposts_linked_lroute_047, g_signposts_linked_lroute_048,
		g_signposts_linked_lroute_049, g_signposts_linked_lroute_050, g_signposts_linked_lroute_051, g_signposts_linked_lroute_052,
		g_signposts_linked_lroute_053, g_signposts_linked_lroute_054, g_signposts_linked_lroute_055, g_signposts_linked_lroute_056,
		g_signposts_linked_lroute_057, g_signposts_linked_lroute_058, g_signposts_linked_lroute_059, g_signposts_linked_lroute_060,
		g_signposts_linked_lroute_061, g_signposts_linked_lroute_062, g_signposts_linked_lroute_063, g_signposts_linked_lroute_064,
		g_signposts_linked_lroute_065, g_signposts_linked_lroute_066, g_signposts_linked_lroute_067, g_signposts_linked_lroute_068,
		g_signposts_linked_lroute_069, g_signposts_linked_lroute_070, g_signposts_linked_lroute_071, g_signposts_linked_lroute_072,
		g_signposts_linked_lroute_073, g_signposts_linked_lroute_074, g_signposts_linked_lroute_075, g_signposts_linked_lroute_076,
		g_signposts_linked_lroute_077, g_signposts_linked_lroute_078, g_signposts_linked_lroute_079, g_signposts_linked_lroute_080,
		g_signposts_linked_lroute_081, g_signposts_linked_lroute_082, g_signposts_linked_lroute_083, g_signposts_linked_lroute_084,
		g_signposts_linked_lroute_085, g_signposts_linked_lroute_086, g_signposts_linked_lroute_087, g_signposts_linked_lroute_088,
		g_signposts_linked_lroute_089, g_signposts_linked_lroute_090, g_signposts_linked_lroute_091, g_signposts_linked_lroute_092,
		g_signposts_linked_lroute_093, g_signposts_linked_lroute_094, g_signposts_linked_lroute_095, g_signposts_linked_lroute_096,
		g_signposts_linked_lroute_097, g_signposts_linked_lroute_098, g_signposts_linked_lroute_099, g_signposts_linked_lroute_100,
		g_signposts_linked_lroute_101, g_signposts_linked_lroute_102, g_signposts_linked_lroute_103, g_signposts_linked_lroute_104,
		g_signposts_linked_lroute_105,
	};

	if (nr < 0 || nr >= (hafen ? 25 : 105)) return NULL;
	return (uint8_t *)(hafen ? haefen[nr] : wegweiser[nr]);
}
