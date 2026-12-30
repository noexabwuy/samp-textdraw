# Project analysis and SA-MP budgets

Both commands use the Python 3.10+ standard library. Run them from the skill root. By default they write UTF-8 JSON to stdout. To save the result, add `--out path.json` and use an existing directory. Run `--help` for all options. Analysis requires no compiler, server, or game.

The project report includes api_hint and api_headers. Follow includes to identify compatibility wrappers. The viewer_override group tracks open.mp string changes on one global handle. Such an override consumes no additional TD slot. Check the surrounding show and hide logic before relying on it.

## Find integration points

```powershell
$project = Read-Host "Path to your server project"
python scripts/analyze_project.py "$project" --entry gamemodes/main.pwn --focus Inventory --limit 3
```

- Pass the project directory. With `--entry`, the script starts at the selected file and follows explicit `#include` and `#tryinclude` directives within the project. Repeat `--entry` for filterscripts loaded alongside the gamemode. Use `-I` for additional include directories relative to the project root.
- Without `--entry`, the script searches the project directory for Pawn sources. For a single input file, its parent directory becomes the root. To include sibling directories, use a common root and `--entry`.
- Inspect `file`, `line`, and `symbol` in `sites`. Check the index order in `player_storage`, which module creates and destroys objects, the click and disconnect handlers, and the `escape` branch. The `--focus` option prioritizes matching examples while keeping shared handlers in the results.
- An `ascii` result cannot distinguish encodings. Treat `cp1251?` as a guess. Check Cyrillic text, `#pragma codepage`, the definition and usage of `RusToGame`, and the build options. Avoid converting text twice. The `compiler_candidates` and `include_dirs` fields list discovered paths. Verify which ones the project uses before compiling.
- A `partial` status indicates unreadable files or unresolved includes, including conditional ones. Check paths, macros, and the actual build configuration. The scanner does not evaluate preprocessor branches. Multiline declarations, wrappers, and custom handlers may require manual inspection.

One creation call inside a loop can allocate dozens of IDs. To estimate background usage, trace the actual loops, opening conditions, and interfaces active at the same time. A count of matching lines cannot establish the budget.

## Check one screen

```powershell
python scripts/analyze_budget.py hud.report.json
python scripts/analyze_budget.py hud.report.json --background 120 18 42 3
```

Pass a complete TextDrawLab `*.report.json` file. The script reads `scene.layers`, including hidden layers, and cross-checks any available `counts`. Verify each layer's `scope`. Missing `scope` defaults to `global` and missing `visible` defaults to `true`. If you built the scene by hand, reconcile it with the code. Each layer represents one allocated ID.

The four `--background` values cover existing interfaces **outside the reports**. Supply them in the following order.

| Position | What to count |
|---|---|
| GLOBAL | All global TDs allocated on the server, including hidden ones and those intended for other players |
| PLAYER | All PTDs allocated for the player in question, including hidden ones |
| FONT4 | Font 4 sprites visible to this player across both pools |
| FONT5 | Font 5 models visible to this player across both pools |

Check limits in every state. Allow up to 2048 allocated global TDs and 256 PTDs per player. Per frame, use a conservative threshold of 100 visible font 4 sprites and a combined limit of 200 visible font 4 and 5 layers. Two visible objects using the same texture occupy two slots. Reaching a limit is valid and leaves zero headroom.

If background usage is unknown, omit `--background` or supply the values you know, as in `--background 120 18 "?" "?"`. Enter zeros only where you have confirmed zero usage.

## Account for overlaps and transitions

```powershell
python scripts/analyze_budget.py hud.report.json --overlap garage garage.report.json --background 100 20 60 7 --state play main - --state menu main,garage - --state closed main garage --out budget.json
```

The primary screen is `main`. Declare each additional screen with `--overlap NAME FILE`. Without `--state`, all listed screens are open at once. In each `--state NAME VISIBLE HIDDEN`, separate screen names with commas and no spaces. Use `-` for an empty list.

- Open screens use each layer's visibility from the report. Hidden screens retain all IDs after `Hide`. An omitted screen counts as destroyed or awaiting creation.
- For page changes, check the moment when both the new page and the previous page still exist. If background usage varies, use `--state-background menu 120 25 61 8` to replace all four background values for the chosen state.
- Count shared IDs once. Move shared elements into a separate report or the background. Test two snapshots of the same IDs with different text separately. If a hidden screen retains only some IDs, put those IDs in a separate group.
- Calculate usage separately for players with different HUD combinations. If the gamemode creates global TDs for each player, count every instance that exists simultaneously on the server.

## Test allocation failure and reopening

When opening a screen creates TDs, check each returned ID against the appropriate invalid constant. Show the screen and enable selection only after the full allocation succeeds. On failure, destroy the IDs created by that attempt and leave the existing HUD and input state intact. Use `Hide` for screens that intentionally retain IDs and `Destroy` when you need their slots back.

The [shop capacity test](../evals/shop_capacity.pwn) uses the actual shop code. It allocates 254 HUD PTDs, attempts to open a shop that needs four more, then releases two HUD IDs and retries. The retry fills the pool exactly. Any shop ID retained by the failed attempt prevents the retry from succeeding. The test also checks the HUD, shop visibility and final cleanup.

To run it, use an isolated open.mp installation with NPC support, a loopback bind, one allowed NPC and server announcements disabled. Add `examples/shop` and the open.mp headers to the compiler's include paths. Compile the fixture to `gamemodes/td_budget.amx`. Compile the same file with `TD_BUDGET_NPC=1` to `npcmodes/td_budget_npc.amx`. Run `td_budget` as the test gamemode and look for `TD_BUDGET PASS` in the server log. The renderer and `evals/smoke.py` run offline.

## Interpret results and test boundaries

The `states` field shows calculations by state. In `peaks`, the script computes a separate maximum for each limit. The `minimum` field gives the lower bound and `minimum_at` lists the states where it occurs. With fully known background usage, `total` gives the calculated load and `remaining` gives the headroom. A `null` value indicates insufficient data.

| Exit code | Result |
|---|---|
| 0 | `ok` means all four checks passed for the specified states |
| 1 | `exceeded` means at least one lower bound already exceeds its limit |
| 2 | Invalid arguments or data. See stderr for details |
| 3 | `unknown` means background usage is incomplete and no overrun has been established |

With the bundled `hud.report.json` and `garage.report.json` reports, the example above peaks at 160 global TDs, 23 PTDs, 100 sprites, and 110 sprites and models combined. Raise the background sprite count from 60 to 61 and verify exit code 1. In `closed`, ID usage should match `menu` and the sprite count should drop to 64. Remove the background values and verify exit code 3.

The budget covers only the supplied layers. Separately check `report_ok`, render warnings, opening twice, Esc, reopening, disconnects, and `playerid` reuse. Verify that destroying all objects restores the original ID count and that usage stays stable across repeated cycles.
