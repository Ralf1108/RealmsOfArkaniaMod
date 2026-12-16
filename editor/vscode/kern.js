// Kern der Erweiterung, ohne VS Code: Wörter, Vorschläge, Hilfe, eigene Namen, Meldungen der Prüfung.
// Getestet mit: node editor/vscode/test/kern_test.js. Läuft auch im Browser (Editor der Browser-Fassung, web/seite/editor.js): dort ohne fs
'use strict';
const fs = typeof require === 'function' ? require('fs') : null;
const path = typeof require === 'function' ? require('path') : { join: (...p) => p.join('/').replace(/\/+/g, '/'), dirname: p => p.replace(/\/[^/]*$/, '') || '/' };

const BUCHSTABE = 'A-Za-z0-9_äöüÄÖÜß', WORT = `[${BUCHSTABE}]+`;
const ascii = s => s.toLowerCase().replace(/ä/g, 'ae').replace(/ö/g, 'oe').replace(/ü/g, 'ue').replace(/ß/g, 'ss');   // so vergleicht auch das Spiel
const fassung = s => { const m = /^(\d+)\.(\d+)$/.exec(s || ''); return m ? +m[1] * 100 + +m[2] : 0; };

// Stichwörter der Sprache, Kurzbeschreibung aus docs/dsa-script/sprache.md und welt.md
const STICHWORT = {
  wenn: 'Bedingung: `wenn a = 1` … `sonst wenn` … `sonst`', sonst: 'zu `wenn`', für: 'Schleife: `für jeden held` oder `für i von 0 bis 6`', jeden: 'in `für jeden held`: alle lebenden Helden der Gruppe',
  von: '`für i von 0 bis 6`, im `weg`: `von ort nach ort`', bis: '`für i von 0 bis 6`, `wiederhole` … `bis bedingung`', solange: 'Schleife, prüft vor jedem Durchlauf', wiederhole: 'Schleife bis `bis bedingung`, prüft nach jedem Durchlauf',
  abbruch: 'verlässt die Schleife', weiter: 'nächster Durchlauf der Schleife', zurück: 'beendet Funktion oder Block, mit Ergebnis: `zurück 1`', nichts: 'tut nichts, für leere Blöcke', und: 'beides wahr', oder: 'eines wahr', nicht: 'verneint',
  wahl: '`wahl(bedingung, dann, sonst)`: wählt einen Wert, nur der passende Teil wird berechnet', wahr: '1', falsch: '0', einmal: 'nach `stelle`: nur beim ersten Betreten',
  merker: 'eigener Merker, steht im Spielstand: `merker auftrag`, `merker preis = 5`, `merker tür[4] = 1, 2`', variable: 'wird **nicht** gespeichert, beginnt nach Laden wieder mit dem Anfangswert', zahl: 'fester Wert: `zahl preis = 20`',
  funktion: 'eigener Befehl: `funktion name(a, b)`, Ergebnis mit `zurück`', ort: 'Ort der eigenen Welt: `ort name "Aufschrift", x, y`', kreuzung: 'Kreuzung der eigenen Welt: `kreuzung name "Aufschrift", x, y`', weg: 'Weg der eigenen Welt: `weg name`, darin `von … nach …`, `länge`',
  dungeon: 'eigener Dungeon: `dungeon name "karte"` (Karte in karte.json)', bei: 'Block für ein Ereignis: `bei zeit_tag`, Liste in docs/dsa-script/ereignisse.md', stelle: 'Block beim Betreten eines Felds (Ort, Dungeon) oder nach Meilen (Weg), mit `einmal` nur beim ersten Mal',
  truhe: 'Truhe im Dungeon: `truhe ebene,x,y` oder `truhe marke`', gebäude: 'im Ort: läuft, bevor sich das Haus öffnet, `zurück 1` = die Gruppe bleibt draußen', ankunft: 'an der Kreuzung: beim Ankommen', schritt: 'im Dungeon: nach jedem Schritt',
  kampftext: 'im Dungeon: vor jedem Kampf, `kampftext (kampf)`', eingang: 'im Dungeon, Pflicht: `eingang ebene,x,y, blick`', ausgang: 'im Dungeon: wer das Feld betritt, verlässt den Dungeon', bilder: 'Wände im Dungeon (`holz`, `marmor`, `stein`) oder Bildersatz im Ort, als Block ab 1.1',
  abblenden: 'im Dungeon: Bild beim Betreten langsam aufblenden', plan: 'im Ort: Stadtplan, `plan "datei"`', beginn: 'Anfang eines neuen Spiels: `beginn ort, x, y, blick`', lade: 'lädt eine weitere Datei: `lade "thorwal"` für thorwal.abt',
  dsa_script: '**Pflicht**: Fassung der Sprache, `dsa_script 1.0`', abenteuer: '**Pflicht** in start.abt: `abenteuer "Titel"`', kürzel: 'ab 1.1: Kürzel des Abenteuers', version: 'Version des Abenteuers, ohne die Zeile 1', umstellung: 'Block: bringt alte Spielstände auf diese Version, `umstellung 2`',
  nutzt: '`nutzt intern`: erlaubt die inneren Befehle, ohne Zusage', ergänzt: 'baut auf einem anderen Abenteuer auf: `ergänzt "schicksalsklinge"`', inhalt: 'Inhalt einer Truhe: `inhalt kiste = gegenstände.seil, …`',
  gegenstand: 'eigener Gegenstand: `gegenstand name "Name im Spiel"`, darin `wie gegenstände.…`', kennt: 'ab 1.1: Gegenstand eines anderen Abenteuers', begleiter: 'eigener Begleiter: `begleiter name "Name"`', monster: 'eigenes Monster: `monster name "Name"`',
  beute: 'in der Truhe: Block, läuft beim Öffnen', schloss: 'in der Truhe: Erschwernis oder `schlüssel.…`', öffnen: 'in der Truhe: fertiges Teil, etwa `dietrich`', falle: 'in der Truhe: fertiges Teil, etwa `gift`', wie: 'im Gegenstand, Pflicht: Vorbild `wie gegenstände.kristall`',
  benutzbar: 'im Gegenstand: Benutzen fragt das Skript (`bei gegenstand_benutzt`)', länge: 'im Weg: Meilen', über: 'im Weg: Punkte auf der Karte', gelände: 'im Weg: `straße`, `wald`, `hügel`, `gebirge`, `wildnis`', nach: 'im Weg: `von ort nach ort`',
};

/* --- Befehlsliste (befehle.json, erzeugt von Nativ/tools/skript_tabellen.py) --- */
function liste(datei = path.join(__dirname, 'befehle.json')) {   // datei: Pfad oder schon gelesene befehle.json
  const d = typeof datei === 'object' ? datei : JSON.parse(fs.readFileSync(datei, 'utf8')), nach = L => { const m = new Map(); for (const e of L) { const k = ascii(e.name); if (!m.has(k)) m.set(k, []); m.get(k).push(e); } return m; };
  const gruppen = new Map(Object.keys(d.namen).map(g => [ascii(g), g]));
  return { ...d, befehl: nach(d.befehle), merkerNach: nach(d.merker), ereignis: nach(d.ereignisse), teil: nach(d.truhenteile), gruppen };
}
const gilt = (e, info) => (!e.intern || info.intern) && fassung(e.ab) <= info.fassung && (!e.bis || info.fassung <= fassung(e.bis));
const finde = (m, wort, info) => { const L = m.get(ascii(wort)) || []; return L.find(e => gilt(e, info)) || L[0]; };

/* --- das Abenteuer im Ordner: Fassung, nutzt intern, eigene Namen --- */
const KOPF = new RegExp(`^(merker|variable|zahl|funktion|ort|kreuzung|weg|dungeon|gegenstand|begleiter|monster|inhalt)\\s+(${WORT})(\\s*\\([^)]*\\))?([^#]*)(#.*)?$`);
function abenteuer(ordner, texte) {   // texte: {name: Inhalt} statt der Dateien im Ordner
  const info = { ordner, fassung: 100, intern: false, eigene: [], dateien: [] };
  let namen = [];
  try { namen = (texte ? Object.keys(texte) : fs.readdirSync(ordner)).filter(n => n.endsWith('.abt')).sort((a, b) => (b === 'start.abt') - (a === 'start.abt') || a.localeCompare(b)); } catch { return info; }
  for (const n of namen) {
    const t = texte ? texte[n] : fs.readFileSync(path.join(ordner, n), 'utf8'), z = t.split(/\r?\n/); info.dateien.push(n);
    if (n === 'start.abt') { const v = /^dsa_script\s+(\d+\.\d+)/m.exec(t); if (v) info.fassung = fassung(v[1]); info.intern = /^nutzt\s+intern\b/m.test(t); }
    z.forEach((s, i) => {
      const m = KOPF.exec(s); if (!m) return;
      info.eigene.push({ art: m[1], name: m[2], angaben: m[3] ? m[3].trim().slice(1, -1).split(',').map(x => x.trim()).filter(Boolean) : null, zeile_text: s.replace(/\s*#.*$/, '').trim(), kommentar: (m[5] || '').slice(1).trim(), datei: n, zeile: i + 1 });
    });
  }
  return info;
}
const GRUPPE_EIGEN = { gegenstand: 'gegenstaende', begleiter: 'begleiter', monster: 'monster' };
const eigen = (info, wort) => info.eigene.find(e => ascii(e.name) === ascii(wort));

/* --- Vorschläge: vor = Text der Zeile bis zum Cursor, leer = ausgelöst durch ein Leerzeichen --- */
function vorschlaege(vor, info, L, leer = false) {
  const R = [], gp = new RegExp(`(${WORT})\\.(${WORT})?$`).exec(vor);
  if (gp) {   // gegenstände.| : die Namen der Gruppe
    const g = L.gruppen.get(ascii(gp[1]));
    if (!g) return { teil: gp[2] || '', liste: [] };
    for (const [n, w, intern] of L.namen[g]) if (!intern || info.intern) R.push({ label: n, art: 'name', detail: `${g}.${n} = ${w}` });
    for (const e of info.eigene) if (GRUPPE_EIGEN[e.art] === ascii(g)) R.push({ label: e.name, art: 'eigen', detail: e.zeile_text, doku: e.kommentar });
    return { teil: gp[2] || '', liste: R };
  }
  if (new RegExp(`^\\s*bei\\s+(${WORT})?$`).test(vor)) {
    for (const e of L.ereignisse) if (gilt(e, info)) R.push({ label: e.name, art: 'ereignis', detail: e.nummer ? `mit ${e.nummer_text || e.nummer}` : '', doku: e.wann });
    return { liste: R };
  }
  if (new RegExp(`^\\s*(öffnen|oeffnen|falle)\\s+(${WORT})?$`).test(vor)) {
    for (const e of L.truhenteile) if (gilt(e, info)) R.push({ label: e.name, art: 'teil', doku: e.text });
    return { liste: R };
  }
  if (leer) return { liste: [] };   // nach einem Leerzeichen nur bei den Fällen oben
  const anfang = new RegExp(`^\\s*(${WORT})?$`).test(vor), gesehen = new Set();
  for (const e of L.befehle) {
    if (!gilt(e, info) || gesehen.has(ascii(e.name))) continue; gesehen.add(ascii(e.name));
    const a = e.angaben.slice(0, e.pflicht).map((x, i) => `\${${i + 1}:${x.replace(/[$}\\]/g, '')}}`);
    R.push({ label: e.name, art: 'befehl', detail: signatur(e).text + (e.ergebnis ? ' → ' + e.ergebnis : ''), doku: e.text,
      snippet: anfang ? e.name + (a.length ? ' ' + a.join(', ') : '') : `${e.name}(${a.join(', ')})` });
  }
  for (const e of L.merker) if (gilt(e, info) && !gesehen.has(ascii(e.name))) { gesehen.add(ascii(e.name)); R.push({ label: e.name, art: 'merker', detail: e.lesen ? 'Merker des Spiels, nur lesen' : 'Merker des Spiels', doku: e.text }); }
  for (const [k, d] of Object.entries(STICHWORT)) if (!gesehen.has(ascii(k))) { gesehen.add(ascii(k)); R.push({ label: k, art: 'stichwort', doku: d }); }
  for (const g of Object.keys(L.namen)) if (L.namen[g].some(x => !x[2] || info.intern)) R.push({ label: g + '.', art: 'gruppe', detail: `feste Namen, ${L.namen[g].length}`, nochmal: true });
  for (const e of info.eigene) if (!GRUPPE_EIGEN[e.art] && !gesehen.has(ascii(e.name))) {
    gesehen.add(ascii(e.name));
    const a = (e.angaben || []).map((x, i) => `\${${i + 1}:${x}}`);
    R.push({ label: e.name, art: 'eigen', eigen: e.art, detail: e.zeile_text, doku: e.kommentar + (e.kommentar ? '\n\n' : '') + `${e.datei}, Zeile ${e.zeile}`,
      snippet: e.art === 'funktion' ? (anfang ? e.name + (a.length ? ' ' + a.join(', ') : '') : `${e.name}(${a.join(', ')})`) : undefined });
  }
  return { liste: R };
}

/* --- Signatur eines Befehls: Text und Lage der Angaben darin --- */
function signatur(e) {
  let t = e.name + '(';
  const teile = [];
  e.angaben.forEach((a, i) => {
    if (i === e.pflicht) t += i ? ' [, ' : '[';
    else if (i) t += ', ';
    teile.push([t.length, t.length + a.length]); t += a;
  });
  if (e.pflicht < e.angaben.length) t += ']';
  return { text: t + ')', teile };
}

/* --- welcher Befehl, welche Angabe: f(a, b|  oder  ausgabe a, b| --- */
function aufruf(vor, L, info) {
  let tief = 0, i, im_text = false, komma = 0;
  for (i = vor.length - 1; i >= 0; i--) {
    const c = vor[i];
    if (c === '"') { im_text = !im_text; continue; }
    if (im_text) continue;
    if (c === ')') tief++;
    else if (c === '(') { if (!tief) break; tief--; }
    else if (c === ',' && !tief) komma++;
  }
  let name;
  if (i >= 0) name = new RegExp(`(${WORT})\\s*$`).exec(vor.slice(0, i))?.[1];
  else name = new RegExp(`^\\s*(${WORT})\\s+(?![=:])`).exec(vor)?.[1];   // Befehl ohne Klammern am Zeilenanfang
  if (!name) return null;
  const e = finde(L.befehl, name, info);
  if (e) return { befehl: e, aktiv: komma };
  const f = eigen(info, name);
  return f && f.art === 'funktion' ? { befehl: { name: f.name, angaben: f.angaben || [], pflicht: (f.angaben || []).length, text: f.kommentar, ergebnis: '' }, aktiv: komma } : null;
}

/* --- Hilfe zum Wort unter der Maus, als Markdown --- */
function hilfe(wort, zeile, info, L) {
  const p = wort.split('.');
  if (p.length > 1) {
    const g = L.gruppen.get(ascii(p[0]));
    if (g) {
      const n = L.namen[g].find(x => ascii(x[0]) === ascii(p.slice(1).join('.')));
      if (n) return `**${g}.${n[0]}** = ${n[1]}${n[2] ? '\n\ninnerer Name, braucht `nutzt intern`' : ''}`;
      const e = eigen(info, p[p.length - 1]); if (e && GRUPPE_EIGEN[e.art] === ascii(g)) return eigenHilfe(e);
      return null;
    }
    const e = eigen(info, p[0]); if (e) return eigenHilfe(e);   // grab.harun: Marke eines eigenen Dungeons
    return null;
  }
  if (new RegExp(`^\\s*bei\\s+${wort}\\b`).test(zeile)) { const e = finde(L.ereignis, wort, info); if (e) return ereignisHilfe(e); }
  const b = finde(L.befehl, wort, info); if (b) return befehlHilfe(b, info);
  const m = finde(L.merkerNach, wort, info); if (m) return `**Merker \`${m.name}${m.anzahl[1] > 1 ? '[i, j]' : m.anzahl[0] > 1 ? '[i]' : ''}\`**${m.lesen ? ', nur lesen' : ''}\n\n${m.text}${hinweise(m, info)}`;
  const t = finde(L.teil, wort, info); if (t && /^\s*(öffnen|oeffnen|falle)\b/.test(zeile)) return `**${t.name}** (fertiges Teil einer Truhe)\n\n${t.text}`;
  const e = eigen(info, wort); if (e) return eigenHilfe(e);
  const k = Object.keys(STICHWORT).find(k => ascii(k) === ascii(wort)); if (k) return `**${k}**\n\n${STICHWORT[k]}`;
  return null;
}
const hinweise = (e, info) => (e.ab && e.ab !== '1.0' ? `\n\nab dsa_script ${e.ab}` : '') + (e.bis ? `\n\nnur bis dsa_script ${e.bis}` : '') + (e.intern ? '\n\ninnerer Befehl: braucht `nutzt intern`, ohne Zusage' : '') + (fassung(e.ab) > info.fassung ? `\n\n**Gibt es in dsa_script ${info.fassung / 100 | 0}.${info.fassung % 100} noch nicht.**` : '');
function befehlHilfe(e, info) { return '```\n' + signatur(e).text + (e.ergebnis ? ' → ' + e.ergebnis : '') + '\n```\n' + e.text + (e.gruppe ? `\n\n*${e.gruppe}*` : '') + hinweise(e, info); }
function ereignisHilfe(e) {
  return `**bei ${e.name}**${e.nummer ? ` *${e.nummer_text || e.nummer}*` : ''}\n\n${e.wann || ''}` + (e.angaben.length ? `\n\nAngaben: ${e.angaben_text && e.angaben_text !== '–' ? e.angaben_text : e.angaben.join(', ')}` : '') + (e.ergebnis && e.ergebnis !== 'nichts' ? `\n\nErgebnis: ${e.ergebnis}` : '') + (e.intern ? '\n\ninneres Ereignis: braucht `nutzt intern`' : '');
}
function eigenHilfe(e) { return '```\n' + e.zeile_text + '\n```\n' + (e.kommentar ? e.kommentar + '\n\n' : '') + `${e.datei}, Zeile ${e.zeile}`; }

/* --- Definition: eigener Name oder lade "datei" --- */
function definition(wort, zeile, info) {
  const l = /^\s*lade\s+"([^"]+)"/.exec(zeile); if (l) return { datei: path.join(info.ordner, l[1] + '.abt'), zeile: 1 };
  const e = eigen(info, wort.split('.').pop()); return e ? { datei: path.join(info.ordner, e.datei), zeile: e.zeile } : null;
}

/* --- Meldungen von abenteuer/pruefen.mjs: "Fehler: start.abt, Zeile 68: text" --- */
function meldungen(ausgabe, ordner) {
  const R = [];
  for (const z of ausgabe.split(/\r?\n/)) {
    const m = /^\s*(Fehler|Hinweis): (.*)$/.exec(z); if (!m) continue;
    const d = /^([^\s:,][^:,]*\.(?:abt|json|png|txt))(?:, Zeile (\d+))?: (.*)$/.exec(m[2]);
    R.push({ fehler: m[1] === 'Fehler', datei: path.join(ordner, d ? d[1] : 'start.abt'), zeile: d && d[2] ? +d[2] : 1, genau: !!(d && d[2]), text: d ? d[3] : m[2] });
  }
  return R;
}

/* --- Ordner des Abenteuers zu einer Datei: wo start.abt liegt, bis zwei Ebenen darüber --- */
function ordnerVon(datei) {
  let o = path.dirname(datei);
  for (let i = 0; i < 3; i++, o = path.dirname(o)) if (fs.existsSync(path.join(o, 'start.abt'))) return o;
  return null;
}
/* --- RealmsOfArkaniaMod: über dem Abenteuer suchen --- */
function repoVon(ordner) {
  for (let o = ordner; o && path.dirname(o) !== o; o = path.dirname(o)) if (fs.existsSync(path.join(o, 'abenteuer', 'pruefen.mjs'))) return o;
  return null;
}

const KERN = { ascii, fassung, liste, abenteuer, vorschlaege, signatur, aufruf, hilfe, definition, meldungen, ordnerVon, repoVon, STICHWORT, WORT };
if (typeof module !== 'undefined') module.exports = KERN; else globalThis.DSAKern = KERN;
