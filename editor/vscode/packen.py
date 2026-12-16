"""Packt die Erweiterung zu einer .vsix-Datei und installiert sie, ohne npm und vsce.

    python editor/vscode/packen.py              schreibt editor/vscode/build/dsa-script-<version>.vsix
    python editor/vscode/packen.py --einbauen   dazu: code --install-extension, danach VS Code neu laden

Im Paket steht dieses Repo als Vorgabe für die Einstellung dsaScript.repo, so finden Prüfung und Spiel es auch bei Abenteuern
außerhalb des Repos. befehle.json kommt aus Nativ/tools/skript_tabellen.py und wird vorher neu erzeugt.
Die Icons (Logo „Das Schwarze Auge“ und „Die Schicksalsklinge“) schneidet icon.py aus den Spieldaten im Ordner DSA_GAME_DIR,
sonst im Ordner von GOG. Sie stehen nur in der .vsix, nie im Repo. Ohne Spieldaten gibt es kein Icon."""
import json, os, shutil, subprocess, sys, zipfile
from pathlib import Path
from xml.sax.saxutils import escape

HIER = Path(__file__).resolve().parent; REPO = HIER.parents[1]
DATEIEN = ['package.json', 'extension.js', 'kern.js', 'befehle.json', 'language-configuration.json', 'README.md', 'syntaxes/dsa-script.tmLanguage.json', 'snippets/dsa-script.json']

def main():
    subprocess.run([sys.executable, str(REPO / 'Nativ/tools/skript_tabellen.py')], check=True, stdout=subprocess.DEVNULL)
    p = json.loads((HIER / 'package.json').read_text(encoding='utf-8'))
    p['contributes']['configuration']['properties']['dsaScript.repo']['default'] = REPO.as_posix()
    bilder = HIER / 'build' / 'bilder'; spiel = Path(os.environ.get('DSA_GAME_DIR') or 'C:/Program Files/GOG Galaxy/Games/Realms of Arkania')
    icons = (spiel / 'DSAGEN.DAT').exists() and subprocess.run([sys.executable, str(HIER / 'icon.py'), str(spiel), str(bilder)], stdout=subprocess.DEVNULL).returncode == 0
    if icons:
        p['icon'] = 'icon.png'
        for s in p['contributes']['languages']: s['icon'] = {'light': './datei.png', 'dark': './datei.png'}
    else: print(f'Ohne Icon: keine Spieldaten in {spiel} (DSA_GAME_DIR setzen)')
    v, name, wer = p['version'], p['name'], p['publisher']
    manifest = f'''<?xml version="1.0" encoding="utf-8"?>
<PackageManifest Version="2.0.0" xmlns="http://schemas.microsoft.com/developer/vsx-schema/2011" xmlns:d="http://schemas.microsoft.com/developer/vsx-schema-design/2011">
  <Metadata>
    <Identity Language="en-US" Id="{name}" Version="{v}" Publisher="{wer}" />
    <DisplayName>{escape(p['displayName'])}</DisplayName>
    <Description xml:space="preserve">{escape(p['description'])}</Description>
    <Categories>{','.join(p['categories'])}</Categories>
    <GalleryFlags>Public</GalleryFlags>{'<Icon>extension/icon.png</Icon>' if icons else ''}
    <Properties>
      <Property Id="Microsoft.VisualStudio.Code.Engine" Value="{p['engines']['vscode']}" />
      <Property Id="Microsoft.VisualStudio.Code.ExtensionKind" Value="workspace" />
    </Properties>
  </Metadata>
  <Installation><InstallationTarget Id="Microsoft.VisualStudio.Code" /></Installation>
  <Dependencies />
  <Assets>
    <Asset Type="Microsoft.VisualStudio.Code.Manifest" Path="extension/package.json" Addressable="true" />
    <Asset Type="Microsoft.VisualStudio.Services.Content.Details" Path="extension/README.md" Addressable="true" />{'<Asset Type="Microsoft.VisualStudio.Services.Icons.Default" Path="extension/icon.png" Addressable="true" />' if icons else ''}
  </Assets>
</PackageManifest>
'''
    typen = '''<?xml version="1.0" encoding="utf-8"?>
<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">
  <Default Extension=".json" ContentType="application/json" /><Default Extension=".js" ContentType="application/javascript" />
  <Default Extension=".md" ContentType="text/markdown" /><Default Extension=".vsixmanifest" ContentType="text/xml" /><Default Extension=".png" ContentType="image/png" />
</Types>
'''
    ziel = HIER / 'build' / f'{name}-{v}.vsix'; ziel.parent.mkdir(exist_ok=True)
    with zipfile.ZipFile(ziel, 'w', zipfile.ZIP_DEFLATED) as z:
        z.writestr('[Content_Types].xml', typen); z.writestr('extension.vsixmanifest', manifest)
        for d in DATEIEN:
            if d == 'package.json': z.writestr('extension/package.json', json.dumps(p, ensure_ascii=False, indent=1))
            else: z.write(HIER / d, 'extension/' + d)
        if icons:
            for b in ('icon.png', 'datei.png'): z.write(bilder / b, 'extension/' + b)
    print(f'{ziel} ({ziel.stat().st_size // 1024} KB)')
    if '--einbauen' in sys.argv:
        code = shutil.which('code') or shutil.which('code.cmd')
        if not code: raise SystemExit('VS Code (Befehl code) nicht gefunden. In VS Code: Erweiterungen, ..., „Aus VSIX installieren“')
        subprocess.run([code, '--install-extension', str(ziel), '--force'], check=True)
        print('Installiert. In VS Code: „Developer: Reload Window“ oder neu starten.')

if __name__ == '__main__': main()
