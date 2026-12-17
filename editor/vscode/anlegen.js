// Neues Abenteuer aus abenteuer/vorlage und Kopien der Beispiele, ohne VS Code (Befehle in extension.js, Test in test/kern_test.js)
'use strict';
const fs = require('fs'), path = require('path'), { ascii } = require('./kern');
const NICHT = ['meta'];   // gehört zur Vorlage: ihre herausgegebene Version (versionen.json) und ihre Zählung (nutzung.json)

const ordnername = titel => ascii(titel).replace(/[^a-z0-9]+/g, '_').replace(/^_+|_+$/g, '').slice(0, 40).replace(/_+$/, '');
/* Leer heißt: nichts außer Dateien und Ordnern mit Punkt vorn (.vscode, .git). Dorthin kommt ein Abenteuer direkt, ohne Unterordner */
const leer = ordner => { try { return fs.readdirSync(ordner).every(n => n.startsWith('.')); } catch { return !fs.existsSync(ordner); } };   // fehlt er noch, legt anlegen ihn an
/* ziel: { wurzel, direkt }. direkt: das Abenteuer kommt in wurzel selbst, sonst in einen Unterordner mit dem Namen aus dem Titel */
const zielordner = (ziel, name) => ziel.direkt ? ziel.wurzel : path.join(ziel.wurzel, name);
function pruefeTitel(titel, ziel) {   // ziel weglassen: nur den Titel prüfen. -> Meldung oder null
  const n = ordnername(titel || '');
  if (!n) return 'Gib einen Titel ein, zum Beispiel: Der Schatz im Moor';
  if (/["\\]/.test(titel)) return 'Anführungszeichen " und \\ gehen im Titel nicht';
  if (!ziel) return null;
  if (ziel.direkt) return leer(ziel.wurzel) ? null : `Der Ordner ${ziel.wurzel} ist nicht mehr leer`;
  return fs.existsSync(path.join(ziel.wurzel, n)) ? `Den Ordner ${path.basename(ziel.wurzel)}/${n} gibt es schon. Nimm einen anderen Titel oder Ort` : null;
}
function anlegen(vorlage, ziel, titel) {   // -> Ordner des neuen Abenteuers
  titel = titel.trim(); const fehler = pruefeTitel(titel, ziel); if (fehler) throw new Error(fehler);
  const o = zielordner(ziel, ordnername(titel)); fs.mkdirSync(o, { recursive: true });
  fs.cpSync(vorlage, o, { recursive: true, filter: f => !NICHT.includes(path.basename(f)) });
  const start = path.join(o, 'start.abt'), t = fs.readFileSync(start, 'utf8');
  fs.writeFileSync(start, t.replace(/^# [^\n]*/, () => `# ${titel}. Noch die Geschichte der Vorlage „Der Keller der Witwe“, zum Umbauen. Karten: orte/dorf.json und orte/keller.json`).replace(/^abenteuer "[^"\n]*"/m, () => `abenteuer "${titel}"`).replace(/^version \d+/m, 'version 1'));   // die Vorlage hat ihre eigene Zählung
  return o;
}
function beispiel(von, ziel) {   // Kopie zum Ansehen und Ändern. Eine vorhandene bleibt, wie sie ist. -> Ordner
  const o = zielordner(ziel, path.basename(von));
  if (!fs.existsSync(path.join(o, 'start.abt'))) { fs.mkdirSync(o, { recursive: true }); fs.cpSync(von, o, { recursive: true }); }
  return o;
}
/* Vorschläge, wohin ein neues Abenteuer kommt, aus den in VS Code offenen Ordnern. Nie ungefragt in den Benutzerordner.
   offene: Pfade der offenen Ordner, einstellung: dsaScript.abenteuerordner, repoVon: Ordner -> Schicksalsschmiede oder null.
   -> [{ label, detail, wurzel, direkt }], ohne „Anderen Ordner wählen“ */
function vorschlaege(offene, einstellung, repoVon) {
  const v = [], dazu = (wurzel, direkt, label, detail) => { if (!v.some(x => x.wurzel === wurzel && x.direkt === direkt)) v.push({ label, detail, wurzel, direkt }); };
  for (const w of offene) {
    const r = repoVon(w);
    if (leer(w)) dazu(w, true, `$(folder-opened) Hier im geöffneten Ordner ${path.basename(w)}`, `${w}, er ist leer, das Abenteuer kommt direkt hinein`);
    else if (fs.existsSync(path.join(w, 'start.abt'))) dazu(path.dirname(w), false, `$(folder-opened) Neben dem offenen Abenteuer ${path.basename(w)}`, `in einen neuen Ordner in ${path.dirname(w)}`);
    else if (r && path.relative(r, w) === '') dazu(path.join(r, 'abenteuer'), false, '$(folder-opened) Im Ordner abenteuer des Repos', path.join(r, 'abenteuer'));
    else dazu(w, false, `$(folder-opened) Im geöffneten Ordner ${path.basename(w)}`, `in einen neuen Ordner in ${w}`);
  }
  if (einstellung) dazu(einstellung, false, `$(gear) Im eingestellten Ordner ${path.basename(einstellung)}`, `${einstellung} (Einstellung dsaScript.abenteuerordner)`);
  return v;
}
module.exports = { ordnername, pruefeTitel, anlegen, beispiel, leer, vorschlaege, zielordner };
