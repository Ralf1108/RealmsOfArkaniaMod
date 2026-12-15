/*
 * paket.c - der Ordner eines Abenteuers: eigene Dateien, neues Spiel, Spielstaende
 *
 * Jede Datei im Ordner, die heisst wie eine Datei in SCHICK.DAT, hat Vorrang vor ihr. Staedte, Dungeons und Kaempfe: daten.c.
 * Ein eigenstaendiges Abenteuer (Zeile abenteuer "Titel" im Skript) kennt die Schicksalsklinge nicht, beginnt mit der
 * Gruppe aus START.GAM und hat seine Spielstaende in SPIELSTAND/<Ordnername>.
 */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#if defined(_WIN32)
#include <direct.h>
#include <io.h>
#define ORDNER_NEU(p) _mkdir(p)
#define GANZER_PFAD(p, z, n) _fullpath(z, p, n)
#else
#include <limits.h>
#include <unistd.h>
#define O_BINARY 0
#define ORDNER_NEU(p) mkdir(p, 0755)
#define GANZER_PFAD(p, z, n) realpath(p, z)
#endif

#include "v302de.h"
#include "abenteuer.h"
#include "skript.h"
#include "welt.h"
#include "daten.h"
#include "pruefung.h"
#include "seg002.h"
#include "seg026.h"
#include "seg028.h"
#include "seg097.h"
#include "dsa_platform.h"

uint8_t *g_dungeon_bilder;		/* Wandbilder des Dungeons */
static char ordner[4096];		/* "" = kein Ordner */
static char wahl[4096];

void abenteuer_waehlen(const char *pfad)	/* gleich ganz machen: das Spiel wechselt danach den Ordner */
{
	if (GANZER_PFAD(pfad, wahl, sizeof(wahl))) return;
	fprintf(stderr, "Abenteuer nicht gefunden: %s\n", pfad); exit(1);
}
const char *abenteuer_gewaehlt(void)
{
	const char *u = getenv("DSA_ABENTEUER");
	return wahl[0] ? wahl : u && *u ? u : "ABENTEUER";
}

/* Mitgeliefertes Abenteuer: neben einem anderen, im Spielordner oder beim Programm, jeweils unter abenteuer/ */
static const char *programmordner(void)
{
	static char p[4096];
#if defined(_WIN32)
	char *g = NULL; if (_get_pgmptr(&g) || !g) return "."; snprintf(p, sizeof(p), "%s", g);
#elif defined(__linux__)
	const ssize_t l = readlink("/proc/self/exe", p, sizeof(p) - 1); if (l <= 0) return "."; p[l] = 0;
#else
	return ".";
#endif
	{ char *e = p + strlen(p); while (e > p && *e != '/' && *e != '\\') e--; *e = 0; }
	return p[0] ? p : ".";
}
const char *abenteuer_suchen(const char *name, const char *neben)
{
	static char p[4400]; char e[64]; int i;

	for (i = neben ? 0 : 1; i < 4; i++) {
		if (i == 0) snprintf(p, sizeof(p), "%s/../%s", neben, name);
		else snprintf(p, sizeof(p), "%s/abenteuer/%s", i == 1 ? "." : i == 2 ? dsa_platform_get_game_dir() : programmordner(), name);
		if (skript_ordner(p, e, sizeof(e)) > 0) return p;
	}
	return NULL;
}

/* Lesbar geoeffnete Datei aus dem Ordner des Abenteuers oder -1 */
int abenteuer_datei(const char *name, uint32_t *laenge)
{
	char pfad[4400]; int h;

	if (!ordner[0]) return -1;
	if ((h = daten_datei(name, laenge)) != -1) return h;
	snprintf(pfad, sizeof(pfad), "%s/%s", ordner, name);
	if ((h = open(pfad, O_RDONLY | O_BINARY)) == -1) return -1;
	*laenge = (uint32_t)lseek(h, 0, SEEK_END); lseek(h, 0, SEEK_SET);
	return h;
}

/* Traegt die eigenen Kaempfe in die Arbeitskopie der Kampfliste ein */
void abenteuer_kaempfe(int liste)
{
	const uint8_t *k; int i, nummer;

	for (i = 0; (k = daten_kampf(i, &nummer)); i++) {
		lseek(liste, (long)sizeof(struct fight) * nummer + 2, SEEK_SET);
		write(liste, k, sizeof(struct fight));
	}
}

/* Platz fuer die Wandbilder. Hinter dem des Spiels liegt bei 0x2e248 schon der naechste Bereich, groessere bekommen eigenen. */
uint8_t *abenteuer_bilderplatz(uint32_t laenge)
{
	static uint8_t *eigen; static uint32_t gross;

	if (laenge <= 0x2e248) return (uint8_t *)g_buffer9_ptr3;
	if (laenge > gross) { free(eigen); eigen = calloc(gross = laenge, 1); if (!eigen) abort(); }
	return eigen;
}

/* ---------- eigenstaendige Abenteuer ---------- */
int abenteuer_eigenstaendig(void) { return skript_titel() != NULL; }

void abenteuer_ordner(const char *pfad)
{
	static const char namen[5][9] = { "LEER 1", "LEER 2", "LEER 3", "LEER 4", "LEER 5" };
	const char *name; char stand[300]; static char spiel[4096]; int h;

	if (!GANZER_PFAD(pfad, ordner, sizeof(ordner))) { ordner[0] = 0; return; }
	daten_laden(ordner); pruefung(ordner);
	if (!abenteuer_eigenstaendig()) return;
	for (name = ordner + strlen(ordner); name > ordner && name[-1] != '/' && name[-1] != '\\'; name--) { }
	if (GANZER_PFAD(access("SCHICK.DAT", 0) ? dsa_platform_get_game_dir() : ".", spiel, sizeof(spiel))) dsa_platform_set_game_dir(spiel);	/* gilt auch nach dem Wechsel */
	snprintf(stand, sizeof(stand), "SPIELSTAND/%s", name);
	ORDNER_NEU("SPIELSTAND"); ORDNER_NEU(stand);
	if (chdir(stand)) { fprintf(stderr, "Skript: kein Platz fuer Spielstaende in %s\n", stand); exit(1); }	/* sonst wuerden die des Hauptspiels ueberschrieben */
	ORDNER_NEU("TEMP");
	if ((h = open("GAMES.NAM", O_RDONLY | O_BINARY)) == -1 && (h = open("GAMES.NAM", O_WRONLY | O_CREAT | O_BINARY, 0644)) != -1) write(h, namen, sizeof(namen));
	if (h != -1) close(h);
}

int abenteuer_neu_beginnen(void)
{
	return abenteuer_eigenstaendig() && GUI_radio((char *)skript_titel(), 2, "NEU BEGINNEN", "SPIELSTAND LADEN") == 1;
}

int abenteuer_startstand(void)
{
	char pfad[1024];

	return open(dsa_platform_resolve_path("START___.GAM", pfad, sizeof(pfad)), O_RDONLY | O_BINARY);
}

void abenteuer_anfang(void)
{
	skript_anfangswerte();
	if (skript_beginn()) {	/* START.GAM steht im Tempel von Thorwal */
		const struct spielbeginn *const b = g_abenteuer.beginn;

		gs_town_id = gs_town_id_bak = b->stadt; gs_town_loc_type = b->ortsart; gs_town_loc_type_bak = LOCTYPE_NONE; gs_town_typeindex = b->ortsnummer; gs_dungeon_id = DUNGEON_ID_NONE;
		gs_x = b->x; gs_y = b->y; gs_x_bak = b->x_davor; gs_y_bak = b->y_davor; gs_viewdir = gs_viewdir_bak = b->blick;
		gs_day_timer = HOURS(b->stunde); gs_day_of_week = b->wochentag; gs_day_of_month = b->tag; gs_month = b->monat; gs_year = b->jahr;
	}
	g_abenteuer.neues_spiel();
}

/* ---------- was im Spielstand zum Abenteuer gehoert ----------
 * Eine Textdatei. Das Spiel hebt im Spielstand ohnehin jede Datei aus TEMP auf, die es veraendert hat (Dungeonkarten ...), mit Platz fuer 286 Namen.
 * Dieser gehoert einem Text der Schicksalsklinge, den das Spiel nie veraendert (geprueft: nur Dungeons, Staedte, Kampfliste und Haendler kommen nach TEMP).
 *
 *   *spielstand <version> <ordner>      Kopf
 *   name wert wert ...                  Merker, siehe skript.c
 *   *ort 2 flomersheim 0123a5b6...      Nummer und Name jedes Orts. Dahinter, was im Spiel am eigenen Stadtplan anders wurde:
 *                                       je 8 Ziffern Stelle, Byte im Plan, Byte jetzt
 *   *dungeon 1 grab 0123a5b6...         ebenso
 *   *kampf 23                           dieser eigene Kampf hat schon stattgefunden, seine Aufstellung im Spielstand gilt
 *
 * Beim Laden entstehen eigene Karten und Kaempfe neu aus den heutigen Dateien des Abenteuers, darauf kommt, was der Spieler veraendert hat.
 * Aendert eine neue Version eine Karte, gilt das so auch in alten Spielstaenden. Das Spiel merkt sich Orte und Dungeons als Nummer, die mit der
 * Reihenfolge im Skript wechselt. Ueber die Namen findet das Laden die heutige Nummer. */
#define STANDDATEI "TEMP/PHEX2.LTX"
#define STANDPLATZ 60000
#define KAMPFDATEI "TEMP/FIGHT.LST"
static char *stand_text; static int stand_version;	/* zwischen Lesen und Umstellen */

static const char *ordnername(void) { const char *n = ordner + strlen(ordner); while (n > ordner && n[-1] != '/' && n[-1] != '\\') n--; return n; }
static const uint8_t *eigene_karte(const char *datei, const char *endung, int *laenge)
{
	char n[80]; const char *name; const uint8_t *b; int i;
	if (datei) { snprintf(n, sizeof(n), "%s.%s", datei, endung); for (i = 0; (name = daten_eigene(i, &b, laenge)); i++) if (!strcmp(name, n)) return b; }
	return NULL;
}
/* Ort oder Dungeon Nummer i: Name oder NULL = keiner mehr. p = seine Datei in TEMP, b = der eigene Plan oder NULL */
static const char *gebiet(int dungeon, int i, char *p, const uint8_t **b, int *l)
{
	const struct skript_ort *const o = dungeon ? NULL : skript_ort(i);
	if (dungeon ? !skript_dungeonname(i) : !o) return NULL;
	sprintf(p, "TEMP/%s", g_fnames_v302de[i - 1 + (dungeon ? ARCHIVE_FILE_DNGS : ARCHIVE_FILE_CITY_DAT)]);
	*b = eigene_karte(dungeon ? skript_dungeondatei(i) : o->datei, dungeon ? "DNG" : "DAT", l); return dungeon ? skript_dungeonname(i) : o->name;
}

void abenteuer_sichern(void)
{
	char *z, p[80]; FILE *f; int n, i, k, l, d, nummer; const char *name; const uint8_t *b; static uint8_t jetzt[65536];

	if (!abenteuer_eigenstaendig()) return;
	if (!(z = malloc(STANDPLATZ + 4000))) abort();
	n = snprintf(z, STANDPLATZ, "*spielstand %d %.200s\n", skript_version(), ordnername());
	n += skript_sichern(z + n, STANDPLATZ - n);
	if ((f = fopen(KAMPFDATEI, "rb"))) {
		for (i = 0; (b = daten_kampf(i, &nummer)); i++)
			if (!fseek(f, (long)sizeof(struct fight) * nummer + 2, SEEK_SET) && fread(jetzt, sizeof(struct fight), 1, f) == 1 && memcmp(jetzt, b, sizeof(struct fight)) && n < STANDPLATZ - 20) n += sprintf(z + n, "*kampf %d\n", nummer);
		fclose(f);
	}
	for (d = 0; d < 2; d++) for (i = 1; (name = gebiet(d, i, p, &b, &l)); i++) {
		int davor;
		if (n > STANDPLATZ - 100) break;
		n += sprintf(z + n, "*%s %d %s ", d ? "dungeon" : "ort", i, name); davor = n; k = 0;
		if (b && (f = fopen(p, "rb"))) {
			const int g = (int)fread(jetzt, 1, sizeof(jetzt), f); fclose(f); if (g < l) l = g;
			for (; k < l && n < STANDPLATZ - 10; k++) if (jetzt[k] != b[k]) n += sprintf(z + n, "%04x%02x%02x", k, b[k], jetzt[k]);
			if (k < l) { n = davor; fprintf(stderr, "Skript: im Spielstand ist kein Platz mehr fuer Aenderungen an %s\n", name); }	/* dann gilt beim Laden der Plan des Abenteuers */
		}
		z[n++] = '\n';
	}
	if (!(f = fopen(STANDDATEI, "wb")) || (int)fwrite(z, 1, (size_t)n, f) != n) fprintf(stderr, "Skript: die Merker lassen sich nicht speichern\n");
	if (f) fclose(f);
	free(z);
}

static const char *zeile_mit(const char *t, const char *anfang)	/* die Zeile hinter dem Anfang oder NULL */
{
	const size_t l = strlen(anfang);
	for (; t && *t; t = strchr(t, '\n'), t = t ? t + 1 : NULL) if (!strncmp(t, anfang, l)) return t + l;
	return NULL;
}
#define FORT 99	/* diesen Ort oder Dungeon hat das Abenteuer nicht mehr */
static void karten_erneuern(void)
{
	char p[100], kopf[100], name[100]; const char *n, *t; const uint8_t *b; int i, l, d, alt_nr, nummer, neu[2][60]; FILE *f;

	for (d = 0; d < 2; d++) for (i = 0; i < 60; i++) neu[d][i] = FORT;
	for (d = 0; d < 2; d++) for (i = 1; gebiet(d, i, p, &b, &l); i++) { chmod(p, 0666); unlink(p); }	/* was fehlt, holt das Spiel frisch */
	for (t = stand_text; t && *t; t = strchr(t, '\n'), t = t ? t + 1 : NULL) {
		int weit = 0;
		if (sscanf(t, "*ort %d %99s %n", &alt_nr, name, &weit) == 2) d = 0; else if (sscanf(t, "*dungeon %d %99s %n", &alt_nr, name, &weit) == 2) d = 1; else continue;
		for (i = 1; (n = gebiet(d, i, p, &b, &l)) && strcmp(n, name); i++) { }
		if (!n || alt_nr < 1 || alt_nr > 59) continue;
		neu[d][alt_nr] = i;
		if (b && weit && t[weit - 1] == ' ') {
			uint8_t *const z = malloc((size_t)l); const char *q = t + weit; unsigned stelle, alt, jetzt; if (!z) abort();
			memcpy(z, b, (size_t)l);
			for (; *q != '\n' && sscanf(q, "%4x%2x%2x", &stelle, &alt, &jetzt) == 3; q += 8) if ((int)stelle < l && b[stelle] == alt) z[stelle] = (uint8_t)jetzt;	/* hat die neue Version die Stelle geaendert, gilt sie */
			if ((f = fopen(p, "wb"))) { fwrite(z, 1, (size_t)l, f); fclose(f); }
			free(z);
		}
	}
	if (skript_ort(1)) {
		int32_t *const h = skript_herkunft();
		if (gs_town_id > 0 && gs_town_id < 60) gs_town_id = neu[0][gs_town_id];
		if (gs_town_id_bak > 0 && gs_town_id_bak < 60) gs_town_id_bak = neu[0][gs_town_id_bak];
		if (h && h[0] && h[1] > 0 && h[1] < 60 && (h[1] = neu[0][h[1]]) == FORT) h[0] = 0;
	}
	if (skript_dungeonname(1) && gs_dungeon_id > 0 && gs_dungeon_id < 60) gs_dungeon_id = neu[1][gs_dungeon_id];
	if (!access(KAMPFDATEI, 0)) {
		chmod(KAMPFDATEI, 0666); if (!(f = fopen(KAMPFDATEI, "r+b"))) return;
		for (i = 0; (b = daten_kampf(i, &nummer)); i++) {
			snprintf(kopf, sizeof(kopf), "*kampf %d\n", nummer); if (zeile_mit(stand_text, kopf)) continue;
			fseek(f, (long)sizeof(struct fight) * nummer + 2, SEEK_SET); fwrite(b, sizeof(struct fight), 1, f);
		}
		fclose(f);
	}
}
void abenteuer_lesen(void)
{
	FILE *f; size_t n;

	if (!abenteuer_eigenstaendig()) return;
	free(stand_text); stand_text = NULL; skript_anfangswerte();
	if (!(f = fopen(STANDDATEI, "rb"))) return;	/* neues Spiel */
	if (!(stand_text = malloc(STANDPLATZ + 4001))) abort();
	n = fread(stand_text, 1, STANDPLATZ + 4000, f); stand_text[n] = 0; fclose(f);
	stand_version = skript_version(); sscanf(stand_text, "*spielstand %d", &stand_version);
	skript_lesen(stand_text); karten_erneuern();
}

/* Passt der Spielstand? Danach steht die Datei wieder am Anfang. 5952 = STATUS_DOS_LENGTH, der Statusblock des Originals */
int abenteuer_passt(int h)
{
	static uint32_t laengen[286]; char kopf[300], name[201] = ""; const long anfang = 16 + 4 + 5952; long da = anfang + (long)sizeof(laengen); int i, v = 0, n = 0;

	if (!abenteuer_eigenstaendig()) return 1;
	lseek(h, anfang, SEEK_SET);
	if (read(h, laengen, sizeof(laengen)) == (int)sizeof(laengen) && laengen[ARCHIVE_FILE_PHEX2_LTX]) {
		for (i = 0; i < ARCHIVE_FILE_PHEX2_LTX; i++) da += (uint16_t)laengen[i];
		lseek(h, da, SEEK_SET); n = read(h, kopf, sizeof(kopf) - 1);
	}
	lseek(h, 0, SEEK_SET); kopf[n > 0 ? n : 0] = 0;
	if (sscanf(kopf, "*spielstand %d %200[^\n]", &v, name) != 2) { GUI_output("DIESER SPIELSTAND STAMMT NICHT AUS DIESEM ABENTEUER ODER IST ZU ALT."); return 0; }
	if (strcmp(name, ordnername())) { char z[400]; snprintf(z, sizeof(z), "DIESER SPIELSTAND GEH\x99RT ZU EINEM ANDEREN ABENTEUER: %s", name); GUI_output(z); return 0; }
	if (v > skript_version()) { char z[200]; snprintf(z, sizeof(z), "DIESER SPIELSTAND STAMMT AUS VERSION %d DES ABENTEUERS, HIER L\x8eUFT NUR VERSION %d.", v, skript_version()); GUI_output(z); return 0; }
	return 1;
}

static void an_den_anfang(void)	/* der Ort, an dem die Gruppe stand, ist in dieser Version weg */
{
	const struct spielbeginn *const b = g_abenteuer.beginn; int d; const struct skript_dungeon *s;

	if (skript_beginn()) {
		gs_dungeon_id = DUNGEON_ID_NONE; gs_dungeon_level = 0; gs_town_id = gs_town_id_bak = b->stadt; gs_town_loc_type = LOCTYPE_NONE; gs_x = b->x; gs_y = b->y; gs_x_bak = b->x_davor; gs_y_bak = b->y_davor; gs_viewdir = b->blick; return;
	}
	for (d = 1; d < 16; d++) if (skript_dungeondatei(d) && (s = skript_dungeon(d))) { gs_dungeon_id = d; gs_dungeon_level = s->eingang[3]; gs_x = s->eingang[0]; gs_y = s->eingang[1]; gs_viewdir = s->eingang[2]; return; }
}
void abenteuer_geladen(void)
{
	int d, e, x, y, t, art; const struct skript_dungeon *s;

	if (!abenteuer_eigenstaendig() || !stand_text) return;
	if (stand_version < skript_version()) skript_umstellen(stand_version, stand_text);
	free(stand_text); stand_text = NULL; d = gs_dungeon_id; t = gs_town_id; e = gs_dungeon_level; x = gs_x; y = gs_y;
	if (d ? !skript_dungeondatei(d) && skript_dungeondatei(1) : t && skript_ort(1) && (!skript_ort(t) || skript_ort(t)->kreuzung)) { an_den_anfang(); load_area_description(1); return; }
	load_area_description(1);	/* die Umstellung kann die Gruppe versetzt haben */
	if (d) {
		art = x < 0 || x > 15 || y < 0 || y > 15 ? DNG_TILE_WALL : g_dng_map[y * 16 + x] >> 4;
		if ((art == DNG_TILE_WALL || art == DNG_TILE_BLOCKER || art == DNG_TILE_CHEST) && (s = skript_dungeon(d))) { gs_dungeon_level = s->eingang[3]; gs_x = s->eingang[0]; gs_y = s->eingang[1]; gs_viewdir = s->eingang[2]; load_area_description(1); }
	} else if (t && gs_town_loc_type == LOCTYPE_NONE && skript_ort(t) && skript_ort(t)->datei && x >= 0 && x < 16 && y >= 0 && y < 16 && g_dng_map[y * 16 + x]) { an_den_anfang(); load_area_description(1); }
}
