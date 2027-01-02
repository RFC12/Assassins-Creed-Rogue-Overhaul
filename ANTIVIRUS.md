[English](#security) | [Español](#español) | [Rogue Overhaul](README.md)

# Security

What each download carries, what the antivirus engines say about it today, and how to check it yourself. For **2.12.1 R38**. The engines were read between 31 December 2026 and 2 January 2027.

**In short**
- Nexus Mods is for copying by hand: no installer, no program to run. The launcher is only here, on GitHub.
- **`AC-Rogue-Sharp-Textures.asi` is withdrawn for now.** 16 of 65 engines flag it on VirusTotal, and Nexus Mods put its file in quarantine. We have asked them for a manual review. From R36 on, nothing we publish carries it, and the launcher neither installs it nor puts it back. It only made the textures sharper: everything else works the same.
- **`AC-Rogue-Menu-Pointer.asi`, the menu pointer, is withdrawn too since R37.** Nexus Mods held the three files of R37 that carried it, and it is the only part those three have and the others don't. We have withdrawn it while it is reviewed. The menus use the cursor of the game.
- Don't turn your antivirus off, and don't add exclusions for whole folders.

## What each download carries

| Download | Launcher | Withdrawn plugins | Where |
| --- | --- | --- | --- |
| Standard, Light, Update, Debug menu, Visual only, Ultrawide and FPS, Red swords, Custom backgrounds | No | No | Nexus Mods |
| `Rogue-Overhaul-R38-Manual.zip`, `Rogue-Overhaul-R38-Update.zip` | No | No | GitHub |
| `Rogue-Overhaul-R38-Universal.zip`, `RogueOverhaul-Setup.exe` | Yes | No | GitHub |
| R36 | | The menu pointer | GitHub, kept as history. Use R38 |
| R35 and earlier releases | | **Both** | GitHub and the old files of Nexus Mods, kept as history. Use R38 |

**Do you already have them?** With the launcher of R38, press **Update**: your copies move to `_RogueOverhaul_backup`, outside the folders the game loads, the launcher tells you, and **Undo last change** brings them back. The pointer is recognised by its fingerprint: a file with that name that we didn't publish is left alone. By hand, delete `AC-Rogue-Menu-Pointer.asi`, `AC-Rogue-Sharp-Textures.asi` and their `.ini` from `plugins`. Don't open an older launcher afterwards: those still install them.

## What VirusTotal says about each file

| File | Engines that flag it | Which |
| --- | --- | --- |
| `dinput8.dll` | [0 of 68](https://www.virustotal.com/gui/file/c4248c3cf49f2647d15a32d546cd30bfb5f572e5c95c80e62b0389baf8920d68) | |
| `AC-Rogue-Compatibility.asi` | [0 of 70](https://www.virustotal.com/gui/file/b9dd849bd5a1ac01a70f9ab6009c9ae14667101ad462af7b68d45f5ef1c010e2) | |
| `AC-Rogue-Controller.asi`, new in R38 | [None inside Standard R38, on 2 January](https://www.virustotal.com/gui/file/a9eb08b7ca27d33a9bbb2e9c88ec785c6b35a34dffee2167f44fa61755d4d74b) | The one of R37 had [1 of 69](https://www.virustotal.com/gui/file/8a1ad77e1830e7ec247673ad13c497c3fb8f1296f45c9b1f21bbe7fd9887c474), Microsoft `Wacatac.B!ml` |
| `AC.Rogue.PatchFix.asi` | [0 of 69](https://www.virustotal.com/gui/file/805b30615d38486461cc2f7ecee873df91bafa099d2e1b6da4dcb200b226d87f) | |
| `AC-Rogue-Red-Blades.asi` | [0 of 57](https://www.virustotal.com/gui/file/47917279dba28d30edbcd062538c66fb5616e6e216ce77f4bee2c4fabb4a9826) | |
| `AC-Rogue-Templar-Outfit.asi` | [0 of 69](https://www.virustotal.com/gui/file/acfba77b43b5f366f67aa8d8d775a8e7d0a971602d47590dbfd24c7937dcbd9f) | |
| `AC-Rogue-Cheats.asi`, new in R38 | [None inside Standard R38, on 2 January](https://www.virustotal.com/gui/file/a9eb08b7ca27d33a9bbb2e9c88ec785c6b35a34dffee2167f44fa61755d4d74b) | The one of R37 had [none](https://www.virustotal.com/gui/file/1a05726e9b931c3982f6f011901e0b0e5539477ce04fafdcc4004cc16102ee93) |
| `AC-Rogue-Menu-Background.asi`, new in R38 | [None inside Standard R38, on 2 January](https://www.virustotal.com/gui/file/a9eb08b7ca27d33a9bbb2e9c88ec785c6b35a34dffee2167f44fa61755d4d74b) | The one of R37 had [none](https://www.virustotal.com/gui/file/bc1615ff16ea65aba8850e947020b4636fd974ef2487befb7cfa1b25d04ac93a) |
| **`AC-Rogue-Menu-Pointer.asi`**, withdrawn | [1 of 70](https://www.virustotal.com/gui/file/4ecd9de7d1098ca99a7fc3ac80597c32bdf0a09660898ce00705a775b746ea8f), on 29 December | Bkav Pro. Inside the held files, 6: see below |
| **`AC-Rogue-Sharp-Textures.asi`** | **[16 of 65](https://www.virustotal.com/gui/file/0091d635d4bdbf60f0cefe92c1615e61e164008fff78a99d1165d179b05c4a60)** | BitDefender, ESET, Microsoft, Sophos, Symantec and others |
| `RogueOverhaul-Setup.exe`, R38 | Not analysed there yet | It carries neither of the two withdrawn |

The five packages of R38 on Nexus Mods, on 2 January: [Standard](https://www.virustotal.com/gui/file/a9eb08b7ca27d33a9bbb2e9c88ec785c6b35a34dffee2167f44fa61755d4d74b), [Light](https://www.virustotal.com/gui/file/94e1db0d4a0d6a18d64985cff603c83f2d3d419707bdef18c3eb2fa764a91181), [Visual only](https://www.virustotal.com/gui/file/323e7205701e706ba3b8f3a56e72d9d0a810cad36dc5f937c2d65168e1b882b9), [Debug menu](https://www.virustotal.com/gui/file/29c915ce6c554afdc1c2d95ac520d153d743b121516ef3931fc07e350d8c4cd3) and [Update](https://www.virustotal.com/gui/file/f2f686e3d1f61aff7f03aec3c8c8b3b12b52b529a9df33aea9bcf0ae48390905). No engine flags any of them.

These numbers change: the same Sharp textures file had 3 of 69 on 29 December. The links show the ones of today. The `!ml` at the end of a Microsoft name means that an automatic model made the decision.

We don't say that these warnings are wrong. That is for each company to answer. What we can give is the source and a way to prove that the files come from it.

## The two withdrawn

**The menu pointer.** `AC-Rogue-Menu-Pointer.asi` comes from one file, [`puntero.c`](puntero.c). In the menus it put the arrow exactly where the Windows pointer is, selected at its tip, and hid the second cursor. To do that it changes two functions of the game in memory. It reads its `.ini`, writes its `.log`, and has nothing to connect to the internet with.

On 2 January, Nexus Mods held Standard, Visual only and Update of R37, and let Light and the debug menu through. On VirusTotal, [Standard](https://www.virustotal.com/gui/file/64cd0f5121d6bf0e568d703b4729d48a588599925bf6e76b1e6b3188f011f371) had 6 of 66 and [Visual only](https://www.virustotal.com/gui/file/6fe81f5b6f0fcd3842b6e5d05d9979bc5b80f71918f1e5947e24304ac51f53ba) 6 of 67: Avast, AVG, Avira, Bkav Pro, Cynet and WithSecure. [Light](https://www.virustotal.com/gui/file/48cd446ada2547cd5692a6fa66288a2288d6452e8258ec219a13f186a75b3b79) had none. The pointer is what the three have and the other two don't, and Bkav gives the files and the pointer the same name. The same three files without it passed the scan of Nexus Mods that same day. That points to it, but we can't be sure, and we don't say the warnings are wrong.

It has not changed since revision 29, and the files that carried it until R35 passed the scan of Nexus Mods. Its three published versions:

| Versions | Bytes | SHA-256 |
| --- | --- | --- |
| 2.11.4 R29 to 2.11.9 R36 | 56,832 | `4ecd9de7d1098ca99a7fc3ac80597c32bdf0a09660898ce00705a775b746ea8f` |
| 2.11.0 to 2.11.3 | 57,856 | `bac634fdea348df1fb1550575321b1a2c8f5f0d6121684a7b5612593171edc1f` |
| 2.1.0 to 2.10.0 | 56,320 | `c021a9bd69d2e5cff2d59c9582e6534da6199bd51e09e24d16d92ab9c2a68f63` |

**Sharp Textures.** `AC-Rogue-Sharp-Textures.asi` comes from one short file, [`nitidez.c`](nitidez.c). When the game starts it waits for Direct3D, changes one entry in its table of functions, and from then on asks for 16x filtering in the textures of the world. It reads its `.ini`, writes its `.log`, and uses only `KERNEL32` and `msvcrt`. It has nothing to connect to the internet with.

Changing a function while a game runs is also what some harmful programs do, and that may be why it is flagged. We don't know it for certain, and we won't disguise either of the two files to make the warnings go away. If the review asks for a change, it will be made in the source, where you can read it. Both sources stay here so that anybody can review them.

It has not changed since revision 29. For both, the file built from today's source is the same, byte by byte.

## Check the files yourself

**1. That you have ours.** In PowerShell, `Get-FileHash .\plugins\AC-Rogue-Cheats.asi`. The packages of Nexus Mods bring a `SHA256SUMS.txt`, and so does each release of GitHub. Those of R38:

```
c113ce61274a5bd74b7dfbaf3a273a9af273d05e36b64b4e0a687448d72d9214  RogueOverhaul-Setup.exe
c4248c3cf49f2647d15a32d546cd30bfb5f572e5c95c80e62b0389baf8920d68  dinput8.dll
d2cec5e933b27c0168d31b8f749fcd0a279588593f0c18efae101f80a9923166  AC-Rogue-Cheats.asi
4207e1c306e0bd5612f17382aabd91d675dc224abb624a56ce1f9c294374f816  AC-Rogue-Menu-Background.asi
b9dd849bd5a1ac01a70f9ab6009c9ae14667101ad462af7b68d45f5ef1c010e2  AC-Rogue-Compatibility.asi
df3dfb95eaac8b1ee10772c2bea9cb2625047665b0f806888089ecbbe4093c7c  AC-Rogue-Controller.asi
805b30615d38486461cc2f7ecee873df91bafa099d2e1b6da4dcb200b226d87f  AC.Rogue.PatchFix.asi
```

The same fingerprint means that it is the file we published. It doesn't mean, by itself, that a file is safe.

**2. That ours comes from the source.** On Ubuntu 24.04, or WSL:

```sh
sudo apt install gcc-mingw-w64-x86-64 g++-mingw-w64-x86-64 libz-mingw-w64-dev
sh plugins/compila.sh      # debug menu, map and HUD
sh compila.sh /tmp/check   # compatibility, pointer, sharp textures and Templar outfit
sh launcher/compila.sh     # the launcher
```

| File | Source | Gives the same bytes |
| --- | --- | --- |
| `RogueOverhaul-Setup.exe` | [`launcher/`](launcher) | Yes, checked by the [Release](.github/workflows/release.yml) action |
| `AC-Rogue-Cheats.asi` | [`plugins/gen/`](plugins/gen) | Yes |
| `AC-Rogue-Menu-Background.asi` | [`plugins/fondo/`](plugins/fondo) | Yes |
| `AC-Rogue-Compatibility.asi` | [`compat.c`](compat.c) | Yes |
| `AC-Rogue-Menu-Pointer.asi`, withdrawn | [`puntero.c`](puntero.c) | Yes |
| `AC-Rogue-Sharp-Textures.asi`, withdrawn | [`nitidez.c`](nitidez.c) | Yes |
| `AC-Rogue-Templar-Outfit.asi` | [`traje/`](traje) | Yes |
| `AC-Rogue-Controller.asi` | [`mando.c`](mando.c) | Not compared |
| `AC-Rogue-Red-Blades.asi`, only in its own file | [`hojas/hojas.c`](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/blob/v2.11.2/hojas/hojas.c), of 2.11 | Not compared |
| `AC.Rogue.PatchFix.asi` | [PatchFix](https://github.com/playday3008/PatchFix), by PlayDay, with [our change](menus-panoramicos.patch) | Not compared |
| `dinput8.dll` | [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader), by ThirteenAG | It is his file, unchanged |

**3. What they do.** None of our plugins connects to the internet, runs commands or starts with Windows. The debug menu listens on a pipe of your own PC, closed to other computers, so that the Rogue Overhaul app can switch its options. The launcher does connect: to GitHub, for new versions, whose SHA-256 it checks before opening them, and to Nexus Mods, for the main picture of the mods in its list.

## If your antivirus takes a file away

1. Leave it there while you look. The game and the other parts work without it.
2. See which file it was, in the history of your antivirus. If it is `AC-Rogue-Sharp-Textures.asi` or `AC-Rogue-Menu-Pointer.asi`, leave it out: they are withdrawn.
3. If it is another one, compare its fingerprint with the list. If it is different, delete it and download it again from Nexus Mods or from here.
4. If it is the same and you want the maker of your antivirus to look at it, send it to them: [Microsoft](https://www.microsoft.com/wdsi/filesubmission) and the others have a page for it. Then [tell us](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/issues) which antivirus and which name it gave.

Whether to use a file is always your decision. The launcher never adds exclusions or changes your antivirus.

---

## Español

Qué lleva cada descarga, qué dicen hoy los antivirus y cómo comprobarlo por tu cuenta. Para la **2.12.1 R38**. Los motores se consultaron entre el 31 de diciembre de 2026 y el 2 de enero de 2027.

**En corto**
- Nexus Mods es para copiar a mano: sin instalador ni programas que abrir. El launcher está solo aquí, en GitHub.
- **`AC-Rogue-Sharp-Textures.asi` está retirado por ahora.** En VirusTotal lo marcan 16 de 65 motores, y Nexus Mods puso su archivo en cuarentena. Les hemos pedido una revisión manual. Desde la R36, nada de lo que publicamos lo lleva, y el launcher ni lo instala ni lo repone. Solo hacía más nítidas las texturas: lo demás funciona igual.
- **`AC-Rogue-Menu-Pointer.asi`, el puntero de los menús, también está retirado desde la R37.** Nexus Mods retuvo los tres archivos de la R37 que lo llevaban, y es la única parte que tienen esos tres y no los demás. Lo hemos retirado mientras lo revisan. Los menús usan el cursor del juego.
- No apagues tu antivirus ni añadas exclusiones de carpetas enteras.

### Qué lleva cada descarga

| Descarga | Launcher | Plugins retirados | Dónde |
| --- | --- | --- | --- |
| Standard, Light, Update, Debug menu, Visual only, Ultrawide and FPS, Red swords, Custom backgrounds | No | No | Nexus Mods |
| `Rogue-Overhaul-R38-Manual.zip`, `Rogue-Overhaul-R38-Update.zip` | No | No | GitHub |
| `Rogue-Overhaul-R38-Universal.zip`, `RogueOverhaul-Setup.exe` | Sí | No | GitHub |
| R36 | | El puntero de los menús | GitHub, como historial. Usa la R38 |
| R35 y anteriores | | **Los dos** | GitHub y los archivos antiguos de Nexus Mods, como historial. Usa la R38 |

**¿Ya los tienes?** Con el launcher de la R38, pulsa **Actualizar**: tus copias pasan a `_RogueOverhaul_backup`, fuera de las carpetas que carga el juego, el launcher te lo dice y **Deshacer último cambio** las devuelve. El puntero se reconoce por su huella: si hay un archivo con ese nombre que no publicamos nosotros, no se toca. A mano, borra de `plugins` `AC-Rogue-Menu-Pointer.asi`, `AC-Rogue-Sharp-Textures.asi` y sus `.ini`. Después no abras un launcher anterior: esos todavía los instalan.

Lo que dice VirusTotal de cada archivo está en [la tabla de arriba](#what-virustotal-says-about-each-file). Los números cambian: las texturas nítidas tenían 3 de 69 el 29 de diciembre. No decimos que esos avisos sean un error: eso le toca responderlo a cada empresa. Lo que damos es el código y la forma de comprobar que los archivos salen de él.

### Los dos retirados

**El puntero de los menús.** `AC-Rogue-Menu-Pointer.asi` sale de un solo archivo, [`puntero.c`](puntero.c). En los menús ponía la flecha justo donde está el puntero de Windows, elegía en su punta y escondía el segundo cursor. Para eso cambia dos funciones del juego en la memoria. Lee su `.ini`, escribe su `.log` y no tiene con qué conectarse a internet.

Los cinco paquetes de la R38 en Nexus Mods, el 2 de enero: ningún motor marca ninguno ([Standard](https://www.virustotal.com/gui/file/a9eb08b7ca27d33a9bbb2e9c88ec785c6b35a34dffee2167f44fa61755d4d74b)).

El 2 de enero, Nexus Mods retuvo Standard, Visual only y Update de la R37, y dejó pasar Light y el menú debug. En VirusTotal, Standard tenía 6 de 66 y Visual only 6 de 67: Avast, AVG, Avira, Bkav Pro, Cynet y WithSecure. Light no tenía ninguno. El puntero es lo que llevan los tres y no los otros dos, y Bkav les da el mismo nombre a los paquetes y al puntero. Los mismos tres archivos sin él pasaron el análisis de Nexus Mods ese mismo día. Eso lo señala, pero no podemos asegurarlo, y no decimos que los avisos sean un error.

No ha cambiado desde la revisión 29, y los archivos que lo llevaban hasta la R35 pasaron el análisis de Nexus Mods. [Las huellas de sus tres versiones](#the-two-withdrawn).

**Texturas nítidas.** `AC-Rogue-Sharp-Textures.asi` sale de un solo archivo corto, [`nitidez.c`](nitidez.c). Al abrir el juego espera a Direct3D, cambia una entrada de su tabla de funciones y desde entonces pide filtrado 16x en las texturas del mundo. Lee su `.ini`, escribe su `.log` y solo usa `KERNEL32` y `msvcrt`. No tiene con qué conectarse a internet.

Cambiar una función con el juego abierto también lo hacen algunos programas dañinos, y puede que lo marquen por eso. No lo sabemos con certeza, y no vamos a disfrazar ninguno de los dos archivos para que se callen los avisos. Si la revisión pide un cambio, se hará en el código, donde puedes leerlo. El código de los dos sigue aquí para que cualquiera pueda revisarlo. No ha cambiado desde la revisión 29, y lo que se compila hoy de los dos es igual byte a byte.

### Compruébalo tú

1. **Que tienes el nuestro.** En PowerShell, `Get-FileHash .\plugins\AC-Rogue-Cheats.asi`, y compara con [la lista](#check-the-files-yourself) o con el `SHA256SUMS.txt` de tu descarga. Que coincida significa que es el archivo que publicamos. Por sí solo no significa que sea seguro.
2. **Que el nuestro sale del código.** Las órdenes y la tabla de arriba dicen de dónde sale cada archivo y cuáles se han comparado.
3. **Qué hacen.** Ninguno de nuestros complementos se conecta a internet, ejecuta comandos ni arranca con Windows. El launcher sí se conecta: a GitHub, para las versiones nuevas, y a Nexus Mods, para la imagen de los mods de su lista.

### Si tu antivirus se lleva un archivo

1. Déjalo donde está mientras miras. El juego y las demás partes funcionan sin él.
2. Mira cuál fue, en el historial de tu antivirus. Si es `AC-Rogue-Sharp-Textures.asi` o `AC-Rogue-Menu-Pointer.asi`, déjalo fuera: están retirados.
3. Si es otro, compara su huella con la lista. Si es distinta, bórralo y descárgalo otra vez de Nexus Mods o de aquí.
4. Si es la misma y quieres que lo mire la empresa de tu antivirus, envíaselo: [Microsoft](https://www.microsoft.com/wdsi/filesubmission) y las demás tienen una página para eso. Y [cuéntanos](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/issues) qué antivirus fue y qué nombre le dio.

Usar o no un archivo lo decides siempre tú. El launcher nunca añade exclusiones ni cambia tu antivirus.
