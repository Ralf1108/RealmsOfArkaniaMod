/*
 * sk.h - was die Dateien der Schicksalsklinge untereinander teilen (nicht fuer das Basissystem)
 */
#ifndef SK_H
#define SK_H

#include "abenteuer.h"

extern struct trv_start_point sk_wegweiser[], sk_haefen[];		/* sk_wege.c */

/* sk_sonderfaelle.c: Antworten auf die Fragen aus abenteuer.h, gleiche Reihenfolge */
void sk_zeit_tick(void);
void sk_zeit_5min(int32_t n);
void sk_zeit_stunde(void);
void sk_zeit_tag(void);
void sk_zeit_monat(void);
int sk_kampf_merkmale(int kampf);
int sk_lagerkampf(int dungeon);
int sk_kampf_ausfall(int kampf);
void sk_kampf_runde(void);
void sk_kampf_gegner_neu(struct enemy_sheet *gegner);
void sk_kampf_gegnerzug(struct enemy_sheet *gegner);
void sk_kampf_gegner_tot(struct enemy_sheet *gegner);
int sk_kampf_vorteil(const struct struct_hero *held, const struct enemy_sheet *gegner);
int sk_kampf_waffenbonus(const struct struct_hero *held);
int sk_gegner_harmlos(int monster);
void sk_nsc_kampfzug(struct struct_hero *held, int platz);
int sk_stadt_merkmale(int stadt);
int sk_feldart(int stadt, int x, int y);
int sk_wunder_bonus(int gott);
int sk_schmied_anfang(int schmied);
void sk_schmied_schritt(int zustand);
int sk_schmied_zu(int schmied);
int sk_feilschen_bonus(void);
int sk_nsc_treffen(int kneipe);
void sk_nsc_abschied(int nsc);
const struct dungeon_daten *sk_dungeon(int dungeon);
void sk_dungeon_betreten(int dungeon);
void sk_dungeon_verlassen(void);
int sk_dungeon_untergang(void);
int sk_tuer(int x, int y);
int sk_gruppen_vereinen(void);
int sk_hebel_da(void);
void sk_hebel(void);
void sk_gegenstand_abgelegt(int gegenstand);
void sk_gegenstand_benutzt(int gegenstand);
int sk_weg_gesperrt(int landweg);
void sk_weg_vorstrecke(int landweg, int loeschen);
int sk_weg_umkehr(int landweg);
void sk_weg_abzweig(void);
void sk_reise_tag(void);
int sk_reise_treffen(void);
int sk_hafen_nummer(int von, int nach);
int sk_hafen_betreten(void);
void sk_seereise_beginn(int seeweg);
int sk_seereise_treffen(void);

#endif
