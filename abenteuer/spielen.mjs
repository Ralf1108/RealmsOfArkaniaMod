// Spielt ein Abenteuer automatisch durch, ohne Fenster: node abenteuer/spielen.mjs <Ordner> [--test "Name"] [--mit]
//   Spielt <Ordner>/loesung.json und alle Tests aus <Ordner>/test.json. --test spielt nur einen (die Lösung heißt "Lösung"), --mit zeigt jeden Text und jede Antwort.
// Beschreibung: docs/dsa-script/abenteuer-bauen.md, Abschnitt Durchspielen. Braucht dasselbe wie pruefen.mjs.
import path from 'node:path'; import { spawnSync } from 'node:child_process';
const [ordner, ...rest] = process.argv.slice(2);
if (!ordner || ordner.startsWith('--')) { console.error('Aufruf: node abenteuer/spielen.mjs <Ordner> [--test "Name"] [--mit]'); process.exit(2); }
process.exit(spawnSync(process.execPath, [path.join(import.meta.dirname, '../test/abenteuer/pruefe.mjs'), '--loesung', '--abenteuer', path.resolve(ordner), ...rest], { stdio: 'inherit' }).status ?? 1);
