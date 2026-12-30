# Choose the Pawn API

Start a new component with `#include <open.mp>`. The server API and the rendering client are separate choices. An open.mp gamemode can still use a standard SA-MP client. Keep one 640×448 layout and test the same coordinates on multiple screens.

## Select the target

- For an existing project, follow the entry file, resolved includes and compiler. Check `scripts/analyze_project.py` for `api_hint`, `api_headers` and `viewer_override`. A wrapper named `a_samp.inc` may include open.mp. Inspect it before deciding.
- Use [open.mp shop](../examples/shop/shop.pwn) and [its layout](../examples/shop/shop_ui.inc) for default output. For a legacy project or explicit SA-MP request, use the [legacy entry](../examples/samp/shop.pwn) with [its own layout](../examples/samp/shop_ui.inc). Never include both layouts in one mode.
- Compile with the intended headers and their normal diagnostics. Do not define `SAMP_COMPAT`, `MIXED_SPELLINGS` or warning pragmas just to silence errors. Keep the host project's own documented options when integrating. The compiler checker fails on warnings by default.

| Item | open.mp | Legacy SA-MP |
| --- | --- | --- |
| Header | `<open.mp>` | `<a_samp>` |
| Font | `TEXT_DRAW_FONT_1`, `TEXT_DRAW_FONT_SPRITE_DRAW`, `TEXT_DRAW_FONT_MODEL_PREVIEW` | `1`, `4`, `5` |
| Alignment | `TEXT_DRAW_ALIGN_LEFT`, `TEXT_DRAW_ALIGN_CENTRE`, `TEXT_DRAW_ALIGN_RIGHT` | `1`, `2`, `3` |
| Colours | `TextDrawColour`, `TextDrawBoxColour`, `TextDrawBackgroundColour` | Corresponding names ending in `Color` |
| Vehicle preview | `TextDrawSetPreviewVehicleColours` on current compilers | `TextDrawSetPreviewVehCol` |
| Label format | Native format string and typed arguments | Format into a bounded buffer first |
| Change position | `TextDrawSetPos` or `PlayerTextDrawSetPos`, then show again | Recreate the affected handle, restoring style and order |
| Death callback | `OnPlayerDeath(playerid, killerid, WEAPON:reason)` | Untagged `reason` |

The player equivalents use `PlayerTextDraw` and a leading `playerid`. Player creation is `CreatePlayerTextDraw`. Check the project's [TextDraw declarations](https://github.com/openmultiplayer/omp-stdlib/blob/716125e/omp_textdraw.inc) for exact signatures. The long alias declarations require a compiler with `__namemax > 31`.

## Choose between a shared string, a viewer override and a PTD

A driver-specific fare on a shared label can use a viewer override. [The runnable preview](../examples/openmp/viewer.pwn) shows two fares and one fallback. Apply this order in the gamemode.

```pawn
// @ui Fare | scope=global | text=per viewer | source=order | refresh=after show and fare changes
TextDrawShowForPlayer(playerid, Fare);
TextDrawSetStringForPlayer(Fare, playerid, "FARE %02d   $%d", orderid, amount);
```

The handle comes **first** in `TextDrawSetStringForPlayer`. This operation does not allocate another TD. `TextDrawGetString` still reads the shared string. The override disappears on a fresh show or global string update. Store the driver's fare separately and reapply it when necessary. Use a PTD when the geometry, font, colour, click policy or model varies by player. Legacy SA-MP requires a PTD for a personal label.

## Verify the viewer

```powershell
python -B scripts/lab.py examples/openmp/viewer.pwn --pawn-mode replay --player-id 7 --hover-target Fare -o review/driver7.png --strict
python -B scripts/lab.py examples/openmp/viewer.pwn --pawn-mode replay --player-id 8 -o review/driver8.png --strict
python -B scripts/render_matrix.py examples/openmp/viewer.pwn --pawn-mode replay --player-id 9 --out review/fallback --strict
```

Player 7 sees $1280, player 8 sees $3888, and player 9 sees `NO FARE`. Inspect `pawn.queries` for getter results and `pawn.selection` for cursor state. The default `layout` mode previews creation snippets without requiring a show. The `replay` mode expects an ordered sequence of direct native calls. Pass concrete values and freeze branches first. No handlers, includes, timers or gamemode logic run during the replay.

## Export and compile

```powershell
python -B scripts/lab.py review/scene.json --export-pawn global -o review/global.inc
python -B scripts/lab.py review/scene.json --export-pawn player --api samp -o review/legacy-player.inc
```

Each export writes one pool. Split mixed scenes by ownership or keep the original two-array layout. Exported files contain setup helpers. Include them from an entry file and exercise creation, show and cleanup in the build. Compile the target entry rather than the include alone. For scriptable checks, use [the compiler guide](integration.md) and [verification matrix](verification.md).
