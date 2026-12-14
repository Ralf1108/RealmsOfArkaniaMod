// Spielt ein eigenes Abenteuer vom Anfang bis zum Ende durch: node pruefe.mjs --loesung --abenteuer <Ordner>
// Laufen, Türen, Treppen, Truhen, Speichern und Laden macht das Spiel selbst. Nur Bedienung kommt von hier, Kämpfe gelten als gewonnen.
import fs from 'node:fs';
const HOCH = 0x48, LINKS = 0x4b, RECHTS = 0x4d, SYMBOL7 = 135, RICHTUNG = [[0, -1], [1, 0], [0, 1], [-1, 0]];

// Schritte: geh [ebene, x, y], truhe [x, y] (Nachbarfeld), antworte {Teil der Frage: Teil der Antwort}, pruefe {Merker: Wert}, erwarte Text, speichern_laden
const WEGE = {
  sonnenkoenig: [
    { erwarte: 'SEIT DREI TAGEN' },
    { geh: [0, 3, 7], antworte: { 'FEINE LÖCHER': 'GEDUCKT', 'ALTER MANN': 'WASSER GEBEN' }, erwarte: 'ER TRINKT GIERIG', pruefe: { harun: 2, pfeile_vorbei: 1 } },
    { geh: [0, 10, 12], truhe: [10, 11], erwarte: 'GRABRÄUBER' },
    { geh: [0, 7, 14] }, { geh: [0, 7, 15], erwarte: 'RÜHRT SICH NICHT' },
    { geh: [0, 3, 7], erwarte: 'VERGESST DAS NICHT' },
    { geh: [0, 12, 7], erwarte: 'KAMPF 23' },
    { geh: [0, 3, 4], erwarte: 'FEINER SAND' },
    { speichern_laden: true, pruefe: { harun: 2, pfeile_vorbei: 1, obelisk_gelöst: 0 } },
    { geh: [0, 13, 2], antworte: { 'VOR DEN OBELISKEN': 'DER KÖNIG' }, erwarte: 'FLAMMEN ROT', pruefe: { obelisk_gelöst: 0 } },
    { geh: [0, 14, 1], erwarte: 'EIN KRUG', pruefe: { krug_leer: 1 } },
    { geh: [0, 13, 2], antworte: { 'VOR DEN OBELISKEN': 'DER SCHATTEN' }, erwarte: 'LEUCHTEN GOLDEN', pruefe: { obelisk_gelöst: 1 } },
    { geh: [0, 8, 2], truhe: [8, 1], erwarte: 'SEIDE' },
    { geh: [0, 3, 1], erwarte: 'KAMPF 24' },
    { geh: [0, 1, 1], ebene: 1 },
    { geh: [1, 4, 4], erwarte: 'KÄFER', pruefe: { käfer_vorbei: 1 } },
    { speichern_laden: true, pruefe: { obelisk_gelöst: 1, käfer_vorbei: 1, sonnenscheibe: 0 } },
    { geh: [1, 10, 6], erwarte: 'KAMPF 27' },
    { geh: [1, 11, 7], truhe: [11, 8], erwarte: 'SONNENSCHEIBE', pruefe: { sonnenscheibe: 1 } },
    { geh: [1, 1, 1], ebene: 0 },
    { geh: [0, 3, 7], erwarte: 'GEHT VORAUS' },
    { geh: [0, 7, 15], erwarte: 'ABENTEUER BESTANDEN', pruefe: { dungeon_nr: 0, ort: 1, x: 9, y: 8 } },
  ],
};

export async function loesung(lade, name, skriptzeilen, laufzeitfehler, ordner) {
  if (!WEGE[name]) { console.log(`für ${name} ist kein Lösungsweg hinterlegt`); process.exitCode = 1; return; }
  const S = await lade(), M = S.M, log = []; let antworten = {}, fehler = 0;
  const klar = s => s.replace(/[\x80-\xff]/g, c => ({ '\x8e': 'Ä', '\x99': 'Ö', '\x9a': 'Ü', '\x84': 'ä', '\x94': 'ö', '\x81': 'ü', '\xe1': 'ß' })[c] ?? c).replace(/@/g, ' ');
  M.spieler = (kopf, liste) => {
    kopf = klar(kopf); liste = liste.map(klar); log.push(kopf);
    if (!liste.length) return 0;
    const k = Object.keys(antworten).find(k => kopf.includes(k));
    if (k) { const i = liste.findIndex(a => a.includes(antworten[k])); if (i < 0) throw new Error(`Antwort ${antworten[k]} fehlt bei: ${kopf}`); log.push('  > ' + liste[i]); return i + 1; }
    if (/SPIELSTAND.*(ABSPEICHERN|LADEN)/.test(kopf)) return 1;
    if (kopf === klar(M.titel)) return 2;                        // Spielstand laden
    if (liste.length === 2 && liste[0] === 'JA') return 1;
    if (/LIEGT|LIEGEN/.test(kopf)) return 1;                     // Truhe: immer das Erste nehmen
    if (/ALTER MANN/.test(kopf)) return 3;                       // Weitergehen
    if (/OBELISKEN/.test(kopf)) return 4;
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
  M._spiel_tun(0, 0); M._spiel_tun(0, 0);
  for (const [i, s] of WEGE[name].entries()) {
    const ab = i ? log.length : 0, t = JSON.stringify(s); antworten = s.antworte ?? {};
    try {
      if (s.geh) geh(s.geh, s.ebene);
      if (s.ebene !== undefined && wo()[0] !== s.ebene) throw new Error('Treppe führt nicht nach Ebene ' + s.ebene);
      if (s.truhe) { const [, x, y] = wo(); drehe(RICHTUNG.findIndex(([a, b]) => x + a === s.truhe[0] && y + b === s.truhe[1])); M._spiel_tun(0, 0); M._spiel_tun(0, SYMBOL7); }
      if (s.speichern_laden) { const ort = wo(), gesamt = M.HEAPU8.slice(M._spiel_karte(), M._spiel_karte() + 256); M._spiel_tun(1, 0);
        M._spiel_tun(2, 0); M._spiel_tun(0, 0);
        if (String(wo()) !== String(ort)) throw new Error(`nach dem Laden auf ${wo()} statt ${ort}`); gesamt.forEach((v, k) => { if (M.HEAPU8[M._spiel_karte() + k] !== v) throw new Error('Karte nach dem Laden anders: Feld ' + k); }); }
      const neu = log.slice(ab).join('\n');
      if (s.erwarte && !neu.includes(s.erwarte)) throw new Error(`Text fehlt: ${s.erwarte}\n  gelesen: ${neu}`);
      for (const [m, w] of Object.entries(s.pruefe ?? {})) if (wert(m) !== w) throw new Error(`${m} ist ${wert(m)} statt ${w}`);
    } catch (e) { fehler++; console.log(`Schritt ${i + 1} ${t}\n  ${e.stack ?? e}\n  Ort ${wo()} Blick ${wert('blick')}`); break; }
  }
  if (process.argv.includes('--laut')) console.log(log.join('\n'));
  for (const f of laufzeitfehler) { fehler++; console.log(f); }
  console.log(`Lösungsweg ${name}: ${WEGE[name].length} Schritte, ${skriptzeilen.size} Skriptzeilen erreicht, ${fehler ? 'NICHT BESTANDEN' : 'BESTANDEN'}`); process.exitCode = fehler ? 1 : 0;
}
