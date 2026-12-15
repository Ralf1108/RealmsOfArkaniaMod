// Spielt ein eigenes Abenteuer vom Anfang bis zum Ende durch: node pruefe.mjs --loesung --abenteuer <Ordner>
// Laufen, Türen, Treppen, Truhen, Speichern und Laden macht das Spiel selbst. Nur Bedienung kommt von hier, Kämpfe gelten als gewonnen.
import fs from 'node:fs';
const HOCH = 0x48, LINKS = 0x4b, RECHTS = 0x4d, SYMBOL7 = 135, RICHTUNG = [[0, -1], [1, 0], [0, 1], [-1, 0]];

// Schritte: geh [ebene, x, y], truhe [x, y] (Nachbarfeld), antworte {Teil der Frage: Teil der Antwort}, pruefe {Merker: Wert}, erwarte Text, speichern_laden
// Eigene Welt: stadt [x, y] läuft in der Stadt, hinein [x, y] betritt von dort aus ein Nachbarfeld (Haus, Wegweiser) und reist, falls es einer ist
const WEGE = {
  suedweg: [
    { pruefe: { ort: 1, x: 24, y: 11 } },
    { stadt: [9, 10] }, { stadt: [24, 11] },
    { hinein: [24, 12], antworte: { WOHIN: 'FLOMERSHEIM', 'EIN KARREN': 'DURCHSUCHEN' }, erwarte: 'FINDET IHR EIN SEIL', pruefe: { wagen_geplündert: 1, ort: 2, x: 6, y: 3 } },
    { stadt: [8, 4], erwarte: 'SCHÖPFT EIN MÄDCHEN', pruefe: { brunnen: 1 } },
    { stadt: [7, 4] }, { stadt: [5, 4] }, { hinein: [4, 4], erwarte: 'ZUM MÜDEN WANDERER' },
    { stadt: [7, 4] }, { hinein: [7, 5], erwarte: 'ALRIK WAGENKNECHT' },
    { speichern_laden: true, pruefe: { ort: 2, wagen_geplündert: 1, brunnen: 1 } },
    { stadt: [8, 11] },
    { hinein: [8, 12], antworte: { 'WOHIN WILLST DU DEINE GRUPPE VON FLOMERSHEIM': 'GALGENBERG', 'WOHIN WILLST DU DEINE GRUPPE VON GALGENBERG': 'THORWAL', 'UMKEHREN ODER': ['UMKEHREN', 'WEITERREISEN'] }, erwarte: 'LEERER GALGEN', pruefe: { ort: 1, x: 30, y: 8 } },
    { hinein: [31, 8], antworte: { 'VON THORWAL': 'GALGENBERG', 'VON GALGENBERG': 'FLOMERSHEIM' }, erwarte: 'LEERER GALGEN', pruefe: { ort: 2, x: 8, y: 11 } },
    { hinein: [8, 12], antworte: { 'VON FLOMERSHEIM': 'ZURÜCK' }, pruefe: { ort: 2 } },
    { stadt: [6, 3] }, { hinein: [6, 2], antworte: { WOHIN: 'THORWAL' }, pruefe: { ort: 1, x: 25, y: 12 } },
  ],
  vorlage: [
    { pruefe: { ort: 1, x: 9, y: 5 } }, { stadt: [7, 4], erwarte: 'ZWEI MÄGDE' }, { stadt: [6, 4] },
    { hinein: [6, 3], antworte: { EHERING: 'EIN ANDERMAL' }, pruefe: { auftrag: 0, dungeon_nr: 0, x: 6, y: 4 } },
    { hinein: [6, 3], antworte: { EHERING: 'NATÜRLICH' }, erwarte: 'KELLERTÜR', pruefe: { auftrag: 1, dungeon_nr: 1 } },
    { geh: [0, 8, 8], erwarte: 'NETZE|FÄDEN|KNIRSCHT' }, { geh: [0, 5, 2], erwarte: 'KAMPF 1' }, { geh: [0, 2, 1], truhe: [1, 1], erwarte: 'GOLDRING', pruefe: { ring_gefunden: 1 } },
    { speichern_laden: true, pruefe: { ring_gefunden: 1 } },
    { geh: [0, 8, 10], pruefe: { dungeon_nr: 0, ort: 1, x: 6, y: 4 } },
    { hinein: [6, 3], erwarte: 'ABENTEUER BESTANDEN' },
  ],
  sonnenkoenig: [
    { erwarte: 'SEIT DREI TAGEN' },
    { geh: [0, 3, 7], antworte: { 'FEINE LÖCHER': 'GEDUCKT', 'ALTER MANN': 'WASSER GEBEN' }, erwarte: 'ER TRINKT GIERIG', pruefe: { harun: 2 } },
    { geh: [0, 10, 12], truhe: [10, 11], erwarte: 'GRABRÄUBER' },
    { geh: [0, 7, 14] }, { geh: [0, 7, 15], erwarte: 'RÜHRT SICH NICHT' },
    { geh: [0, 3, 7], erwarte: 'VERGESST DAS NICHT' },
    { geh: [0, 12, 7], erwarte: 'KAMPF 23' },
    { geh: [0, 3, 4], erwarte: 'FEINER SAND' },
    { speichern_laden: true, pruefe: { harun: 2, obelisk_gelöst: 0 } },
    { geh: [0, 13, 2], antworte: { 'VOR DEN OBELISKEN': 'DER KÖNIG' }, erwarte: 'FLAMMEN ROT', pruefe: { obelisk_gelöst: 0 } },
    { geh: [0, 14, 1], erwarte: 'EIN KRUG', pruefe: { krug_leer: 1 } },
    { geh: [0, 13, 2], antworte: { 'VOR DEN OBELISKEN': 'DER SCHATTEN' }, erwarte: 'LEUCHTEN GOLDEN', pruefe: { obelisk_gelöst: 1 } },
    { geh: [0, 8, 2], truhe: [8, 1], erwarte: 'SEIDE' },
    { geh: [0, 3, 1], erwarte: 'KAMPF 24' },
    { geh: [0, 1, 1], ebene: 1 },
    { geh: [1, 4, 4], erwarte: 'KÄFER' },
    { speichern_laden: true, pruefe: { obelisk_gelöst: 1, sonnenscheibe: 0 } },
    { geh: [1, 10, 6], erwarte: 'KAMPF 27' },
    { geh: [1, 11, 7], truhe: [11, 8], erwarte: 'SONNENSCHEIBE', pruefe: { sonnenscheibe: 1 } },
    { geh: [1, 1, 1], ebene: 0 },
    { geh: [0, 3, 7], erwarte: 'GEHT VORAUS' },
    { geh: [0, 7, 15], erwarte: 'ABENTEUER BESTANDEN' },
  ],
};

export async function loesung(lade, name, skriptzeilen, laufzeitfehler, ordner) {
  if (!WEGE[name]) { console.log(`für ${name} ist kein Lösungsweg hinterlegt`); process.exitCode = 1; return; }
  const S = await lade(), M = S.M, log = []; let antworten = {}, fehler = 0;
  const klar = s => s.replace(/[\x80-\xff]/g, c => ({ '\x8e': 'Ä', '\x99': 'Ö', '\x9a': 'Ü', '\x84': 'ä', '\x94': 'ö', '\x81': 'ü', '\xe1': 'ß' })[c] ?? c).replace(/@/g, ' ');
  M.spieler = (kopf, liste) => {
    kopf = klar(kopf); liste = liste.map(klar); log.push(kopf); if (process.argv.includes('--mit')) fs.writeSync(2, kopf + ' ' + liste.join('|') + '\n');
    if (!liste.length) return 0;
    const k = Object.keys(antworten).find(k => kopf.includes(k));
    if (k) { const w = Array.isArray(antworten[k]) ? antworten[k].length > 1 ? antworten[k].shift() : antworten[k][0] : antworten[k], i = liste.findIndex(a => a.includes(w)); if (i < 0) throw new Error(`Antwort ${w} fehlt bei: ${kopf} ${JSON.stringify(liste)}`); log.push('  > ' + liste[i]); return i + 1; }
    if (/SPIELSTAND.*(ABSPEICHERN|LADEN)/.test(kopf)) return 1;
    if (kopf === klar(M.titel)) return 2;                        // Spielstand laden
    if (liste.length === 2 && liste[0] === 'JA') return 1;
    if (/LIEGT|LIEGEN/.test(kopf)) return 1;                     // Truhe: immer das Erste nehmen
    if (/ALTER MANN/.test(kopf)) return 3;                       // Weitergehen
    if (/OBELISKEN/.test(kopf)) return 4;
    if (/UMKEHREN ODER/.test(kopf)) return 1;
    if (/SEHR ERSCHÖPFT/.test(kopf)) return 0;
    throw new Error('Frage ohne Antwort: ' + kopf + ' ' + JSON.stringify(liste));
  };
  M.titel = fs.readdirSync(ordner).filter(f => f.endsWith('.abt')).map(f => fs.readFileSync(`${ordner}/${f}`, 'utf8').match(/^abenteuer "(.*)"/m)?.[1]).find(Boolean).toUpperCase();
  const wert = n => { const p = M.stringToNewUTF8(n); return M._spiel_wert(p); };
  const wo = () => [wert('ebene'), wert('x'), wert('y')], feld = (x, y) => M.HEAPU8[M._spiel_karte() + y * 16 + x] >> 4;
  const drehe = r => { for (let i = 0; i < 4 && wert('blick') !== r; i++) M._spiel_tun(0, (r - wert('blick') + 4) % 4 === 3 ? LINKS : RECHTS); };
  function weg(zx, zy) {   // Breitensuche; Treppen nur als Ziel
    const [, x, y] = wo(), von = new Map([[y * 16 + x, null]]), rand = [[x, y]];
    while (rand.length) { const [a, b] = rand.shift(); if (a === zx && b === zy) break;
      RICHTUNG.forEach(([dx, dy], r) => { const n = a + dx, m = b + dy, k = m * 16 + n; if (n < 0 || m < 0 || n > 15 || m > 15 || von.has(k) || [15, 7, 8, 10].includes(feld(n, m)) || [3, 4].includes(feld(n, m)) && (n !== zx || m !== zy)) return; von.set(k, [a, b, r]); rand.push([n, m]); }); }
    if (!von.has(zy * 16 + zx)) return null; const p = []; for (let k = zy * 16 + zx; von.get(k); k = von.get(k)[1] * 16 + von.get(k)[0]) p.unshift(von.get(k)[2]); return p;
  }
  let text = '';
  const geh = ([e, x, y], sonstEbene) => {
    for (let n = 0; n < 300; n++) {
      const [a, b, c] = wo(); if (b === x && c === y && a === e || sonstEbene !== undefined && a === sonstEbene || !wert('dungeon_nr')) { M._spiel_tun(0, 0); return; }
      if (a !== e) throw new Error(`auf Ebene ${a} statt ${e}`);
      const p = weg(x, y); if (!p) throw new Error(`kein Weg von ${wo()} nach ${[e, x, y]}`);
      drehe(p[0]); const [dx, dy] = RICHTUNG[p[0]];
      if (feld(b + dx, c + dy) === 1) { M._spiel_tun(0, 0); M._spiel_tun(0, SYMBOL7); if (feld(b + dx, c + dy) === 1) { M._spiel_tun(0, SYMBOL7); } }
      M._spiel_tun(0, HOCH);
    }
    throw new Error('Ziel nicht erreicht: ' + [e, x, y]);
  };
  const breite = () => wert('ort') === 1 && name === 'suedweg' ? 32 : 16, tun = k => M._spiel_tun(3, k);
  const stadt = (zx, zy) => {   // nur über Straßen, in einzelnen Schritten
    for (let n = 0; n < 200; n++) {
      const [, x, y] = wo(); if (x === zx && y === zy) { tun(0); return; }
      const B = breite(), von = new Map([[y * B + x, null]]), rand = [[x, y]], K = M._spiel_karte();
      while (rand.length) { const [a, b] = rand.shift(); RICHTUNG.forEach(([dx, dy], r) => { const p = a + dx, q = b + dy, k = q * B + p; if (p < 0 || q < 0 || p >= B || q > 15 || von.has(k) || M.HEAPU8[K + k]) return; von.set(k, [a, b, r]); rand.push([p, q]); }); }
      if (!von.has(zy * B + zx)) throw new Error(`keine Straße von ${x},${y} nach ${zx},${zy}`);
      let r, k = zy * B + zx; while (von.get(k)) { r = von.get(k)[2]; k = von.get(k)[1] * B + von.get(k)[0]; }
      drehe_stadt(r); tun(HOCH); if (String(wo()) === String([0, x, y])) throw new Error(`kein Schritt möglich von ${x},${y} Richtung ${r}`);
    }
  };
  const drehe_stadt = r => { for (let i = 0; i < 4 && wert('blick') !== r; i++) tun((r - wert('blick') + 4) % 4 === 3 ? LINKS : RECHTS); };
  const hinein = (zx, zy) => { const [, x, y] = wo(); drehe_stadt(RICHTUNG.findIndex(([a, b]) => x + a === zx && y + b === zy)); tun(HOCH); for (let i = 0; i < 4; i++) tun(0); };
  const ohneDungeon = !wert('dungeon_nr');
  if (ohneDungeon) tun(0); else { M._spiel_tun(0, 0); M._spiel_tun(0, 0); }
  for (const [i, s] of WEGE[name].entries()) {
    const ab = i ? log.length : 0, t = JSON.stringify(s); antworten = s.antworte ?? {};
    try {
      if (s.geh) geh(s.geh, s.ebene);
      if (s.stadt) stadt(...s.stadt);
      if (s.hinein) hinein(...s.hinein);
      if (s.ebene !== undefined && wo()[0] !== s.ebene) throw new Error('Treppe führt nicht nach Ebene ' + s.ebene);
      if (s.truhe) { const [, x, y] = wo(); drehe(RICHTUNG.findIndex(([a, b]) => x + a === s.truhe[0] && y + b === s.truhe[1])); M._spiel_tun(0, 0); M._spiel_tun(0, SYMBOL7); }
      if (s.speichern_laden) { const ort = wo(), gesamt = M.HEAPU8.slice(M._spiel_karte(), M._spiel_karte() + 256); M._spiel_tun(1, 0);
        M._spiel_tun(2, 0); M._spiel_tun(wert('dungeon_nr') ? 0 : 3, 0);
        if (String(wo()) !== String(ort)) throw new Error(`nach dem Laden auf ${wo()} statt ${ort}`); gesamt.forEach((v, k) => { if (M.HEAPU8[M._spiel_karte() + k] !== v) throw new Error('Karte nach dem Laden anders: Feld ' + k); }); }
      const neu = log.slice(ab).join('\n');
      if (s.erwarte && !s.erwarte.split('|').some(t => neu.includes(t))) throw new Error(`Text fehlt: ${s.erwarte}\n  gelesen: ${neu}`);
      for (const [m, w] of Object.entries(s.pruefe ?? {})) if (wert(m) !== w) throw new Error(`${m} ist ${wert(m)} statt ${w}`);
    } catch (e) { fehler++; console.log(`Schritt ${i + 1} ${t}\n  ${e.stack ?? e}\n  Ort ${wo()} Blick ${wert('blick')}`); break; }
  }
  if (process.argv.includes('--laut')) console.log(log.join('\n'));
  for (const f of laufzeitfehler) { fehler++; console.log(f); }
  console.log(`Lösungsweg ${name}: ${WEGE[name].length} Schritte, ${skriptzeilen.size} Skriptzeilen erreicht, ${fehler ? 'NICHT BESTANDEN' : 'BESTANDEN'}`); process.exitCode = fehler ? 1 : 0;
}
