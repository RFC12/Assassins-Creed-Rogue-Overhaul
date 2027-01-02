#!/usr/bin/env python3
"""Every other package, out of the same files as Light, Standard and Experimental. Run arma.py first.
python3 paquetes/completo.py folder-with-AC-Rogue-Templar-Outfit folder-of-arma.py out-folder
Stops if the launcher or any part is missing, and opens each zip again to check it."""
import sys, zipfile, hashlib, pathlib, json, re, subprocess, io
R = pathlib.Path(__file__).resolve().parent.parent; P = R/'payload'; traje, armados, sale = map(pathlib.Path, sys.argv[1:4]); sale.mkdir(parents=True, exist_ok=True)
v = (R/'launcher/version.h').read_text(); base = re.search(r'VER_BASE "([^"]+)"', v)[1]; rev = int(re.search(r'VER_REV (\d+)', v)[1]); V = f'{base}-r{rev}'; VP = '2.12.1-r38'; sha = lambda b: hashlib.sha256(b).hexdigest()
setup = R/'RogueOverhaul-Setup.exe'
if not setup.is_file() or setup.stat().st_size < 5_000_000: sys.exit('RogueOverhaul-Setup.exe is missing: sh launcher/compila.sh')
Exe = setup.read_bytes(); assert f'{base} Revision {rev}'.encode() in Exe, 'the launcher is of another version'
Pl = lambda f: (P/'plugins'/f).read_bytes()
for f in ('AC-Rogue-Cheats.asi', 'AC-Rogue-Menu-Background.asi'): assert VP.encode() in Pl(f), f + ' is of another version'; assert Pl(f) in Exe, 'the launcher carries another ' + f
QUE = { # what each file is; the version is the one it was last changed in
 'dinput8.dll': ('Ultimate ASI Loader', 'ThirteenAG', '10.1.4', []), 'AC-Rogue-Cheats.asi': ('Debug menu', 'plugins/gen', VP, ['dinput8.dll']), 'AC-Rogue-Menu-Background.asi': ('Map, HUD and menus', 'plugins/fondo', VP, ['dinput8.dll']),
 'AC-Rogue-Controller.asi': ('Controllers', 'mando.cpp', '2.12.1-r38', ['dinput8.dll']),
 'AC.Rogue.PatchFix.asi': ('Frame rate and widescreen', 'menus-panoramicos.patch', '3.5.1-dev', ['dinput8.dll']), 'AC-Rogue-Templar-Outfit.asi': ('Templar outfit (experimental)', 'traje', '2.11.0', ['dinput8.dll']), 'RogueOverhaul-Setup.exe': ('Launcher', 'launcher', V, [])}
def x64(b): o = int.from_bytes(b[0x3c:0x40], 'little'); return b[:2] == b'MZ' and b[o:o+4] == b'PE\0\0' and b[o+4:o+6] == b'\x64\x86'
def manifiesto(x, perfil):
    c = []
    for k in sorted(x):
        n = k.split('/')[-1]
        if n.endswith(('.asi', '.dll', '.exe')): q = QUE[n]; assert x64(x[k]), k + ' is not x64'; c.append(dict(file=k, name=q[0], source=q[1], version=q[2], needs=q[3], architecture='x64', sha256=sha(x[k])))
    return json.dumps(dict(product='Rogue Overhaul', version=base, revision=rev, channel='pre-release', profile=perfil, components=c), indent=1).encode()
def cierra(nombre, x, perfil, suma=True):
    if suma: x = dict(x); x['MANIFEST.json'] = manifiesto(x, perfil); x['SHA256SUMS.txt'] = ''.join(f'{sha(x[k])}  {k}\n' for k in sorted(x)).encode()
    assert all(x.values()), 'empty file'; assert not any('hdr' in k.lower() for k in x); z = sale/f'{nombre}_{V}.zip'
    with zipfile.ZipFile(z, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as q:
        for k in sorted(x): i = zipfile.ZipInfo(k, (2026, 12, 30, 12, 0, 0)); i.compress_type = zipfile.ZIP_DEFLATED; q.writestr(i, x[k], compresslevel=9)
    with zipfile.ZipFile(z) as q: assert q.testzip() is None and {k: q.read(k) for k in q.namelist()} == x
    print(f'{z.stat().st_size:>9} {len(x):>3}  {z.name}'); return z
def leido(n): z = next(armados.glob(f'Rogue-Overhaul-{n}_*_{V}.zip')); q = zipfile.ZipFile(z); return {k: q.read(k) for k in q.namelist()}
std = leido('Standard'); leido('Light'); leido('Experimental'); lic = {'plugins/RogueOverhaul-LICENSES.txt': (P/'LICENSES.txt').read_bytes(), 'dinput8.dll': (P/'dinput8.dll').read_bytes()}
nota = lambda en, es: ('\ufeff' + f'ROGUE OVERHAUL {base}, Revision {rev}\nHaDezOG\nhttps://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul\n\nENGLISH\n{en}\n\nESPAÑOL\n{es}\n').replace('\n', '\r\n').encode('utf-8')
copia = ('Close the game, copy dinput8.dll and the whole plugins folder next to ACC.exe, and play.', 'Cierra el juego, copia dinput8.dll y la carpeta plugins entera junto a ACC.exe, y juega.')
tr = {**lic, **{'plugins/' + f: (traje/f).read_bytes() for f in ('AC-Rogue-Templar-Outfit.asi', 'AC-Rogue-Templar-Outfit.ini')}}
menu = {**lic, 'plugins/AC-Rogue-Cheats.asi': Pl('AC-Rogue-Cheats.asi'), 'plugins/AC-Rogue-Cheats.ini': std['plugins/AC-Rogue-Cheats.ini']}
ver = {k: b for k, b in std.items() if k == 'dinput8.dll' or any(s in k for s in ('Menu-Background', 'PatchFix', 'LICENSES', 'Backgrounds/'))}
R1 = 'LEEME - README.txt'
menu[R1] = nota('Only the debug menu, with crouching and the whistle. ' + copia[0] + ' F1, or Back + Start, opens it.', 'Solo el menú debug, con agacharse y silbar. ' + copia[1] + ' F1, o Back + Start, lo abre.')
ver[R1] = nota('Only what you see: map, HUD, menus, frame rate and widescreen. No debug menu. ' + copia[0], 'Solo lo visual: mapa, HUD, menús, FPS y pantalla ancha. Sin menú debug. ' + copia[1])
tr[R1] = nota('Templar outfit, experimental and off until Enabled = 1 in its .ini. It is not a new entry in Equipment: it takes the place of the Assassin outfit of Shay, the one he starts the game with, so wear that one. To remove it, set Enabled = 0 and start the game once before deleting the files. ' + copia[0], 'Traje templario, experimental y apagado hasta que pongas Enabled = 1 en su .ini. No es una entrada nueva en Equipamiento: ocupa el lugar del traje de Asesino de Shay, el que lleva al empezar, así que ponte ese. Para quitarlo, pon Enabled = 0 y abre el juego una vez antes de borrar los archivos. ' + copia[1])
fon = {k: b for k, b in std.items() if 'Backgrounds/' in k}
fon[R1] = nota('Three menu backgrounds, made for this mod, and the folder for your own picture (Custom, with its guide). Standard, Light and Visual Only already have them: this is for an older copy of the mod. It needs AC-Rogue-Menu-Background.asi. Copy the plugins folder next to ACC.exe. To choose one, write it in plugins/AC-Rogue-Menu-Background.ini, as in Picture = Backgrounds\\Templar-Crimson.jpg, or use the launcher.', 'Tres fondos para el menú, hechos para este mod, y la carpeta para tu propia imagen (Custom, con su guía). Standard, Light y Visual Only ya los traen: esto es para una copia anterior del mod. Necesita AC-Rogue-Menu-Background.asi. Copia la carpeta plugins junto a ACC.exe. Para elegir uno, escríbelo en plugins/AC-Rogue-Menu-Background.ini, por ejemplo Picture = Backgrounds\\Templar-Crimson.jpg, o usa el launcher.')
docs = {f: (R/f).read_bytes() for f in ('docs/install.md', 'docs/crouching.md', 'docs/agacharse.md', 'docs/settings.md', 'docs/ajustes.md', 'docs/linux.md', 'docs/problems.md', 'docs/crash-reshade-ubisoft.md', 'ANTIVIRUS.md')}
rel = (R/f'docs/releases/{V}.md').read_text(encoding='utf-8')
u = {'RogueOverhaul-Setup.exe': Exe, 'READ-ME-FIRST.txt': nota('Easiest: open RogueOverhaul-Setup.exe. It installs, repairs, copies your saves and starts the game.\nBy hand: what is in Manual-Installation goes next to ACC.exe.\nOptional-Components has the Templar outfit, which is experimental. Close the game before changing anything.', 'Mira LEEME-PRIMERO.txt.'), 'LEEME-PRIMERO.txt': nota('See READ-ME-FIRST.txt.', 'Lo más fácil: abre RogueOverhaul-Setup.exe. Instala, repara, copia tus partidas e inicia el juego.\nA mano: lo que hay en Manual-Installation va junto a ACC.exe.\nEn Optional-Components está el traje templario, que es experimental. Cierra el juego antes de cambiar nada.'), 'CHANGELOG.txt': re.sub(r'<[^>]+>', '', rel).strip().encode('utf-8'), 'Licenses/LICENSE.txt': (R/'LICENSE').read_bytes(), 'Licenses/THIRD-PARTY.txt': (P/'LICENSES.txt').read_bytes()}
u.update({'Manual-Installation/' + k: b for k, b in std.items() if k != R1}); u.update({'Optional-Components/Templar-Outfit/' + k: b for k, b in tr.items() if 'Templar' in k or k == R1}); u.update({'Documentation/' + k.split('/')[-1]: b for k, b in docs.items()})
hechos = [cierra(n, x, p) for n, x, p in (('Rogue-Overhaul-Universal', u, 'complete'), ('Rogue-Overhaul-Debug-Menu-Standalone', menu, 'debug-menu'), ('Rogue-Overhaul-Visual-Only', ver, 'visual'), ('Rogue-Overhaul-Templar-Outfit', tr, 'experimental'), ('Rogue-Overhaul-Custom-Backgrounds', fon, 'optional'))]
fu = {l: (R/l).read_bytes() for l in subprocess.run(['git', '-C', str(R), 'ls-files'], capture_output=True, text=True).stdout.split('\n') if l and not l.startswith('docs/') and (R/l).is_file()}; fu.update({l: b for l, b in docs.items()}); hechos.append(cierra('Rogue-Overhaul-Source', {k: b for k, b in fu.items() if b}, 'source', False))
(sale/'SHA256.txt').write_text(''.join(f'{sha(z.read_bytes())}  {z.name}\n' for z in hechos) + f'{sha(Exe)}  RogueOverhaul-Setup.exe\n')
