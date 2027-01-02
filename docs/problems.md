# Known problems and what has been tested

[English](#english) | [Español](#español) | [Rogue Overhaul](../README.md)

**Game**: seen while playing. **Simulated**: tests on Wine, without the game. **Pending**: written and tested apart, not seen in the game yet.

## English

| What | Status in revision 38 | Evidence |
| --- | --- | --- |
| The ship stopped in a mission, before its last battle, until the hood was turned off (one report) | Mitigated, that mission pending | We haven't repeated it, and nobody has played that mission with R38 yet. The log showed that, with the hood on Auto, the mod took his hands to it a second after taking the helm. Game, on 2 January: some five minutes sailing, and the mod did nothing with the hood or the neckerchief at the helm. All modes: simulated |
| Attacks on civilians, above all when landing | New | Game, on 2 January, in Full: next to a civilian, "Assassinate" no longer shows and "Steal" still does; soldiers as always. Smart, aiming a pistol at one, and landing on one with the button held: simulated. Smart and While climbing are experimental. Explosions and darts can still reach them |
| Crouch with A or X got in the way while running or after a jump, and your own crouch button | Corrected, new | Simulated. With a real controller: pending |
| Everybody brought by the menu fought like a line soldier with sword and pistol | Corrected | Game, on 2 January: brutes with their axe on both sides, gunners with their musket. The log of the game gives each one his own class. The other characters, one by one: simulated |
| The game closed on the way to the main menu, at `ACC.exe+919F7E`, with five people brought by the menu still around | Cause not confirmed | Once, in the menus of the game itself. In the next game, after **Everyone leaves**, it went back well. Until it is known, use it before leaving |
| The look of the Morrigan | New | Game: sails, figureheads and wheels, changed from land with no restart. Not every one of them has been looked at |
| DualSense without other programs | New | Game: by cable and by Bluetooth. Every press that was made reached the game |
| No sound, or a loading that never ends, after plugging a DualSense by cable with the game open | Open | It is the sound engine of the game, when Windows finds a new sound card. Plug it in before opening the game |
| The sword that a mission left without giving back, and up to five knives | New | Game, on 1 January |
| DualShock 4, adaptive triggers in the game, mission zones on the map, Eagle Vision colours | New, pending | Simulated, or compared with the game's own shaders. The triggers were felt on a real DualSense with a test program |
| The game closed two seconds after opening, at `ACC.exe+6E077C`, with the HDR of Windows and Auto HDR on | Corrected | Game: three closes in a row before, and none in four sessions at 4K after it, one of 1 h 26 min. The log says that Direct3D refused the picture twice in each one, and that the game went on. If the colours look odd to you with HDR, tell us |
| On Steam, the dark Templar map doesn't show, and the colours of the resources in the menu don't match the rest (one report) | Open | The map works on our PC and it hasn't been repeated. We need the `AC-Rogue-Menu-Background.log` of a game where it happens |
| Your own keys and buttons for the hood and the neckerchief | New | Game, on 31 December: H and J worked, new keys were chosen in the menu and answered at once. The menu also took a button of the controller. Simulated: holding the D-pad, the wheel and the buttons of the mouse, and two or three buttons together |
| Your own pictures for the menu, fitted to the screen | New | Simulated: more than 20 pictures of every kind and shape, in the launcher. Seen in the menu of the game: pending |
| The launcher with a controller | New | Simulated: 11 checks, with Xbox, PlayStation and Switch buttons. A real one: pending |
| The game stopped in the middle of the campaign, with no message (one report, revision 33, after 34 minutes) | Cause not confirmed | No error of the game, of the mod or of Windows was left, and the launcher, a separate program, stopped at the same moment. That points to the whole PC. New logs were added: the four last ones are kept, the memory is written every minute, and the launcher says if Windows was started again since |
| Loading the pistols at x1.5, x2 or x3 went back to normal halfway, or did nothing | Corrected | Game: with the button, by itself after the last shot, crouched and with an enemy in front, until both pistols are loaded. Walking or running, the game itself stops the loading, at any speed. With the keyboard: simulated |
| The neckerchief went up with every shot | Corrected | Game. The smoke of the pistols counted as gas |
| The hood and the neckerchief go up when he crouches, runs, fights or is seen | Improved | Game. In smoke or gas, and with "enemies near": simulated |
| Getting up while standing still, he kept the crouched pose until he moved | Corrected with a controller | Game: twice in a row. He takes a very short step by himself. With the keyboard, he still waits for your next step |
| Hood or neckerchief in restricted areas | Not possible yet | It has not been found how the game marks them |
| The neckerchief stayed over his face in scenes | Corrected | Game: a scene played with it on before. The game leaves the order for when he moves again, so now the mod takes it off at once |
| No ponytail, in scenes and after being somebody else | Corrected | Game: after changing looks and clothes. In a scene, simulated: pending |
| Red blades missing after a scene | Corrected, pending | They waited 8 to 18 s, until he walked. Now one second. Simulated with the times of a real session |
| Shay with the clothes of Haytham and others | New | Game: 30 outfits, with his own face and hair. The women's are narrow on him. Liam's hood, the Assassin's coat and the soldiers' hats were corrected afterwards: simulated, and Jack Weeks's hat in the game. In a scene: pending |
| Closes on starting with ReShade and the Ubisoft overlay | Corrected | Game. [Details](crash-reshade-ubisoft.md) |
| The health bars stay white from the seventh piece on (Shay with upgrades, and the Morrigan) | Corrected, pending | The mod only painted six. Not seen with every upgrade yet |
| The debug menu changed another option, or lost presses | Corrected | Simulated: 292 diagonals, every setting and switch. The menu itself, in the game |
| Your own menu background | New | Simulated in 16:9, 21:9 and 32:9. The new default one, in the game at 21:9 |
| Starting on Ubisoft Connect, copying Standard by hand | Works | A player whose game closed with earlier versions confirmed it with revision 33. Installing with the launcher on that PC, and a long campaign: pending |
| Steam | This build has not been played there yet | It has the same parts. The place where it draws was found in both known `ACC.exe` |
| "Always on" hood: his hands still go to it when going aboard | Corrected, pending | The mod took it down for a moment in short scenes. If the game itself plays the gesture, it can still be seen |
| The Templar outfit is not in Equipment | It is how it works | It takes the place of Shay's Assassin outfit, the one he starts the game with: wear that one. Only in Experimental and in its own package, off until `Enabled = 1` in `AC-Rogue-Templar-Outfit.ini` |
| `AC5_HoodToggle` or `ACRogue_CrouchToggle` together with this mod | The launcher warns | They do the same things. Not tried together in the game |
| Community Rewards Items Unlocked logs a fault while it starts | Not ours | The game goes on. The mod no longer counts it as a start that failed |
| A crash at `ACC.exe+55Exxx` while loading | Usually the save | It also happened without the mod. The launcher restores a copy that worked |
| 16:9, 16:10, 32:9, other cards, Windows 10, Switch Pro | Simulated or pending | Only played at 2560x1080 on Windows 11, with DualSense and Xbox controllers |
| Climbing anything, the Templar outfit | Experimental | |
| `AC-Rogue-Sharp-Textures.asi`: 16 of 65 engines flag it, and Nexus Mods put its file in quarantine | Withdrawn in R36 | [What it does, and why](../ANTIVIRUS.md). No download carries it, and the launcher no longer installs it: simulated. The rest works without it |
| `AC-Rogue-Menu-Pointer.asi`: Nexus Mods held the three files of R37 that carried it | Withdrawn in R37 | [What we know](../ANTIVIRUS.md). The menus use the cursor of the game, so on a wide screen the arrow and what it selects can be a few pixels apart, and the Windows cursor can show too. The launcher moves the old one to the backup: simulated |

## Español

| Qué | Estado en la revisión 38 | Prueba |
| --- | --- | --- |
| El barco se paró en una misión, antes de su última batalla, hasta apagar la capucha (un aviso) | Mitigado, esa misión por ver | Aquí no se ha repetido, y nadie ha jugado aún esa misión con la R38. El registro enseñaba que, con la capucha en Auto, el mod le llevaba las manos a ella un segundo después de coger el timón. Juego, el 2 de enero: unos cinco minutos navegando, y el mod no hizo nada con la capucha ni la pañoleta al timón. Todos los modos: simulado |
| Ataques a civiles, sobre todo al caer | Nuevo | Juego, el 2 de enero, en Completa: junto a un civil ya no sale «Asesinar» y sí «Robar»; los soldados, como siempre. Inteligente, apuntar con la pistola a uno y caer sobre uno con el botón mantenido: simulado. Inteligente y Al trepar son experimentales. Las explosiones y los dardos todavía pueden alcanzarlos |
| Agacharse con A o X estorbaba al correr o después de un salto, y tu propio botón de agacharse | Corregido, nuevo | Simulado. Con un mando de verdad: por ver |
| `AC-Rogue-Sharp-Textures.asi`: lo marcan 16 de 65 motores, y Nexus Mods puso su archivo en cuarentena | Retirado en la R36 | [Qué hace y por qué](../ANTIVIRUS.md#español). Ninguna descarga lo lleva, y el launcher ya no lo instala: simulado. Lo demás funciona sin él |
| `AC-Rogue-Menu-Pointer.asi`: Nexus Mods retuvo los tres archivos de la R37 que lo llevaban | Retirado en la R37 | [Lo que sabemos](../ANTIVIRUS.md#español). Los menús usan el cursor del juego: en pantalla ancha, la flecha y lo que elige pueden quedar a unos píxeles, y puede verse también el cursor de Windows. El launcher aparta el antiguo al respaldo: simulado |
| El juego se cerraba a los dos segundos de abrirlo, en `ACC.exe+6E077C`, con el HDR y el HDR automático de Windows | Corregido | En el juego: tres cierres seguidos antes, y ninguno en cuatro sesiones a 4K después, una de 1 h 26 min. El registro dice que Direct3D negó la imagen dos veces en cada una y que el juego siguió. Si con HDR ves raros los colores, cuéntalo |
| En Steam no sale el mapa templario oscuro, y los colores de los recursos del menú no casan (un informe) | Abierto | En nuestro PC el mapa funciona y no se ha podido repetir. Hace falta el `AC-Rogue-Menu-Background.log` de una partida donde pase |
| Tus teclas y botones para la capucha y la pañoleta | Nuevo | Juego, el 31 de diciembre: H y J funcionaron, y las teclas nuevas elegidas en el menú respondieron al momento. El menú también tomó un botón del mando. Simulado: mantener la cruceta, la rueda y los botones del ratón, y dos o tres botones a la vez |
| Tus imágenes del menú, ajustadas a la pantalla | Nuevo | Simulado: más de 20 imágenes de todo tipo y forma, en el launcher. Visto en el menú del juego: pendiente |
| El launcher con mando | Nuevo | Simulado: 11 comprobaciones, con botones de Xbox, PlayStation y Switch. Uno real: por ver |
| El juego se detuvo en plena campaña, sin mensaje (un informe, revisión 33, a los 34 minutos) | Causa sin confirmar | No quedó ningún error del juego, del mod ni de Windows, y el launcher, que es un programa aparte, se detuvo en el mismo momento. Eso apunta al equipo entero. Hay registros nuevos: se guardan los cuatro últimos, se anota la memoria cada minuto, y el launcher dice si Windows arrancó después |
| La recarga a x1,5, x2 o x3 volvía a la normal a la mitad, o no hacía nada | Corregido | En el juego: con el botón, sola tras el último disparo, agachado y con un enemigo delante, hasta que están las dos pistolas. Andando o corriendo es el propio juego el que corta la recarga, a cualquier velocidad. Con el teclado: simulado |
| La pañoleta subía con cada disparo | Corregido | En el juego. El humo de las pistolas contaba como gas |
| La capucha y la pañoleta se ponen al agacharse, correr, pelear o ser visto | Mejorado | En el juego. En humo o gas, y con «enemigos cerca»: simulado |
| Al levantarse sin moverse, conservaba la postura agachada hasta moverse | Corregido con mando | En el juego: dos veces seguidas. Da él solo un paso muy corto. Con teclado, aún espera a tu siguiente paso |
| Capucha o pañoleta en zonas restringidas | Aún no es posible | No se ha encontrado cómo las marca el juego |
| La pañoleta seguía en la cara durante las escenas | Corregido | En el juego: una escena, con la pañoleta puesta antes. El juego deja la orden para cuando vuelva a moverse, así que ahora el mod la quita al instante |
| Sin coleta, en escenas y tras llevar otro aspecto | Corregido | En el juego: tras cambiar de aspecto y de ropa. En una escena, simulado: por ver |
| Espadas rojas que faltan tras una escena | Corregido, por ver | Esperaban de 8 a 18 s, hasta que caminaba. Ahora, un segundo. Simulado con los tiempos de una sesión real |
| Shay con la ropa de Haytham y otros | Nuevo | En el juego: 30 ropas, con su rostro y su pelo. Las de mujer le quedan estrechas. La capucha de Liam, el abrigo del Asesino y los sombreros de soldado se corrigieron después: simulado, y el de Jack Weeks en el juego. En una escena: por ver |
| Se cierra al arrancar con ReShade y el overlay de Ubisoft | Corregido | En el juego. [Detalles](crash-reshade-ubisoft.md) |
| Las barras de salud quedan blancas desde el séptimo trozo (Shay con mejoras, y el Morrigan) | Corregido, por ver | El mod solo pintaba seis. Aún no visto con todas las mejoras |
| El menú debug cambiaba otra opción o perdía pulsaciones | Corregido | Simulado: 292 diagonales, cada ajuste y cada interruptor. El menú en sí, en el juego |
| Tu propio fondo del menú | Nuevo | Simulado en 16:9, 21:9 y 32:9. El nuevo predeterminado, en el juego a 21:9 |
| Arrancar en Ubisoft Connect, copiando Standard a mano | Funciona | Lo confirmó con la revisión 33 un jugador al que las anteriores se le cerraban. Instalarlo ahí con el launcher, y una campaña larga: por ver |
| Steam | Esta compilación aún no se ha jugado ahí | Lleva las mismas partes. El sitio donde dibuja se encontró en los dos `ACC.exe` conocidos |
| Capucha «siempre»: las manos van a ella al abordar | Corregido, por ver | El mod la bajaba un momento en escenas cortas. Si el gesto lo hace el propio juego, aún puede verse |
| El traje templario no sale en Equipamiento | Funciona así | Ocupa el lugar del traje de Asesino de Shay, el que lleva al empezar: ponte ese. Solo en Experimental y en su propio paquete, apagado hasta `Enabled = 1` en `AC-Rogue-Templar-Outfit.ini` |
| `AC5_HoodToggle` o `ACRogue_CrouchToggle` junto a este mod | El launcher avisa | Hacen lo mismo. No probados juntos en el juego |
| Community Rewards Items Unlocked anota un fallo al arrancar | No es nuestro | El juego sigue. El mod ya no lo cuenta como arranque fallido |
| Cierre en `ACC.exe+55Exxx` al cargar | Suele ser la partida | También pasó sin el mod. El launcher repone una copia que funcionó |
| 16:9, 16:10, 32:9, otras gráficas, Windows 10, Switch Pro | Simulado o por ver | Solo jugado a 2560x1080 en Windows 11, con DualSense y mando de Xbox |
| Escalar cualquier cosa, traje templario | Experimental | |
