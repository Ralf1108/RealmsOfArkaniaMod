/*
 * sk_wege.c - Wegweiser und Haefen der Schicksalsklinge (frueher seg093.c)
 *
 * Die Listen der verbundenen Wege (..._linked_...) liest das Basissystem weiter aus der Spieldatei des Spielers.
 */
#include "v302de.h"
#include "sk.h"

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

struct trv_start_point sk_wegweiser[106] = {
	{ TOWN_ID_THORWAL            , 1, (uint8_t*)g_signposts_linked_lroute_001 }, //  1
	{ TOWN_ID_THORWAL            , 2, (uint8_t*)g_signposts_linked_lroute_002 }, //  2
	{ TOWN_ID_THORWAL            , 4, (uint8_t*)g_signposts_linked_lroute_003 }, //  3
	{ TOWN_ID_SERSKE             , 1, (uint8_t*)g_signposts_linked_lroute_004 }, //  4
	{ TOWN_ID_SERSKE             , 2, (uint8_t*)g_signposts_linked_lroute_005 }, //  5
	{ TOWN_ID_BREIDA             , 1, (uint8_t*)g_signposts_linked_lroute_006 }, //  6
	{ TOWN_ID_BREIDA             , 2, (uint8_t*)g_signposts_linked_lroute_007 }, //  7
	{ TOWN_ID_BREIDA             , 3, (uint8_t*)g_signposts_linked_lroute_008 }, //  8
	{ TOWN_ID_PEILINEN           , 1, (uint8_t*)g_signposts_linked_lroute_009 }, //  9
	{ TOWN_ID_PEILINEN           , 2, (uint8_t*)g_signposts_linked_lroute_010 }, // 10
	{ TOWN_ID_ROVAMUND           , 1, (uint8_t*)g_signposts_linked_lroute_011 }, // 11
	{ TOWN_ID_ROVAMUND           , 2, (uint8_t*)g_signposts_linked_lroute_012 }, // 12
	{ TOWN_ID_ROVAMUND           , 3, (uint8_t*)g_signposts_linked_lroute_013 }, // 13
	{ TOWN_ID_NORDVEST           , 1, (uint8_t*)g_signposts_linked_lroute_014 }, // 14
	{ TOWN_ID_NORDVEST           , 2, (uint8_t*)g_signposts_linked_lroute_015 }, // 15
	{ TOWN_ID_KRAVIK             , 1, (uint8_t*)g_signposts_linked_lroute_016 }, // 16
	{ TOWN_ID_KRAVIK             , 2, (uint8_t*)g_signposts_linked_lroute_017 }, // 17
	{ TOWN_ID_SKELELLEN          , 1, (uint8_t*)g_signposts_linked_lroute_018 }, // 18
	{ TOWN_ID_SKELELLEN          , 2, (uint8_t*)g_signposts_linked_lroute_019 }, // 19
	{ TOWN_ID_MERSKE             , 2, (uint8_t*)g_signposts_linked_lroute_020 }, // 20
	{ TOWN_ID_MERSKE             , 3, (uint8_t*)g_signposts_linked_lroute_021 }, // 21
	{ TOWN_ID_MERSKE             , 4, (uint8_t*)g_signposts_linked_lroute_022 }, // 22
	{ TOWN_ID_EFFERDUN           , 2, (uint8_t*)g_signposts_linked_lroute_023 }, // 23
	{ TOWN_ID_TJOILA             , 1, (uint8_t*)g_signposts_linked_lroute_024 }, // 24
	{ TOWN_ID_TJOILA             , 2, (uint8_t*)g_signposts_linked_lroute_025 }, // 25
	{ TOWN_ID_RUKIAN             , 1, (uint8_t*)g_signposts_linked_lroute_026 }, // 26
	{ TOWN_ID_RUKIAN             , 2, (uint8_t*)g_signposts_linked_lroute_027 }, // 27
	{ TOWN_ID_ANGBODIRTAL        , 1, (uint8_t*)g_signposts_linked_lroute_028 }, // 28
	{ TOWN_ID_AUPLOG             , 1, (uint8_t*)g_signposts_linked_lroute_029 }, // 29
	{ TOWN_ID_AUPLOG             , 2, (uint8_t*)g_signposts_linked_lroute_030 }, // 30
	{ TOWN_ID_AUPLOG             , 3, (uint8_t*)g_signposts_linked_lroute_031 }, // 31
	{ TOWN_ID_VILNHEIM           , 1, (uint8_t*)g_signposts_linked_lroute_032 }, // 32
	{ TOWN_ID_VILNHEIM           , 2, (uint8_t*)g_signposts_linked_lroute_033 }, // 33
	{ TOWN_ID_VILNHEIM           , 3, (uint8_t*)g_signposts_linked_lroute_034 }, // 34
	{ TOWN_ID_VILNHEIM           , 4, (uint8_t*)g_signposts_linked_lroute_035 }, // 35
	{ TOWN_ID_BODON              , 1, (uint8_t*)g_signposts_linked_lroute_036 }, // 36
	{ TOWN_ID_OBERORKEN          , 1, (uint8_t*)g_signposts_linked_lroute_037 }, // 37
	{ TOWN_ID_OBERORKEN          , 2, (uint8_t*)g_signposts_linked_lroute_038 }, // 38
	{ TOWN_ID_OBERORKEN          , 3, (uint8_t*)g_signposts_linked_lroute_039 }, // 39
	{ TOWN_ID_PHEXCAER           , 1, (uint8_t*)g_signposts_linked_lroute_040 }, // 40
	{ TOWN_ID_PHEXCAER           , 2, (uint8_t*)g_signposts_linked_lroute_041 }, // 41
	{ TOWN_ID_PHEXCAER           , 3, (uint8_t*)g_signposts_linked_lroute_042 }, // 42
	{ TOWN_ID_PHEXCAER           , 4, (uint8_t*)g_signposts_linked_lroute_043 }, // 43
	{ TOWN_ID_GROENVELDEN        , 1, (uint8_t*)g_signposts_linked_lroute_044 }, // 44
	{ TOWN_ID_FELSTEYN           , 1, (uint8_t*)g_signposts_linked_lroute_045 }, // 45
	{ TOWN_ID_FELSTEYN           , 2, (uint8_t*)g_signposts_linked_lroute_046 }, // 46
	{ TOWN_ID_FELSTEYN           , 3, (uint8_t*)g_signposts_linked_lroute_047 }, // 47
	{ TOWN_ID_EINSIEDLERSEE      , 1, (uint8_t*)g_signposts_linked_lroute_048 }, // 48
	{ TOWN_ID_ORKANGER           , 1, (uint8_t*)g_signposts_linked_lroute_049 }, // 49
	{ TOWN_ID_ORKANGER           , 2, (uint8_t*)g_signposts_linked_lroute_050 }, // 50
	{ TOWN_ID_CLANEGH            , 1, (uint8_t*)g_signposts_linked_lroute_051 }, // 51
	{ TOWN_ID_CLANEGH            , 2, (uint8_t*)g_signposts_linked_lroute_052 }, // 52
	{ TOWN_ID_CLANEGH            , 3, (uint8_t*)g_signposts_linked_lroute_053 }, // 53
	{ TOWN_ID_LISKOR             , 1, (uint8_t*)g_signposts_linked_lroute_054 }, // 54
	{ TOWN_ID_LISKOR             , 2, (uint8_t*)g_signposts_linked_lroute_055 }, // 55
	{ TOWN_ID_LISKOR             , 3, (uint8_t*)g_signposts_linked_lroute_056 }, // 56
	{ TOWN_ID_THOSS              , 1, (uint8_t*)g_signposts_linked_lroute_057 }, // 57
	{ TOWN_ID_THOSS              , 2, (uint8_t*)g_signposts_linked_lroute_058 }, // 58
	{ TOWN_ID_THOSS              , 3, (uint8_t*)g_signposts_linked_lroute_059 }, // 59
	{ TOWN_ID_TJANSET            , 1, (uint8_t*)g_signposts_linked_lroute_060 }, // 60
	{ TOWN_ID_TJANSET            , 2, (uint8_t*)g_signposts_linked_lroute_061 }, // 61
	{ TOWN_ID_ALA                , 1, (uint8_t*)g_signposts_linked_lroute_062 }, // 62
	{ TOWN_ID_ALA                , 2, (uint8_t*)g_signposts_linked_lroute_063 }, // 63
	{ TOWN_ID_ORVIL              , 1, (uint8_t*)g_signposts_linked_lroute_064 }, // 64
	{ TOWN_ID_ORVIL              , 2, (uint8_t*)g_signposts_linked_lroute_065 }, // 65
	{ TOWN_ID_ORVIL              , 3, (uint8_t*)g_signposts_linked_lroute_066 }, // 66
	{ TOWN_ID_ROVIK              , 1, (uint8_t*)g_signposts_linked_lroute_067 }, // 67
	{ TOWN_ID_KORD               , 1, (uint8_t*)g_signposts_linked_lroute_068 }, // 68
	{ TOWN_ID_RUNINSHAVEN        , 1, (uint8_t*)g_signposts_linked_lroute_069 }, // 69
	{ TOWN_ID_RUNINSHAVEN        , 2, (uint8_t*)g_signposts_linked_lroute_070 }, // 70
	{ TOWN_ID_RUNINSHAVEN        , 4, (uint8_t*)g_signposts_linked_lroute_071 }, // 71
	{ TOWN_ID_OTTARJE            , 1, (uint8_t*)g_signposts_linked_lroute_072 }, // 72
	{ TOWN_ID_OTTARJE            , 2, (uint8_t*)g_signposts_linked_lroute_073 }, // 73
	{ TOWN_ID_OTTARJE            , 3, (uint8_t*)g_signposts_linked_lroute_074 }, // 74
	{ TOWN_ID_SKJAL              , 1, (uint8_t*)g_signposts_linked_lroute_075 }, // 75
	{ TOWN_ID_SKJAL              , 2, (uint8_t*)g_signposts_linked_lroute_076 }, // 76
	{ TOWN_ID_SKJAL              , 3, (uint8_t*)g_signposts_linked_lroute_077 }, // 77
	{ TOWN_ID_PREM               , 1, (uint8_t*)g_signposts_linked_lroute_078 }, // 78
	{ TOWN_ID_PREM               , 2, (uint8_t*)g_signposts_linked_lroute_079 }, // 79
	{ TOWN_ID_DASPOTA            , 1, (uint8_t*)g_signposts_linked_lroute_080 }, // 80
	{ TOWN_ID_DASPOTA            , 2, (uint8_t*)g_signposts_linked_lroute_081 }, // 81
	{ TOWN_ID_DASPOTA            , 3, (uint8_t*)g_signposts_linked_lroute_082 }, // 82
	{ TOWN_ID_RYBON              , 1, (uint8_t*)g_signposts_linked_lroute_083 }, // 83
	{ TOWN_ID_RYBON              , 2, (uint8_t*)g_signposts_linked_lroute_084 }, // 84
	{ TOWN_ID_LJASDAHL           , 2, (uint8_t*)g_signposts_linked_lroute_085 }, // 85
	{ TOWN_ID_LJASDAHL           , 3, (uint8_t*)g_signposts_linked_lroute_086 }, // 86
	{ TOWN_ID_LJASDAHL           , 4, (uint8_t*)g_signposts_linked_lroute_087 }, // 87
	{ TOWN_ID_VARNHEIM           , 1, (uint8_t*)g_signposts_linked_lroute_088 }, // 88
	{ TOWN_ID_VARNHEIM           , 2, (uint8_t*)g_signposts_linked_lroute_089 }, // 89
	{ TOWN_ID_VARNHEIM           , 3, (uint8_t*)g_signposts_linked_lroute_090 }, // 90
	{ TOWN_ID_VAERMHAG           , 1, (uint8_t*)g_signposts_linked_lroute_091 }, // 91
	{ TOWN_ID_VAERMHAG           , 2, (uint8_t*)g_signposts_linked_lroute_092 }, // 92
	{ TOWN_ID_TYLDON             , 1, (uint8_t*)g_signposts_linked_lroute_093 }, // 93
	{ TOWN_ID_TYLDON             , 2, (uint8_t*)g_signposts_linked_lroute_094 }, // 94
	{ TOWN_ID_VIDSAND            , 1, (uint8_t*)g_signposts_linked_lroute_095 }, // 95
	{ TOWN_ID_BRENDHIL           , 1, (uint8_t*)g_signposts_linked_lroute_096 }, // 96
	{ TOWN_ID_MANRIN             , 1, (uint8_t*)g_signposts_linked_lroute_097 }, // 97
	{ TOWN_ID_FAEHRSTATION_TJOILA, 1, (uint8_t*)g_signposts_linked_lroute_098 }, // 98
	{ TOWN_ID_FAEHRSTATION_TJOILA, 2, (uint8_t*)g_signposts_linked_lroute_099 }, // 99
	{ TOWN_ID_FAEHRSTATION_TJOILA, 3, (uint8_t*)g_signposts_linked_lroute_100 }, // 100
	{ TOWN_ID_FAEHRE_ANGBODIRTAL , 1, (uint8_t*)g_signposts_linked_lroute_101 }, // 101
	{ TOWN_ID_FAEHRE_ANGBODIRTAL , 2, (uint8_t*)g_signposts_linked_lroute_102 }, // 102
	{ TOWN_ID_FAEHRE_ANGBODIRTAL , 3, (uint8_t*)g_signposts_linked_lroute_103 }, // 103
	{ TOWN_ID_HJALLANDER_HOF     , 1, (uint8_t*)g_signposts_linked_lroute_104 }, // 104
	{ TOWN_ID_LEUCHTTURM_RUNIN   , 2, (uint8_t*)g_signposts_linked_lroute_105 }, // 105
	{ -1                         , 0, NULL                                    }
};

struct trv_start_point sk_haefen[26] = { // a list of the available sea routes for each of the 25 harbors in the game.
	{ TOWN_ID_THORWAL         , 3, (uint8_t*)g_harbors_linked_sea_routes_01 }, //  1
	{ TOWN_ID_SERSKE          , 3, (uint8_t*)g_harbors_linked_sea_routes_02 }, //  2
	{ TOWN_ID_MERSKE          , 1, (uint8_t*)g_harbors_linked_sea_routes_03 }, //  3
	{ TOWN_ID_EFFERDUN        , 1, (uint8_t*)g_harbors_linked_sea_routes_04 }, //  4
	{ TOWN_ID_LISKOR          , 4, (uint8_t*)g_harbors_linked_sea_routes_05 }, //  5
	{ TOWN_ID_TJANSET         , 3, (uint8_t*)g_harbors_linked_sea_routes_06 }, //  6
	{ TOWN_ID_ORVIL           , 4, (uint8_t*)g_harbors_linked_sea_routes_07 }, //  7
	{ TOWN_ID_OVERTHORN       , 1, (uint8_t*)g_harbors_linked_sea_routes_08 }, //  8
	{ TOWN_ID_ROVIK           , 2, (uint8_t*)g_harbors_linked_sea_routes_09 }, //  9
	{ TOWN_ID_HJALSINGOR      , 1, (uint8_t*)g_harbors_linked_sea_routes_10 }, // 10
	{ TOWN_ID_GUDDASUNDEN     , 1, (uint8_t*)g_harbors_linked_sea_routes_11 }, // 11
	{ TOWN_ID_KORD            , 2, (uint8_t*)g_harbors_linked_sea_routes_12 }, // 12
	{ TOWN_ID_TREBAN          , 1, (uint8_t*)g_harbors_linked_sea_routes_13 }, // 13
	{ TOWN_ID_ARYN            , 1, (uint8_t*)g_harbors_linked_sea_routes_14 }, // 14
	{ TOWN_ID_RUNINSHAVEN     , 3, (uint8_t*)g_harbors_linked_sea_routes_15 }, // 15
	{ TOWN_ID_OTTARJE         , 4, (uint8_t*)g_harbors_linked_sea_routes_16 }, // 16
	{ TOWN_ID_SKJAL           , 4, (uint8_t*)g_harbors_linked_sea_routes_17 }, // 17
	{ TOWN_ID_PREM            , 3, (uint8_t*)g_harbors_linked_sea_routes_18 }, // 18
	{ TOWN_ID_LJASDAHL        , 1, (uint8_t*)g_harbors_linked_sea_routes_19 }, // 19
	{ TOWN_ID_VARNHEIM        , 4, (uint8_t*)g_harbors_linked_sea_routes_20 }, // 20
	{ TOWN_ID_VAERMHAG        , 3, (uint8_t*)g_harbors_linked_sea_routes_21 }, // 21
	{ TOWN_ID_VIDSAND         , 2, (uint8_t*)g_harbors_linked_sea_routes_22 }, // 22
	{ TOWN_ID_BRENDHIL        , 2, (uint8_t*)g_harbors_linked_sea_routes_23 }, // 23
	{ TOWN_ID_MANRIN          , 2, (uint8_t*)g_harbors_linked_sea_routes_24 }, // 24
#ifndef M302de_ORIGINAL_BUGFIX
	/* Original-Bug 41: After doing a ship passage to Leuchtturm Runin and leaving the harbor,
	 * the party is positioned in a remote town square. */
	/* Reason: The following line is incorrect; it is a duplicate of the corresponding entry in g_signposts. */
//	{ TOWN_ID_LEUCHTTURM_RUNIN, 2, (int8_t*)0x14fca0b2 }, // 25 links to land route 105
	{ TOWN_ID_LEUCHTTURM_RUNIN, 2, (int8_t*)g_signposts_linked_lroute_105 }, // 25 links to land route 105
#else
	{ TOWN_ID_LEUCHTTURM_RUNIN, 1, (uint8_t*)g_harbors_linked_sea_routes_25 }, // 25
#endif
	{ -1                 , 0, NULL }
};
