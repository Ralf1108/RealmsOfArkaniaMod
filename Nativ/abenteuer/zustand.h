/*
 * zustand.h - Variablen, die das geladene Abenteuer bestimmen. Fuer das Neuladen im laufenden Spiel, siehe neuladen.c
 *
 * Jedes Modul nennt sie in einer Liste. Beim Neuladen kommen sie auf den Stand vom Programmstart, bei einem Fehler zurueck
 * auf den alten. spiel = 1: Tabellen des Spiels, die das Laden fuellt. Sie bleiben beim Neuladen, wie sie sind, und
 * kommen nur bei einem Fehler zurueck. Ende der Liste: p == NULL
 */
#ifndef ZUSTAND_H
#define ZUSTAND_H
#include <stddef.h>
struct abenteuer_zustand { void *p; size_t n; int spiel; };
#define ZUSTAND(v) { (void *)&(v), sizeof(v), 0 }
#define ZUSTAND_SPIEL(v) { (void *)&(v), sizeof(v), 1 }
#define ZUSTAND_ENDE { NULL, 0, 0 }
const struct abenteuer_zustand *skript_zustand(void);
const struct abenteuer_zustand *skript_abenteuer_zustand(void);
const struct abenteuer_zustand *daten_zustand(void);
const struct abenteuer_zustand *welt_zustand(void);
const struct abenteuer_zustand *ressourcen_zustand(void);
const struct abenteuer_zustand *abenteuer_zustand(void);
const struct abenteuer_zustand *pruefung_zustand(void);
void abenteuer_neuladen_fehler(const char *text);	/* vor exit() beim Laden: waehrend des Neuladens kehrt es nicht zurueck */
#endif
