#!/usr/bin/env python3
"""The packages of a release: Universal, Manual and Update, out of payload/ and the launcher. python3 paquetes/oficiales.py out-folder
Stops if any part is missing or of another version, and opens each zip again to check it."""
import sys, zipfile, hashlib, pathlib, json, re
R = pathlib.Path(__file__).resolve().parent.parent; P = R/'payload'; G = P/'plugins'; sale = pathlib.Path(sys.argv[1]); sale.mkdir(parents=True, exist_ok=True)
h = (R/'launcher/version.h').read_text(); base = re.search(r'VER_BASE "([^"]+)"', h)[1]; rev = int(re.search(r'VER_REV (\d+)', h)[1]); V = f'{base}-r{rev}'; VP = '2.12.1-r38'; N = f'Rogue-Overhaul-R{rev}'; sha = lambda b: hashlib.sha256(b).hexdigest()
exe = (R/'RogueOverhaul-Setup.exe').read_bytes(); assert f'{base} Revision {rev}'.encode() in exe, 'the launcher is of another version'
QUE = {'dinput8.dll': ('Ultimate ASI Loader, by ThirteenAG', '10.1.4'), 'AC-Rogue-Compatibility.asi': ('Protection of the start', '2.11.8-r35'), 'AC-Rogue-Cheats.asi': ('Debug menu', VP), 'AC-Rogue-Menu-Background.asi': ('Map, HUD and menus', VP),
 'AC-Rogue-Controller.asi': ('Controllers: DualSense and DualShock 4 read directly, and reconnecting', '2.12.1'), 'AC.Rogue.PatchFix.asi': ('Widescreen and frame rate, from PatchFix by PlayDay', '3.5.1'), 'RogueOverhaul-Setup.exe': ('Launcher', V)}
assert not any('Sharp' in p.name or 'Menu-Pointer' in p.name for p in P.rglob('*')), 'withdrawn, under review' # nitidez.c and puntero.c stay, their plugins do not travel
asi = sorted(f.name for f in G.glob('*.asi')); assert set(asi) == {q for q in QUE if q.endswith('.asi')}, asi
for f in asi:
    d = (G/f).read_bytes(); assert d in exe, 'the launcher carries another ' + f
    if QUE[f][1] == VP: assert VP.encode() in d, f + ' is of another version'
assert (P/'dinput8.dll').read_bytes() in exe
partes = {'dinput8.dll': (P/'dinput8.dll').read_bytes(), 'plugins/RogueOverhaul-LICENSES.txt': (P/'LICENSES.txt').read_bytes(), **{'plugins/' + f: (G/f).read_bytes() for f in asi}}
manual = {**partes, **{'plugins/' + f.name: f.read_bytes() for f in G.glob('*') if f.suffix in ('.ini', '.jpg')}, 'plugins/AC-Rogue-Menu-Background.jpg': (P/'fondo-16x9.jpg').read_bytes(),
 **{'plugins/Backgrounds/' + f.name: f.read_bytes() for f in (G/'Backgrounds').glob('*.jpg')}, 'plugins/Backgrounds/Custom/LEEME - README.txt': (G/'Backgrounds/Custom-README.txt').read_bytes()}
manual['plugins/AC-Rogue-Cheats.ini'] = re.sub(rb'(?m)^Edition *=.*?(\r?)$', rb'Edition=2\1', manual['plugins/AC-Rogue-Cheats.ini']); assert b'Edition=2' in manual['plugins/AC-Rogue-Cheats.ini']
txt = lambda en, es: ('\ufeff' + f'ROGUE OVERHAUL {base} R{rev}\nHaDezOG\nhttps://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul\n\nENGLISH\n{en}\n\nESPAÑOL\n{es}\n').replace('\n', '\r\n').encode('utf-8')
L = 'README - LEEME.txt'
manual[L] = txt('Close the game. Copy dinput8.dll and the whole plugins folder next to ACC.exe. Play: F1, or Back + Start, opens the debug menu.\nComing from R30 to R36? Use the Update package: this one brings the settings back to how they come.\nIf you had an older version, delete from plugins AC-Rogue-Menu-Pointer.asi, AC-Rogue-Sharp-Textures.asi and their .ini: they are withdrawn while they are reviewed.\nTo take it off, delete dinput8.dll and the files of plugins that start with AC-Rogue or AC.Rogue.\nThe game stays at 60 FPS. For more, in plugins\\AC.Rogue.PatchFix.ini: FPSUnlock=true and Target=120, 144... or 0 for no limit.',
 'Cierra el juego. Copia dinput8.dll y la carpeta plugins entera junto a ACC.exe. Juega: F1, o Back + Start, abre el menú debug.\n¿Vienes de la R30 a la R36? Usa el paquete Update: este devuelve los ajustes a como vienen.\nSi tenías una versión anterior, borra de plugins AC-Rogue-Menu-Pointer.asi, AC-Rogue-Sharp-Textures.asi y sus .ini: están retirados mientras los revisan.\nPara quitarlo, borra dinput8.dll y los archivos de plugins que empiezan por AC-Rogue o AC.Rogue.\nEl juego queda a 60 FPS. Para subirlos, en plugins\\AC.Rogue.PatchFix.ini: FPSUnlock=true y Target=120, 144... o 0 sin límite.')
update = {**partes, L: txt('For R30 to R36 installed by hand. Close the game and copy dinput8.dll and plugins next to ACC.exe, replacing. There are no settings files here, so yours stay.\nThen delete these from plugins, if they are there: AC-Rogue-Menu-Pointer.asi and .ini, and AC-Rogue-Sharp-Textures.asi and .ini. Both parts are withdrawn while they are reviewed. The menus use the cursor of the game.\nWith an older version, or a new install, use the Manual package or the launcher.',
 'Para la R30 a la R36 puesta a mano. Cierra el juego y copia dinput8.dll y plugins junto a ACC.exe, reemplazando. Aquí no hay ajustes, así que los tuyos se quedan.\nDespués borra de plugins, si están: AC-Rogue-Menu-Pointer.asi y .ini, y AC-Rogue-Sharp-Textures.asi y .ini. Las dos partes están retiradas mientras las revisan. Los menús usan el cursor del juego.\nCon una versión anterior, o para instalar de cero, usa el paquete Manual o el launcher.')}
guias = ('README.md', 'README_ES.md', 'INSTALLATION.md', 'CONTROLS.md', 'COMPATIBILITY.md', 'TROUBLESHOOTING.md', 'CHANGELOG.md', 'CREDITS.md', 'THIRD_PARTY_NOTICES.md', 'ANTIVIRUS.md', 'LICENSES.txt', 'LICENSE')
universal = {'RogueOverhaul-Setup.exe': exe, **{'Manual-Installation/' + k: b for k, b in manual.items()}, **{'Documentation/' + g: (R/g).read_bytes() for g in guias},
 L: txt('Easiest: open RogueOverhaul-Setup.exe. It installs, updates, repairs, copies your saves and starts the game.\nBy hand: what is in Manual-Installation goes next to ACC.exe.', 'Lo más fácil: abre RogueOverhaul-Setup.exe. Instala, actualiza, repara, copia tus partidas y abre el juego.\nA mano: lo que hay en Manual-Installation va junto a ACC.exe.')}
def cierra(n, x):
    assert all(x.values()) and not any(k.endswith(('.log', '.zip', '.dmp')) for k in x)
    comp = [dict(file=k, size=len(x[k]), sha256=sha(x[k]), **(dict(name=QUE[f][0], version=QUE[f][1]) if (f := k.split('/')[-1]) in QUE else {})) for k in sorted(x)]
    x = {**x, 'MANIFEST.json': json.dumps(dict(product='Rogue Overhaul', version=base, revision=rev, package=n, files=comp), indent=1).encode()}; z = sale/f'{n}.zip'
    with zipfile.ZipFile(z, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as q:
        for k in sorted(x): i = zipfile.ZipInfo(k, (2027, 1, 1, 12, 0, 0)); i.compress_type = zipfile.ZIP_DEFLATED; q.writestr(i, x[k], compresslevel=9)
    with zipfile.ZipFile(z) as q: assert q.testzip() is None and {k: q.read(k) for k in q.namelist()} == x
    print(f'{z.stat().st_size:>9} {len(x):>3}  {z.name}')
cierra(N + '-Universal', universal); cierra(N + '-Manual', manual); cierra(N + '-Update', update); (sale/'RogueOverhaul-Setup.exe').write_bytes(exe)
todo = sorted(p for p in sale.iterdir() if p.name.startswith(N) or p.name == 'RogueOverhaul-Setup.exe')
(sale/'MANIFEST.json').write_text(json.dumps(dict(product='Rogue Overhaul', version=base, revision=rev, files=[dict(file=p.name, size=p.stat().st_size, sha256=sha(p.read_bytes())) for p in todo], components=[dict(file=k, size=len(partes[k]), sha256=sha(partes[k]), name=QUE[k.split('/')[-1]][0], version=QUE[k.split('/')[-1]][1]) for k in sorted(partes) if k.split('/')[-1] in QUE]), indent=1))
(sale/'SHA256SUMS.txt').write_text(''.join(f'{sha(p.read_bytes())}  {p.name}\n' for p in todo + [sale/'MANIFEST.json']))
