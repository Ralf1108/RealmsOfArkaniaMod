/*
 * paket.c - der Ordner eines Abenteuers: eigene Dateien, neues Spiel, Spielstaende
 *
 * Jede Datei im Ordner, die heisst wie eine Datei in SCHICK.DAT, hat Vorrang vor ihr. KAEMPFE.LST ersetzt einzelne Kaempfe.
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
#include "seg002.h"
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
	snprintf(pfad, sizeof(pfad), "%s/%s", ordner, name);
	if ((h = open(pfad, O_RDONLY | O_BINARY)) == -1) return -1;
	*laenge = (uint32_t)lseek(h, 0, SEEK_END); lseek(h, 0, SEEK_SET);
	return h;
}

/* Traegt die eigenen Kaempfe in die Arbeitskopie der Kampfliste ein: je 2 Bytes Nummer, dann der Kampf */
void abenteuer_kaempfe(int liste)
{
	uint8_t k[2 + sizeof(struct fight)]; uint32_t laenge; const int h = abenteuer_datei("KAEMPFE.LST", &laenge);

	if (h == -1) return;
	while (read(h, k, sizeof(k)) == (int)sizeof(k)) {
		lseek(liste, (long)sizeof(struct fight) * (k[0] | k[1] << 8) + 2, SEEK_SET);
		write(liste, k + 2, sizeof(struct fight));
	}
	close(h);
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

static void welt_pruefen(void)	/* sonst kaeme stillschweigend eine Datei der Schicksalsklinge */
{
	const struct skript_ort *o; const char *d; int i, k;
	for (i = 1; i <= 52 + 15; i++) for (k = 0; k < 3; k++) {
		const int index = i > 52 ? i - 52 + (k == 0 ? ARCHIVE_FILE_DNGS - 1 : k == 1 ? ARCHIVE_FILE_DNGS_DDT : ARCHIVE_FILE_DNGS_DTX) : i + (k ? ARCHIVE_FILE_CITY_LTX : ARCHIVE_FILE_CITY_DAT - 1);
		uint32_t l; int h; o = i > 52 ? NULL : skript_ort(i); d = i > 52 ? skript_dungeondatei(i - 52) : NULL;
		if (!(o && o->datei) && !d) continue;
		if ((h = abenteuer_datei(welt_dateiname(index), &l)) == -1) { fprintf(stderr, "Skript: %s fehlt im Ordner des Abenteuers. Erzeugen: python Nativ/tools/paket_bauen.py <Ordner>\n", welt_dateiname(index)); exit(1); }
		close(h);
	}
}

void abenteuer_ordner(const char *pfad)
{
	static const char namen[5][9] = { "LEER 1", "LEER 2", "LEER 3", "LEER 4", "LEER 5" };
	const char *name; char stand[300]; static char spiel[4096]; int h;

	if (!GANZER_PFAD(pfad, ordner, sizeof(ordner))) { ordner[0] = 0; return; }
	if (!abenteuer_eigenstaendig()) return;
	welt_pruefen();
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

/* Eigene Merker stehen im Spielstand dort, wo die Schicksalsklinge ihre Reiseereignisse und Truhen hat. Kein Teil des
 * Basissystems benutzt diese Stellen (geprueft mit datseg_status.h). */
static const struct { int ab, laenge; } platz[] = { { 0x106e, 177 }, { 0x138b, 172 } };
void abenteuer_sichern(uint8_t *status)
{
	uint8_t b[SKRIPT_GESPEICHERT] = { 0 }; int i, n = 0;

	if (!abenteuer_eigenstaendig()) return;
	skript_sichern(b);
	for (i = 0; i < 2; n += platz[i++].laenge) memcpy(status + platz[i].ab, b + n, (size_t)platz[i].laenge);
}
void abenteuer_lesen(const uint8_t *status)
{
	uint8_t b[SKRIPT_GESPEICHERT]; int i, n = 0;

	if (!abenteuer_eigenstaendig()) return;
	for (i = 0; i < 2; n += platz[i++].laenge) memcpy(b + n, status + platz[i].ab, (size_t)platz[i].laenge);
	skript_lesen(b);
}
