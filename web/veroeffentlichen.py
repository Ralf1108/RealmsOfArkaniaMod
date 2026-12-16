#!/usr/bin/env python3
"""Stellt die Browser-Fassung auf GitHub Pages: baut web/pages/ (nur eingecheckte Abenteuer, keine Spieldaten)
und schiebt den Inhalt als einzigen Commit in den Branch gh-pages von origin.

    python web/veroeffentlichen.py [--ohne-bauen]

Adresse danach: https://<nutzer>.github.io/<repo>/ (GitHub Pages, Quelle: Branch gh-pages, Ordner /)."""
import argparse, os, shutil, subprocess, sys, tempfile
from pathlib import Path

WEB = Path(__file__).resolve().parent; ROOT = WEB.parent; PAGES = WEB / 'pages'
A = argparse.ArgumentParser(); A.add_argument('--ohne-bauen', action='store_true'); a = A.parse_args()

def git(*args, cwd=ROOT):
    r = subprocess.run(['git', *args], cwd=cwd, capture_output=True, text=True, encoding='utf-8')
    if r.returncode: sys.exit(f'git {" ".join(args)}: {r.stderr.strip()}')
    return r.stdout.strip()

if not a.ohne_bauen:
    r = subprocess.run([sys.executable, str(WEB / 'bauen_web.py'), '--oeffentlich'], cwd=ROOT)
    if r.returncode: sys.exit('Bauen fehlgeschlagen')
if not (PAGES / 'index.html').exists(): sys.exit('web/pages/ fehlt, erst bauen')
for p in PAGES.rglob('*'):   # Schutz: keine Spieldaten des Originals
    if p.suffix.upper() in ('.DAT', '.EXE', '.ALF', '.NVF', '.LTX', '.DTX', '.TAB') : sys.exit(f'Nicht veröffentlichen, Datei des Originals? {p}')

url = git('remote', 'get-url', 'origin'); stand = git('rev-parse', '--short', 'HEAD')
with tempfile.TemporaryDirectory() as t:
    shutil.copytree(PAGES, t, dirs_exist_ok=True)
    (Path(t) / '.nojekyll').write_text('')   # Monaco hat Ordner mit _ am Anfang
    git('init', '-q', '-b', 'gh-pages', cwd=t)
    git('add', '-A', cwd=t)
    git('-c', 'core.autocrlf=false', 'commit', '-q', '-m', f'Browser-Fassung, gebaut aus {stand}', cwd=t)
    r = subprocess.run(['git', 'push', '--force', url, 'gh-pages:gh-pages'], cwd=t)
    if r.returncode: sys.exit('Push fehlgeschlagen')
print('Veröffentlicht im Branch gh-pages.')
