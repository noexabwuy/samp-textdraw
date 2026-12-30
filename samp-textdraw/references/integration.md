# Integrate with an existing gamemode

[shop_ui.inc](../examples/shop/shop_ui.inc) defines the layout and allocates objects. [shop.pwn](../examples/shop/shop.pwn) is a standalone example. Players open the shop with `/shop`, buy water, and use `/drink` to consume a bottle. It targets open.mp with the current Pawn headers. The [legacy shop](../examples/samp/shop.pwn) uses [its own include](../examples/samp/shop_ui.inc) and the original SA-MP headers. Keep the verification scripts and description files outside the gamemode.

The demo gives players 100 starting credits and lets them carry up to three bottles for the duration of their connection. These counters belong to the example. In a live gamemode, use its existing balance, inventory, authorization, distance checks, and purchase rules.

## Port the example

1. Use the [integration point guide](budgets.md) to locate the main `.pwn` file, included modules, and command, click, and disconnect handlers. Choose a prefix that avoids conflicts. Preserve the project's encoding and array declaration style.
2. Copy `shop_ui.inc` next to the entry file or into the include directory. Add `#include "shop_ui.inc"` after the existing `#include <open.mp>`. Adjust the relative path if needed.
3. Move `Shop_Open`, `Shop_Update`, `Shop_Buy`, and `Shop_Close` into a project module. Bind `ShopOpen` and the item variables to player state. Avoid adding another `main`, `AddPlayerClass`, `SetGameModeText`, or duplicate `public` handlers to the gamemode.
4. Insert calls into existing handlers. If the project uses hooks or a UI dispatcher, follow its event order. Pass unrelated clicks on to the next handler.

| Integration point | Action |
|---|---|
| Gamemode initialization | Call `ShopUI_Create()` once. If slots run out, disable opening the shop and log the issue |
| Player connection | Reset menu state and load player data from the gamemode |
| Command or zone entry | Run the checks, then call `Shop_Open(playerid)`. Calling it while the menu is open allocates no new objects |
| External data change | If the menu is open, refresh strings with `Shop_Update` after committing the changes |
| `OnPlayerClickPlayerTextDraw` | Check `ShopOpen[playerid]` and compare the clicked ID with `ShopP[playerid][SHOP_BUY]`. In `Shop_Buy`, recheck the price, balance, and available space |
| `OnPlayerClickTextDraw` | On `INVALID_TEXT_DRAW` with the shop open, call `Shop_Close(playerid, false)`. Calling `CancelSelectTextDraw` again here can trigger a loop |
| Death or programmatic exit | If the shop owns the cursor, call `Shop_Close(playerid, true)` |
| Disconnect | Clear the open flag and reset per-player object tracking. Save player data through the gamemode's persistence mechanism |
| Gamemode shutdown | Close menus for remaining players, then call `ShopUI_Free()` |

The example counts successful allocations so it can roll back partial creation after a failure. When adding an element, update its index, the corresponding array size, and the successful allocation count. Keep indices consecutive. Document the new field's [source and update timing](architecture.md).

## Check compilation

Run the command from the skill root. Substitute a trusted compiler and the target project's include directory. To check an include file, build the entry `.pwn` that uses it.

```powershell
$tools = Read-Host "Path to the Pawn compiler directory"
python scripts/compile_check.py examples/shop/shop.pwn --compiler "$tools/pawncc.exe" --include "$tools/include" --build-dir "$env:TEMP/td-shop"
```

The Python 3.10+ script invokes the selected `pawncc` directly. Each attempt creates a separate subdirectory in `--build-dir` for `pawncc.log` and the output `check.amx`. The script leaves AMX installation and server startup to the project. Repeat `--include` for extra directories and `--define NAME=123` for integer preprocessor definitions. The include search path automatically includes the entry file's directory. The default timeout is 90 seconds. For a large gamemode, use `--timeout 300`.

Use the real SDK for the selected profile. See [API profiles](api.md). Compile the actual entry point, including its callbacks. Resolve diagnostics at the source. The build checker fails on warnings by default.

The script writes one JSON object to stdout. The `ok` field is true when the compiler exits with code zero, reports no errors or warnings by default, and produces a nonempty AMX. Inspect `warnings`, `errors`, and `diagnostics` for filenames, line numbers, codes, and messages. The `log` field points to the full compiler output. For launch problems, inspect `failure`. The script exits with 0 for success, 1 for a failed compilation, or 2 for a launch problem, invalid arguments, or a timeout. If the project uses its own build pipeline, also run its standard build command.

## Check layout and behavior

Pass the static layout from `shop_ui.inc` to the [matrix check](verification.md). The test harness does not expand `#include` directives or execute game code. In [targets.json](../examples/shop/targets.json), the `ShopP[playerid][2]` button background serves as both the visible target and the clickable layer. After changing indices, verify the layer names in the report.

```powershell
python scripts/render_matrix.py examples/shop/shop_ui.inc --font-profile sanltd --targets examples/shop/targets.json --out "$env:TEMP/td-shop-layout" --strict
```

Test the longest string, `NOT ENOUGH CREDITS`, and the full bag state separately. Use two players to test behavior in the target gamemode. The first player's purchases must leave the second player's balance and labels unchanged. Three purchases should fill the bag and leave 25 credits. The next attempt should return `BAG FULL` without charging the player. After `/drink` and another purchase, the player should have 0 credits. Free a slot with `/drink` and verify that the shop rejects the next purchase for insufficient funds. Check Esc, reopening, death, and reconnecting in the same slot.
