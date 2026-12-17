// Test in einem echten VS Code: node editor/vscode/test/vscode_test.js
// Startet VS Code mit eigenem, leerem Profil (die Einstellungen des Nutzers bleiben unberührt), lädt die Erweiterung aus diesem Ordner
// und öffnet eine Kopie von abenteuer/vorlage. Die Schritte stehen in test/vscode/index.js.
// Braucht: python test/abenteuer/bauen.py (für die Prüfung). Mit DSA_PROGRAMM=<Pfad zu SCHICK_PORT.EXE> auch Spiel starten und beenden.
// Mit DSA_PAKET=<.vsix aus packen.py --release>: prüft das fertige Paket ohne Repo, mit leerem Benutzerordner, samt Spiel starten.
'use strict';
const { spawnSync, execSync } = require('child_process'), path = require('path'), fs = require('fs'), os = require('os');
let EXT = path.resolve(__dirname, '..'); const REPO = path.resolve(EXT, '../..'), PAKET = process.env.DSA_PAKET;

function vscodeExe() {
  if (process.env.VSCODE_EXE) return process.env.VSCODE_EXE;
  const code = execSync(process.platform === 'win32' ? 'where code.cmd' : 'which code').toString().split(/\r?\n/)[0].trim();
  return process.platform === 'win32' ? path.join(path.dirname(path.dirname(code)), 'Code.exe') : code;
}
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'dsa-vscode-')), ordner = path.join(tmp, 'vorlage'), ergebnis = path.join(tmp, 'ergebnis.json');
fs.cpSync(path.join(REPO, 'abenteuer/vorlage'), ordner, { recursive: true });
fs.mkdirSync(path.join(ordner, '.vscode'));
if (PAKET) { const r = spawnSync('python', ['-m', 'zipfile', '-e', path.resolve(PAKET), path.join(tmp, 'paket')]); if (r.status) throw new Error('Auspacken: ' + r.stderr); EXT = path.join(tmp, 'paket', 'extension'); fs.mkdirSync(path.join(tmp, 'heim')); }
fs.writeFileSync(path.join(ordner, '.vscode/settings.json'), JSON.stringify(PAKET ? {} : { 'dsaScript.repo': REPO, 'dsaScript.programm': process.env.DSA_PROGRAMM || '' }, null, 1));
const env = { ...process.env, DSA_TEST_ORDNER: ordner, DSA_TEST_ERGEBNIS: ergebnis }; delete env.ELECTRON_RUN_AS_NODE;
if (PAKET) { env.DSA_TEST_HEIM = env.USERPROFILE = path.join(tmp, 'heim'); delete env.DSA_SAVE_DIR; }
const r = spawnSync(vscodeExe(), [ordner, `--extensionDevelopmentPath=${EXT}`, `--extensionTestsPath=${path.join(__dirname, 'vscode')}`,
  `--user-data-dir=${path.join(tmp, 'profil')}`, `--extensions-dir=${path.join(tmp, 'erweiterungen')}`, '--disable-workspace-trust', '--skip-welcome', '--skip-release-notes', '--new-window'],
  { env, stdio: 'ignore', timeout: 240000 });
if (!fs.existsSync(ergebnis)) { console.log(`VS Code lieferte kein Ergebnis (Ende ${r.status}, ${r.error?.message || ''}). Ordner: ${tmp}`); process.exit(1); }
const { fehler, schritte } = JSON.parse(fs.readFileSync(ergebnis, 'utf8'));
for (const f of fehler) console.log('FEHLER: ' + f);
console.log(`VS Code: ${schritte.length} Schritte, ${fehler.length ? 'NICHT ' : ''}BESTANDEN`);
if (!fehler.length) { try { fs.rmSync(tmp, { recursive: true, force: true, maxRetries: 10, retryDelay: 500 }); } catch (e) { console.log('Ordner bleibt (VS Code hält ihn noch): ' + tmp); } } else console.log('Ordner bleibt: ' + tmp);
process.exitCode = fehler.length ? 1 : 0;
