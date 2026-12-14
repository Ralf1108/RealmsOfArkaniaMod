// Rauchtest der Browser-Fassung: liest die Originaldateien ein, startet das Spiel, laedt START und macht Bilder.
//   npm install --prefix web/test playwright-core      (einmalig, Chromium aus ms-playwright oder CHROME=<Pfad>)
//   node web/test/rauchtest.js [handy]                  Bilder: web/test/bilder/
'use strict';
const fs = require('fs'), path = require('path');
const { chromium } = require('playwright-core');
const SPIEL = process.env.DSA_SPIEL || 'C:/Program Files/GOG Galaxy/Games/Realms of Arkania';
const SEITE = process.env.SEITE || 'http://127.0.0.1:8085/';
const HANDY = process.argv[2] === 'handy', BILDER = path.join(__dirname, 'bilder');
const DATEIEN = /^(SCHICK\.DAT|SCHICKM\.EXE|DSAGEN\.DAT|GEN\.EXE|INTRO_E\.OVL|INTRODAT\..*|.*\.(NVF|CHR|GAM|NAM|CFG))$/i;
const ENTER = 0x1C0D;

(async () => {
  fs.mkdirSync(BILDER, { recursive: true });
  const b = await chromium.launch({ headless: true, executablePath: process.env.CHROME });
  const p = await (await b.newContext(HANDY ? { viewport: { width: 390, height: 844 }, hasTouch: true, isMobile: true, deviceScaleFactor: 2 } : { viewport: { width: 1100, height: 850 } })).newPage();
  const fehler = [];
  p.on('pageerror', e => fehler.push(e.stack || e.message));
  await p.goto(SEITE);
  await p.waitForFunction(() => window.M);
  await p.setInputFiles('#dateien', fs.readdirSync(SPIEL).filter(f => DATEIEN.test(f)).map(f => path.join(SPIEL, f)));
  await p.waitForFunction(() => /übernommen/.test(document.getElementById('meldung').textContent), null, { timeout: 60000 });
  let nr = 0;
  const bild = name => p.screenshot({ path: path.join(BILDER, `${HANDY ? 'handy' : 'pc'}_${nr++}_${name}.png`) });
  await bild('startseite');
  await p.click('#los'); await p.waitForTimeout(6000); await bild('schwierigkeit');
  for (const name of ['programm', 'laden', 'spielstand', 'tempel']) {
    await p.evaluate(t => M._dsa_web_taste(t), ENTER);
    await p.waitForTimeout(2000); await bild(name);
  }
  const laeuft = await p.evaluate(() => !document.getElementById('spiel').hidden);
  await b.close();
  if (fehler.length || !laeuft) { console.error('FEHLER\n' + fehler.join('\n')); process.exit(1); }
  console.log('in Ordnung, Bilder in ' + BILDER);
})().catch(e => { console.error(e); process.exit(1); });
