[Rogue Overhaul](README.md) | [Español](#español)

# Compatibility

What has been seen working, and what hasn't been tried. "In the game" means played; "simulated" means tested on Wine with a stand-in game.

| | R35 to R38 |
| --- | --- |
| Windows 11, Ubisoft Connect | In the game |
| Windows 10 | Not tried by us |
| Steam | This revision hasn't been played there by us. A player uses the mod on Steam; two things don't look right for him, below |
| 3840x2160, Windows HDR and Auto HDR on | In the game |
| 2560x1080 | In the game, up to R34 |
| 1920x1080, 16:10, 32:9 | Simulated |
| NVIDIA RTX 5060 Ti | In the game |
| AMD, Intel | Not tried by us |
| DualSense and Xbox controllers, in the game | In the game |
| DualShock 4, adaptive triggers in the game | Simulated. [Controllers](docs/controllers.md) |
| Controller in the launcher | Simulated |
| Linux and Steam Deck | [Not played yet](docs/linux.md) |

**`ACC.exe`:** it isn't changed, and there is more than one version of it. The mod looks for what it needs inside yours. If it doesn't find something, that part stays off and the log says so.

**HDR:** the protection of the start gives the game one picture in a plain format when Direct3D refuses the one it asked for. If the colours look washed out or too dark with HDR on, tell us, with a picture. To switch it off: `ScreenGuard = 0` under `[Compatibility]` in `plugins\AC-Rogue-Compatibility.ini`.

**Open on Steam:** a player reports that the dark Templar map doesn't show and that the colours of the resources in the menu don't match the rest. The map works on our PC and we haven't been able to repeat it. If it happens to you, `AC-Rogue-Menu-Background.log`, from `plugins`, is what we need.

**Other mods:** anything that uses `.asi` files can share `dinput8.dll`. ReShade and the overlay of Ubisoft Connect work together with this one.

---

## Español

| | R35 a R38 |
| --- | --- |
| Windows 11, Ubisoft Connect | En el juego |
| Windows 10 | No lo hemos probado |
| Steam | No hemos jugado esta revisión ahí. Un jugador usa el mod en Steam; dos cosas no se le ven bien, abajo |
| 3840x2160, con HDR y HDR automático de Windows | En el juego |
| 2560x1080 | En el juego, hasta la R34 |
| 1920x1080, 16:10, 32:9 | Simulado |
| NVIDIA RTX 5060 Ti | En el juego |
| AMD, Intel | No lo hemos probado |
| DualSense y mandos de Xbox, en el juego | En el juego |
| DualShock 4, gatillos adaptativos en el juego | Simulado. [Mandos](docs/controllers.md#español) |
| Mando en el launcher | Simulado |
| Linux y Steam Deck | [Sin jugar todavía](docs/linux.md) |

**HDR:** si con HDR los colores se ven lavados u oscuros, cuéntalo con una imagen. Para apagar la protección: `ScreenGuard = 0` en `[Compatibility]`, dentro de `plugins\AC-Rogue-Compatibility.ini`.

**Abierto en Steam:** a un jugador no le sale el mapa templario oscuro, y los colores de los recursos del menú no le casan con lo demás. En nuestro PC el mapa funciona y no hemos podido repetirlo. Si te pasa, nos hace falta `AC-Rogue-Menu-Background.log`, de `plugins`.
