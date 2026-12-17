// Neues Abenteuer aus abenteuer/vorlage, ohne VS Code (Befehl „Neues Abenteuer anlegen“ in extension.js, Test in test/kern_test.js)
'use strict';
const fs = require('fs'), path = require('path'), { ascii } = require('./kern');
const NICHT = ['versionen.json', 'nutzung.json'];   // gehören zur Vorlage: ihre herausgegebene Version und ihre Zählung

const ordnername = titel => ascii(titel).replace(/[^a-z0-9]+/g, '_').replace(/^_+|_+$/g, '').slice(0, 40).replace(/_+$/, '');
function pruefeTitel(titel, repo) {   // -> Meldung oder null
  const n = ordnername(titel || '');
  if (!n) return 'Gib einen Titel ein, zum Beispiel: Der Schatz im Moor';
  if (/["\\]/.test(titel)) return 'Anführungszeichen " und \\ gehen im Titel nicht';
  return fs.existsSync(path.join(repo, 'abenteuer', n)) ? `Den Ordner abenteuer/${n} gibt es schon. Nimm einen anderen Titel` : null;
}
function anlegen(repo, titel) {   // -> Ordner des neuen Abenteuers
  titel = titel.trim(); const fehler = pruefeTitel(titel, repo); if (fehler) throw new Error(fehler);
  const von = path.join(repo, 'abenteuer', 'vorlage'), ziel = path.join(repo, 'abenteuer', ordnername(titel));
  fs.cpSync(von, ziel, { recursive: true, filter: f => !NICHT.includes(path.basename(f)) });
  const start = path.join(ziel, 'start.abt'), t = fs.readFileSync(start, 'utf8');
  fs.writeFileSync(start, t.replace(/^# [^\n]*/, () => `# ${titel}. Noch die Geschichte der Vorlage „Der Keller der Witwe“, zum Umbauen. Karten: dorf.json und keller.json`).replace(/^abenteuer "[^"\n]*"/m, () => `abenteuer "${titel}"`));
  return ziel;
}
module.exports = { ordnername, pruefeTitel, anlegen };
