[Rogue Overhaul](README.md) | [Español](#español) | [12 languages](docs/install.md)

# Installation

**Before you start:** close the game, and keep a copy of your saves. You need Assassin's Creed Rogue for PC (Steam or Ubisoft Connect) and 64-bit Windows 10 or 11.

## With the launcher

1. Open `RogueOverhaul-Setup.exe` and press **Install**. If it doesn't find your game, press **Change** and choose the folder with `ACC.exe`.
2. Press **Play**. **F1**, or **Back + Start** on a controller, opens the debug menu.

You can do all of it [with a controller](CONTROLS.md#the-launcher).

## By hand

1. Extract `Rogue-Overhaul-R38-Manual.zip`.
2. Copy `dinput8.dll` and the whole `plugins` folder next to `ACC.exe`. Nothing else has to run.

## Updating

- **With the launcher, from any version:** press **Update**. Your settings stay.
- **By hand, from R30 to R37:** close the game, extract `Rogue-Overhaul-R38-Update.zip` and copy what is inside next to `ACC.exe`, replacing. It has no settings files, so yours are kept. Then delete `AC-Rogue-Menu-Pointer.asi`, `AC-Rogue-Sharp-Textures.asi` and their `.ini` from `plugins`, if they are there.
- **By hand, from an older version:** delete first the files of `plugins` that start with `AC-Rogue` or `AC.Rogue`, and use the Manual package. If you had the Templar outfit on, set `Enabled = 0` in its `.ini` and start the game once before deleting it.

Don't open the launcher of an older revision afterwards: it may put its own files back.

## Taking it off

- **Launcher:** press **Uninstall**. What it takes away is kept in `_RogueOverhaul_backup`.
- **By hand:** delete `dinput8.dll` and the files of `plugins` that start with `AC-Rogue` or `AC.Rogue`. If you use other `.asi` mods, leave `dinput8.dll`: they need it.

Your saves are not touched in either case.

## Checking the download

Each release has `SHA256SUMS.txt`, and each package has a `MANIFEST.json` with the version, size and SHA-256 of every file. In PowerShell: `Get-FileHash .\RogueOverhaul-Setup.exe`.

---

## Español

**Antes de empezar:** cierra el juego y guarda una copia de tus partidas. Necesitas Assassin's Creed Rogue para PC (Steam o Ubisoft Connect) y Windows 10 u 11 de 64 bits.

**Con el launcher:** abre `RogueOverhaul-Setup.exe` y pulsa **Instalar**. Si no encuentra el juego, pulsa **Cambiar** y elige la carpeta con `ACC.exe`. Después, **Iniciar partida**. **F1**, o **Back + Start**, abre el menú debug.

**A mano:** extrae `Rogue-Overhaul-R38-Manual.zip` y copia `dinput8.dll` y la carpeta `plugins` entera junto a `ACC.exe`.

**Actualizar**
- Con el launcher, desde cualquier versión: **Actualizar**. Tus ajustes se quedan.
- A mano, desde la R30 a la R37: copia encima `Rogue-Overhaul-R38-Update.zip`. No trae ajustes, así que los tuyos se conservan. Después borra de `plugins`, si están, `AC-Rogue-Menu-Pointer.asi`, `AC-Rogue-Sharp-Textures.asi` y sus `.ini`.
- A mano, desde una anterior: borra antes los archivos de `plugins` que empiezan por `AC-Rogue` o `AC.Rogue` y usa el paquete Manual. Si tenías el traje templario, pon `Enabled = 0` en su `.ini` y abre el juego una vez antes de borrarlo.

Después no abras el launcher de una revisión anterior: puede volver a poner sus archivos.

**Quitarlo:** en el launcher, **Desinstalar**. A mano, borra `dinput8.dll` y los archivos de `plugins` que empiezan por `AC-Rogue` o `AC.Rogue`. Si usas otros mods `.asi`, deja `dinput8.dll`. Tus partidas no se tocan.
