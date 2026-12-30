# Resolution and click-target checks

Prepare one static Pawn file or JSON scene per state. Freeze text, colors, layer order, visibility and coordinates. The script reads each file once and renders the same bytes at every size. Only width and height change. The player's actual display settings are irrelevant to this test.

## Run the matrix in PowerShell

Run from the skill directory with Python 3.10+ and the standard library. See [installation](installation.md) for the bootstrap option. The commands below enforce the SanLtd profile. The Pawn shop has English labels. To test its Russian labels, use the [localized state](../examples/shop/russian.json) and the commands in [SKILL.md](../SKILL.md#tools).

```powershell
$check = '.\scripts\render_matrix.py'
python -B -X utf8 $check '.\examples\shop\shop_ui.inc' --font-profile sanltd --targets '.\examples\shop\targets.json' --out '.\review\shop' --strict
```

For a sibling TextDrawLab installation with the HUD sample, or your own menu and hover scenes, use the corresponding command below.

```powershell
python -B -X utf8 $check '..\TextDrawLab\examples\hud.pwn' --out '.\review\hud'
python -B -X utf8 $check '.\menu.json' '.\menu-hover.json' --targets '.\targets.json' --out '.\review\menu'
```

The default matrix produces six frames per state.

| Size | Inspect |
|---|---|
| 1280×1024 | Stretched icons and tight side margins on 5∶4 screens |
| 1024×768 | Labels, line breaks and button gaps at 4∶3 |
| 1280×800 | Top and bottom margins at 16∶10 |
| 1366×768 | Fractional coordinate rounding and seams between adjacent sprites |
| 1920×1080 | Overall composition at 16∶9 |
| 2560×1080 | Background, icon and button stretching on ultrawide screens |

Override the CLI, game directory, fonts or sizes as needed.

```powershell
python -B -X utf8 $check '.\dialog.inc' --out '.\review\ru' `
  --lab "$env:TDLAB_EXE" --game "$env:TDLAB_GAME" `
  --font-profile sanltd --encoding sanltd --sizes '1024x768,1366x768,1920x1080'
```

| Argument | Behavior |
|---|---|
| Input files | One or more paths. The CLI treats `.pwn`, `.pawn`, `.inc` and `.txt` as Pawn and other extensions as JSON. It tries UTF-8 with optional BOM first, then Windows-1251. |
| `--out DIR` | Required directory outside the game installation. Reusing the directory replaces frames and reports of the same name. |
| --player-id N | Set the viewer ID for a Pawn call sequence. The default is 0. |
| --pawn-mode replay | Start hidden, follow show calls and separate server state from the displayed copy. |
| --hover-target NAME | Highlight a selected handle after SelectTextDraw for the current viewer. |
| `--lab PATH` | Executable or its directory. Overrides `TDLAB_EXE` and automatic [CLI discovery](installation.md). |
| `--game DIR` | Game assets directory. Falls back to `TDLAB_GAME` or the default game directory. |
| `--sizes LIST` | Comma-separated resolutions that replace the default matrix. |
| `--encoding NAME` | Text encoding for each render request. Omit to use scene or renderer defaults. The selected CLI must support the requested encoding. |
| `--font-profile sanltd` | Require the verified Russian font pair for all frames. Use `game` for the installed GTA files. The default is `auto`. |
| `--font-txd FILE --font-dat FILE` | Explicit font atlas and metrics for all frames. Use both files from the same localization release. |
| `--targets FILE` | One set of target mappings for all inputs. Run separate batches if the controls change. |
| `--strict` | Return exit code 2 for warnings as well as failed geometry checks. |

The script starts one `TextDrawLab.exe --stdio` process per state. It sends one JSON line per frame with `id`, `file`, `width`, `height`, `out` and optional `encoding`. The `file` field points to a temporary copy of the input bytes. TextDrawLab detects the source file encoding. After the last request, the script closes stdin, waits for the process to finish and removes the copy. The game stays closed.

Check `encoding` and `fontProfile` on every successful frame. SanLtd Cyrillic needs the matching atlas. A GTA US warning calls for checking `--font-profile sanltd` and `TDLAB_SANLTD`. For a Latin variant, test `--encoding translit` separately. Transliteration may change word lengths and line breaks.

## Check individual buttons

The script checks every visible layer with `selectable=true`. Each must have `drawn=true` and a `hit` rectangle with positive width and height entirely on screen. Any positive-area overlap between clickable rectangles fails. Edges may touch, and nonselectable labels or backgrounds can sit under a control.

Without `--targets`, an in-bounds clickable rectangle can extend beyond its intended button unnoticed. Use a target file to identify the expected visible area. This example pairs a separate `BuyClick` layer with the `BuyBase` background and checks a second button by its numeric ID.

```json
[
  {"hit": "BuyClick", "visual": "BuyBase"},
  {"hit": 3, "rect": [200, 250, 300, 290], "minCoverage": 0.95, "minPrecision": 0.96}
]
```

- Set `hit` to the clickable layer. Supply exactly one of `visual` or `rect`. A `visual` layer may be the button itself. Use exact names from `report.layers[].name`, such as `Panel[2]` in Pawn, or zero-based integer layer IDs. The string `"3"` is a name and the number `3` is an ID. Missing, hidden or ambiguously named layers fail.
- A plain label often lacks a visible rectangle. Use `rect` with left, top, right and bottom coordinates on the 640×448 grid. The example describes a 100×40 button. The script scales each axis independently into pixels.
- `coverage` measures the fraction of the visual target that responds to a click. The default `minCoverage` is 0.95. `precision` measures the fraction of the clickable area inside the target. The default `minPrecision` is 0, allowing extra space around small buttons. Raise it when a clickable area could reach neighboring content. Both thresholds accept values from 0 to 1.
- Measurements use the actual integer `hit` in pixels. The script reorders reversed visual edges on mirrored sprites only for the area calculation. A negative `hit` dimension remains an error. Check rounding at every size, especially for small controls.

## Read the results

The console summary gives issue counts and the path to `matrix.json` in `report`. Each state directory, such as `01-menu`, contains pairs such as `1366x768.png` and `1366x768.report.json` for each size.

```powershell
$result = Get-Content -Raw -Encoding utf8 '.\review\menu\matrix.json' | ConvertFrom-Json
$result.failures
$result.errors
$result.warnings
$result.states[0].frames | Select-Object size, overlaps, png
$result.states[0].frames[0].coverage | Format-List
```

Each entry in `states[]` records the source path, SHA-256 of the original bytes and `frames`. Successful frames include `png`, `report`, `pixelSHA256`, `hits`, `overlaps` and `coverage`. The script details the first 100 overlaps per frame. Use `layers` and `scene.layers` in the renderer report to identify the affected TextDraw.

For Font 5 previews, inspect `models` in each frame. Zero changed pixels in the 256×256 preview is an error. A model touching the edge produces a cropping warning.

| Exit code | Meaning |
|---|---|
| 0 | All requested checks passed. |
| 1 | File access, launch or rendering failed. Check `failures` or stderr. |
| 2 | Check `errors`, or `warnings` when using `--strict`. Invalid arguments also produce exit code 2 and a usage message. |

## Inspect the images and code

1. View each PNG as a whole and at 100%. Check panel edges, empty space, wrapping, final characters, seams, layer order and legibility against the actual background.
2. Compare normal, hover, selected and disabled states at the same resolution. Exercise the longest real string, Cyrillic, maximum digit counts and extreme bar values.
3. Compare each click area with the visible button and surrounding gaps. The `rect` field describes sprite or background bounds. Inspect the PNG for glyph outlines, transparent padding and decorative layers covering controls.
4. Review creation and display order, selection mode, click handlers and cancellation in the code. TextDrawLab renders static states. It cannot execute Pawn, simulate player behavior or guarantee that Font 5 previews match the client.

## Check the installation

```powershell
python -B evals/smoke.py --out review/checks
```

The smoke test verifies strict SanLtd selection, Cyrillic conversion and pixel equality after conversion. It checks three shop states at six sizes, detection of an incorrect click target, budget overflow when a HUD overlaps, and handling of unknown background usage.

To compile, add `--compiler PATH_TO_PAWNCC --include INCLUDE_DIRECTORY`. The default smoke test targets open.mp. To test the legacy example, use `--api samp` and genuine SA-MP headers. Without a compiler the report records compilation as skipped.

Evaluate the skill separately with [evals.json](../evals/evals.json). Use fresh inputs and withhold the expected solution from the agent performing the task.

## Check contrast and box drift

Use two or more reports for the same layout and state.

```powershell
python -B scripts/validate_layout.py review/frame720.report.json review/frame1080.report.json
```

The check compares UseBox heights in the 640×448 grid and reports click intersections. It estimates text contrast at the anchor on the clear color, solid boxes and white sprites. It flags a potential draw-order problem if a later solid sprite covers a text anchor. Check the actual previews for textured backgrounds, outlines and visual overlaps. Use `--strict` to fail a batch when the diagnostics emit warnings.
