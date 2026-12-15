// Startseite der Browser-Fassung: Spieldateien einlesen, im Browser merken, Spiel starten.
'use strict';
const $ = id => document.getElementById(id);
const ORDNER = '/spiel';
const PFLICHT = ['SCHICK.DAT', 'SCHICKM.EXE', 'GAMES.NAM'];
const KANN = { 'DSAGEN.DAT': 'Heldengenerator', 'INTRODAT.VOL': 'Intro' };
const NUTZEN = /^(SCHICK\.DAT|SCHICKM\.EXE|DSAGEN\.DAT|GEN\.EXE|INTRO_E\.OVL|INTRODAT\.(DIR|VOL|SND)|TRACK\d\d\.OGG|.*\.(NVF|CHR|GAM|NAM|CFG|AD))$/;
let M, laeuft = false, ABENTEUER = [];

const melde = t => { $('meldung').textContent = t; };
const syncen = laden => new Promise((ok, f) => M.FS.syncfs(laden, e => e ? f(e) : ok()));

function zeigeListe() {
  const da = new Set(M.FS.readdir(ORDNER)), li = [];
  const zeile = (art, text) => { const e = document.createElement('li'); e.className = art; e.textContent = text; li.push(e); };
  for (const n of PFLICHT) zeile(da.has(n) ? 'ok' : 'fehlt', n + (da.has(n) ? '' : ' fehlt'));
  for (const [n, wozu] of Object.entries(KANN)) zeile(da.has(n) ? 'ok' : 'kann', `${n} (${wozu})`);
  const musik = da.has('MUSIC') ? M.FS.readdir(ORDNER + '/MUSIC').length - 2 : 0;
  zeile(musik ? 'ok' : 'kann', `Musik: ${musik} Stücke`);
  $('liste').replaceChildren(...li);
  $('los').disabled = !PFLICHT.every(n => da.has(n));
}

async function einlesen(dateien) {
  let n = 0;
  for (const d of dateien) {
    const name = d.name.toUpperCase();
    if (!NUTZEN.test(name)) continue;
    melde(`Lese ${d.name} …`);
    const inhalt = new Uint8Array(await d.arrayBuffer());
    let ziel = `${ORDNER}/${name}`;
    const t = name.match(/^TRACK(\d\d)\.OGG$/);
    if (t) { M.FS.mkdirTree(ORDNER + '/MUSIC'); ziel = `${ORDNER}/MUSIC/Track${t[1]}.OGG`; }
    M.FS.writeFile(ziel, inhalt); n++;
  }
  await syncen(false);
  zeigeListe();
  melde(n ? `${n} Dateien übernommen.` : 'Keine passenden Dateien gefunden.');
}

function groesse() {
  const b = $('buehne').getBoundingClientRect(), f = Math.min(b.width / 4, b.height / 3);
  const w = Math.max(160, Math.floor(f * 4)), h = Math.max(120, Math.floor(f * 3)), c = $('canvas');
  c.style.setProperty('width', w + 'px', 'important'); c.style.setProperty('height', h + 'px', 'important');
}

const gewaehlt = () => ABENTEUER[$('abenteuer').selectedIndex];
function abenteuerZeigen() { const a = gewaehlt(); $('hinweis').hidden = !a?.eigen; $('introzeile').hidden = !!a?.eigen; }

// Skripte und Dateien des Abenteuers in den Speicher legen, nicht zu den Spieldateien
async function abenteuerLaden(a) {
  const ziel = '/abenteuer/' + a.ordner;
  if (a.ergaenzt) { const b = ABENTEUER.find(x => x.ordner === a.ergaenzt); if (!b) throw new Error(`Abenteuer ${a.ergaenzt} fehlt`); await abenteuerLaden(b); }
  M.FS.mkdirTree(ziel);
  await Promise.all(a.dateien.map(async n => {
    const r = await fetch(`abenteuer/${a.ordner}/${n}`);
    if (!r.ok) throw new Error(`${n} fehlt auf dem Server (${r.status})`);
    if (n.includes('/')) M.FS.mkdirTree(`${ziel}/${n.slice(0, n.lastIndexOf('/'))}`);   // Bildersatz einer Stadt
    M.FS.writeFile(`${ziel}/${n}`, new Uint8Array(await r.arrayBuffer()));
  }));
  return ['--abenteuer', ziel];
}

async function starten() {
  if (laeuft) return;
  laeuft = true;
  const a = gewaehlt(); let wahl = [];
  try { if (a) { melde('Lade Abenteuer …'); wahl = await abenteuerLaden(a); melde(''); } } catch (e) { laeuft = false; melde('Fehler: ' + e.message); return; }
  $('start').hidden = true; $('spiel').hidden = false;
  groesse(); addEventListener('resize', groesse);
  $('canvas').focus();
  // Spielstaende regelmaessig in den Browserspeicher schreiben
  let schreibt = false;
  const sichern = async () => { if (!schreibt) { schreibt = true; try { await syncen(false); } finally { schreibt = false; } } };
  M.sichern = sichern;
  setInterval(sichern, 5000);
  document.addEventListener('visibilitychange', sichern);
  try { M.callMain(['--gamedir', ORDNER, ...wahl, '--music=cd', $('intro').checked && !a?.eigen ? '--intro' : '--kein-intro']); groesse(); }
  catch (e) { if (e?.name !== 'ExitStatus') throw e; }
}

(async () => {
  try {
    const FEHLER = [];
    M = await Schick({ canvas: $('canvas'), preRun: [m => { m.ENV.DSA_FENSTER = '3'; }], print: t => console.log(t), printErr: t => { FEHLER.push(t); console.warn(t); },
      onExit: async c => { await syncen(false); $('spiel').hidden = true; $('start').hidden = false; $('los').disabled = true; melde(`Das Spiel wurde beendet (${c}).\n${FEHLER.slice(-3).join('\n')}\nZum Neustart die Seite neu laden.`); },
      onAbort: g => { $('spiel').hidden = true; $('start').hidden = false; melde('Das Spiel ist abgestürzt: ' + g); } });
    window.M = M;
    M.FS.mkdir(ORDNER); M.FS.mount(M.IDBFS, {}, ORDNER);
    await syncen(true);
    ABENTEUER = await (await fetch('abenteuer/liste.json')).json();
    $('abenteuer').replaceChildren(...ABENTEUER.map(a => new Option(a.titel)));
    abenteuerZeigen(); zeigeListe(); melde('');
  } catch (e) { melde('Fehler: ' + e); }
})();

for (const id of ['ordner', 'dateien']) $(id).addEventListener('change', e => einlesen(e.target.files).catch(f => melde('Fehler: ' + f)));
$('los').addEventListener('click', starten);
$('abenteuer').addEventListener('change', abenteuerZeigen);
$('weg').addEventListener('click', async () => {
  if (!confirm('Alle Spieldateien und Spielstände in diesem Browser löschen?')) return;
  const leeren = p => { for (const n of M.FS.readdir(p)) { if (n === '.' || n === '..') continue; const q = p + '/' + n; if (M.FS.isDir(M.FS.stat(q).mode)) { leeren(q); M.FS.rmdir(q); } else M.FS.unlink(q); } };
  leeren(ORDNER); await syncen(false); zeigeListe(); melde('Gelöscht.');
});
$('canvas').addEventListener('contextmenu', e => e.preventDefault());
$('leiste').addEventListener('pointerdown', e => {
  const b = e.target.closest('button'); if (!b) return;
  e.preventDefault();
  if ('rechts' in b.dataset) M._dsa_web_rechtsklick(); else M._dsa_web_taste(Number(b.dataset.taste));
  $('canvas').focus();
});
