// start.abt, lade, Fassung und die Prüfung der Kämpfe beim Start: jeder Fall ist ein eigener Ordner und ein eigener Programmlauf.
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { spawnSync } from 'node:child_process';
const GUT = 'Skripte und Daten in Ordnung', KOPF = 'dsa_script 1.0\nabenteuer "Probe"\n', GRAB = path.join(import.meta.dirname, '../../abenteuer/sonnenkoenig');
const FAELLE = [
  ['ohne start.abt', { 'x.abt': KOPF }, 'start.abt fehlt. Dort beginnt jedes Abenteuer'],
  ['nur start.abt', { 'start.abt': KOPF }, GUT],
  ['zweite Datei', { 'start.abt': KOPF + 'lade "zwei"\nbei zeit_tag\n  probe()\n', 'zwei.abt': 'funktion probe()\n  zurück 1\n' }, GUT],
  ['gleiche Fassung', { 'start.abt': KOPF + 'lade "zwei"\n', 'zwei.abt': 'dsa_script 1.0\n' }, GUT],
  ['andere Fassung', { 'start.abt': KOPF + 'lade "zwei"\n', 'zwei.abt': '# zwei\ndsa_script 1.1\n' }, 'zwei.abt, Zeile 2: Hier steht dsa_script 1.1, in start.abt aber 1.0. Alle Dateien eines Abenteuers brauchen dieselbe Fassung'],
  ['Fassung nur in der zweiten', { 'start.abt': 'abenteuer "Probe"\nlade "zwei"\n', 'zwei.abt': 'dsa_script 1.0\n' }, 'start.abt, Zeile 1: Im Abenteuer fehlt die Zeile, mit welcher Fassung es arbeitet. Schreib dsa_script 1.0'],
  ['unbekannte Fassung', { 'start.abt': 'dsa_script 9.0\nabenteuer "Probe"\n' }, 'start.abt, Zeile 1: Das Abenteuer braucht dsa_script 9.0, dieses Spiel kann'],
  ['Datei fehlt', { 'start.abt': KOPF + 'lade "fehlt"\n' }, 'start.abt, Zeile 3: fehlt.abt gibt es nicht'],
  ['doppelt', { 'start.abt': KOPF + 'lade "zwei"\nlade "zwei"\n', 'zwei.abt': '' }, 'start.abt, Zeile 4: zwei.abt ist schon geladen'],
  ['lade in der zweiten', { 'start.abt': KOPF + 'lade "zwei"\n', 'zwei.abt': 'lade "drei"\n' }, 'zwei.abt, Zeile 1: lade steht nur in start.abt'],
  ['Schreibfehler in der zweiten', { 'start.abt': KOPF + 'lade "zwei"\n', 'zwei.abt': 'bei zeit_tag\n  unsinn 5\n' }, 'zwei.abt, Zeile 2: unbekannt: unsinn'],
  ['nicht geladen', { 'start.abt': KOPF, 'drei.abt': '' }, 'Hinweis: drei.abt wird nicht geladen'],
  ['Gegner im Hindernis', null, 'in einem Hindernis'],
];
export function einstieg(pruefe) {
  const ordner = fs.mkdtempSync(path.join(os.tmpdir(), 'dsa-einstieg-')); let schlecht = 0;
  for (const [name, dateien, soll] of FAELLE) {
    const d = path.join(ordner, 'probe'); fs.rmSync(d, { recursive: true, force: true });
    if (dateien) { fs.mkdirSync(d); for (const [n, t] of Object.entries(dateien)) fs.writeFileSync(path.join(d, n), t); }
    else { fs.cpSync(GRAB, d, { recursive: true }); const g = path.join(d, 'grab.json'), t = fs.readFileSync(g, 'utf8'), neu = t.replace('"x": 9, "y": 12', '"x": 3, "y": 16'); if (neu === t) throw new Error('grab.json: Figur nicht gefunden'); fs.writeFileSync(g, neu); }
    const r = spawnSync(process.execPath, [pruefe, '--laden', '--abenteuer', d], { encoding: 'utf8' }), ist = r.stdout + r.stderr;
    const fehlerfrei = soll === GUT || soll.startsWith('Hinweis');
    if (!ist.includes(soll) || (r.status === 0) !== fehlerfrei) { schlecht++; console.log(`FEHLER ${name}:\n  soll: ${soll}\n  ist:  ${ist.trim().slice(0, 400)}`); }
  }
  fs.rmSync(ordner, { recursive: true, force: true });
  console.log(`Einstieg: ${FAELLE.length - schlecht} von ${FAELLE.length} ${schlecht ? 'NICHT ' : ''}BESTANDEN`); process.exitCode = schlecht ? 1 : 0;
}
