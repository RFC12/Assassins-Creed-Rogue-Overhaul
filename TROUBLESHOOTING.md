[Rogue Overhaul](README.md) | [Español](#español) | [Everything known, and what was tested](docs/problems.md)

# Troubleshooting

| What happens | What to do |
| --- | --- |
| The game closes two seconds after opening | Update to R38. If it goes on, press **Create report** in the launcher |
| It closes on loading a save | **Test without the mod**. If it also closes, the save or the game files are the cause: verify them in Steam or Ubisoft Connect, or choose another copy in **Back up saves** |
| F1 does nothing | Check that `dinput8.dll` is next to `ACC.exe` and `AC-Rogue-Cheats.asi` in `plugins`. In the launcher: **Repair** |
| The map or the menus look like the original | **Repair**. Then check **Map style** in Options |
| A file is gone from `plugins` | The antivirus may have taken it. [How to check it first](ANTIVIRUS.md) |
| Colours look odd with HDR | [What to try](COMPATIBILITY.md) |
| It works, but an older version is installed | Don't open an old launcher. Open the one of R38 and press **Update** |
| No sound, or a loading that never ends, after plugging a DualSense by cable | Plug it in before you open the game, or use it by Bluetooth. The sound engine the game uses can stop when Windows finds a new sound card |

**Reporting it.** Open an [issue](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/issues) or write on [Nexus Mods](https://www.nexusmods.com/assassinscreedrogue/mods/502?tab=bugs) with: Steam or Ubisoft Connect, the version, launcher or by hand, and the file of **Create report**. By hand, these logs from `plugins`: `AC-Rogue-Cheats.log`, `AC-Rogue-Startup.log`, `AC-Rogue-Compatibility.log`, `AC-Rogue-Menu-Background.log` and `AC.Rogue.PatchFix.log`. Have a look before sending them: they are plain text.

---

## Español

| Qué pasa | Qué hacer |
| --- | --- |
| El juego se cierra a los dos segundos de abrirlo | Actualiza a la R38. Si sigue, pulsa **Crear informe** en el launcher |
| Se cierra al cargar una partida | **Probar sin mod**. Si también se cierra, la causa es la partida o los archivos del juego: verifícalos en Steam o Ubisoft Connect, o elige otra copia en **Respaldar partidas** |
| F1 no hace nada | Mira que `dinput8.dll` esté junto a `ACC.exe` y `AC-Rogue-Cheats.asi` en `plugins`. En el launcher: **Reparar** |
| El mapa o los menús salen como en el original | **Reparar**. Después mira **Estilo del mapa** en Opciones |
| Falta un archivo en `plugins` | Puede habérselo llevado el antivirus. [Cómo comprobarlo antes](ANTIVIRUS.md#español) |
| Hay una versión vieja instalada | No abras un launcher antiguo. Abre el de la R38 y pulsa **Actualizar** |
| Sin sonido, o una carga que no acaba, tras enchufar un DualSense por cable | Enchúfalo antes de abrir el juego, o úsalo por Bluetooth. El motor de sonido que usa el juego puede pararse cuando Windows encuentra otra tarjeta de sonido |
