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
  kampftext: 'im Dungeon: vor jedem Kampf, `kampftext (kampf)`', eingang: 'im Dungeon, Pflicht: `eingang ebene,x,y, blick`', ausgang: 'im Dungeon: wer das Feld betritt, verlässt den Dungeon', bilder: 'Wände im Dungeon (`holz`, `marmor`, `stein`), ab 1.1 mit Ordner eigener PNG: `bilder marmor "wand"`. Oder Bildersatz im Ort, als Block ab 1.1',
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
  const info = { ordner, fassung: 100, intern: false, eigene: [], dateien: [], zeilen: {}, json: {}, texte: new Map(), namen: new Map(), ressourcen: new Map(), sprachen: {} };
  let namen = [], alle = [];
  try { alle = texte ? Object.keys(texte) : fs.readdirSync(ordner); namen = alle.filter(n => n.endsWith('.abt')).sort((a, b) => (b === 'start.abt') - (a === 'start.abt') || a.localeCompare(b)); } catch { return info; }
  for (const n of alle) {   // JSON-Dateien: Zeilen für die Verweise, dazu texte_de.json, Übersetzungen und namen.json
    if (!n.endsWith('.json') || /^(loesung|test|nutzung|versionen)\.json$/.test(n)) continue;
    let roh; try { roh = texte ? texte[n] : fs.readFileSync(path.join(ordner, n), 'utf8'); } catch { continue; }
    if (typeof roh !== 'string') continue;
    const z = roh.split(/\r?\n/); info.json[n] = z;
    const s = /^texte_(\w+)\.json$/.exec(n); if (!s && n !== 'namen.json' && n !== 'ressourcen.json') continue;
    try {
      const J = JSON.parse(roh); if (n === 'ressourcen.json' && Object.values(J).some(v => v && typeof v === 'object')) continue;   // alte Form mit Gruppen: keine ressourcen.name
      for (const [k, v] of Object.entries(J)) if (k !== 'notiz' && typeof v === 'string') {
        const e = { name: k, text: v, zeile: z.findIndex(l => l.includes(JSON.stringify(k))) + 1 };
        if (n === 'ressourcen.json') info.ressourcen.set(ascii(k), { ...e, text: v.replace(/\\/g, '/') });
        else if (!s) info.namen.set(ascii(k), e); else if (s[1] === 'de') info.texte.set(ascii(k), e); else (info.sprachen[s[1]] ??= new Map()).set(ascii(k), v);
      }
    } catch { /* kaputtes JSON meldet die Prüfung */ }
  }
  for (const n of namen) {
    const t = texte ? texte[n] : fs.readFileSync(path.join(ordner, n), 'utf8'), z = t.split(/\r?\n/); info.dateien.push(n); info.zeilen[n] = z;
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
  if (gp && TABELLE[ascii(gp[1])]) {   // texte.|, namen.| und ressourcen.| : aus texte_de.json, namen.json und ressourcen.json
    for (const e of tabelle(info, gp[1]).values()) R.push({ label: e.name, art: 'text', detail: e.text.slice(0, 60), doku: e.text });
    return { teil: gp[2] || '', liste: R };
  }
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
  if (info.texte.size) R.push({ label: 'texte.', art: 'gruppe', detail: `Texte aus texte_de.json, ${info.texte.size}`, nochmal: true });
  if (info.namen.size) R.push({ label: 'namen.', art: 'gruppe', detail: `Namen aus namen.json, ${info.namen.size}`, nochmal: true });
  if (info.ressourcen.size) R.push({ label: 'ressourcen.', art: 'gruppe', detail: `Bilder aus ressourcen.json, ${info.ressourcen.size}`, nochmal: true });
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
function hilfe(wort, zeile, info, L, wo) {   // wo = {datei, zeile (ab 0), spalte (ab 0)}: Stelle des Worts, für text(n) der Schicksalsklinge
  const p = wort.split('.');
  if (p.length > 1 && TABELLE[ascii(p[0])]) {
    const e = tabelle(info, p[0]).get(ascii(p.slice(1).join('.'))), datei = TABELLE[ascii(p[0])], n = verweise(wort, info).filter(v => v.datei !== datei).length;
    if (!e) return `**${wort}**\n\nsteht nicht in ${datei}`;
    if (ascii(p[0]) === 'ressourcen') {   // Datei oder Ordner, mit Vorschau, wenn der Editor sie zeigen kann (info.bildUrl)
      const url = /\.png$/i.test(e.text) && info.bildUrl?.(e.text);
      return `**${wort}**\n\n\`${e.text}\`` + (url ? `\n\n![${e.text}](${url})` : '') + `\n\n${datei}, Zeile ${e.zeile}. ${n === 1 ? 'Eine Stelle nennt sie' : n ? n + ' Stellen nennen sie' : 'Nirgends benutzt'}, alle zeigt Umschalt+F12, umbenennen F2.`;
    }
    return `**${wort}**\n\n${zitat(e.text)}` + (ascii(p[0]) === 'texte' ? Object.entries(info.sprachen).map(([s, m]) => m.has(ascii(e.name)) ? `\n\n*${s}:* ${zitat(m.get(ascii(e.name)))}` : '').join('') : '') +
      `\n\n${datei}, Zeile ${e.zeile}. ${n === 1 ? 'Eine Stelle nennt ihn' : n ? n + ' Stellen nennen ihn' : 'Nirgends benutzt'}, alle zeigt Umschalt+F12, umbenennen F2.`;
  }
  const o = wo && originalHilfe(wort, zeile, info, L, wo); if (o) return o;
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

/* --- Texte der Schicksalsklinge: text(n), text2(n), spieltext(n) zeigen in Textdateien von SCHICK.DAT. Die Texte gehören zum Originalspiel,
 * sie werden nur gelesen, nie gespeichert. Welche Datei an einer Stelle geladen ist, entscheidet das Spiel im Lauf: textQuellen() rät es aus dem Skript --- */
const CP437 = 'ÇüéâäàåçêëèïîìÄÅÉæÆôöòûùÿÖÜ¢£¥₧ƒáíóúñÑªº¿⌐¬½¼¡«»░▒▓│┤╡╢╖╕╣║╗╝╜╛┐└┴┬├─┼╞╟╚╔╩╦╠═╬╧╨╤╥╙╘╒╓╫╪┘┌█▄▌▐▀αßΓπΣσµτΦΘΩδ∞φε∩≡±≥≤⌠⌡÷≈°∙·√ⁿ²■ ';
let SPIEL = null;   // { b: Inhalt von SCHICK.DAT, texte: Map Nummer -> [Text] }
function spielDaten(b) { SPIEL = b && b.length > 8 ? { b, texte: new Map() } : null; return !!SPIEL; }
function spielDatenAus(ordner) {   // nur mit fs: SCHICK.DAT aus dem Spielordner
  if (!fs) return false;
  for (const o of [ordner, process.env.DSA_GAME_DIR, 'C:/Program Files/GOG Galaxy/Games/Realms of Arkania'].filter(Boolean)) {
    try { return spielDaten(fs.readFileSync(path.join(o, 'SCHICK.DAT'))); } catch { /* weiter suchen */ }
  }
  return false;
}
function originalTexte(nr) {
  if (!SPIEL) return null;
  if (!SPIEL.texte.has(nr)) {
    const b = SPIEL.b, u32 = i => b[i] | b[i + 1] << 8 | b[i + 2] << 16 | (b[i + 3] << 24 >>> 0);
    if (nr * 4 + 8 > b.length) return null;
    const a = u32(nr * 4), e = u32(nr * 4 + 4); if (!(a < e && e <= b.length)) return null;
    let s = ''; for (let i = a; i < e; i++) s += b[i] < 128 ? String.fromCharCode(b[i]) : CP437[b[i] - 128];
    SPIEL.texte.set(nr, s.replace(/</g, '„').replace(/>/g, '“').split('\0'));   // < und > sind im Spiel die deutschen Anführungszeichen
  }
  return SPIEL.texte.get(nr);
}

// kleiner Rechner für die Ausdrücke in lade_text2 wahl(haus < 41, dateien.thorwal1_ltx, …): Ergebnis sind alle möglichen Werte, null = unbekannt
function rechne(text, bind, L) {
  const T = text.match(new RegExp(`\\d+|${WORT}(?:\\.${WORT})*|<=|>=|!=|[=<>()+,-]`, 'g')) || []; let i = 0;
  const art = (a, b, f) => { if (!a || !b) return null; const R = new Set(); for (const x of a) for (const y of b) { R.add(f(x, y)); if (R.size > 40) return null; } return [...R]; };
  const vgl = (a, b, f) => art(a, b, (x, y) => +f(x, y)) || [0, 1];
  function grund() {
    const t = T[i++]; if (t === undefined) return null;
    if (t === '(') { const v = oder(); i++; return v; }
    if (/^\d+$/.test(t)) return [+t];
    if (t === '-') { const v = grund(); return v && v.map(x => -x); }
    if (t === 'nicht') { const v = grund(); return v && [...new Set(v.map(x => +!x))]; }
    if (ascii(t) === 'wahl' && T[i] === '(') {
      i++; const c = oder(); i++; const a = oder(); i++; const b = oder(); i++;
      if (c && c.every(Boolean)) return a; if (c && !c.some(Boolean)) return b;
      return a && b ? [...new Set([...a, ...b])] : null;
    }
    if (T[i] === '(') { let tief = 0; do { if (T[i] === '(') tief++; else if (T[i] === ')') tief--; i++; } while (tief && i < T.length); return null; }   // anderer Aufruf: unbekannt
    if (bind[ascii(t)]) return bind[ascii(t)];
    const p = t.split('.'); if (p.length === 2) { const g = L.gruppen.get(ascii(p[0])); const n = g && L.namen[g].find(x => ascii(x[0]) === ascii(p[1])); if (n) return [n[1]]; }
    return null;
  }
  function summe() { let v = grund(); while (T[i] === '+' || T[i] === '-') { const o = T[i++], w = grund(); v = art(v, w, o === '+' ? (x, y) => x + y : (x, y) => x - y); } return v; }
  function vergleich() {
    const v = summe(), o = T[i]; const F = { '=': (x, y) => x === y, '!=': (x, y) => x !== y, '<': (x, y) => x < y, '>': (x, y) => x > y, '<=': (x, y) => x <= y, '>=': (x, y) => x >= y }[o];
    if (!F) return v; i++; return vgl(v, summe(), F);
  }
  function und() { let v = vergleich(); while (T[i] === 'und') { i++; const w = vergleich(); v = art(v, w, (x, y) => +(!!x && !!y)) || [0, 1]; } return v; }
  function oder() { let v = und(); while (T[i] === 'oder') { i++; const w = und(); v = art(v, w, (x, y) => +(!!x || !!y)) || [0, 1]; } return v; }
  try { return oder(); } catch { return null; }
}

const einzug = s => s.length - s.trimStart().length, leer = s => !s.trim() || s.trimStart().startsWith('#');
function oben(z, i) { for (let j = i; j >= 0; j--) if (!leer(z[j]) && !einzug(z[j])) return j; return -1; }   // Kopf des Blocks
function bindungen(z, i, L, bind) {   // aus den umgebenden "wenn x = 5" und "wenn x = 5 oder x = 7"
  const B = { ...bind }; let tief = einzug(z[i]);
  for (let j = i - 1; j >= 0 && tief > 0; j--) {
    if (leer(z[j]) || einzug(z[j]) >= tief) continue;
    tief = einzug(z[j]);
    const w = /^\s*(?:sonst\s+)?wenn\s+(.*?)\s*(#.*)?$/.exec(z[j]); if (!w) continue;
    const teile = w[1].split(/\s+oder\s+/), namen = new Set(), werte = [];
    for (const t of teile) { const m = new RegExp(`^(${WORT})\\s*=\\s*(.+)$`).exec(t.trim()); if (!m) { namen.clear(); break; } namen.add(ascii(m[1])); const v = rechne(m[2], B, L); if (!v) { namen.clear(); break; } werte.push(...v); }
    if (namen.size === 1) { const n = [...namen][0]; if (!B[n]) B[n] = werte; }
  }
  return B;
}
function ladendeFunktionen(info, re) {   // Funktionen, die selbst eine Textdatei laden, etwa pause_traveling: Name -> Ausdruck
  const F = new Map();
  for (const zz of Object.values(info.zeilen)) { let f = null; for (const s of zz) { const k = new RegExp(`^funktion\\s+(${WORT})\\s*(?:\\(([^)]*)\\))?`).exec(s); if (k) f = { name: k[1], angaben: (k[2] || '').split(',').map(x => ascii(x.trim())).filter(Boolean) }; else if (!leer(s) && !einzug(s)) f = null; else if (f) { const m = re.exec(s); if (m) F.set(ascii(f.name), { ausdruck: m[1], angaben: f.angaben }); } } }
  return F;
}
function geladen(z, i, art, info) {   // letztes lade_text / lade_text2 auf dem Weg zu Zeile i im selben Block, auch in einer gerufenen Funktion
  const re = new RegExp(`^\\s*${art === 'text2' ? 'lade_text2' : 'lade_text'}\\s+(.+?)\\s*(#.*)?$`); let tief = einzug(z[i]);
  const F = (info.lader ??= {})[art] ??= ladendeFunktionen(info, re);
  for (let j = i - 1; j >= 0; j--) {
    if (leer(z[j])) continue;
    const e = einzug(z[j]); if (!e) return null;
    if (e > tief) continue; tief = e;
    const m = re.exec(z[j]); if (m) return { ausdruck: m[1], zeile: j };
    const f = new RegExp(`^\\s*(${WORT})\\b(?!\\s*=)\\s*(.*?)\\s*(#.*)?$`).exec(z[j]); if (f && F.has(ascii(f[1]))) { const g = F.get(ascii(f[1])); return { ausdruck: g.ausdruck, angaben: g.angaben, werte: f[2] ? f[2].replace(/^\(|\)$/g, '').split(',') : [], zeile: j }; }
  }
  return null;
}
// Nummern der Textdateien, die an Zeile i von datei für text/text2/spieltext geladen sein können
function textQuellen(info, L, datei, i, art, bind = {}, tiefe = 0, gesehen = new Set()) {
  const D = n => L.namen.dateien?.find(x => x[0] === n)?.[1];
  if (art === 'spieltext') return [D('text_ltx')];
  const z = info.zeilen[datei]; if (!z || tiefe > 5) return [];
  const B = bindungen(z, i, L, bind), g = geladen(z, i, art, info);
  const k = oben(z, i), kopf = k >= 0 ? z[k] : '', ereignis = /^bei\s+reiseereignis\s+(\d+)\b/.exec(kopf);
  if (g && g.angaben) g.angaben.forEach((a, n) => { let v = g.werte[n] !== undefined ? rechne(g.werte[n], B, L) : null; if (v && v.length === 1 && v[0] === -1 && ereignis) v = [+ereignis[1]]; B[a] = v; });   // -1 = das laufende Reiseereignis
  if (g) { const v = rechne(g.ausdruck, B, L); return v || (g.ausdruck.match(/dateien\.\w+/g) || []).map(n => D(n.slice(8))).filter(x => x !== undefined); }
  let m;
  if ((m = /^dungeon\s+(\d+)\b/.exec(kopf)) && art === 'text') return [D('dngs_dtx') + +m[1]];
  if ((m = /^bei\s+reiseereignis\s+(\d+)\b/.exec(kopf))) {
    if (art === 'text') return [D('feature_ltx')];
    for (const [n, zz] of Object.entries(info.zeilen)) { const f = zz.findIndex(s => /^funktion\s+TRV_load_textfile\b/.test(s)); if (f >= 0) { const e = zz.findIndex((s, j) => j > f && /^\s*lade_text2\b/.test(s)); if (e > 0) return textQuellen(info, L, n, e + 1, art, { nummer: [+m[1]] }, tiefe + 1, gesehen); } }
  }
  const R = new Set();
  if ((m = new RegExp(`^funktion\\s+(${WORT})`).exec(kopf)) && !gesehen.has(m[1])) {   // wer ruft die Funktion?
    gesehen.add(m[1]); const ruf = new RegExp(`^\\s*(?:${m[1]}\\b(?!\\s*=)|.*\\b${m[1]}\\s*\\()`);
    for (const [n, zz] of Object.entries(info.zeilen)) zz.forEach((s, j) => { if (j !== k && ruf.test(s.replace(/#.*$/, '')) && oben(zz, j) !== j) for (const x of textQuellen(info, L, n, j, art, {}, tiefe + 1, gesehen)) R.add(x); });
  }
  if (!R.size && art === 'text') {   // im Ort: die Textdatei der Stadt
    const ort = B.ort || ((m = /^(\w+)\.abt$/.exec(datei)) && rechne('orte.' + m[1], {}, L));
    if (ort) for (const o of ort) R.add(D('city_ltx') + o);
  }
  return [...R];
}
function dateiName(nr, L) {
  const D = L.namen.dateien || [], f = D.find(x => x[1] === nr && !/^(dngs|city)_/.test(x[0]));
  if (f) return f[0].toUpperCase().replace(/_([A-Z]+)$/, '.$1');
  const city = D.find(x => x[0] === 'city_ltx')?.[1], dtx = D.find(x => x[0] === 'dngs_dtx')?.[1];
  if (nr > city && nr < city + 60) { const o = L.namen.orte?.find(x => x[1] === nr - city); return (o ? o[0].toUpperCase() : `ORT ${nr - city}`) + '.LTX'; }
  if (nr > dtx && nr < dtx + 20) return `Dungeon ${nr - dtx} (DTX)`;
  return `Datei ${nr}`;
}
const zitat = t => t.split(/@|\n|\r/).map(z => '> ' + z).join('  \n');
function originalHilfe(wort, zeile, info, L, wo) {
  let art, n; const vor = zeile.slice(0, wo.spalte), nach = zeile.slice(wo.spalte + wort.length);
  if (/^\d+$/.test(wort)) { const m = /\b(text2|text|spieltext)\(\s*$/.exec(vor); if (m) { art = m[1]; n = +wort; } }
  else if (/^(text2|text|spieltext)$/.test(wort)) { const m = /^\(\s*(\d+)\s*\)/.exec(nach); if (m) { art = wort; n = +m[1]; } }
  if (!art) return null;
  const Q = textQuellen(info, L, wo.datei, wo.zeile, art), kopf = `**${art}(${n})**`;
  if (!SPIEL) return `${kopf}: Text aus den Dateien des Originalspiels. Zum Anzeigen den Spielordner mit SCHICK.DAT angeben.`;
  if (!Q.length) return `${kopf}: welche Textdatei hier geladen ist, lässt sich aus dem Skript nicht ablesen.`;
  return kopf + Q.slice(0, 4).map(q => { const T = originalTexte(q); return `\n\n*${dateiName(q, L)}:*\n\n` + (T && T[n] !== undefined ? zitat(T[n]) : '(gibt es dort nicht)'); }).join('') + (Q.length > 1 ? '\n\nWelche gilt, hängt vom Ablauf ab.' : '');
}

/* --- Definition: eigener Name oder lade "datei" --- */
function definition(wort, zeile, info) {
  const l = /^\s*lade\s+"([^"]+)"/.exec(zeile); if (l) return { datei: path.join(info.ordner, l[1] + '.abt'), zeile: 1 };
  const t = /^(texte|namen|ressourcen)\.(.+)$/i.exec(wort); if (t) { const e = tabelle(info, t[1]).get(ascii(t[2])); return e ? { datei: path.join(info.ordner, TABELLE[ascii(t[1])]), zeile: e.zeile } : null; }
  const e = eigen(info, wort.split('.').pop()); return e ? { datei: path.join(info.ordner, e.datei), zeile: e.zeile } : null;
}

/* --- texte. und namen.: wo steht der Eintrag, wer nennt ihn --- */
const TABELLE = { texte: 'texte_de.json', namen: 'namen.json', ressourcen: 'ressourcen.json' };
function tabelle(info, art) { return ascii(art) === 'namen' ? info.namen : ascii(art) === 'ressourcen' ? info.ressourcen : info.texte; }
const EINTRAG_IN = (art, d) => art === 'namen' ? d === 'namen.json' : art === 'ressourcen' ? d === 'ressourcen.json' : /^texte_\w+\.json$/.test(d);
// Alle Stellen zu texte.x oder namen.x: Skripte, JSON-Dateien, der Eintrag selbst und seine Übersetzungen. {datei, zeile ab 1, spalte ab 0, laenge}
function verweise(wort, info) {
  const m = /^(texte|namen|ressourcen)\.(.+)$/i.exec(wort); if (!m) return [];
  const art = ascii(m[1]), name = ascii(m[2]), R = [], im = new RegExp(`\\b(texte|namen|ressourcen)\\.(${WORT})`, 'gi');
  for (const [d, Z] of Object.entries(info.zeilen)) Z.forEach((s, i) => { const ohne = s.replace(/"[^"]*"|#.*$/g, x => ' '.repeat(x.length)); for (const x of ohne.matchAll(im)) if (ascii(x[1]) === art && ascii(x[2]) === name) R.push({ datei: d, zeile: i + 1, spalte: x.index, laenge: x[0].length, vorsatz: x[1].length + 1 }); });
  for (const [d, Z] of Object.entries(info.json)) {
    const eintrag = EINTRAG_IN(art, d);
    Z.forEach((s, i) => {
      if (eintrag) { for (const x of s.matchAll(/"([^"\\]+)"\s*:/g)) if (ascii(x[1]) === name) R.push({ datei: d, zeile: i + 1, spalte: x.index + 1, laenge: x[1].length, vorsatz: 0, eintrag: true }); }
      else if (art !== 'ressourcen') for (const x of s.matchAll(/"(texte|namen)\.([^"\\]+)"/g)) if (x[1] === art && ascii(x[2]) === name) R.push({ datei: d, zeile: i + 1, spalte: x.index + 1, laenge: x[0].length - 2, vorsatz: x[1].length + 1 });
    });
  }
  return R;
}
// Umbenennen (F2): texte.x, namen.x, ressourcen.x überall, dazu der Eintrag selbst und bei texte. jede Übersetzung.
// -> {fehler} oder {aenderungen: [{datei, zeile ab 1, spalte ab 0, laenge, text}]}
function umbenennen(wort, neu, info) {
  const m = /^(texte|namen|ressourcen)\.(.+)$/i.exec(wort); if (!m) return { fehler: 'Umbenennen geht bei texte., namen. und ressourcen.' };
  const art = ascii(m[1]); neu = String(neu).trim().replace(new RegExp(`^${m[1]}\\.`, 'i'), '');
  if (!/^[a-z0-9_äöüß]+$/.test(neu)) return { fehler: 'Nur Kleinbuchstaben, Ziffern und _' };
  if (!tabelle(info, art).has(ascii(m[2]))) return { fehler: `${wort} steht nicht in ${TABELLE[art]}` };
  if (ascii(neu) !== ascii(m[2]) && tabelle(info, art).has(ascii(neu))) return { fehler: `${art}.${neu} gibt es schon` };
  return { aenderungen: verweise(wort, info).map(v => ({ datei: v.datei, zeile: v.zeile, spalte: v.spalte + v.vorsatz, laenge: v.laenge - v.vorsatz, text: neu })) };
}
// Was steht in einer JSON-Datei an der Stelle? Ein Verweis "texte.x" oder in texte_de.json und namen.json der Name eines Eintrags. -> {wort, start, ende} oder null
function jsonWort(datei, zeile, spalte) {
  const n = String(datei).split(/[\\/]/).pop(), eintrag = n === 'namen.json' ? 'namen' : n === 'ressourcen.json' ? 'ressourcen' : /^texte_\w+\.json$/.test(n) ? 'texte' : null;
  for (const x of zeile.matchAll(/"([^"\\]*)"(\s*:)?/g)) {
    if (spalte <= x.index || spalte > x.index + x[1].length + 1) continue;
    if (eintrag && x[2] && x[1] !== 'notiz') return { wort: eintrag + '.' + x[1], start: x.index + 1, ende: x.index + 1 + x[1].length };
    if (/^(texte|namen)\.[^.]+$/.test(x[1])) return { wort: x[1], start: x.index + 1, ende: x.index + 1 + x[1].length };
  }
  return null;
}

/* --- Vorschläge in den JSON-Dateien: feste Werte zu bekannten Schlüsseln, dazu "texte. und "namen. ---
   Die Listen stehen so in Nativ/abenteuer/daten.c (richtung, gebaeudeart, goetter), kern_test.js vergleicht */
const JSONWERTE = {
  richtung: ['nord', 'ost', 'süd', 'west'],
  gebaeudeart: ['kneipe', 'heiler', 'krämer', 'waffenhändler', 'kräuterhändler', 'herberge', 'schmied', 'tempel', 'sonder', 'markt', 'wegweiser'],
  goetter: ['praios', 'rondra', 'efferd', 'travia', 'boron', 'hesinde', 'firun', 'phex', 'peraine', 'ingerimm', 'rahja', 'swafnir', 'ifirn'],
};
function jsonVorschlaege(zeilen, nr, spalte, info, L) {   // zeilen der Datei, nr ab 0 -> {teil, liste} oder null
  const vor = zeilen[nr].slice(0, spalte), m = /"([^"]*)$/.exec(vor); if (!m || (vor.slice(0, m.index).match(/"/g) || []).length % 2) return null;
  if (/^(texte|namen)\./.test(m[1])) return vorschlaege(m[1], info, L);
  const davor = vor.slice(0, m.index), k = /"([^"]+)"\s*:\s*$/.exec(davor), liste = /"([^"]+)"\s*:\s*\[[^\]]*$/.exec(davor);
  const schluessel = k ? ascii(k[1]) : liste ? ascii(liste[1]) : null; if (!schluessel) return null;
  // Werte, die schon beim selben Schlüssel im Dokument stehen, schlägt der JSON-Editor selbst vor (VS Code und Monaco): sonst stünden sie doppelt da
  const da = new Set(); for (const z of zeilen) for (const x of z.matchAll(/"([^"\\]+)"\s*:\s*"([^"\\]*)"/g)) if (ascii(x[1]) === schluessel) da.add(x[2]);
  const werte = (W, art) => ({ teil: m[1], liste: W.filter(w => !da.has(w)).map(w => ({ label: w, art: 'name', detail: art })) });
  const gruppe = g => L.namen[g].filter(x => !x[2] && x[0] !== 'kein').map(x => x[0]);
  if (/^(blick|zielblick|fluchtblick|tuer|bild)$/.test(schluessel)) return werte(JSONWERTE.richtung, 'Richtung');
  if (schluessel === 'gott') return werte(JSONWERTE.goetter, 'Gott');
  if (schluessel === 'beute' || schluessel === 'gegenstand') return werte([...gruppe('gegenstände'), ...info.eigene.filter(e => e.art === 'gegenstand').map(e => e.name)], 'Gegenstand');
  if (schluessel === 'art') {   // im Stadtplan unter "gebäude", im Kampf unter "gegner"
    for (let i = nr; i >= 0; i--) {
      if (/"geb(ä|ae)ude"\s*:/.test(zeilen[i])) return werte(JSONWERTE.gebaeudeart, 'Gebäudeart');
      if (/"gegner"\s*:/.test(zeilen[i])) return werte([...gruppe('monster'), ...info.eigene.filter(e => e.art === 'monster').map(e => e.name)], 'Monster');
    }
  }
  return null;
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

const KERN = { ascii, fassung, liste, abenteuer, vorschlaege, signatur, aufruf, hilfe, definition, verweise, umbenennen, TABELLE, jsonWort, jsonVorschlaege, JSONWERTE, meldungen, ordnerVon, repoVon, spielDaten, spielDatenAus, textQuellen, originalTexte, STICHWORT, WORT };
if (typeof module !== 'undefined') module.exports = KERN; else globalThis.DSAKern = KERN;
