/*
 * skript.c - Uebersetzer und Ausfuehrung der Skriptsprache (docs/dsa-script/sprache.md)
 */
#include <ctype.h>
#include <dirent.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "skript.h"
#include "pruefung.h"

/* ==================== Gemeinsames ==================== */
enum { OP_ZAHL, OP_LOKAL, OP_SETZE_LOKAL, OP_MERKER, OP_SETZE_MERKER, OP_WEG, OP_NICHT, OP_MINUS,
	OP_PLUS, OP_ABZUG, OP_MAL, OP_DURCH, OP_REST, OP_GLEICH, OP_UNGLEICH, OP_KLEINER, OP_GROESSER, OP_KLEINERGLEICH, OP_GROESSERGLEICH,
	OP_SPRUNG, OP_SPRUNG_FALSCH, OP_UND, OP_ODER, OP_WAHR, OP_DOPPELT, OP_PLATZ, OP_BEFEHL, OP_FUNKTION, OP_ZURUECK, OP_ZEILE, OP_SETZE_LIES };

#define MAX_LOKAL 64
#define STAPEL 8192
#define TIEFE 32

static int32_t *code; static int code_n, code_max;
static struct eintrag { int art, schluessel, start, parameter, lokale, datei, zeile; } *eintraege; static int eintrag_n, eintrag_max;
static struct { char *name; int eintrag, parameter, benutzt; } *funktionen; static int funktion_n;
static struct { char *name; int merker, benutzt; struct skript_quelle q; } *aliase; static int alias_n;
static struct { char *name; int32_t wert; } *konstanten; static int konstante_n;
static char **texte; static int text_n;				/* feste Texte */
static char *dateien[256]; static int datei_n;
static struct skript_truhe *truhen; static int truhe_n;
static struct skript_merker *eigene; static int eigen_n;		/* im Skript angelegte Variablen, Nummern hinter den Merkern des Spiels */
static struct zusatz { void *anfang; int bytes, sichern; } *eigen_zusatz;	/* zu jeder eigenen Variablen: Anfangswerte, steht im Spielstand */
static struct skript_dungeon *dungeons; static int dungeon_n;
static char *titel;
static int merker_n;
static char meldung[300];

const char *skript_meldung(void) { return meldung; }
const char *skript_titel(void) { return titel; }
static int32_t beginn[13]; static int beginn_da;
static struct skript_weg *wege; static int weg_n;
const int32_t *skript_beginn(void) { return beginn_da ? beginn : NULL; }
static struct skript_ort orte[53]; static int ort_n;
static struct skript_landweg landwege[60]; static int landweg_n;
static struct skript_stelle stellen[256]; static int stelle_n;
static struct { char *datei; int stellen; } eigene_dungeons[16]; static int eigener_dungeon_n;	/* ab 1 */
const struct skript_ort *skript_ort(int nr) { return nr >= 1 && nr <= ort_n ? &orte[nr] : NULL; }
const struct skript_landweg *skript_landweg(int nr) { return nr >= 1 && nr <= landweg_n ? &landwege[nr] : NULL; }
const struct skript_stelle *skript_stelle(int nr) { return nr < stelle_n ? &stellen[nr] : NULL; }
const char *skript_dungeondatei(int d) { return d >= 1 && d <= eigener_dungeon_n ? eigene_dungeons[d].datei : NULL; }
int skript_dungeon_stellen(int d) { return d >= 1 && d < 16 && eigene_dungeons[d].stellen; }
const struct skript_weg *skript_weg(int nr) { return nr < weg_n ? &wege[nr] : NULL; }
static struct skript_aufruf *rufe; static int ruf_n; static struct skript_quelle beginn_q;
static int funktion_alt, alias_alt, eintrag_alt, truhe_alt, weg_alt;	/* was davor liegt, gehoert zum ergaenzten Abenteuer und darf ersetzt werden */
const struct skript_dungeon *skript_dungeon(int d) { int i; for (i = dungeon_n - 1; i >= 0; i--) if (dungeons[i].dungeon == d) return &dungeons[i]; return NULL; }

static void *groesser(void *p, int n, size_t g) { p = realloc(p, (size_t)(n + 1) * g); if (!p) abort(); return p; }
const struct skript_merker *skript_merker(int m) { return m < merker_n ? &skript_merker_liste[m] : &eigene[m - merker_n]; }

/* Suche nach Namen und Ereignissen: feste Streutabelle, Wert -1 = leer */
#define STREU 8192
static struct { const char *name; int wert; } streu[STREU]; static int streu_fertig;
static unsigned int name_streu(const char *s) { unsigned int h = 5381; while (*s) h = h * 33 + (unsigned char)*s++; return h; }
static void streu_neu(const char *name, int wert) { unsigned int h = name_streu(name); while (streu[h % STREU].name) h++; streu[h % STREU].name = name; streu[h % STREU].wert = wert; }
/* Fassung der Schnittstelle, mit der das Abenteuer arbeiten will: 100 = 1.0. Neue Fassung: hier eintragen, siehe docs/dsa-script/versionen.md */
static const int fassungen[] = { 100,
#ifdef SKRIPT_PRUEFUNG
	101, 200,
#endif
	0 };
static int fassung = 100, intern_frei = 1;
static int sichtbar(int intern, int ab, int bis) { return (!intern || intern_frei) && ab <= fassung && (!bis || fassung <= bis); }
static int streu_sichtbar(int wert)
{
	if (wert & 1) { const struct skript_befehl *b = &skript_befehle[wert >> 1]; return sichtbar(b->intern, b->ab, b->bis); }
	{ const struct skript_merker *m = &skript_merker_liste[wert >> 1]; return sichtbar(m->intern, m->ab, m->bis); }
}
static int streu_suche(const char *name, int art, int alle)	/* art: 0 = Merker, 1 = Befehl; alle = auch, was dieses Abenteuer nicht sehen darf */
{
	unsigned int h = name_streu(name); int i;
	if (!streu_fertig) {
		for (merker_n = 0; skript_merker_liste[merker_n].name; merker_n++) streu_neu(skript_merker_liste[merker_n].name, merker_n * 2);
		for (i = 0; skript_befehle[i].name; i++) streu_neu(skript_befehle[i].name, i * 2 + 1);
		streu_fertig = 1;
	}
	for (; streu[h % STREU].name; h++) if ((streu[h % STREU].wert & 1) == art && !strcmp(streu[h % STREU].name, name) && (alle || streu_sichtbar(streu[h % STREU].wert))) return streu[h % STREU].wert >> 1;
	return -1;
}

static char *kopie(const char *s, int n) { char *p = malloc((size_t)n + 1); memcpy(p, s, (size_t)n); p[n] = 0; return p; }

/* ==================== Uebersetzer ==================== */
enum { T_ENDE, T_ZEILE, T_EIN, T_AUS, T_NAME, T_ZAHL, T_TEXT, T_WUERFEL, T_ZEICHEN };

static const char *q;			/* Lesestelle */
static int lesezeile, zeile, tiefe_n, tiefen[64], wartend, zeilenanfang, klammern;
static int tok, tok_zahl, tok_zahl2; static char tok_text[2000];
static jmp_buf fehlersprung;
static struct { char name[64]; } lokale[MAX_LOKAL]; static int lokal_n, lokal_max;
static int schleife_ende, schleife_anfang;	/* Ketten noch offener Spruenge, -1 = keine Schleife */

static void fehler(const char *muster, ...)
{
	va_list a; int n = snprintf(meldung, sizeof(meldung), "%s, Zeile %d: ", dateien[datei_n - 1], zeile);
	va_start(a, muster); vsnprintf(meldung + n, sizeof(meldung) - (size_t)n, muster, a); va_end(a);
	longjmp(fehlersprung, 1);
}

static struct skript_quelle hier(void) { struct skript_quelle s; s.datei = dateien[datei_n - 1]; s.zeile = zeile; return s; }

static int namenszeichen(int c) { return isalnum(c) || c == '_' || c == '.' || c >= 0x80; }

/* UTF-8 nach CP437, dem Zeichensatz des Spiels */
static int suche437(const char **p)	/* -1 = unbekannt */
{
	static const struct { const char *u; unsigned char c; } t[] = { {"ä",0x84},{"ö",0x94},{"ü",0x81},{"Ä",0x8e},{"Ö",0x99},{"Ü",0x9a},{"ß",0xe1},{"é",0x82},{"á",0xa0},{"„",'<'},{"“",'>'},{"–",'-'},{"’",'\''} };
	unsigned int i;
	if ((unsigned char)**p < 0x80) return *(*p)++;
	for (i = 0; i < sizeof(t) / sizeof(t[0]); i++) if (!strncmp(*p, t[i].u, strlen(t[i].u))) { *p += strlen(t[i].u); return t[i].c; }
	return -1;
}
static int zeichen437(const char **p) { const char *const v = *p; const int c = suche437(p); if (c < 0) fehler("Dieses Zeichen kennt das Spiel nicht: %.4s", v); return c; }

/* In Namen sind ä und ae, ö und oe, ü und ue, ß und ss gleich. Beides ist zwei Bytes lang. */
static void ohne_umlaute(char *s)
{
	static const char *const t[] = { "äae", "öoe", "üue", "ßss" }; int i;
	for (; *s; s++) for (i = 0; i < 4; i++) if (!strncmp(s, t[i], 2)) { memcpy(s, t[i] + 2, 2); s++; break; }
}

void skript_ohne_umlaute(char *s) { ohne_umlaute(s); }
int skript_fester_name(const char *name, int32_t *wert)
{
	int i; for (i = 0; i < skript_namen_anzahl; i++) if (!strcmp(skript_namen[i].name, name)) { *wert = skript_namen[i].wert; return 1; }
	return 0;
}
static int gross(int c) { return c == 0x84 ? 0x8e : c == 0x94 ? 0x99 : c == 0x81 ? 0x9a : c < 0x80 ? toupper(c) : c; }
int skript_schrift(const char *utf8, char *ziel, int platz)
{
	int n = 0;
	while (*utf8) {
		const int c = suche437(&utf8);
		if (c < 0) return -1;
		if (n + 3 > platz) return -2;
		if (c == 0xe1) { ziel[n++] = 'S'; ziel[n++] = 'S'; } else ziel[n++] = (char)gross(c);
	}
	ziel[n] = 0; return n;
}

/* zeile = Zeile des gelesenen Zeichens, lesezeile = Lesestelle */
static void lies(void)
{
	int n = 0;

	zeile = lesezeile;
	if (wartend > 0) { wartend--; tok = T_EIN; return; }
	if (wartend < 0) { wartend++; tok = T_AUS; return; }
	if (zeilenanfang) {
		int e;
		for (;;) {	/* leere Zeilen und Kommentare ueberspringen */
			for (e = 0; *q == ' ' || *q == '\t'; q++) e += *q == '\t' ? 8 - e % 8 : 1;
			if (*q == '#') while (*q && *q != '\n') q++;
			if (*q == '\r') q++;
			if (*q != '\n') break;
			q++; lesezeile++;
		}
		if (!*q) e = 0;
		zeile = lesezeile;
		zeilenanfang = 0;
		if (e > tiefen[tiefe_n]) { if (tiefe_n >= 63) fehler("zu tief eingerückt"); tiefen[++tiefe_n] = e; tok = T_EIN; return; }
		while (e < tiefen[tiefe_n]) { tiefe_n--; wartend--; }
		if (e != tiefen[tiefe_n]) fehler("Einrückung passt zu keiner Zeile darüber");
		if (wartend) { lies(); return; }
	}
	for (;;) {
		while (*q == ' ' || *q == '\t' || *q == '\r') q++;
		if (*q == '#') while (*q && *q != '\n') q++;
		if (*q == '\n' && klammern) { q++; lesezeile++; continue; }	/* in Klammern darf umgebrochen werden */
		break;
	}
	zeile = lesezeile;
	if (!*q) { tok = T_ENDE; return; }
	if (*q == '\n') { q++; lesezeile++; zeilenanfang = 1; tok = T_ZEILE; return; }
	if (isdigit((unsigned char)*q)) {
		char *e; tok_zahl = (int)strtol(q, &e, 0); q = e; tok = T_ZAHL;
		if ((*q == 'W' || *q == 'w') && isdigit((unsigned char)q[1])) { tok_zahl2 = (int)strtol(q + 1, &e, 10); q = e; tok = T_WUERFEL; }
		if (namenszeichen((unsigned char)*q)) fehler("Zahl nicht verstanden");
		return;
	}
	if (namenszeichen((unsigned char)*q)) {
		while (namenszeichen((unsigned char)*q)) { if (n >= 60) fehler("Name ist zu lang"); tok_text[n++] = *q++; }
		tok_text[n] = 0; ohne_umlaute(tok_text); tok = T_NAME; return;
	}
	if (*q == '"') {
		for (q++; *q != '"';) {
			if (!*q || *q == '\n') fehler("Text endet nicht, es fehlt \"");
			if (n >= (int)sizeof(tok_text) - 2) fehler("Text ist zu lang");
			if (*q == '\\' && q[1]) { q++; tok_text[n++] = *q == 'n' ? '@' : *q; q++; }	/* @ ist der Zeilenwechsel des Spiels */
			else tok_text[n++] = (char)zeichen437(&q);
		}
		q++; tok_text[n] = 0; tok = T_TEXT; return;
	}
	tok = T_ZEICHEN; tok_text[0] = *q++; tok_text[1] = tok_text[2] = 0;
	if (strchr("<>!:", tok_text[0]) && *q == '=') tok_text[1] = *q++;
	if (tok_text[0] == '(' || tok_text[0] == '[') klammern++;
	if (tok_text[0] == ')' || tok_text[0] == ']') klammern--;
}

static int ist(const char *s) { return (tok == T_NAME || tok == T_ZEICHEN) && !strcmp(tok_text, s); }
static int nimm(const char *s) { if (!ist(s)) return 0; lies(); return 1; }
static void brauche(const char *s) { if (!nimm(s)) fehler("hier fehlt \"%s\"", s); }
static void zeilenende(void) { if (tok == T_ENDE) return; if (tok != T_ZEILE) fehler("hier sollte die Zeile enden, gefunden: %s", tok == T_EIN ? "Einrückung" : tok_text); lies(); }

static int schreib(int32_t w) { if (code_n == code_max) code = groesser(code, (code_max = code_max * 2 + 1024), sizeof(*code)); code[code_n] = w; return code_n++; }
static int sprung(int op, int ziel) { schreib(op); return schreib(ziel); }

static int suche_alias(const char *n) { int i; for (i = 0; i < alias_n; i++) if (!strcmp(aliase[i].name, n)) { aliase[i].benutzt = 1; return aliase[i].merker; } return streu_suche(n, 0, 0); }
static void alias_neu(char *n, int merker) { aliase = groesser(aliase, alias_n, sizeof(*aliase)); aliase[alias_n].name = n; aliase[alias_n].merker = merker; aliase[alias_n].benutzt = 0; aliase[alias_n++].q = hier(); }
static int suche_lokal(const char *n) { int i; for (i = lokal_n - 1; i >= 0; i--) if (!strcmp(lokale[i].name, n)) return i; return -1; }
static int suche_befehl(const char *n) { return streu_suche(n, 1, 0); }
static int suche_funktion(const char *n) { int i; for (i = 0; i < funktion_n; i++) if (!strcmp(funktionen[i].name, n)) return i; return -1; }
static void nicht_sichtbar(const char *n, int intern, int ab, int bis);
static int suche_name(const char *n, int32_t *w)
{
	int u = 0, o = skript_namen_anzahl - 1, i;
	for (i = 0; i < konstante_n; i++) if (!strcmp(konstanten[i].name, n)) { *w = konstanten[i].wert; return 1; }
	while (u <= o) { const int m = (u + o) / 2, v = strcmp(n, skript_namen[m].name); if (!v) { if (skript_namen[m].intern && !intern_frei) nicht_sichtbar(n, 1, 100, 0); *w = skript_namen[m].wert; return 1; } if (v < 0) o = m - 1; else u = m + 1; }
	return 0;
}
/* Warum gibt es den Namen nicht? Innere und spaetere Namen nennen den Grund */
static void nicht_sichtbar(const char *n, int intern, int ab, int bis)
{
	if (intern && !intern_frei) fehler("%s gehört zum Inneren des Spiels. Wer das braucht, schreibt nutzt intern", n);
	if (ab > fassung) fehler("%s gibt es erst ab dsa_script %d.%d", n, ab / 100, ab % 100);
	fehler("%s gibt es nur bis dsa_script %d.%d", n, bis / 100, bis % 100);
}
static void unbekannt(const char *n)
{
	int i;
	if ((i = streu_suche(n, 0, 1)) >= 0) nicht_sichtbar(n, skript_merker_liste[i].intern, skript_merker_liste[i].ab, skript_merker_liste[i].bis);
	if ((i = streu_suche(n, 1, 1)) >= 0) nicht_sichtbar(n, skript_befehle[i].intern, skript_befehle[i].ab, skript_befehle[i].bis);
	fehler("unbekannt: %s", n);
}
static int neu_lokal(const char *n)
{
	if (lokal_n >= MAX_LOKAL) fehler("zu viele eigene Werte in einem Block, höchstens %d", MAX_LOKAL);
	strcpy(lokale[lokal_n].name, n); if (lokal_n + 1 > lokal_max) lokal_max = lokal_n + 1; return lokal_n++;
}
/* Die Schrift des Spiels hat nur Grossbuchstaben. %s, %d usw. bleiben stehen. */
static int fester_text(const char *v)
{
	static char s[2 * sizeof(tok_text)]; int n = 0;
	while (*v) {
		const unsigned char c = (unsigned char)*v++;
		if (c == '%') { s[n++] = '%'; while (*v && strchr("-0123456789.l", *v)) s[n++] = *v++; if (*v) s[n++] = *v++; }
		else if (c == 0xe1) { s[n++] = 'S'; s[n++] = 'S'; }
		else s[n++] = (char)gross(c);
	}
	s[n] = 0; if (n > 420) fehler("Text passt in kein Fenster: %d Zeichen, höchstens 420", n);
	texte = groesser(texte, text_n, sizeof(*texte)); texte[text_n] = kopie(s, n); return SKRIPT_TEXT + text_n++;
}

static void ausdruck(void);
static int konstante(int ab, int32_t *w)	/* steht seit ab nur eine feste Zahl oder ein fester Text da? */
{
	if (code_n - ab == 2 && code[ab] == OP_ZAHL) { *w = code[ab + 1]; return 1; }
	if (code_n - ab == 3 && code[ab] == OP_ZAHL && code[ab + 2] == OP_MINUS) { *w = -code[ab + 1]; return 1; }
	return 0;
}
static void platz(int m)	/* [i] oder [i, j], ohne Klammern Platz 0 */
{
	if (!nimm("[")) { schreib(OP_ZAHL); schreib(0); return; }
	{
		const struct skript_merker *const k = skript_merker(m); const int ab = code_n; int32_t w;
		ausdruck(); if (konstante(ab, &w) && (w < 0 || w >= k->anzahl / k->zweite)) fehler("%s hat keinen Platz %d", k->name, (int)w);
	}
	if (skript_merker(m)->zweite > 1) { brauche(","); schreib(OP_ZAHL); schreib(skript_merker(m)->zweite); schreib(OP_MAL); ausdruck(); schreib(OP_PLUS); }
	brauche("]");
}
static void einzahl(const char *wofuer, int32_t *w)	/* feste Zahl ausserhalb von Anweisungen */
{
	int minus = nimm("-");
	if (tok == T_ZAHL) *w = tok_zahl; else if (tok != T_NAME || !suche_name(tok_text, w)) fehler("%s: feste Zahl erwartet", wofuer);
	if (minus) *w = -*w;
	lies();
}

/* Passt eine feste Angabe zur Art im Muster? Was erst beim Spielen feststeht, prueft lauf() */
static void angabe_pruefen(const char *name, char art, int32_t w)
{
	if (art == 'h' && (w < 0 || w > 6) || art == 'H' && (w < -1 || w > 6)) fehler("diesen Helden gibt es nicht");
	if (art == 't' && w < SKRIPT_TEXT || art == 'T' && w && w < SKRIPT_TEXT) fehler("hier wird ein Text gebraucht, keine Zahl");
	if (art == 'z' && w >= SKRIPT_TEXT) fehler("%s: hier wird eine Zahl gebraucht, kein Text", name);
}
static void vorlage_pruefen(const struct skript_aufruf *a, int n)	/* format: so viele Werte wie Platzhalter, und von der richtigen Art */
{
	const char *v = texte[a->wert[0] - SKRIPT_TEXT]; int k = 0;
	for (; *v; v++) if (*v == '%') {
		v++; while (*v && strchr("-0123456789.l", *v)) v++;
		if (*v == '%') continue;
		if (!*v || !strchr("sdiuc", *v)) fehler("format: %%%c gibt es nicht, nur %%s, %%d und %%%%", *v ? *v : ' ');
		if (++k < 4 && a->fest >> k & 1) angabe_pruefen("format", *v == 's' ? 't' : 'z', a->wert[k]);
	}
	if (k != n - 1) fehler("format: die Vorlage hat %d Platzhalter, dahinter stehen %d Werte", k, n - 1);
}
/* Parameter eines Befehls oder einer Funktion, klammer = in Klammern */
static struct skript_aufruf gelesen;	/* feste Angaben des letzten parameter() */
static int parameter(const char *muster, int klammer, const char *name)
{
	int n = 0, freiwillig = 0; struct skript_aufruf a; memset(&a, 0, sizeof(a)); a.q = hier();
	if (!(klammer ? ist(")") : tok == T_ZEILE || tok == T_ENDE)) do {
		if (muster && *muster == '?') { freiwillig = 1; muster++; }
		if (muster && !*muster) fehler("%s: zu viele Angaben", name);
		if (muster && *muster == 'm') {
			const int m = tok == T_NAME ? suche_alias(tok_text) : -1;
			if (m < 0) fehler("%s: hier muss ein Merker stehen", name);
			lies(); platz(m); schreib(OP_PLATZ); schreib(m);
		} else {
			const int ab = code_n; int32_t w; ausdruck();
			if (konstante(ab, &w)) {
				if (n < 4) { a.fest |= 1 << n; a.wert[n] = w; }
				if (muster && !(n && !strcmp(name, "format"))) angabe_pruefen(name, *muster == '*' ? muster[-1] : *muster, w);
			}
		}
		n++;
		if (muster && *muster != '*') muster++;
	} while (nimm(","));
	if (muster && *muster && *muster != '?' && *muster != '*' && !freiwillig) fehler("%s: es fehlen Angaben", name);
	gelesen = a; return n;
}
static void aufruf(const char *name, int klammer)
{
	const int b = suche_befehl(name), f = b < 0 ? suche_funktion(name) : -1; int n;
	if (b < 0 && f < 0) unbekannt(name);
	n = parameter(b >= 0 ? skript_befehle[b].muster : NULL, klammer, name);
	if (f >= 0 && n != funktionen[f].parameter) fehler("%s braucht %d Angaben, nicht %d", name, funktionen[f].parameter, n);
	if (f >= 0) funktionen[f].benutzt = 1;
	else {
		gelesen.befehl = skript_befehle[b].name; if (!strcmp(name, "format") && gelesen.fest & 1) vorlage_pruefen(&gelesen, n);
		rufe = groesser(rufe, ruf_n, sizeof(*rufe)); rufe[ruf_n++] = gelesen;
	}
	schreib(b >= 0 ? OP_BEFEHL : OP_FUNKTION); schreib(b >= 0 ? b : funktionen[f].eintrag); schreib(n);
}

static void grundwert(void)
{
	char name[64]; int32_t w; int i;
	if (tok == T_ZAHL) { schreib(OP_ZAHL); schreib(tok_zahl); lies(); return; }
	if (tok == T_TEXT) { schreib(OP_ZAHL); schreib(fester_text(tok_text)); lies(); return; }
	if (tok == T_WUERFEL) {
		i = suche_befehl("wuerfle"); schreib(OP_ZAHL); schreib(tok_zahl); schreib(OP_ZAHL); schreib(tok_zahl2); schreib(OP_BEFEHL); schreib(i); schreib(2); lies(); return;
	}
	if (nimm("(")) { ausdruck(); brauche(")"); return; }
	if (tok != T_NAME) fehler("hier fehlt ein Wert%s%s", tok == T_ZEICHEN ? ", gefunden: " : "", tok == T_ZEICHEN ? tok_text : "");
	strcpy(name, tok_text); lies();
	if (!strcmp(name, "wahr") || !strcmp(name, "falsch")) { schreib(OP_ZAHL); schreib(name[0] == 'w'); return; }
	if (ist("(") && !strcmp(name, "wahl")) {	/* wahl(bedingung, dann, sonst): nur der passende Teil laeuft */
		int s, ende; lies(); ausdruck(); brauche(","); s = sprung(OP_SPRUNG_FALSCH, 0); ausdruck(); brauche(","); ende = sprung(OP_SPRUNG, 0);
		code[s] = code_n; ausdruck(); brauche(")"); code[ende] = code_n; return;
	}
	if (nimm("(")) { aufruf(name, 1); brauche(")"); return; }
	if (nimm(":=")) {	/* Zuweisung mitten im Ausdruck */
		const int m = suche_lokal(name) < 0 ? suche_alias(name) : -1;
		if (m >= 0) { schreib(OP_ZAHL); schreib(0); ausdruck(); schreib(OP_SETZE_LIES); schreib(m); return; }
		ausdruck(); if ((i = suche_lokal(name)) < 0) i = neu_lokal(name);
		schreib(OP_DOPPELT); schreib(OP_SETZE_LOKAL); schreib(i); return;
	}
	if ((i = suche_lokal(name)) >= 0) { schreib(OP_LOKAL); schreib(i); return; }
	if ((i = suche_alias(name)) >= 0) {
		platz(i); if (nimm(":=")) { ausdruck(); schreib(OP_SETZE_LIES); } else schreib(OP_MERKER); schreib(i); return;
	}
	if (suche_name(name, &w)) { schreib(OP_ZAHL); schreib(w); return; }
	if (suche_befehl(name) >= 0 || suche_funktion(name) >= 0) fehler("%s braucht Klammern: %s(...)", name, name);
	unbekannt(name);
}
static void vorzeichen(void) { if (nimm("-")) { vorzeichen(); schreib(OP_MINUS); } else grundwert(); }
static void punkt(void) { vorzeichen(); while (ist("*") || ist("/") || ist("%")) { const int c = tok_text[0]; int ab; int32_t w; lies(); ab = code_n; vorzeichen(); if (c != '*' && konstante(ab, &w) && !w) fehler("durch 0 geteilt"); schreib(c == '*' ? OP_MAL : c == '/' ? OP_DURCH : OP_REST); } }
static void strich(void) { punkt(); while (ist("+") || ist("-")) { const int c = tok_text[0]; lies(); punkt(); schreib(c == '+' ? OP_PLUS : OP_ABZUG); } }
static void vergleich(void)
{
	static const char *const z[] = { "=", "!=", "<", ">", "<=", ">=" }; int i;
	strich();
	for (i = 0; i < 6; i++) if (ist(z[i])) { lies(); strich(); schreib(OP_GLEICH + i); return; }
}
static void verneinung(void) { if (nimm("nicht")) { verneinung(); schreib(OP_NICHT); } else vergleich(); }
static void und_kette(void) { verneinung(); while (nimm("und")) { const int s = sprung(OP_UND, 0); verneinung(); schreib(OP_WAHR); code[s] = code_n; } }
static void ausdruck(void) { und_kette(); while (nimm("oder")) { const int s = sprung(OP_ODER, 0); und_kette(); schreib(OP_WAHR); code[s] = code_n; } }

static void block(void);
static void loese(int kette, int ziel) { while (kette > 0) { const int n = code[kette]; code[kette] = ziel; kette = n; } }

static void anweisung(void)
{
	char name[64]; int i;
	if (tok != T_NAME) fehler("hier sollte eine Anweisung stehen");
	schreib(OP_ZEILE); schreib(zeile);
	if (nimm("wenn")) {
		int ende = 0, s;
		ausdruck(); s = sprung(OP_SPRUNG_FALSCH, 0); block();
		while (nimm("sonst")) {
			ende = sprung(OP_SPRUNG, ende); code[s] = code_n; s = 0;
			if (nimm("wenn")) { schreib(OP_ZEILE); schreib(zeile); ausdruck(); s = sprung(OP_SPRUNG_FALSCH, 0); block(); } else { block(); break; }
		}
		if (s) code[s] = code_n;
		loese(ende, code_n); return;
	}
	if (ist("solange") || ist("fuer")) {
		const int fuer = ist("fuer"), ende_alt = schleife_ende, anfang_alt = schleife_anfang; int anfang, s, v = 0, grenze = 0;
		lies();
		if (fuer) {
			if (tok != T_NAME) fehler("für: hier fehlt ein Name");
			strcpy(name, tok_text); lies(); brauche("von"); ausdruck(); v = neu_lokal(name); schreib(OP_SETZE_LOKAL); schreib(v);
			brauche("bis"); ausdruck(); grenze = neu_lokal(" "); schreib(OP_SETZE_LOKAL); schreib(grenze);
			anfang = code_n; schreib(OP_LOKAL); schreib(v); schreib(OP_LOKAL); schreib(grenze); schreib(OP_KLEINERGLEICH);
		} else { anfang = code_n; ausdruck(); }
		s = sprung(OP_SPRUNG_FALSCH, 0); schleife_ende = schleife_anfang = 0; block();
		loese(schleife_anfang, code_n);
		if (fuer) { schreib(OP_LOKAL); schreib(v); schreib(OP_ZAHL); schreib(1); schreib(OP_PLUS); schreib(OP_SETZE_LOKAL); schreib(v); }
		sprung(OP_SPRUNG, anfang); code[s] = code_n; loese(schleife_ende, code_n);
		schleife_ende = ende_alt; schleife_anfang = anfang_alt; if (fuer) strcpy(lokale[v].name, " "); return;
	}
	if (nimm("wiederhole")) {
		const int ende_alt = schleife_ende, anfang_alt = schleife_anfang, anfang = code_n;
		schleife_ende = schleife_anfang = 0; block(); loese(schleife_anfang, code_n);
		if (!ist("bis")) fehler("nach wiederhole und dem Block fehlt bis");
		schreib(OP_ZEILE); schreib(zeile); lies(); ausdruck(); sprung(OP_SPRUNG_FALSCH, anfang); loese(schleife_ende, code_n);
		schleife_ende = ende_alt; schleife_anfang = anfang_alt; zeilenende(); return;
	}
	if (nimm("abbruch")) { if (schleife_ende < 0) fehler("abbruch geht nur in einer Schleife"); schleife_ende = sprung(OP_SPRUNG, schleife_ende); zeilenende(); return; }
	if (nimm("weiter")) { if (schleife_ende < 0) fehler("weiter geht nur in einer Schleife"); schleife_anfang = sprung(OP_SPRUNG, schleife_anfang); zeilenende(); return; }
	if (nimm("zurueck")) { if (tok == T_ZEILE || tok == T_ENDE) { schreib(OP_ZAHL); schreib(0); } else ausdruck(); schreib(OP_ZURUECK); zeilenende(); return; }
	if (nimm("nichts")) { zeilenende(); return; }
	if (ist("sonst")) fehler("sonst ohne wenn");
	strcpy(name, tok_text); lies();
	if (ist("=") || ist("[")) {
		if ((i = suche_alias(name)) >= 0 && suche_lokal(name) < 0) {
			platz(i); brauche("="); ausdruck(); schreib(OP_SETZE_MERKER); schreib(i);
		} else {
			int32_t w; brauche("=");
			if (suche_name(name, &w)) fehler("%s ist ein fester Name", name);
			ausdruck(); if ((i = suche_lokal(name)) < 0) i = neu_lokal(name);
			schreib(OP_SETZE_LOKAL); schreib(i);
		}
		zeilenende(); return;
	}
	if (ist("(")) { lies(); aufruf(name, 1); brauche(")"); } else aufruf(name, 0);
	schreib(OP_WEG); zeilenende();
}
static void block(void)
{
	int vorbei = 0;
	zeilenende(); if (tok != T_EIN) fehler("hier fehlt ein eingerückter Block"); lies();
	while (tok != T_AUS && tok != T_ENDE) {
		if (vorbei == 1) { pruefung_hinweis(hier(), "diese Zeile wird nie erreicht"); vorbei = 2; }
		if (!vorbei && (ist("zurueck") || ist("abbruch") || ist("weiter"))) vorbei = 1;
		anweisung();
	}
	if (tok == T_AUS) lies();
}

/* ein Eintrag = Ereignis oder Funktion */
static int *ereignis_streu, ereignis_max;	/* Nummer + 1 des Eintrags */
static int ereignis_zahl[EV_ZAHL];
static unsigned int ereignis_h(int art, int schluessel) { return (unsigned int)art * 40503u + (unsigned int)schluessel * 2654435761u; }
static void ereignis_merken(int e) { unsigned int h = ereignis_h(eintraege[e].art, eintraege[e].schluessel); h ^= h >> 15; while (ereignis_streu[h % (unsigned)ereignis_max]) h++; ereignis_streu[h % (unsigned)ereignis_max] = e + 1; }
static void ereignisse_ordnen(void)
{
	int i; free(ereignis_streu); ereignis_max = eintrag_n * 2 + 64; ereignis_streu = calloc((size_t)ereignis_max, sizeof(int)); memset(ereignis_zahl, 0, sizeof(ereignis_zahl));
	for (i = 0; i < eintrag_n; i++) if (eintraege[i].art < EV_ZAHL) { ereignis_merken(i); ereignis_zahl[eintraege[i].art]++; }
}
static int eintrag_neu(int art, int schluessel)
{
	int i;
	if (art != EV_FUNKTION) for (i = 0; i < eintrag_n; i++) if (eintraege[i].art == art && eintraege[i].schluessel == schluessel) { if (i < eintrag_alt) { eintraege[i].art = EV_ERSETZT; continue; } fehler("dieses Ereignis gibt es schon in %s", dateien[eintraege[i].datei]); }
	eintraege = groesser(eintraege, eintrag_n, sizeof(*eintraege)); memset(&eintraege[eintrag_n], 0, sizeof(*eintraege));
	eintraege[eintrag_n].art = art; eintraege[eintrag_n].schluessel = schluessel; eintraege[eintrag_n].datei = datei_n - 1; eintraege[eintrag_n].zeile = zeile; return eintrag_n++;
}
static void eintrag_block(int e)
{
	eintraege[e].start = code_n; eintraege[e].datei = datei_n - 1; lokal_max = lokal_n; schleife_ende = schleife_anfang = -1;
	block(); schreib(OP_ZAHL); schreib(0); schreib(OP_ZURUECK);
	eintraege[e].lokale = lokal_max; lokal_n = 0;
}
static int namensliste(void)	/* (a, b, c) */
{
	if (!nimm("(")) return 0;
	if (!ist(")")) do { if (tok != T_NAME) fehler("hier fehlt ein Name"); neu_lokal(tok_text); lies(); } while (nimm(","));
	brauche(")"); return lokal_n;
}
static int32_t feld_lesen(void)
{
	int32_t e, x, y; einzahl("Feld", &e); brauche(","); einzahl("Feld", &x); brauche(","); einzahl("Feld", &y);
	if (e < 0 || e > 15 || x < 0 || x > 15 || y < 0 || y > 15) fehler("Feld gibt es nicht");
	return e << 12 | x << 8 | y;
}
static void blockanfang(void) { zeilenende(); if (tok != T_EIN) fehler("hier fehlt ein eingerückter Block"); lies(); }
static void blockende(void) { if (tok == T_AUS) lies(); }
static void (*truhenteil(void))(void)
{
	int i; if (tok != T_NAME) fehler("hier fehlt der Name eines Truhenteils");
	for (i = 0; skript_truhenteile[i].name; i++) if (!strcmp(skript_truhenteile[i].name, tok_text)) { lies(); zeilenende(); return skript_truhenteile[i].f; }
	fehler("diesen Truhenteil gibt es nicht: %s", tok_text); return NULL;
}
static void truhe_block(int d)
{
	struct skript_truhe t; int32_t w; const int f = feld_lesen(); const int k = d << 16 | f;
	memset(&t, 0, sizeof(t)); t.dungeon = d; t.feld = f; t.inhalt = -1; t.q = hier();
	blockanfang();
	while (tok != T_AUS && tok != T_ENDE) {
		if (nimm("oeffnen")) { if (tok == T_ZEILE) { t.oeffnen_skript = 1; eintrag_block(eintrag_neu(EV_truhe_oeffnen, k)); } else t.oeffnen = truhenteil(); }
		else if (nimm("falle")) { if (tok == T_ZEILE) { t.falle_skript = 1; eintrag_block(eintrag_neu(EV_truhe_falle, k)); } else t.falle = truhenteil(); }
		else if (nimm("beute")) { t.beute_skript = 1; eintrag_block(eintrag_neu(EV_truhe_beute, k)); }
		else if (nimm("inhalt")) { if (tok != T_NAME || (t.inhalt = suche_alias(tok_text)) < 0) fehler("inhalt: hier muss ein Merker stehen"); lies(); zeilenende(); }
		else if (nimm("schloss")) { einzahl("schloss", &w); t.schloss = w; zeilenende(); }
		else if (nimm("ap")) { einzahl("ap", &w); t.ap = w; zeilenende(); }
		else if (nimm("geld")) { einzahl("geld", &w); t.geld = w; zeilenende(); }
		else if (nimm("proviant")) { einzahl("proviant", &w); t.proviant = w; zeilenende(); }
		else fehler("in einer Truhe gibt es nur öffnen, falle, beute, inhalt, schloss, ap, geld und proviant");
	}
	blockende(); for (w = 0; w < truhe_alt; w++) if (truhen[w].dungeon == d && truhen[w].feld == f) { truhen[w] = t; return; }
	truhen = groesser(truhen, truhe_n, sizeof(*truhen)); truhen[truhe_n++] = t;
}
static void dungeon_block(void)
{
	int32_t d, w; struct skript_dungeon k = { 0 }; int eingang = 0; einzahl("dungeon", &d);
	if (tok == T_TEXT) lies(); else if (eigener_dungeon_n) fehler("dungeon: hier fehlt die Datei, zum Beispiel dungeon grab \"grab\"");
	blockanfang(); k.dungeon = d; k.bilder = 2;
	while (tok != T_AUS && tok != T_ENDE) {
		if (nimm("schritt")) eintrag_block(eintrag_neu(EV_dungeon_schritt, d));
		else if (nimm("kampftext")) { const int e = eintrag_neu(EV_kampf_einleitung, d); eintraege[e].parameter = namensliste(); eintrag_block(e); }
		else if (nimm("truhe")) truhe_block(d);
		else if (nimm("stelle")) { const int f = feld_lesen(); if (d < 1 || d > 15) fehler("dungeon: 1 bis 15"); eigene_dungeons[d].stellen = 1; eintrag_block(eintrag_neu(EV_dungeon_stelle, d << 16 | f)); }
		else if (nimm("eingang")) {
			const int f = feld_lesen(); brauche(","); einzahl("blick", &w); if (w < 0 || w > 3) fehler("eingang: Blick ist nord, ost, süd oder west");
			eingang = 1; k.q = hier(); k.eingang[0] = f >> 8 & 15; k.eingang[1] = f & 15; k.eingang[2] = w; k.eingang[3] = f >> 12; zeilenende();
		} else if (nimm("bilder")) {
			static const char *const art[] = { "holz", "marmor", "stein" }; int i;
			for (i = 0; i < 3 && !ist(art[i]); i++) { }
			if (i == 3) fehler("bilder: holz, marmor oder stein"); k.bilder = i; lies(); zeilenende();
		} else if (nimm("abblenden")) { k.abblenden = 1; zeilenende(); }
		else fehler("in einem Dungeon gibt es nur eingang, bilder, abblenden, schritt, stelle, truhe und kampftext, nicht %s", tok_text);
	}
	blockende(); if (eingang) { dungeons = groesser(dungeons, dungeon_n, sizeof(*dungeons)); dungeons[dungeon_n++] = k; }
}
static void variable_neu(char *name, int groesse, int anzahl, int sichern)
{
	struct skript_merker m; memset(&m, 0, sizeof(m)); m.name = name; m.p = calloc((size_t)anzahl, (size_t)groesse); m.anzahl = anzahl; m.groesse = (signed char)groesse; m.vorzeichen = groesse > 1; m.zweite = 1;
	eigen_zusatz = groesser(eigen_zusatz, eigen_n, sizeof(*eigen_zusatz)); eigen_zusatz[eigen_n].anfang = NULL; eigen_zusatz[eigen_n].bytes = groesse * anzahl; eigen_zusatz[eigen_n].sichern = sichern;
	eigene = groesser(eigene, eigen_n, sizeof(*eigene)); eigene[eigen_n++] = m;
	alias_neu(name, merker_n + eigen_n - 1);
}
static char *neuer_name(const char *wofuer)
{
	if (tok != T_NAME) fehler("%s: hier fehlt ein Name", wofuer);
	if (suche_alias(tok_text) >= 0) fehler("%s gibt es schon", tok_text);
	{ char *n = kopie(tok_text, (int)strlen(tok_text)); lies(); return n; }
}

/* Zeilen dsa_script und nutzt stehen irgendwo im Ordner und gelten fuer ihn ganz: vorher suchen */
static int wort(const char **p, const char *w) { const size_t l = strlen(w); if (strncmp(*p, w, l) || namenszeichen((unsigned char)(*p)[l])) return 0; for (*p += l; **p == ' ' || **p == '\t'; (*p)++) { } return 1; }
static int zeilenrest_leer(const char *p) { while (*p == ' ' || *p == '\t' || *p == '\r') p++; return !*p || *p == '\n' || *p == '#'; }
static void zeile_weg(void) { while (*q && *q != '\n') q++; lies(); zeilenende(); }	/* schon gelesen */
static void kopfzeilen(int n, char **namen, char **inhalte)
{
	static const char wie[] = "Schreib dsa_script 1.0"; int i, f = 0, hier;
	fassung = 0; intern_frei = 0;
	for (i = 0; i < n; i++) {
		static const char *const nur[] = { "nutzt", "abenteuer", "ergänzt", "ergaenzt", "lade" }; int j;
		const char *p = inhalte[i]; dateien[datei_n] = namen[i]; datei_n++;	/* nur fuer die Meldung */
		if (!strncmp(p, "\xef\xbb\xbf", 3)) p += 3;
		for (zeile = 1, hier = 0; ; zeile++) {
			if (i) for (j = 0; j < 5; j++) { const char *v = p; if (wort(&v, nur[j])) fehler("%s steht nur in start.abt und gilt für alle Dateien", nur[j]); }
			if (wort(&p, "dsa_script")) {
				int h, m, l = 0, k;
				if (sscanf(p, "%d.%d%n", &h, &m, &l) < 2 || !l || h < 0 || h > 99 || m < 0 || m > 99 || !zeilenrest_leer(p + l)) fehler("Fassung nicht verstanden. %s", wie);
				if (hier++) fehler("dsa_script steht schon in einer anderen Zeile");
				if (i && f && fassung != h * 100 + m) fehler("Hier steht dsa_script %d.%d, in start.abt aber %d.%d. Alle Dateien eines Abenteuers brauchen dieselbe Fassung", h, m, fassung / 100, fassung % 100);
				fassung = h * 100 + m; for (k = 0; fassungen[k] && fassungen[k] != fassung; k++) { }
				if (!fassungen[k]) { char z[60] = ""; for (k = 0; fassungen[k]; k++) sprintf(z + strlen(z), "%s%d.%d", k ? ", " : "", fassungen[k] / 100, fassungen[k] % 100); fehler("Das Abenteuer braucht dsa_script %d.%d, dieses Spiel kann %s", h, m, z); }
				f = 1;
			} else if (wort(&p, "nutzt")) { if (!wort(&p, "intern") || !zeilenrest_leer(p)) fehler("nach nutzt gibt es nur intern"); intern_frei = 1; }
			while (*p && *p != '\n') p++;
			if (!*p++) break;
		}
		datei_n--; if (!f) break;	/* start.abt muss sie nennen */
	}
	if (!f) { zeile = 1; dateien[datei_n] = namen[0]; datei_n++; fehler("Im Abenteuer fehlt die Zeile, mit welcher Fassung es arbeitet. %s", wie); }
}

static void datei_beginnen(const char *quelltext) { if (!strncmp(quelltext, "\xef\xbb\xbf", 3)) quelltext += 3; q = quelltext; lesezeile = 1; tiefe_n = tiefen[0] = wartend = klammern = lokal_n = 0; zeilenanfang = 1; lies(); }

/* ---------- eigene Welt ---------- */
static void eigener_name(char *n, int32_t w)
{
	int32_t alt; if (suche_name(n, &alt)) fehler("%s gibt es schon", n);
	konstanten = groesser(konstanten, konstante_n, sizeof(*konstanten)); konstanten[konstante_n].name = n; konstanten[konstante_n++].wert = w;
}
static char *dateiname(const char *wofuer)
{
	const char *p = tok_text; char *n; if (tok != T_TEXT) fehler("%s: hier fehlt der Name der Datei in Anführungszeichen", wofuer);
	for (; *p; p++) if (!isalnum((unsigned char)*p) && *p != '_' && *p != '-') fehler("%s: im Dateinamen gehen nur Buchstaben ohne Umlaute, Ziffern, _ und -, ohne Endung", wofuer);
	if (p == tok_text || p - tok_text > 40) fehler("%s: der Dateiname ist leer oder zu lang", wofuer);
	n = kopie(tok_text, (int)strlen(tok_text)); lies(); return n;
}
/* vor allem anderen: die Namen, damit sie ueberall gelten, egal in welcher Datei sie stehen */
static void weltnamen(void)
{
	int tiefe = 0;
	while (tok != T_ENDE) {
		const int kreuzung = ist("kreuzung");
		if (tok == T_EIN) tiefe++; else if (tok == T_AUS) tiefe--;
		if (tiefe || tok != T_NAME) { lies(); continue; }
		if (ist("dsa_script") || ist("nutzt")) { zeile_weg(); continue; }
		if (nimm("ort") || nimm("kreuzung")) {
			struct skript_ort o; int32_t w; memset(&o, 0, sizeof(o)); o.kreuzung = kreuzung; o.q = hier();
			if (ort_n == 52) fehler("höchstens 52 Orte und Kreuzungen");
			o.name = neuer_name("ort"); if (tok != T_TEXT) fehler("%s: hier fehlt die Aufschrift in Anführungszeichen", o.name);
			{ const int t = fester_text(tok_text); o.titel = texte[t - SKRIPT_TEXT]; } lies();
			brauche(","); einzahl("x", &w); o.x = w; brauche(","); einzahl("y", &w); o.y = w;
			if (o.x < 0 || o.x > 318 || o.y < 0 || o.y > 198) fehler("%s liegt nicht auf der Karte (0 bis 318, 0 bis 198)", o.name);
			orte[++ort_n] = o; eigener_name(o.name, ort_n);
		} else if (nimm("weg")) {
			if (landweg_n == 59) fehler("höchstens 59 Wege");
			memset(&landwege[++landweg_n], 0, sizeof(landwege[0])); landwege[landweg_n].q = hier(); landwege[landweg_n].name = neuer_name("weg"); eigener_name(landwege[landweg_n].name, landweg_n);
		} else if (nimm("dungeon")) {
			char *n; if (tok != T_NAME) { lies(); continue; }
			n = kopie(tok_text, (int)strlen(tok_text)); lies(); if (tok != T_TEXT) continue;	/* vorhandener Name */
			if (eigener_dungeon_n == 15) fehler("höchstens 15 Dungeons");
			eigene_dungeons[++eigener_dungeon_n].datei = dateiname(n); eigener_name(n, eigener_dungeon_n);
		} else lies();
	}
}
static void nur_eigenstaendig(const char *was) { if (!titel) fehler("%s gibt es nur in eigenständigen Abenteuern, siehe abenteuer \"Titel\"", was); }
static void ort_block(int kreuzung)
{
	int32_t nr; struct skript_ort *o;
	einzahl("ort", &nr); o = &orte[nr];
	nur_eigenstaendig(kreuzung ? "kreuzung" : "ort");
	while (tok != T_ZEILE && tok != T_ENDE) lies();
	if (tok == T_ZEILE) lies();
	if (tok == T_EIN) {
		lies();
		while (tok != T_AUS && tok != T_ENDE) {
			if (!kreuzung && nimm("plan")) {
				int32_t w; if (tok == T_TEXT) o->datei = dateiname("plan"); else { einzahl("plan", &w); if (w < 1 || w > 52) fehler("plan: diesen Ort gibt es im Original nicht"); o->plan = w; } zeilenende();
			} else if (!kreuzung && nimm("stelle")) {
				int32_t x, y; einzahl("x", &x); brauche(","); einzahl("y", &y); if (x < 0 || x > 31 || y < 0 || y > 15) fehler("stelle: dieses Feld gibt es nicht");
				eintrag_block(eintrag_neu(EV_ort_stelle, nr << 16 | x << 8 | y));
			} else if (kreuzung && nimm("ankunft")) eintrag_block(eintrag_neu(EV_kreuzung_ankunft, nr));
			else fehler(kreuzung ? "in einer Kreuzung gibt es nur ankunft, nicht %s" : "in einem Ort gibt es nur plan und stelle, nicht %s", tok_text);
		}
		blockende();
	}
	if (!kreuzung && !o->datei && !o->plan) fehler("der Ort %s braucht einen Stadtplan: plan \"datei\"", o->name);
}
static void ortsangabe(const char *wofuer, int *ort, int *platz)
{
	int32_t w; einzahl(wofuer, &w); if (!skript_ort(w)) fehler("%s: das ist kein eigener Ort", wofuer); *ort = w; *platz = 1;
	if (tok == T_ZAHL) { einzahl(wofuer, &w); if (w < 1 || w > 99) fehler("%s: Nummer des Wegweisers", wofuer); if (orte[*ort].kreuzung) fehler("%s: eine Kreuzung hat keine Nummern", wofuer); *platz = w; }
}
static void weg_block(void)
{
	int32_t nr, w; struct skript_landweg *l; int n = 0; int16_t p[2 * 64];
	einzahl("weg", &nr); l = &landwege[nr];
	nur_eigenstaendig("weg"); blockanfang();
	while (tok != T_AUS && tok != T_ENDE) {
		if (nimm("von")) { ortsangabe("von", &l->von, &l->von_platz); brauche("nach"); ortsangabe("nach", &l->nach, &l->nach_platz); if (l->von == l->nach) fehler("ein Weg verbindet zwei verschiedene Orte"); zeilenende(); }
		else if (nimm("laenge")) { einzahl("länge", &w); if (w < 1 || w > 255) fehler("länge: 1 bis 255 Meilen"); l->laenge = w; zeilenende(); }
		else if (nimm("tempo")) { einzahl("tempo", &w); if (w < -50 || w > 100) fehler("tempo: -50 bis 100 Prozent"); l->tempo = w / 10; zeilenende(); }
		else if (nimm("begegnungen")) { einzahl("begegnungen", &w); if (w < 0 || w > 100) fehler("begegnungen: 0 bis 100 Prozent am Tag"); l->begegnungen = w; zeilenende(); }
		else if (nimm("ueber")) {
			do { if (n == 64) fehler("über: höchstens 64 Punkte"); einzahl("x", &w); if (w < 0 || w > 319) fehler("über: x liegt nicht auf der Karte"); p[2 * n] = (int16_t)w; brauche(","); einzahl("y", &w); if (w < 0 || w > 199) fehler("über: y liegt nicht auf der Karte"); p[2 * n++ + 1] = (int16_t)w; } while (nimm(","));
			zeilenende();
		} else if (nimm("stelle")) {
			int i, k = 0; einzahl("stelle", &w); if (!l->laenge) fehler("länge muss vor stelle stehen"); if (w < 1 || w >= l->laenge) fehler("stelle: 1 bis %d Meilen", l->laenge - 1);
			for (i = 0; i < stelle_n; i++) k += stellen[i].weg == nr; if (k == 15) fehler("höchstens 15 Stellen an einem Weg"); if (stelle_n == 150) fehler("höchstens 150 Stellen an allen Wegen");
			stellen[stelle_n].weg = nr; stellen[stelle_n++].meile = w; eintrag_block(eintrag_neu(EV_reiseereignis, stelle_n));
		} else fehler("in einem Weg gibt es nur von ... nach, länge, über, tempo, begegnungen und stelle, nicht %s", tok_text);
	}
	if (!l->von || !l->laenge) fehler("der Weg %s braucht von ... nach und länge", l->name);
	l->punkte = n; if (n) l->punkt = memcpy(malloc((size_t)n * 4), p, (size_t)n * 4); blockende();
}

/* erster Durchgang: Vereinbarungen und Namen der Funktionen, damit die Reihenfolge der Dateien egal ist */
static void vereinbarungen(void)
{
	char name[64];
	while (tok != T_ENDE) {
		if (ist("dsa_script") || ist("nutzt")) zeile_weg();
		else if (nimm("merker")) {
			char *n = neuer_name("merker"); int m; int32_t w = 1; int i = 0;
			if (nimm("[")) { einzahl(n, &w); brauche("]"); if (w < 1 || w > 128) fehler("merker: zwischen 1 und 128 Plätzen"); i = -1; }
			if (!ist("=") || i < 0) {	/* eigener Merker, steht im Spielstand */
				variable_neu(n, 2, w, 1); i = 0;
				if (nimm("=")) do { int32_t v; if (i >= w) fehler("%s: zu viele Werte", n); einzahl(n, &v); ((int16_t *)eigene[eigen_n - 1].p)[i++] = (int16_t)v; } while (nimm(","));
				zeilenende(); continue;
			}
			lies();
			if (tok == T_ZAHL || ist("-")) { int32_t v; einzahl(n, &v); variable_neu(n, 2, 1, 1); *(int16_t *)eigene[eigen_n - 1].p = (int16_t)v; zeilenende(); continue; }
			if (tok != T_NAME || (m = streu_suche(tok_text, 0, 0)) < 0) unbekannt(tok_text);
			alias_neu(n, m); lies(); zeilenende();
		} else if (nimm("zahl")) {
			int32_t w; char *n = neuer_name("zahl"); brauche("="); einzahl(n, &w);
			konstanten = groesser(konstanten, konstante_n, sizeof(*konstanten)); konstanten[konstante_n].name = n; konstanten[konstante_n++].wert = w; zeilenende();
		} else if (nimm("variable")) {
			char *n = neuer_name("variable"); int32_t w = 1; int i = 0;
			if (nimm("[")) { einzahl(n, &w); brauche("]"); if (w < 1 || w > 4096) fehler("variable: zwischen 1 und 4096 Plätzen"); }
			variable_neu(n, 4, w, 0);
			if (nimm("=")) do { if (i >= w) fehler("%s: zu viele Werte", n); einzahl(n, (int32_t *)eigene[eigen_n - 1].p + i++); } while (nimm(","));
			zeilenende();
		} else if (nimm("inhalt")) {	/* Gegenstaende einer eigenen Truhe */
			char *n = neuer_name("inhalt"); uint8_t b[64]; int32_t w; int i = 0; brauche("=");
			do { if (i >= 63) fehler("%s: zu viele Gegenstände", n); einzahl(n, &w); b[i++] = (uint8_t)w; } while (nimm(","));
			b[i++] = 0xff; variable_neu(n, 1, i, 2); memcpy(eigene[eigen_n - 1].p, b, (size_t)i); zeilenende();
		} else if (nimm("beginn")) {	/* Stadt, Ortsart, Nummer, x, y, x und y davor, Blick, Stunde, Wochentag, Tag, Monat, Jahr */
			static const int32_t ueblich[8] = { 0, 8, 4, 1, 1, 15 }; int i; beginn_q = hier();
			for (i = 0; i < 4; i++) { if (i) brauche(","); einzahl("beginn", &beginn[i]); }
			if (nimm(",")) for (; i < 13; i++) { if (i > 4) brauche(","); einzahl("beginn", &beginn[i]); }
			else { const int32_t x = beginn[1], y = beginn[2], b = beginn[3]; beginn[1] = beginn[2] = 0; beginn[3] = beginn[5] = x; beginn[4] = beginn[6] = y; beginn[7] = b; memcpy(beginn + 8, ueblich + 1, 5 * sizeof(*beginn)); }	/* Ort, x, y, Blick */
			beginn_da = 1; zeilenende();
		} else if (ist("wegweiser") || ist("hafen")) {	/* Ort, Nummer im Ort, Wege (ohne: die Liste der Spieldatei) */
			struct skript_weg g; uint8_t b[32]; int32_t w; int i = 0; g.hafen = ist("hafen"); g.wege = NULL; lies();
			einzahl("Ort", &w); g.ort = (signed char)w; brauche(","); einzahl("Nummer", &w); g.platz = (signed char)w;
			while (nimm(",")) { if (i >= 31) fehler("zu viele Wege"); einzahl("Weg", &w); b[i++] = (uint8_t)w; }
			if (i) { b[i++] = 0xff; g.wege = memcpy(malloc((size_t)i), b, (size_t)i); }
			zeilenende(); wege = groesser(wege, weg_n, sizeof(*wege)); wege[weg_n++] = g;
		} else if (nimm("lade")) { dateiname("lade"); zeilenende();
		} else if (nimm("ergaenzt")) { if (tok != T_TEXT) fehler("ergänzt: hier fehlt der Name des Abenteuers in Anführungszeichen"); lies(); zeilenende();
		} else if (nimm("bei")) { while (tok != T_ZEILE && tok != T_ENDE) lies();
		} else if (nimm("abenteuer")) {
			if (tok != T_TEXT) fehler("abenteuer: hier fehlt der Titel in Anführungszeichen");
			if (titel) fehler("abenteuer gibt es schon"); { const int t = fester_text(tok_text); titel = texte[t - SKRIPT_TEXT]; } lies(); zeilenende();
		} else if (nimm("funktion")) {
			int n; if (tok != T_NAME) fehler("funktion: hier fehlt ein Name");
			strcpy(name, tok_text); if (suche_befehl(name) >= 0 || suche_funktion(name) >= 0) fehler("%s gibt es schon", name);
			lies(); if (!ist("(")) fehler("hier fehlt \"(\""); n = namensliste(); lokal_n = 0;
			funktionen = groesser(funktionen, funktion_n, sizeof(*funktionen)); funktionen[funktion_n].name = kopie(name, (int)strlen(name)); funktionen[funktion_n].parameter = n; funktionen[funktion_n].benutzt = 0;
			funktionen[funktion_n].eintrag = eintrag_neu(EV_FUNKTION, funktion_n); eintraege[eintrag_n - 1].parameter = n; funktion_n++;
		} else if (tok == T_EIN) { int t = 0; do { if (tok == T_EIN) t++; if (tok == T_AUS) t--; lies(); } while (t && tok != T_ENDE); } else lies();
	}
}
static void ereignisse(void)
{
	while (tok != T_ENDE) {
		if (nimm("ort")) { ort_block(0); continue; }
		if (nimm("kreuzung")) { ort_block(1); continue; }
		if (nimm("weg")) { weg_block(); continue; }
		if (ist("dsa_script") || ist("nutzt")) zeile_weg();
		else if (ist("beginn") || ist("wegweiser") || ist("hafen") || ist("lade") || ist("ergaenzt") || ist("abenteuer") || ist("merker") || ist("zahl") || ist("variable") || ist("inhalt")) { while (tok != T_ZEILE && tok != T_ENDE) lies(); zeilenende(); }
		else if (nimm("funktion")) { const int e = funktionen[suche_funktion(tok_text)].eintrag; lies(); namensliste(); eintrag_block(e); }
		else if (nimm("dungeon")) dungeon_block();
		else if (nimm("bei")) {
			int a, e; int32_t k = SKRIPT_ALLE;
			for (a = 0; a < EV_ZAHL && strcmp(tok_text, skript_ereignisnamen[a]); a++) { }
			if (tok != T_NAME || a >= EV_ZAHL || !skript_ereignisarten[a].ab) fehler("dieses Ereignis gibt es nicht: %s", tok_text);
			{
				const struct skript_ereignisart *const s = &skript_ereignisarten[a]; int n;
				if (!sichtbar(s->intern, s->ab, s->bis)) nicht_sichtbar(tok_text, s->intern, s->ab, s->bis);
				lies(); if (tok == T_ZAHL || tok == T_NAME || ist("-")) { if (!s->nummer) fehler("bei %s: hier gibt es keine Nummer", skript_ereignisnamen[a]); einzahl("bei", &k); }
				n = s->angaben + (s->nummer && k == SKRIPT_ALLE);
				e = eintrag_neu(a, k); if ((eintraege[e].parameter = namensliste()) > n) fehler("bei %s: höchstens %d Angaben", skript_ereignisnamen[a], n); eintrag_block(e);
			}
		} else fehler("außerhalb von Blöcken gibt es nur dsa_script, nutzt, abenteuer, ergänzt, lade, beginn, ort, kreuzung, weg, wegweiser, hafen, merker, zahl, variable, inhalt, funktion, dungeon und bei");
	}
}

/* ---------- eigene Merker im Spielstand: 4 Bytes Kennung, dann die Werte der Reihe nach ---------- */
static uint32_t kennung(int *laenge)	/* aendern sich Namen, Zahl oder Reihenfolge, passt ein alter Spielstand nicht mehr */
{
	uint32_t h = 2166136261u; int i; *laenge = 4;
	for (i = 0; i < eigen_n; i++) if (eigen_zusatz[i].sichern) { h = (h ^ name_streu(eigene[i].name)) * 16777619u; h = (h ^ (uint32_t)eigen_zusatz[i].bytes) * 16777619u; *laenge += eigen_zusatz[i].bytes; }
	return h;
}
static void anfang_merken(void) { int i; for (i = 0; i < eigen_n; i++) if (!eigen_zusatz[i].anfang) eigen_zusatz[i].anfang = memcpy(malloc((size_t)eigen_zusatz[i].bytes), eigene[i].p, (size_t)eigen_zusatz[i].bytes); }
void skript_anfangswerte(void) { int i; for (i = 0; i < eigen_n; i++) memcpy(eigene[i].p, eigen_zusatz[i].anfang, (size_t)eigen_zusatz[i].bytes); }
void skript_sichern(uint8_t *z)
{
	int i, l; const uint32_t k = kennung(&l); memcpy(z, &k, 4); z += 4;
	for (i = 0; i < eigen_n; i++) if (eigen_zusatz[i].sichern) { memcpy(z, eigene[i].p, (size_t)eigen_zusatz[i].bytes); z += eigen_zusatz[i].bytes; }
}
void skript_lesen(const uint8_t *z)
{
	int i, l; const uint32_t k = kennung(&l); skript_anfangswerte();
	if (memcmp(z, &k, 4)) return;	/* Startstand oder Spielstand einer anderen Fassung */
	for (z += 4, i = 0; i < eigen_n; i++) if (eigen_zusatz[i].sichern) { memcpy(eigene[i].p, z, (size_t)eigen_zusatz[i].bytes); z += eigen_zusatz[i].bytes; }
}

/* Alle Texte zusammen uebersetzen; bei einem Fehler gilt keiner davon */
static int lade_alle(int n, char **namen, char **inhalte)
{
	const int fassung0 = fassung, intern0 = intern_frei, c0 = code_n, e0 = eintrag_n, f0 = funktion_n, a0 = alias_n, k0 = konstante_n, t0 = truhe_n, v0 = eigen_n, g0 = dungeon_n; char *const titel0 = titel; volatile int i; int d0, l;
	if (datei_n + n > 256) { strcpy(meldung, "zu viele Skriptdateien"); return 0; }
	streu_suche("", 0, 1); meldung[0] = 0; d0 = datei_n; funktion_alt = f0; alias_alt = a0; ruf_n = 0; eintrag_alt = e0; truhe_alt = t0; weg_alt = weg_n;
	if (setjmp(fehlersprung)) { fassung = fassung0; intern_frei = intern0; datei_n = d0; code_n = c0; eintrag_n = e0; funktion_n = f0; alias_n = a0; konstante_n = k0; truhe_n = t0; eigen_n = v0; dungeon_n = g0; weg_n = weg_alt; titel = titel0; ereignisse_ordnen(); return 0; }
	ort_n = landweg_n = stelle_n = eigener_dungeon_n = 0; memset(eigene_dungeons, 0, sizeof(eigene_dungeons));
	kopfzeilen(n, namen, inhalte);
	for (i = 0; i < n; i++) { dateien[datei_n++] = kopie(namen[i], (int)strlen(namen[i])); datei_beginnen(inhalte[i]); weltnamen(); }
	datei_n = d0;
	for (i = 0; i < n; i++) { dateien[datei_n++] = kopie(namen[i], (int)strlen(namen[i])); datei_beginnen(inhalte[i]); vereinbarungen(); }
	for (i = 0; i < n; i++) { datei_n = d0 + i + 1; datei_beginnen(inhalte[i]); ereignisse(); }
	if (titel) { kennung(&l); if (l > SKRIPT_GESPEICHERT) fehler("zu viele Merker und Inhalte: %d Bytes, höchstens %d", l, SKRIPT_GESPEICHERT); }
	else for (l = v0; l < eigen_n; l++) if (eigen_zusatz[l].sichern == 1) fehler("eigene Merker (%s) gibt es nur in eigenständigen Abenteuern, siehe abenteuer \"Titel\"", eigene[l].name);
	anfang_merken(); ereignisse_ordnen(); return 1;
}
int skript_lade_text(const char *quelltext, const char *dateiname) { char *n = (char *)dateiname, *t = (char *)quelltext; return lade_alle(1, &n, &t); }

/* ---------- Ordner: start.abt ist der Einstieg und nennt mit lade "name" alle weiteren Dateien ---------- */
static char *dateiinhalt(const char *ordner, const char *name)	/* NULL = gibt es nicht */
{
	char pfad[4400], *t; FILE *f; long l;

	snprintf(pfad, sizeof(pfad), "%s/%s", ordner, name); if (!(f = fopen(pfad, "rb"))) return NULL;
	fseek(f, 0, SEEK_END); l = ftell(f); rewind(f); t = malloc((size_t)l + 1); if (!t) abort(); l = (long)fread(t, 1, (size_t)l, f); t[l] = 0; fclose(f); return t;
}
/* Naechste Kopfzeile <wort> "Text" ab *p: 1 = gefunden */
static int kopfzeile(const char **p, const char *w, char *ziel, size_t platz, int *z)
{
	while (**p) {
		const char *v = *p; if (!strncmp(v, "\xef\xbb\xbf", 3)) v += 3;
		++*z; *p += strcspn(*p, "\n"); if (**p) ++*p;
		if (wort(&v, w) && *v == '"') { snprintf(ziel, platz, "%.*s", (int)strcspn(v + 1, "\"\r\n"), v + 1); return 1; }
	}
	return 0;
}
static int ist_skript(const char *n) { const size_t l = strlen(n); return l > 4 && (!strcmp(n + l - 4, ".abt") || !strcmp(n + l - 4, ".ABT")); }
int skript_ordner(const char *ordner, char *ergaenzt, size_t platz)
{
	DIR *d = opendir(ordner); struct dirent *e; int n = 0, z = 0; char *t; const char *p;

	ergaenzt[0] = 0; if (!d) return 0;
	while ((e = readdir(d))) n += ist_skript(e->d_name);
	closedir(d);
	if ((t = dateiinhalt(ordner, "start.abt"))) { p = t; if (!kopfzeile(&p, "ergänzt", ergaenzt, platz, &z)) { p = t; kopfzeile(&p, "ergaenzt", ergaenzt, platz, &z); } free(t); }
	return n;
}
int skript_lade_ordner(const char *ordner)
{
	DIR *d; struct dirent *e; char *namen[256], *texte_[256], z[60], name[70]; const char *p; int n = 0, i, zl = 0, gut = 1, da = 0;

	if (!(d = opendir(ordner))) return 0;
	while ((e = readdir(d))) da += ist_skript(e->d_name);
	closedir(d); if (!da) return 0;
	if (!(texte_[0] = dateiinhalt(ordner, "start.abt"))) { strcpy(meldung, "start.abt fehlt. Dort beginnt jedes Abenteuer"); fprintf(stderr, "Skript: %s\n", meldung); return -1; }
	namen[n++] = kopie("start.abt", 9);
	for (p = texte_[0]; gut && kopfzeile(&p, "lade", z, sizeof(z), &zl); ) {
		snprintf(name, sizeof(name), "%s.abt", z);
		for (i = 0; i < n; i++) if (!strcmp(namen[i], name)) { snprintf(meldung, sizeof(meldung), "start.abt, Zeile %d: %s ist schon geladen", zl, name); gut = 0; }
		if (gut && n == 256) { strcpy(meldung, "zu viele Skriptdateien"); gut = 0; }
		if (gut && !(texte_[n] = dateiinhalt(ordner, name))) { snprintf(meldung, sizeof(meldung), "start.abt, Zeile %d: %s gibt es nicht", zl, name); gut = 0; }
		if (gut) namen[n++] = kopie(name, (int)strlen(name));
	}
	gut = gut && lade_alle(n, namen, texte_); if (!gut) fprintf(stderr, "Skript: %s\n", meldung);
	if (gut && (d = opendir(ordner))) {	/* vergessen? */
		while ((e = readdir(d))) if (ist_skript(e->d_name)) { for (i = 0; i < n && strcmp(namen[i], e->d_name); i++) { } if (i == n) { struct skript_quelle s; s.datei = e->d_name; s.zeile = 0; pruefung_hinweis(s, "wird nicht geladen, in start.abt fehlt lade \"%.*s\"", (int)strlen(e->d_name) - 4, e->d_name); } }
		closedir(d);
	}
	for (i = 0; i < n; i++) { free(namen[i]); free(texte_[i]); }
	return gut ? n : -1;
}

/* ---------- fuer pruefung.c ---------- */
const struct skript_aufruf *skript_aufruf(int nr) { return nr < ruf_n ? &rufe[nr] : NULL; }
struct skript_quelle skript_beginn_quelle(void) { return beginn_q; }
int skript_eintrag(int nr, int *art, int *schluessel, struct skript_quelle *s)
{
	if ((nr += eintrag_alt) >= eintrag_n) return 0;
	*art = eintraege[nr].art; *schluessel = eintraege[nr].schluessel; s->datei = dateien[eintraege[nr].datei]; s->zeile = eintraege[nr].zeile; return 1;
}
void skript_ungenutztes(void)
{
	int i;
	for (i = funktion_alt; i < funktion_n; i++) if (!funktionen[i].benutzt) { const struct eintrag *const e = &eintraege[funktionen[i].eintrag]; struct skript_quelle s; s.datei = dateien[e->datei]; s.zeile = e->zeile; pruefung_hinweis(s, "die Funktion %s wird nie aufgerufen", funktionen[i].name); }
	for (i = alias_alt; i < alias_n; i++) if (!aliase[i].benutzt) pruefung_hinweis(aliase[i].q, "%s wird nie benutzt", aliase[i].name);
}

/* ==================== Ausfuehrung ==================== */
#ifdef SKRIPT_PRUEFUNG	/* Tests: welche Zeilen wurden erreicht, und Abbruch von Endlosschleifen */
void skript_erreicht(const char *datei, int zeile);
static int32_t merker_lies(int m, int32_t i);
int32_t skript_lies(const char *name) { char z[64]; int m; snprintf(z, sizeof(z), "%s", name); ohne_umlaute(z); m = suche_alias(z); return m < 0 ? -9999 : merker_lies(m, 0); }
#define SKRIPT_ZEILE skript_erreicht(dateien[laufdatei], laufzeile);
#else
#define SKRIPT_ZEILE
#endif
static int32_t stapel[STAPEL]; static int sp, tiefe;
static char arena[65536]; static int arena_n;		/* Texte eines Ereignisses */
static int32_t ergebnis; static int abgebrochen, laufzeile, laufdatei, ereignis_tiefe;

int32_t skript_ergebnis(void) { return ergebnis; }
static char ergebnis_text[4096];	/* der Textspeicher wird am Ende des Ereignisses geleert */
const char *skript_ergebnis_text(void) { return ergebnis_text; }
int skript_ereignis_da(int art) { return ereignis_zahl[art] > 0; }
void skript_abbruch(const char *grund) { abgebrochen = 1; snprintf(meldung, sizeof(meldung), "%s, Zeile %d: %s", dateien[laufdatei], laufzeile, grund); fprintf(stderr, "Skript: %s\n", meldung); }
#define ARENA (SKRIPT_TEXT + 0x10000000)
static void arena_aufraeumen(void)	/* behaelt nur Texte, die noch auf dem Stapel stehen */
{
	static char neu[sizeof(arena)]; int n = 0, i, k;
	for (i = 0; i < sp; i++) if (stapel[i] >= ARENA && stapel[i] < ARENA + arena_n) {
		const char *t = arena + (stapel[i] - ARENA); const int l = (int)strlen(t) + 1;
		for (k = 0; k < n; k += (int)strlen(neu + k) + 1) if (!strcmp(neu + k, t)) break;
		if (k >= n) { if (n + l > (int)sizeof(neu)) break; k = n; memcpy(neu + n, t, (size_t)l); n += l; }
		stapel[i] = ARENA + k;
	}
	memcpy(arena, neu, (size_t)n); arena_n = n;
}
int32_t skript_text_neu(const char *s)
{
	if (arena_n + (int)strlen(s) + 1 > (int)sizeof(arena) && ereignis_tiefe == 1) arena_aufraeumen();
	{
	const int l = (int)strlen(s) + 1, p = arena_n;
	if (p + l > (int)sizeof(arena)) { skript_abbruch("zu viel Text in einem Ereignis"); return SKRIPT_TEXT; }
	memcpy(arena + p, s, (size_t)l); arena_n += l; return ARENA + p;
	}
}
char *skript_text(int32_t w)
{
	static char leer[1];
	if (w >= ARENA && w < ARENA + arena_n) return arena + (w - ARENA);
	if (w >= SKRIPT_TEXT && w < SKRIPT_TEXT + text_n) return texte[w - SKRIPT_TEXT];
	skript_abbruch("hier wird ein Text gebraucht, keine Zahl"); leer[0] = 0; return leer;
}

static void platz_fehlt(const struct skript_merker *k, int32_t i) { char t[200]; snprintf(t, sizeof(t), "%s hat keinen Platz %d", k->name, (int)i); skript_abbruch(t); }
uint8_t *skript_merker_zeiger(int32_t w)
{
	const struct skript_merker *k = skript_merker(w & 4095); w >>= 12;
	if (w >= 0 && w < k->anzahl && k->groesse == 1) return (uint8_t *)k->p + w;
	skript_abbruch("dieser Merker passt hier nicht"); return NULL;
}
static int32_t merker_lies(int m, int32_t i)
{
	const struct skript_merker *k = skript_merker(m); const uint8_t *p = (const uint8_t *)k->p + i * k->groesse;
	if (i < 0 || i >= k->anzahl) { platz_fehlt(k, i); return 0; }
	if (k->lies) return k->lies(i / k->zweite, i % k->zweite);
	if (k->groesse == 1) return k->vorzeichen ? *(const int8_t *)p : *p;
	if (k->groesse == 2) { uint16_t w; memcpy(&w, p, 2); return k->vorzeichen ? (int16_t)w : w; }
	{ int32_t w; memcpy(&w, p, 4); return w; }
}
int32_t skript_merker_wert(int32_t w, int i) { return merker_lies(w & 4095, (w >> 12) + i); }
static void merker_setze(int m, int32_t i, int32_t w)
{
	const struct skript_merker *k = skript_merker(m); uint8_t *p = (uint8_t *)k->p + i * k->groesse;
	if (i < 0 || i >= k->anzahl) { platz_fehlt(k, i); return; }
	if (k->setze) { k->setze(i / k->zweite, i % k->zweite, w); return; }
	if (k->groesse == 1) *p = (uint8_t)w; else if (k->groesse == 2) { const uint16_t v = (uint16_t)w; memcpy(p, &v, 2); } else memcpy(p, &w, 4);
}
void skript_merker_setze(int32_t w, int i, int32_t neu) { merker_setze(w & 4095, (w >> 12) + i, neu); }

/* Parameter liegen schon auf dem Stapel */
static int32_t lauf(int e, int anzahl)
{
	const int basis = sp - anzahl, datei_alt = laufdatei; int pc = eintraege[e].start, i; int32_t a, b;
	if (tiefe >= TIEFE || basis + eintraege[e].lokale + 64 > STAPEL) { skript_abbruch("zu viele verschachtelte Aufrufe"); sp = basis; return 0; }
	tiefe++; laufdatei = eintraege[e].datei; for (i = anzahl; i < eintraege[e].lokale; i++) stapel[basis + i] = 0;
	sp = basis + eintraege[e].lokale;
#define HOCH(w) (stapel[sp++] = (w))
#define RUNTER() (stapel[--sp])
#define ZWEI(x) b = RUNTER(); a = RUNTER(); HOCH(x); break
	while (!abgebrochen) {
		if (sp > STAPEL - 16) { skript_abbruch("Ausdruck ist zu lang"); break; }
		switch (code[pc++]) {
			case OP_ZEILE: laufzeile = code[pc++]; SKRIPT_ZEILE break;
			case OP_ZAHL: HOCH(code[pc]); pc++; break;
			case OP_LOKAL: HOCH(stapel[basis + code[pc]]); pc++; break;
			case OP_SETZE_LOKAL: a = RUNTER(); stapel[basis + code[pc++]] = a; break;
			case OP_DOPPELT: a = stapel[sp - 1]; HOCH(a); break;
			case OP_PLATZ: a = RUNTER(); HOCH(a * 4096 + code[pc]); pc++; break;
			case OP_MERKER: a = RUNTER(); HOCH(merker_lies(code[pc], a)); pc++; break;
			case OP_SETZE_MERKER: b = RUNTER(); a = RUNTER(); merker_setze(code[pc++], a, b); break;
			case OP_SETZE_LIES: b = RUNTER(); a = RUNTER(); merker_setze(code[pc], a, b); HOCH(merker_lies(code[pc], a)); pc++; break;	/* Ergebnis in der Groesse des Merkers */
			case OP_WEG: sp--; break;
			case OP_NICHT: a = RUNTER(); HOCH(!a); break;
			case OP_WAHR: a = RUNTER(); HOCH(a != 0); break;
			case OP_MINUS: a = RUNTER(); HOCH(-a); break;
			case OP_PLUS: ZWEI(a + b);
			case OP_ABZUG: ZWEI(a - b);
			case OP_MAL: ZWEI(a * b);
			case OP_DURCH: b = RUNTER(); a = RUNTER(); if (!b) skript_abbruch("durch 0 geteilt"); HOCH(b ? a / b : 0); break;
			case OP_REST: b = RUNTER(); a = RUNTER(); if (!b) skript_abbruch("durch 0 geteilt"); HOCH(b ? a % b : 0); break;
			case OP_GLEICH: ZWEI(a == b);
			case OP_UNGLEICH: ZWEI(a != b);
			case OP_KLEINER: ZWEI(a < b);
			case OP_GROESSER: ZWEI(a > b);
			case OP_KLEINERGLEICH: ZWEI(a <= b);
			case OP_GROESSERGLEICH: ZWEI(a >= b);
			case OP_SPRUNG: pc = code[pc]; break;
			case OP_SPRUNG_FALSCH: a = RUNTER(); pc = a ? pc + 1 : code[pc]; break;
			case OP_UND: a = RUNTER(); if (a) pc++; else { HOCH(0); pc = code[pc]; } break;
			case OP_ODER: a = RUNTER(); if (!a) pc++; else { HOCH(1); pc = code[pc]; } break;
			case OP_BEFEHL: {
				const struct skript_befehl *k = &skript_befehle[code[pc]]; const int n = code[pc + 1]; const char *m = k->muster; pc += 2;
				for (i = 0; i < n && *m; m++) {
					if (*m == '?') continue;
					if (*m == '*') break;
					if (*m == 'h' && (stapel[sp - n + i] < 0 || stapel[sp - n + i] > 6)) skript_abbruch("diesen Helden gibt es nicht");
					i++;
				}
				a = 0; if (!abgebrochen) a = k->f(n, &stapel[sp - n]);
				sp -= n; HOCH(a); break;
			}
			case OP_FUNKTION: i = code[pc]; b = code[pc + 1]; pc += 2; a = lauf(i, b); HOCH(a); break;
			case OP_ZURUECK: a = RUNTER(); sp = basis; tiefe--; laufdatei = datei_alt; return a;
		}
	}
	sp = basis; tiefe--; laufdatei = datei_alt; return 0;
}

static int suche_genau(int art, int schluessel)
{
	unsigned int h = ereignis_h(art, schluessel); int e; h ^= h >> 15;
	for (; (e = ereignis_streu[h % (unsigned)ereignis_max]); h++) if (eintraege[e - 1].art == art && eintraege[e - 1].schluessel == schluessel) return e - 1;
	return -1;
}
static int suche_ereignis(int art, int schluessel) { int e; if (!ereignis_zahl[art]) return -1; e = suche_genau(art, schluessel); return e >= 0 ? e : suche_genau(art, SKRIPT_ALLE); }
int skript_hat_genau(int art, int schluessel) { int i; for (i = 0; i < eintrag_n; i++) if (eintraege[i].art == art && eintraege[i].schluessel == schluessel) return 1; return 0; }
int skript_hat(int art, int schluessel) { return suche_ereignis(art, schluessel) >= 0; }
int skript_ereignis(int art, int schluessel, int anzahl, const int32_t *w)
{
	const int e = suche_ereignis(art, schluessel), arena_alt = arena_n, zeile_alt = laufzeile; int i, v;
	if (e < 0) return 0;
	ereignis_tiefe++; v = schluessel != SKRIPT_ALLE && eintraege[e].schluessel == SKRIPT_ALLE;	/* Block ohne Nummer: sie ist die erste Angabe */
	for (i = 0; i < eintraege[e].parameter; i++) stapel[sp + i] = v && !i ? schluessel : i - v < anzahl ? w[i - v] : 0;
	sp += eintraege[e].parameter; ergebnis = lauf(e, eintraege[e].parameter); ereignis_tiefe--;
	ergebnis_text[0] = 0; if (ergebnis >= SKRIPT_TEXT) snprintf(ergebnis_text, sizeof(ergebnis_text), "%s", skript_text(ergebnis));
	arena_n = ereignis_tiefe ? arena_alt : 0; laufzeile = zeile_alt; if (!ereignis_tiefe) abgebrochen = 0;
	return 1;
}
const struct skript_truhe *skript_truhe(int nr) { return nr < truhe_n ? &truhen[nr] : NULL; }
