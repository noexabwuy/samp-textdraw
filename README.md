# samp-textdraw

Build TextDraw interfaces in Pawn with an agent. The skill defaults to **open.mp** and supports legacy SA-MP 0.3.7. It generates editable arrays and helpers, separates shared and per-player state, and checks handles, texture slots and click areas.

## Install

```sh
npx skills add noexabwuy/samp-textdraw --skill samp-textdraw
```

For manual installation, copy [samp-textdraw/](samp-textdraw/) into your agent's skills directory. Try asking “Use $samp-textdraw to build a taxi display for open.mp. Show each driver their own fare and let them close the panel. Keep it separate from my gamemode.”

## Render a sample

The skill runs [TextDrawLab](https://github.com/moreveal/TextDrawLab) on Windows x64 with local GTA SA 1.0 US Hoodlum and SA-MP 0.3.7 R5-1 files. The game and server stay closed. The first run downloads the [pinned CLI](samp-textdraw/scripts/release.json) and checks its SHA-256 digest and file inventory. Subsequent runs can use the local cache.

With Python 3.10+ installed, open PowerShell in the repository root and run the following commands. For bundled Python or offline setup, see [installation](samp-textdraw/references/installation.md).

```powershell
Set-Location samp-textdraw
$env:TDLAB_GAME = Read-Host 'Folder containing gta_sa.exe and samp.dll'
python -B scripts/lab.py examples/shop/shop_ui.inc --font-profile game --size 1280x720 -o review/shop.png
python -B scripts/lab.py examples/openmp/viewer.pwn --pawn-mode replay --player-id 7 --font-profile game -o review/fare.png
```

Change the player ID to 8 or 9 to preview two fares and the fallback on a single shared label. The [API guide](samp-textdraw/references/api.md) covers per-viewer updates and the [legacy sample](samp-textdraw/examples/samp/shop.pwn). Compile with the target project's Pawn compiler and headers.

## Examples and tools

- [Coupon 50/50](samp-textdraw/examples/Coupon5050/coupon5050.pwn) and [Los Santos Taxi](samp-textdraw/examples/LosSantosTaxi/taxi_demo.pwn) are standalone open.mp filterscripts.
- The [model and sprite tools](samp-textdraw/references/assets.md) search names and render local model angles.
- The [diagnostics](samp-textdraw/references/verification.md) check click areas, anchor contrast, draw order and UseBox drift. Use `--export-pawn mixed` to keep both TD types.

## Compatibility

The skill previews Pawn and TextDrawLab scenes. The previous component JSON schema and its generated runtime were retired so projects can keep the screen and its integration in Pawn. Static replay follows the calls in a concrete trace. It cannot execute arbitrary gamemode logic or dispatch click callbacks. Model previews are approximate.

[Skill instructions](samp-textdraw/SKILL.md) · [Layout and scaling](samp-textdraw/references/rendering.md) · [SanLtd text](samp-textdraw/references/typography.md) · [Integration](samp-textdraw/references/integration.md) · [Limits](samp-textdraw/references/budgets.md)
