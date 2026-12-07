<img width="1022" height="766" alt="image" src="https://github.com/user-attachments/assets/35edbb25-9f9f-4418-8afd-49f1384231ee" />

# Assault Cube Internal Cheat

An internal (injected DLL) training project for **AssaultCube 1.3.0.2**, written in C++20 with a Direct3D 9 + ImGui overlay.

## Features

- **ESP**: boxes, names and health. Boxes turn grey when the player is behind a wall.
- **Line ESP**: lines to each player, coloured by team.
- **Radar**: rotating top-down view with a view cone. Out-of-range players are pinned to the edge.
- **Aimbot**: hold right mouse button to snap to the visible enemy nearest your crosshair.
- **Triggerbot**: fires automatically while an enemy is under the crosshair.
- **No recoil / knockback**, **no spread**, **rapid fire**, **fullbright**

Visibility uses the game's own line-of-sight trace (`raycubelos`). Code patches check the original bytes before writing and are restored on unload.

## Controls

| Key | Action |
|---|---|
| `INSERT` | Toggle menu |
| `END` | Unload |
| `RMB` (hold) | Aimbot |

## Structure

```
src/
├── main.cpp       # Entry point and main loop
├── game.*         # Game state and helpers
├── structs.*      # Reversed structs and offsets
├── patch.h        # Byte patching with verify/restore
├── overlay.*      # D3D9 overlay window
├── gui.* menu.*   # ImGui rendering and menu
└── features/      # aimbot, esp, line_esp, radar, triggerbot,
                   # rapid_fire, no_recoil, no_spread, fullbright
```

All addresses and struct offsets are in `src/structs.h`.

## Known limitations

- Features run on their own thread, not the game's, so they can race with the game during map loads.
- Weapon stats are shared by weapon type, so bots holding the same weapon also lose recoil.

## Credits

- [Dear ImGui](https://github.com/ocornut/imgui)
