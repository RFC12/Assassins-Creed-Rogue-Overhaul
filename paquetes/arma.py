#!/usr/bin/env python3
"""The three packages to copy and replace: Light, Standard and Experimental.
python3 paquetes/arma.py folder-with-AC-Rogue-Templar-Outfit out-folder"""
import sys, zipfile, hashlib, pathlib
R = pathlib.Path(__file__).resolve().parent.parent; P = R/'payload'; leeme = R/'paquetes/LEEME.txt'; traje, sale = map(pathlib.Path, sys.argv[1:3]); V = '2.12.1-r38'
BASE = ['AC-Rogue-Compatibility.asi', 'AC-Rogue-Cheats.asi', 'AC-Rogue-Menu-Background.asi', 'AC-Rogue-Menu-Background.ini', 'AC-Rogue-Menu-Background-Story.jpg', 'AC.Rogue.PatchFix.asi', 'AC.Rogue.PatchFix.ini']
MAS = ['AC-Rogue-Controller.asi', 'AC-Rogue-Controller.ini']
LLEVA = {1: 'FPS-Ultrawide-HUD-Maps-DebugMenu', 2: 'Light-Controller-RedBlades-Characters-Crouch-Whistle', 3: 'Standard-ClimbAnything-TemplarOutfit'}
ED = {
 1: ('Light', BASE, dict(Enabled=0, Whistle=0, Label=0, RedBlades=0, HoodCrouch=0), 0, 'LIGHT: frame rate, widescreen and ultrawide, map, HUD, menus and the debug menu. No crouching, no whistle, no characters.', 'LIGHT: FPS, pantalla ancha y ultrawide, mapa, HUD, menús y el menú debug. Sin agacharse, sin silbido y sin personajes.'),
 2: ('Standard', BASE + MAS, {}, 0, 'STANDARD: everything in Light, plus controller buttons, red blades, characters, crouching and the whistle.', 'STANDARD: todo lo de Light, más botones del mando, espadas rojas, personajes, agacharse y silbar.'),
 3: ('Experimental', BASE + MAS, {}, 1, 'EXPERIMENTAL: everything in Standard, plus climbing anything and the Templar outfit (off until you turn it on). It is still being tested: use it if you want the newest things and can put up with a fault.', 'EXPERIMENTAL: todo lo de Standard, más escalar cualquier cosa y el traje templario (apagado hasta que lo enciendas). Sigue en pruebas: úsala si quieres lo más nuevo y no te importa encontrar algún fallo.')}
def ini(n, cambia, trepa):
    out = []
    for l in (P/'plugins/AC-Rogue-Cheats.ini').read_text().split('\n'):
        k = l.split('=')[0].strip(); out.append(f'{k}={cambia[k]}' if '=' in l and k in cambia else l)
        if k == 'Edition': out[-1] = f'Edition={n}'; out += ['ClimbAnything=1'] if trepa else []
    assert f'Edition={n}' in out; return '\r\n'.join(x.rstrip('\r') for x in out).encode()
t = leeme.read_text(encoding='utf-8-sig').replace('\r\n', '\n'); sale.mkdir(parents=True, exist_ok=True); sumas = []
for n, (nom, fs, cambia, trepa, en, es) in ED.items():
    x = {'dinput8.dll': (P/'dinput8.dll').read_bytes(), 'plugins/RogueOverhaul-LICENSES.txt': (P/'LICENSES.txt').read_bytes(), 'plugins/AC-Rogue-Menu-Background.jpg': (P/'fondo-16x9.jpg').read_bytes()}
    for f in fs: x['plugins/' + f] = (P/'plugins'/f).read_bytes()
    x['plugins/AC-Rogue-Cheats.ini'] = ini(n, cambia, trepa)
    for f in sorted((P/'plugins/Backgrounds').glob('*.jpg')): x['plugins/Backgrounds/' + f.name] = f.read_bytes()
    x['plugins/Backgrounds/Custom/LEEME - README.txt'] = (P/'plugins/Backgrounds/Custom-README.txt').read_bytes()
    if n == 3:
        for f in ('AC-Rogue-Templar-Outfit.asi', 'AC-Rogue-Templar-Outfit.ini'): x['plugins/' + f] = (traje/f).read_bytes()
    ben = '' if n == 1 else '\nCircle (B on Xbox): a tap crouches. With a weapon in your hand, hold it to put the weapon away; then hold it again to open chests, search bodies, use doors, the helm or start missions. The screen reminds you.\n'
    bes = '' if n == 1 else '\nCírculo (B en Xbox): un toque te agacha. Con un arma en la mano, mantenlo para enfundar; después mantenlo otra vez para abrir cofres, registrar cuerpos, usar puertas, tomar el timón o empezar misiones. La pantalla te lo recuerda.\n'
    c = f'''{en}
{ben}
Changing from another edition or an older version? Delete first the files in plugins that start with AC-Rogue or AC.Rogue. If the Templar outfit was on, first set Enabled = 0 in its .ini and start the game once.
The game stays at 60 FPS. For more, in plugins/AC.Rogue.PatchFix.ini: FPSUnlock=true and Target=120, 144... or 0 for no limit.

{es}
{bes}
¿Vienes de otra edición o de una versión anterior? Borra antes los archivos de plugins que empiezan por AC-Rogue o AC.Rogue. Si tenías encendido el traje templario, pon antes Enabled = 0 en su .ini y abre el juego una vez.
El juego queda a 60 FPS. Para subirlos, en plugins/AC.Rogue.PatchFix.ini: FPSUnlock=true y Target=120, 144... o 0 sin límite.

'''
    t_ = t.replace('ROGUE OVERHAUL 2.11.8, Revision 35', 'ROGUE OVERHAUL ' + nom.upper() + '   2.11.8, Revision 35'); assert t_ != t; i = t_.index('=' * 20); x['LEEME - README.txt'] = ('\ufeff' + (t_[:i] + c + t_[i:])).replace('\n', '\r\n').encode('utf-8')
    assert not any('HDR' in k.upper() for k in x)
    z = sale/f'Rogue-Overhaul-{nom}_{LLEVA[n]}_{V}.zip'
    with zipfile.ZipFile(z, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as q:
        for k in sorted(x): i_ = zipfile.ZipInfo(k, (2026, 12, 30, 12, 0, 0)); i_.compress_type = zipfile.ZIP_DEFLATED; q.writestr(i_, x[k], compresslevel=9)
    sumas.append(f'{hashlib.sha256(z.read_bytes()).hexdigest()}  {z.name}'); print(len(x), z.stat().st_size, z.name)
(sale/'SHA256.txt').write_text('\n'.join(sumas) + '\n')
