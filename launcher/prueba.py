# Pruebas del instalador en Wine con carpetas sinteticas (ACC.exe falso). No usa el juego ni partidas reales.
import glob,subprocess,os,shutil,sys,hashlib,time
here=os.path.dirname(os.path.abspath(__file__)); X=os.path.join(here,'..','RogueOverhaul-Setup.exe'); PAY=os.path.join(here,'..','payload')
R='/tmp/ro test/Assassin\'s Creed Rogue'; OUT='/tmp/ro test/out.txt'; bad=0
env=dict(HOME=os.environ['HOME'],PATH=os.environ['PATH'],DISPLAY=os.environ.get('DISPLAY',':9'),WINEDEBUG='-all',LANG='C.UTF-8')
W=lambda p:'Z:'+p.replace('/','\\')
def run(do,*a):
    if os.path.exists(OUT): os.remove(OUT)
    r=subprocess.run(['wine',X,'/quiet','/do:'+do,'/game:'+W(R),'/out:'+W(OUT),'/lang:en',*a],env=env,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,timeout=120).returncode
    return r,(open(OUT,encoding='utf-8-sig').read() if os.path.exists(OUT) else '')
def new():
    for q in glob.glob('/root/Documents/RogueOverhaul/Settings')+glob.glob('/root/.wine/drive_c/users/*/Documents/RogueOverhaul/Settings'): shutil.rmtree(q,ignore_errors=True)
    for q in glob.glob('/root/Documents/RogueOverhaul/playtime.ini')+glob.glob('/root/.wine/drive_c/users/*/Documents/RogueOverhaul/playtime.ini'): os.remove(q)
    shutil.rmtree('/tmp/ro test',ignore_errors=True); os.makedirs(R); put('ACC.exe',b'MZfake'); put('DataPC_RiverValley.forge',b'x')
def put(p,d): f=R+'/'+p; os.makedirs(os.path.dirname(f),exist_ok=True); open(f,'wb').write(d if isinstance(d,bytes) else d.encode())
def snap(): return {os.path.relpath(os.path.join(d,f),R):open(os.path.join(d,f),'rb').read() for d,_,fs in os.walk(R) for f in fs if '_RogueOverhaul_backup' not in d}
pay=lambda p:open(PAY+'/'+p,'rb').read()
def ck(n,c):
    global bad; print(('ok    ' if c else 'FALLA ')+n); bad+=not c
def states(): return [l.split(' ')[0] for l in run('status')[1].splitlines()[:8]]
ASI=['AC-Rogue-Cheats','AC-Rogue-Menu-Background','AC-Rogue-Controller','AC.Rogue.PatchFix']
DLL='dinput8.dll'; TODO=['0']*3+['2']*2+['0']*3 # la cuarta y la quinta son el puntero y Sharp Textures, retirados: nunca se instalan
new(); a=snap(); ck('vacio: nada instalado',states()==['2']*7+['0'])
r,_=run('install'); b=snap(); ck('instala todo',r==0 and states()==TODO and all(b['plugins/%s.asi'%x]==pay('plugins/%s.asi'%x) for x in ASI) and b[DLL]==pay(DLL))
r,m=run('install'); ck('repetir no cambia nada',r==0 and snap()==b and 'nothing' in m and len(os.listdir(R+'/_RogueOverhaul_backup'))==1)
r,_=run('undo'); ck('deshacer deja el juego como estaba',r==0 and snap()==a)
new(); put('plugins/AC-Rogue-Cheats.asi',b'MZ old Rogue Debug Menu 2.11.3, Windows'); put('plugins/AC-Rogue-Cheats.ini','[Menu]\nKey=113\n'); put('plugins/OptiPatcher.asi','third'); put('scripts/AC-Rogue-Controller.asi','stray'); put('plugins/AC-Rogue-Menu-Background.jpg','mine'); a=snap()
_,s=run('status'); ck('detecta la version anterior, el plugin ajeno y la copia mal puesta','1 2.11.3' in s and 'OptiPatcher.asi' in s and 'scripts\\AC-Rogue-Controller.asi dup' in s)
r,_=run('install'); b=snap(); ck('actualiza y conserva ajustes, imagen propia y plugin ajeno',r==0 and states()==TODO and b['plugins/AC-Rogue-Cheats.ini']==a['plugins/AC-Rogue-Cheats.ini'] and b['plugins/OptiPatcher.asi']==b'third' and b['plugins/AC-Rogue-Menu-Background.jpg']==b'mine' and 'scripts/AC-Rogue-Controller.asi' not in b)
r,_=run('extra','/file:plugins\\OptiPatcher.asi'); ck('desactiva plugin ajeno','plugins/OptiPatcher.asi.ro-off' in snap() and r==0)
r,_=run('extra','/file:plugins\\OptiPatcher.asi.ro-off'); ck('lo vuelve a activar',snap()==b)
[run('undo') for _ in range(3)]; ck('deshacer tres veces vuelve al inicio',snap()==a)
run('install'); put('plugins/AC-Rogue-Controller.asi','roto'); r,_=run('repair'); b=snap(); ck('reparar arregla y conserva ajustes',r==0 and states()==TODO and b['plugins/AC-Rogue-Cheats.ini']==a['plugins/AC-Rogue-Cheats.ini'])
r,_=run('repair','/reset'); ck('reparar no toca la imagen propia',snap()['plugins/AC-Rogue-Menu-Background.jpg']==b'mine'); ck('reparar con ajustes de fabrica',snap()['plugins/AC-Rogue-Cheats.ini']==pay('plugins/AC-Rogue-Cheats.ini'))
r,_=run('uninstall','/parts:32'); s=states(); ck('quita solo una parte',s==['0','0','0','2','2','2','0','0'])
r,_=run('uninstall'); b=snap(); ck('desinstala y deja el cargador para el plugin ajeno',r==0 and DLL in b and not any(k.endswith('.asi') and 'Rogue' in k for k in b) and 'plugins/AC-Rogue-Menu-Background.jpg' in b)
new(); a=snap(); run('install'); r,_=run('uninstall'); ck('desinstalar todo deja el juego original',snap()==a and not os.path.exists(R+'/plugins'))
new(); put(DLL,b'MZ'+b'\0'*58+(64).to_bytes(4,'little')+b'PE\0\0'+(0x8664).to_bytes(2,'little')+b'\0'*600); a=snap(); run('install'); b=snap(); ck('encadena un dinput8 de otro mod',b.get('dinput8Hooked.dll')==a[DLL] and b[DLL]==pay(DLL)); run('uninstall'); ck('y lo devuelve al quitar',snap()==a)
new(); put(DLL,b'MZ'+b'\0'*58+(64).to_bytes(4,'little')+b'PE\0\0'+(0x14c).to_bytes(2,'little')+b'\0'*600); s=states()[0]; run('install'); ck('sustituye un cargador de 32 bits',s=='4' and states()[0]=='0')
new(); put(DLL,b'MZ'+b'\0'*58+(64).to_bytes(4,'little')+b'PE\0\0'+(0x8664).to_bytes(2,'little')+b'\0'*600+'Ultimate ASI Loader'.encode('utf-16le')); a=snap(); s=states()[0]; run('install'); ck('conserva otro cargador compatible',s=='3' and snap()[DLL]==a[DLL])
new(); put('plugins/AC-Rogue-Templar-Outfit.asi','t'); put('plugins/AC-Rogue-Templar-Outfit.ini','[Outfit]\r\nEnabled = 1\r\n'); r,m=run('extra','/file:plugins\\AC-Rogue-Templar-Outfit.asi'); b=snap(); ck('traje: primero lo apaga y conserva el plugin',b'Enabled = 0' in b['plugins/AC-Rogue-Templar-Outfit.ini'] and 'plugins/AC-Rogue-Templar-Outfit.asi' in b and 'outfit' in m); run('extra','/file:plugins\\AC-Rogue-Templar-Outfit.asi'); ck('traje: despues lo desactiva','plugins/AC-Rogue-Templar-Outfit.asi.ro-off' in snap())
new(); put('plugins/.owner16','abc'); a=snap(); r,_=run('install'); ck('no toca una sesion pendiente del lanzador RC',r==2 and snap()==a)
new(); os.makedirs(R+'/plugins/AC.Rogue.PatchFix.asi/x'); a=snap(); r,m=run('install'); ck('fallo a mitad: todo vuelve (carpeta con nombre de archivo)',(r==1 and snap()==a) or states()==TODO); print('      codigo',r)
new(); put('plugins/AC-Rogue-Menu-Background.asi','viejo'); os.makedirs(R+'/plugins/AC-Rogue-Controller.asi.ro-new'); a=snap(); r,_=run('install'); ck('fallo real a mitad: vuelve todo atras',r==1 and snap()==a)
new(); os.remove(R+'/DataPC_RiverValley.forge'); ck('rechaza una carpeta que no es Rogue',run('install')[0]==2)
new(); shutil.copy('/usr/lib/x86_64-linux-gnu/wine/x86_64-windows/notepad.exe',R+'/ACC.exe'); p=subprocess.Popen(['wine',R+'/ACC.exe'],env=env,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL); time.sleep(5); a=snap(); r,_=run('install'); ck('se niega con el juego abierto',r==2 and snap()==a); subprocess.run(['wine','taskkill','/f','/im','ACC.exe'],env=env,capture_output=True)
put('plugins/AC-Rogue-Cheats.log','17:07:09 Another version17:07:09 Rogue Debug Menu 2.11.3\nC:\\users\\root\\x\n'); r,m=run('report'); ck('informe: doble inicio y rutas ocultas','looks mixed' in m and '/ro test' not in m and 'ro test' not in m); open('/tmp/informe.txt','w').write(m)
def reg(*a): subprocess.run(['wine','reg','add',*a,'/f'],env=env,capture_output=True)
B='/tmp/ro games'; shutil.rmtree(B,ignore_errors=True)
for g in ('lib2/steamapps/common','ubi'): d=B+'/'+g+"/Assassin's Creed Rogue"; os.makedirs(d); open(d+'/ACC.exe','w').close(); open(d+'/DataPC.forge','w').close()
os.makedirs(B+'/steam/steamapps'); open(B+'/steam/steamapps/libraryfolders.vdf','w').write('"libraryfolders"\n{\n"0"\n{\n"path"\t\t"%s"\n}\n}'%W(B+'/lib2').replace('\\','\\\\'))
reg(r'HKCU\Software\Valve\Steam','/v','SteamPath','/d',W(B+'/steam').replace('\\','/')); reg(r'HKLM\SOFTWARE\WOW6432Node\Ubisoft\Launcher\Installs\895','/v','InstallDir','/d',W(B+"/ubi/Assassin's Creed Rogue").replace('\\','/')+'/')
g=run('games')[1]; ck('encuentra el juego en Steam (segunda biblioteca) y Ubisoft Connect',len(g.splitlines())==2 and 'lib2' in g and 'ubi' in g) or print(repr(g))
import json
J='plugins/AC-Rogue-Menu-Background.jpg'
for r_,n_ in (('2.37','21x9'),('3.56','32x9'),('1.6','16x9')):
    new(); env['RO_ASPECT']=r_; run('install'); ck('fondo para '+n_,snap()[J]==pay('fondo-%s.jpg'%n_) and states()==TODO)
env['RO_ASPECT']='2.37'; s_=states()[2]; run('install'); ck('al cambiar de pantalla cambia el fondo',s_=='1' and snap()[J]==pay('fondo-21x9.jpg'))
if os.path.exists('/tmp/sh/wall.jpg'): put(J,open('/tmp/sh/wall.jpg','rb').read()); s_=states()[2]; run('install'); ck('el fondo de la 20 se renueva',s_=='1' and snap()[J]==pay('fondo-21x9.jpg'))
put(J,'mia'); run('install'); run('repair'); ck('la imagen del jugador se respeta',snap()[J]==b'mia'); run('uninstall'); ck('y tambien al desinstalar',snap()[J]==b'mia'); del env['RO_ASPECT']
new(); run('install'); [put(f,'x') for f in ('plugins/a.dmp','plugins/AC.Rogue.PatchFix.1.log','plugins/AC.Rogue.PatchFix.log','plugins/x.asi.ro-new','dinput8.dll.ro-new')]; run('repair'); b=snap(); ck('reparar limpia volcados y restos, y conserva el registro actual',not any(k.endswith(('.dmp','.ro-new','.1.log')) for k in b) and 'plugins/AC.Rogue.PatchFix.log' in b)
import glob
S='/tmp/ro test/partidas'; B2='/tmp/ro test/buena'
def sset(d,**k):
    shutil.rmtree(d,ignore_errors=True); os.makedirs(d); [open(d+'/'+a+'.sav','w').write(v) for a,v in k.items()]
def sget(d): return {f:open(d+'/'+f).read() for f in sorted(os.listdir(d))}
doc=[d for d in glob.glob('/root/Documents/RogueOverhaul')+glob.glob('/root/.wine/drive_c/users/*/Documents/RogueOverhaul') if os.path.isdir(d)][0]; shutil.rmtree(doc+'/Saves',ignore_errors=True)
sset(S,a='1',b='2'); ck('partidas: elegir carpeta',run('saves','/file:'+W(S))[1]=='ok'); ck('partidas: rechaza una carpeta que no es de partidas',run('saves','/file:'+W(R))[1]=='no')
run('snap'); time.sleep(1.1); run('snap'); c=os.listdir(doc+'/Saves'); ck('partidas: una copia, sin repetir',len(c)==1 and sget(doc+'/Saves/'+c[0])==sget(S))
run('good'); ck('partidas: marca la buena',os.listdir(doc+'/Saves')[0].endswith('-OK')); good=sget(S); sset(S,a='rota',c='3'); mala=sget(S); time.sleep(1.1)
ck('partidas: restaurar la buena',run('restore','/file:'+W(doc+'/Saves/'+os.listdir(doc+'/Saves')[0]))[1]=='ok' and sget(S)==good); ck('partidas: la anterior quedo copiada',any(sget(doc+'/Saves/'+d)==mala for d in os.listdir(doc+'/Saves')))
sset(B2,z='9'); time.sleep(1.1); ck('partidas: restaurar desde otra carpeta',run('restore','/file:'+W(B2))[1]=='ok' and sget(S)==sget(B2)); ck('partidas: no restaura basura',run('restore','/file:'+W(R))[1]=='no' and sget(S)==sget(B2))
V=['videos/acr_logo.bik','videos/ubi_logo.bik','videos/abstergo_logo.bik','videos/en/warning_disclaimer.bik','videos/es/warning_disclaimer.bik']
def vid(): [put(v,v) for v in V+['videos/en/otro.bik','videos/creditos.bik']]
new(); vid(); a=snap(); run('install'); b=snap(); ck('inicio rapido: una instalacion normal no toca los videos',all(b.get(v)==a[v] for v in a if v.startswith('videos/')) and not any('.ro-off' in k for k in b)); new(); vid(); a=snap(); ck('inicio rapido: pendiente',states()[7]=='2'); run('install','/parts:239'); b=snap(); ck('inicio rapido: aparta los cinco videos y ninguno mas',all(v+'.ro-off' in b and v not in b for v in V) and 'videos/en/otro.bik' in b and 'videos/creditos.bik' in b and states()==TODO)
run('undo'); ck('inicio rapido: deshacer',snap()==a); run('install','/parts:128'); b=snap(); ck('inicio rapido solo, sin instalar el mod',V[0]+'.ro-off' in b and 'dinput8.dll' not in b)
put(V[0],'nuevo de Steam'); run('install','/parts:128'); ck('inicio rapido: Steam repuso un video',V[0] not in snap()); run('uninstall'); b=snap(); ck('desinstalar devuelve los videos',all(v in b for v in V) and not any('.ro-off' in k for k in b))
new(); run('install'); ck('fondo de HaDezOG para el menu y cruz roja en el titulo',snap()['plugins/AC-Rogue-Menu-Background.jpg']==pay('fondo-16x9.jpg') and b'RedEmblem = 1' in snap()['plugins/AC-Rogue-Menu-Background.ini'])
new(); run('install'); a='plugins/AC-Rogue-Menu-Background'; put(a+'.asi',b'MZ Rogue Overhaul 2.11.4-r21, map and menus'); put(a+'.ini','[Menu]\nRedEmblem = 0\nButtons = 2\n'); run('install'); ck('quien viene de la 21 recupera la cruz roja y conserva el resto',snap()[a+'.ini']==b'[Menu]\nRedEmblem = 1\nButtons = 2\n' and states()==TODO)
put(a+'.ini','[Menu]\nRedEmblem = 0\n'); run('install'); run('repair'); ck('si luego la apaga el jugador, se respeta',snap()[a+'.ini']==b'[Menu]\nRedEmblem = 0\n')
new(); run('install'); os.remove(R+'/plugins/AC-Rogue-Menu-Background.jpg'); put('plugins/AC-Rogue-Menu-Background.ini','[Menu]\nRedEmblem = 1\nButtons = 2\n'); s7=states()[2]; run('install'); ck('quien viene de la 19 recibe el fondo y conserva el resto',s7=='1' and b'RedEmblem = 1\nButtons = 2' in snap()['plugins/AC-Rogue-Menu-Background.ini'] and states()==TODO)
new(); put('plugins/AC-Rogue-Menu-Background.png','mia'); run('install'); ck('respeta la imagen propia en png','plugins/AC-Rogue-Menu-Background.jpg' not in snap() and states()==TODO)
def diag(t):
    p='/tmp/ro test/inf.txt'; open(p,'w',encoding='utf-8').write(t); return run('diag','/file:'+W(p))[1].strip().split('\n')
C=lambda t,m,o,g='<game>',n=1:'  2026-12-28T%s UTC | ACC.exe | 0.0.0.0 | 54d3bf92 | %s | 0.0.0.0 | 54d3bf92 | c0000005 | %s | 0x1 | 0x2 | %s\\ACC.exe | %s\\%s | x |  | \n'%(t,m,o,g,g,m)
ck('detector: informe limpio',diag('Rogue Overhaul\nplugins\\AC-Rogue-Cheats.asi: installed  ab\n')==['No known problems found'])
ck('detector: partida danada, dos veces',diag(C('10:00:00','ACC.exe','000000000055e977')+C('09:00:00','ACC.exe','000000000055e6e0'))==['A saved game closes the game while loading [2] 2026-12-28T10:00:00'])
ck('detector: partida danada, el otro punto (55b5cc)',diag(C('10:00:00','ACC.exe','000000000055b5cc'))==['A saved game closes the game while loading [1] 2026-12-28T10:00:00'])
ck('detector: otra carpeta del juego no cuenta',diag(C('10:00:00','ACC.exe','000000000055e977','D:\\otro'))==['No known problems found'])
d=diag(C('10:00:00','AC-Rogue-Cheats.asi','0000000000001000')+C('10:00:00','nvwgf2umx.dll','0000000000001000')+C('10:00:00','ACC.exe','0000000000001000')); ck('detector: mod, archivo ajeno y punto desconocido','inside the mod: AC-Rogue-Cheats.asi' in d[0]+d[1] and 'another file: nvwgf2umx.dll' in d[0]+d[1] and 'not known' in d[2])
d=diag('plugins\\AC-Rogue-Cheats.asi: missing\ndinput8.dll: other ASI loader\nplugins\\AC-Rogue-Controller.asi: other version 2.11.3  ab\n  scripts\\x.asi (copy in the wrong folder)\n== AC-Rogue-Cheats.log  (w)\n1 Rogue Debug Menu 2\n1 Rogue Debug Menu 2\n1 Turned off by itself: hood (it failed, last at 1)\n'); ck('detector: archivos, copias, doble inicio y funcion apagada',len(d)==4 and any('AC-Rogue-Cheats.asi, AC-Rogue-Controller.asi' in x for x in d) and any('x.asi' in x for x in d) and any('opened twice' in x for x in d) and any('itself off: hood' in x for x in d))
import glob
for f in sorted(glob.glob('/mnt/user-data/attachments/*/8db6213d-attachment.txt')+glob.glob('/mnt/user-data/attachments/*/9aac59c3-attachment.txt')): print('informe real',os.path.basename(f),run('diag','/file:'+W(f))[1])
d=diag(C('10:00:00','binkw64.dll','0000000000026639')+'== AC-Rogue-Cheats.log  (w)\n16:57:04 video skipped (1 of 2309)\n'); ck('detector: cierre por saltar un video es del mod',d==['The game closed inside the mod: AC-Rogue-Cheats.asi [1] 2026-12-28T10:00:00'])
opt=lambda n:run('option','/file:%d'%n)
I=lambda f:snap()['plugins/'+f].decode()
new(); run('install'); ck('opciones: de fabrica, espadas rojas y FPS del juego','RedBlades = 0' in I('AC-Rogue-Menu-Background.ini') and 'RedBlades=1' in I('AC-Rogue-Cheats.ini') and 'FPSUnlock=false' in I('AC.Rogue.PatchFix.ini'))
r=[opt(0) for _ in range(3)]; ck('opciones: espadas Shay, no, todos',[x[1].split(': ')[1] for x in r]==['Off','Everyone','Only Shay (beta)'] and all(x[0]==0 for x in r))
ck('opciones: espadas de Shay en su archivo','RedBlades=0' in I('AC-Rogue-Menu-Background.ini').replace(' ','') and 'RedBlades=1' in I('AC-Rogue-Cheats.ini'))
r=[opt(1)[1].split(': ')[1] for _ in range(6)]; ck('opciones: limite de FPS',r==['60 FPS','100 FPS','120 FPS','144 FPS','No limit','As the game'])
for _ in range(5): opt(1)
a=I('AC.Rogue.PatchFix.ini'); ck('opciones: sin limite escrito y el resto intacto','FPSUnlock=true' in a and '\nTarget=0' in a and a.count(';')==pay('plugins/AC.Rogue.PatchFix.ini').decode().count(';') and 'WidescreenMenus=true' in a)
norm=lambda:{k:v.replace(b' ',b'') for k,v in snap().items() if k.endswith('.ini')}
for n,z in ((2,4),(3,2),(4,2),(5,2),(6,5),(7,2)):
    a=norm(); s1=[opt(n) for _ in range(z)]; ck('opciones: la fila %d pasa por %d valores y vuelve'%(n,z),len({x[1] for x in s1})==z and all(x[0]==0 for x in s1) and s1[-1][1]==(opt(n),[opt(n) for _ in range(z-1)])[1][-1][1])
b=snap(); r=run('switch','/file:1'); ck('interruptor: apagar el menu debug',r[1].endswith('Off') and 'plugins/AC-Rogue-Cheats.asi.ro-off' in snap() and 'plugins/AC-Rogue-Cheats.asi' not in snap() and states()==TODO and '(disabled)' in run('report')[1])
run('install'); ck('interruptor: actualizar no lo vuelve a encender','plugins/AC-Rogue-Cheats.asi' not in snap()); run('repair'); ck('interruptor: reparar tampoco','plugins/AC-Rogue-Cheats.asi' not in snap())
put('plugins/AC-Rogue-Cheats.asi.ro-off',b'MZ Rogue Debug Menu 2.11.3, x'); run('install'); ck('interruptor: el apagado tambien se actualiza',snap()['plugins/AC-Rogue-Cheats.asi.ro-off']==pay('plugins/AC-Rogue-Cheats.asi'))
r=run('switch','/file:1'); ck('interruptor: encender',r[1].endswith('On') and 'plugins/AC-Rogue-Cheats.asi' in snap()); run('switch','/file:2'); run('uninstall'); ck('interruptor: desinstalar quita tambien los apagados',not any('.asi' in k for k in snap()))
vid(); run('install'); run('install','/parts:128'); r=run('switch','/file:7'); ck('interruptor: inicio rapido',r[1].endswith('Off') and V[0] in snap() and run('switch','/file:7')[1].endswith('On') and V[0]+'.ro-off' in snap())
A='plugins/AC-Rogue-Menu-Background'; Ch='plugins/AC-Rogue-Cheats.ini'
def viene(r,cruz,todos,shay):
    new(); run('install'); put(A+'.asi',('MZ Rogue Overhaul 2.11.4-r%d, map'%r).encode()); put(A+'.ini','[Menu]\nRedEmblem = %d\n[Weapons]\nRedBlades = %d\n'%(cruz,todos)); put(Ch,'[Menu]\nRedBlades=%d\nOutfit=3\n'%shay); run('install'); a,b=snap()[A+'.ini'].decode(),snap()[Ch].decode(); assert 'Outfit=3' in b; return a.split('RedEmblem = ')[1][0]+a.split('RedBlades = ')[1][0]+b.split('RedBlades=')[1][0]
ck('quien viene de la 22 recupera la cruz, y las espadas rojas solo Shay',viene(22,0,0,0)=='101')
ck('quien viene de la 25 con espadas para todos pasa a solo Shay',viene(25,1,2,0)=='101')
ck('quien las tenia apagadas en la 25 las conserva apagadas',viene(25,1,0,0)=='100' and viene(24,0,0,0)=='000')
ck('desde la 26 manda el jugador',viene(26,1,2,0)=='120')
ck('detector: hueco en las partidas',diag(C('10:00:00','ACC.exe','0000000000025534'))==['The game closes on starting [1] 2026-12-28T10:00:00'])
ck('detector: video, tambien sin registro',diag(C('10:00:00','binkw64.dll','0000000000026639'))==['The game closed inside the mod: AC-Rogue-Cheats.asi [1] 2026-12-28T10:00:00'])
new(); ck('detector: sobre este equipo',run('diag')[0]==0 and 'missing' in run('diag')[1])
new(); run('install'); put('plugins/AC-Rogue-Cheats.asi',b'MZ Rogue Debug Menu 2.12.2-r39, Windows'); ck('una revision posterior no se rebaja',states()==TODO and run('install')[0]==0 and b'r39' in snap()['plugins/AC-Rogue-Cheats.asi'])
new(); run('install'); own=b'MZ Rogue Debug Menu 2.11.8-r99-dev, Windows'; put('plugins/AC-Rogue-Cheats.asi',own); s_=states(); run('install'); v1=snap()['plugins/AC-Rogue-Cheats.asi']; run('repair'); ck('una compilacion propia no se sustituye, ni al reparar',s_==TODO and v1==own and snap()['plugins/AC-Rogue-Cheats.asi']==own)
def rel(tag,url='https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases/download/x/RogueOverhaul-Setup.exe',dg='sha256:'+'a'*64):
    json.dump({'tag_name':tag,'name':'x','assets':[{'name':'otro.zip','digest':'sha256:'+'b'*64,'browser_download_url':'https://x/otro.zip'},{'name':'RogueOverhaul-Setup.exe','label':None,'uploader':{'login':'x'},'digest':dg,'browser_download_url':url}]},open('/tmp/ro test/rel.json','w')); return run('release','/file:'+W('/tmp/ro test/rel.json'))[1].split('|')
new(); a=rel('v2.12.2-r39'); ck('actualizacion: r39 es nueva, con su huella',a[1]=='newer' and a[2].endswith('Setup.exe') and a[3]=='a'*64)
ck('actualizacion: r38, r36, r27 y 2.11.3 no lo son, 2.13.0 si',[rel(t)[1] for t in ('v2.12.1-r38','v2.11.9-r36','v2.11.4-r27','v2.11.3','v2.13.0')]==['same','same','same','same','newer'])
ck('actualizacion: rechaza otra direccion o sin huella',rel('v3','https://evil.example/RogueOverhaul-Setup.exe')[2]=='' and rel('v3',dg='')[2]=='')
new(); run('install'); f=R+'/plugins/AC-Rogue-Cheats.ini'; d=open(f).read().replace('Neckerchief=1','Neckerchief=0'); open(f,'w').write(d+'\n[Menu2]\nmio=7\n'); run('uninstall'); ck('desinstalar: no queda nada',not os.path.exists(f)); run('install'); ck('volver a instalar: con mis ajustes de antes','mio=7' in open(f).read() and 'Neckerchief=0' in open(f).read()); run('repair','/reset'); ck('restablecer: los de fabrica','mio=7' not in open(f).read())
g=R+'/plugins/AC-Rogue-Menu-Background.asi'; os.remove(g); r=run('heal'); ck('antes de jugar: repone lo que falta',r[0]==0 and os.path.exists(g) and 'Map' in r[1]); put('plugins/AC-Rogue-Cheats.asi',b'MZ'+b'0'*2000); r=run('heal'); ck('  y lo que es de otra version',open(R+'/plugins/AC-Rogue-Cheats.asi','rb').read()==pay('plugins/AC-Rogue-Cheats.asi')); r=run('heal'); ck('  y si todo esta bien no toca nada',r==(0,'')); run('uninstall'); ck('  y tras desinstalar no reinstala solo',run('heal')==(0,'') and not os.path.exists(g))
new(); run('install'); ck('en Linux: ACC.exe usa nuestro dinput8.dll','native,builtin' in subprocess.run(['wine','reg','query',r'HKCU\Software\Wine\AppDefaults\ACC.exe\DllOverrides'],env=env,capture_output=True,text=True).stdout)
b=R+'/plugins/AC-Rogue-Menu-Background'; d=open(b+'.asi','rb').read().replace(b'2.12.1-r38',b'2.11.4-r27'); open(b+'.asi','wb').write(d); t=open(b+'.ini').read().replace('ChartMinimap = 2','ChartMinimap = 1'); open(b+'.ini','w').write(t); run('install'); ck('desde la r27: el mapa pasa a templario','ChartMinimap = 2' in open(b+'.ini').read()); open(b+'.ini','w').write(t); run('install'); ck('  una sola vez','ChartMinimap = 1' in open(b+'.ini').read())
put('dlss5-feed.addon64',b'x'); r=run('extra','/file:dlss5-feed.addon64'); ck('otro complemento de ReShade se puede apagar',r[0]==0 and os.path.exists(R+'/dlss5-feed.addon64.ro-off'))
# 29 dic 2026: ReShade + overlay de Ubisoft. El mismo cierre de brianMoser1989 y del PC de HaDezOG
U=lambda t,mo='unknown',o='0000000000000000',v='54ed8f46':'  2026-12-29T%s UTC | ACC.exe | 0.0.0.0 | %s | %s | 0.0.0.0 | 00000000 | c0000005 | %s | 0x7bb8 | 0x2 | <game>\\ACC.exe | %s | x |  | \n'%(t,v,mo,o,mo)
DX='Other plugins:\n  scripts\\AC5_HoodToggle.asi\n  scripts\\ACRogue_CrouchToggle.asi\nOther DLLs next to ACC.exe that can hook the game:\n  dxgi.dll\n'
d=diag(DX+U('14:36:31')+U('14:29:02')); ck('detector: choque de ReShade con el overlay de Ubisoft',d[0]=='ReShade and the Ubisoft overlay closed the game on starting [2] 2026-12-29T14:36:31' and not any('another file' in x for x in d))
ck('detector: avisa de los plugins que hacen lo mismo',any('same as this mod: AC5_HoodToggle.asi, ACRogue_CrouchToggle.asi' in x for x in d))
ck('detector: archivo desconocido no es un archivo ajeno',diag(U('14:36:31'))==['The game closed at a place not known yet [1] 2026-12-29T14:36:31'] and 'not known' in diag(DX+U('14:00:00',o='0000000000001234'))[0])
d=diag('== AC-Rogue-Cheats.log  (w)\n15:34:27 Safe start 2: it did not get there\n'); ck('detector: el mod esta en descanso',len(d)==1 and 'resting: AC-Rogue-Cheats.asi' in d[0])
new(); run('install'); put('plugins/AC-Rogue-Start.txt','2.12.1-r38 2 s\r\n'); run('repair'); ck('reparar: el mod vuelve a probarlo todo','plugins/AC-Rogue-Start.txt' not in snap())
# fondos
from PIL import Image as Im
bg=lambda n:run('bg','/file:%d'%n)
FI='plugins/AC-Rogue-Menu-Background.ini'
new(); run('install'); B_=[k for k in snap() if 'Backgrounds' in k]; ck('fondos: se instalan los tres',len(B_)==3 and states()==TODO)
r=[bg(0)[1].split(': ')[1] for _ in range(4)]; ck('fondos: pasa por todos y vuelve',r==['Arctic Templar Expedition','Templar Crimson','As the game','Templar Arctic Storm'] and 'Enabled = 1' in snap()[FI].decode().replace('Enabled=1','Enabled = 1'))
r=[bg(1)[1].split(': ')[1] for _ in range(4)]; ck('fondos: la tarjeta de Historia tambien',r==['Templar Arctic Storm','Templar Crimson','As the game','Arctic Templar Expedition'])
for k_,z_ in ((2,3),(3,6),(4,3),(5,2)): r=[bg(k_)[1] for _ in range(z_)]; ck('fondos: la fila %d da la vuelta'%k_,len(set(r))==z_)
os.makedirs('/tmp/ro test/mias',exist_ok=True); Im.new('RGB',(320,180),(200,20,20)).save('/tmp/ro test/mias/mi ñandú #1.png'); Im.new('RGB',(64,64)).save('/tmp/ro test/mias/b.bmp'); open('/tmp/ro test/mias/rota.jpg','w').write('no soy una imagen')
r=run('bgadd','/file:'+W('/tmp/ro test/mias/mi ñandú #1.png')); c_=[k for k in snap() if '/Custom/' in k]; t_=snap()[FI].decode(); ck('fondos: anade la tuya, con un nombre que el juego pueda leer',r[0]==0 and len(c_)==1 and c_[0].isascii() and c_[0].split('/')[-1] in t_)
a=len(c_); run('bgadd','/file:'+W('/tmp/ro test/mias/mi ñandú #1.png')); ck('fondos: la misma dos veces no se repite',len([k for k in snap() if '/Custom/' in k])==1); ck('fondos: y un bmp',run('bgadd','/file:'+W('/tmp/ro test/mias/b.bmp'))[0]==0)
t_=snap()[FI]; r=run('bgadd','/file:'+W('/tmp/ro test/mias/rota.jpg')); ck('fondos: una rota se rechaza y no cambia nada',r[0]==1 and "can't be opened" in r[1] and snap()[FI]==t_)
m_={k:v for k,v in snap().items() if '/Custom/' in k}; run('install'); run('repair'); ck('fondos: actualizar y reparar conservan las tuyas y tu eleccion',{k:v for k,v in snap().items() if '/Custom/' in k}==m_ and snap()[FI]==t_)
run('bgdef'); ck('fondos: predeterminado',bg(0)[1].split(': ')[1]=='Arctic Templar Expedition' and len([k for k in snap() if '/Custom/' in k])==1); run('uninstall'); ck('fondos: desinstalar deja solo las tuyas',{k:v for k,v in snap().items() if 'Backgrounds' in k}==m_)
import subprocess as sp
new(); run('install'); r30=lambda f:next((o for d in (here+'/..',here+'/../../assassins-creed-rogue-overhaul') for o in [sp.run(['git','-C',d,'show','ef8dc44:payload/'+f],capture_output=True).stdout] if o),b''); viejo=r30('fondo-21x9.jpg'); vst=r30('plugins/AC-Rogue-Menu-Background-Story.jpg'); ck('fondos: los archivos de la 30 estan para probar',len(viejo)>1e6 and len(vst)>1e4); put('plugins/AC-Rogue-Menu-Background.jpg',viejo); put('plugins/AC-Rogue-Menu-Background-Story.jpg',vst); shutil.rmtree(R+'/plugins/Backgrounds'); s_=states()[2]; run('install'); b=snap(); ck('fondos: quien viene de la 30 recibe los nuevos',len(viejo)>1e6 and s_=='1' and b['plugins/AC-Rogue-Menu-Background.jpg']==pay('fondo-16x9.jpg') and b['plugins/AC-Rogue-Menu-Background-Story.jpg']==pay('plugins/AC-Rogue-Menu-Background-Story.jpg') and states()==TODO)
put('plugins/AC-Rogue-Menu-Background.jpg','mia'); run('install'); r=[bg(0)[1].split(': ')[1] for _ in range(5)]; ck('fondos: la imagen que ya tenia sale como suya',snap()['plugins/AC-Rogue-Menu-Background.jpg']==b'mia' and 'Yours' in r and 'Templar Arctic Storm' in r)
# Sharp Textures, retirada en la r36: ni instalar, ni actualizar, ni reparar, ni jugar la vuelven a poner
Sh='plugins/AC-Rogue-Sharp-Textures'; lim=lambda:not any('Sharp' in k for k in snap()); perf=lambda:glob.glob('/tmp/**/RogueOverhaul/**/*.ini',recursive=True)+glob.glob('/root/**/RogueOverhaul/**/*.ini',recursive=True)
new(); run('install'); run('install'); run('repair'); run('repair','/reset'); run('install','/parts:255'); run('repair','/parts:16'); ck('retirada: ningun camino la pone',lim() and states()==TODO)
ck('retirada: tampoco viaja dentro del launcher',b'16x filtering for' not in open(X,'rb').read() and b'Sharper textures for' not in open(X,'rb').read() and 'Sharper textures for'.encode('utf-16le') not in open(X,'rb').read())
for q in ('install','repair'):
    new(); run('install'); b=snap(); put(Sh+'.asi','r35'); put(Sh+'.ini','Level = 8\n'); put(Sh+'.log','x'); a=snap(); s_=states(); n_=run('status')[1]; r,m=run(q); ck('retirada: %s la aparta, lo dice y deja lo demas igual'%q,s_[4]=='1' and r==0 and 'temporarily withdrawn' in m and snap()==b and states()==TODO); r,_=run('undo'); ck('  y Deshacer la devuelve entera',r==0 and snap()==a)
new(); run('install'); put(Sh+'.asi.ro-off','r35'); run('install'); ck('retirada: tambien si estaba apagada',lim())
new(); run('install'); a=run('install'); ck('retirada: si no estaba, no se nombra','withdrawn' not in a[1])
new(); run('install'); put(Sh+'.asi','r35'); os.remove(R+'/plugins/AC-Rogue-Controller.asi'); r=run('heal'); ck('retirada: antes de jugar repone lo demas y no esta',r[0]==0 and 'Sharp' not in r[1] and lim() and states()==TODO)
new(); run('install'); fs=[f for f in glob.glob(doc+'/**/*',recursive=True) if os.path.isfile(f) and b'Parts=' in open(f,'rb').read().replace(b'\0',b'')]
import re as _r
for f in fs: d=open(f,'rb').read(); e='utf-16le' if b'\0' in d else 'latin-1'; open(f,'wb').write(_r.sub(r'Parts=\d+','Parts=127',d.decode(e)).encode(e))
r=run('heal'); ck('retirada: el perfil de la r35 la pedia (Parts=127) y no vuelve',len(fs)>0 and r==(0,'') and lim())
new(); run('install'); put(Sh+'.asi','r35'); run('uninstall'); ck('retirada: desinstalar se lleva la copia',not any('.asi' in k for k in snap()))
# El puntero de los menus, retirado en la r37: se aparta solo si es uno de los nuestros, por su huella
Pu='plugins/AC-Rogue-Menu-Pointer'; hist=[]
for c,f in (('85c2299','payload/plugins/'),('0f8c37a',''),('6fb0422','')):
    o=next((o for d in (here+'/..',here+'/../../assassins-creed-rogue-overhaul') for o in [sp.run(['git','-C',d,'show',c+':'+f+'AC-Rogue-Menu-Pointer.asi'],capture_output=True).stdout] if o),b''); hist.append(o)
ck('puntero: estan los tres que publicamos',[hashlib.sha256(o).hexdigest()[:8] for o in hist]==['4ecd9de7','bac634fd','c021a9bd']); sinP=lambda:not any('Menu-Pointer' in k for k in snap())
new(); run('install'); run('repair'); run('repair','/reset'); run('install','/parts:255'); run('repair','/parts:8'); ck('puntero: ningun camino lo pone',sinP() and states()==TODO)
ck('puntero: tampoco viaja dentro del launcher',all(o[k:k+2048] not in open(X,'rb').read() for o in hist for k in range(2048,20480,2048)) and 'Menu pointer for Assassin'.encode('utf-16le') not in open(X,'rb').read())
for i,o in enumerate(hist):
    for q in ('install','repair'):
        new(); run('install'); b=snap(); put(Pu+'.asi',o); put(Pu+'.ini','[Pointer]\nSpeed = 2\n'); put(Pu+'.log','x'); a=snap(); s_=states(); r,m=run(q); bk=[f for f in glob.glob(R+'/_RogueOverhaul_backup/*/plugins/*Menu-Pointer.asi.bak')]; ck('puntero %d: %s lo aparta al respaldo, lo dice y deja lo demas igual'%(i+1,q),s_[3]=='1' and r==0 and 'menu pointer is temporarily withdrawn' in m and snap()==b and states()==TODO and len(bk)==1 and open(bk[0],'rb').read()==o); r,_=run('undo'); ck('  y Deshacer lo devuelve entero',r==0 and snap()==a)
new(); run('install'); put(Pu+'.asi.ro-off',hist[0]); run('install'); ck('puntero: tambien si estaba apagado',sinP())
new(); run('install'); put(Pu+'.asi',b'MZ de otro autor'); put(Pu+'.ini','a=1'); b=snap(); r,m=run('install'); r2,_=run('repair'); run('uninstall'); c=snap(); ck('puntero: uno con otra huella no se toca, ni sus ajustes','pointer' not in m and b[Pu+'.asi']==c.get(Pu+'.asi') and c.get(Pu+'.ini')==b'a=1' and states()[3]=='2')
new(); run('install'); put(Pu+'.asi',hist[0]); put(Sh+'.asi','r35'); r,m=run('install'); ck('puntero: con las texturas a la vez, se dicen los dos',r==0 and 'Sharp Textures is' in m and 'menu pointer is' in m and sinP() and lim())
new(); run('install'); a=run('install'); ck('puntero: si no estaba, no se nombra','pointer' not in a[1])
new(); run('install'); put(Pu+'.asi',hist[0]); put(Pu+'.ini','x'); os.remove(R+'/plugins/AC-Rogue-Controller.asi'); r=run('heal'); ck('puntero: antes de jugar repone lo demas y lo aparta',r[0]==0 and sinP() and states()==TODO)
new(); run('install'); put(Pu+'.asi',hist[0]); run('uninstall'); ck('puntero: desinstalar se lleva la copia',not any('.asi' in k for k in snap()))
print('Fallos:',bad); sys.exit(bad)
