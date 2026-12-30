---
name: samp-textdraw
description: Design, generate, render and integrate Pawn TextDraws and PlayerTextDraws for open.mp by default, with optional legacy SA-MP support. Use for HUDs, menus, shops, inventories, screenshot matching, SanLtd Cyrillic, scaling, clicks and TD limits. Russian search terms include текстдравы, текстдроу, интерфейсы SA-MP and кириллица SanLtd. Exclude CEF and web interfaces unless they involve a TextDraw conversion.
---

# open.mp and SA-MP TextDraws

Match the requested deliverable. For reviews, lead with measured defects. For planning, leave the code unchanged. For implementations, treat Pawn as the source of truth and render the exact files the developer will receive.

## Operating assumptions

- Default to **open.mp** and `#include <open.mp>` for new Pawn code. Use the [API guide](references/api.md) for native signatures, formatting, per-viewer text and callback tags. Use legacy SA-MP only on request or in a confirmed legacy target. Preserve an existing project's toolchain and flag ambiguous wrappers. Do not mask warnings with compatibility defines.
- Keep the client conventional. Use one layout on the 640×448 grid for all viewers, with no assumed resolution, language or aspect ratio. Target SanLtd for Russian text. Do not require client scripts, custom TXDs, CEF or plugins unless the user requests them.
- Render offline with the TextDrawLab CLI using local stock SA-MP 0.3.7 R5-1 assets. Keep the game and launcher closed. Use a separate local test server for runtime checks. The reference setup uses GTA SA 1.0 US. Qualify accuracy claims for other clients.
- Prioritize working actions and correct data, then recognizable composition and typography, then consistency across displays, then TD savings. Simplify the design when detail exceeds the budget.

## Workflow

1. **Inspect the project.** If the user supplies a gamemode, read its instructions, run `scripts/analyze_project.py` as described in [budgets](references/budgets.md) and inspect one or two recent, comparable systems still in use. Trace clicks, string encoding, and the paths that open and close each screen. Preserve the project's encoding. Keep private settings and logs out of the response.
2. **Define the screen.** Identify the main action, data sources, updates, states, adjacent HUDs and delivery format. Ask together about any unresolved decisions that materially affect the product. Make routine artistic choices independently. Briefly describe the design and proceed unless the user requested approval.
3. **Plan the composition.** Use the [design guide](references/design.md) to choose the focal point, secondary elements, sizes and spacing. For screenshots, measure proportions within the usable area. Identify the features that must match and any engine limitations. Review [scaling](references/rendering.md) and [typography](references/typography.md). Consult [sprites](references/sprites.md) and [models](references/models.md) as needed.
4. **Assign responsibilities.** Choose who owns each group, who sees it, when it updates and how it responds to clicks. Use [architecture](references/architecture.md), [dynamic state](references/dynamic-state.md) and [interaction](references/interaction.md). Decide whether a closed screen retains its IDs or frees them. Reuse shared static layers across players where appropriate.
5. **Write Pawn.** Use arrays with named indices and functions that follow project conventions. Separate creation, updates and business logic. Make each component easy to trace to its code and state. For static SanLtd strings, write Cyrillic in the working source and convert once with `--bake-pawn`. Convert dynamic strings as the project formats them. Keep the gamemode independent of a custom runtime. See the [shop example](examples/shop/shop.pwn) and its [UI module](examples/shop/shop_ui.inc).
6. **Check the rendered result.** Render both the working source and the final file. For loops, server data or dynamic arguments, [capture reproducible states](references/dynamic-state.md) with the actual parameters. Investigate skipped calls. Inspect the full PNG and zoom in on likely defects. Compare measurements against the reference. Fix the source and repeat until the defects are resolved or a specific limitation is confirmed.
7. **Check the budget with the existing HUD.** Use [the budget tool](references/budgets.md#account-for-overlaps-and-transitions) for the open screen, transitions and closed state. Count every allocated global TD and the active player's PTDs, including hidden ones. Count visible sprites and model previews separately. Include HUD and other modules once, as reports or background counts. Report the new screen's usage and flag unknown background counts when working standalone.
8. **Run the [verification matrix](references/verification.md).** Test the same coordinates across resolutions, boundary states and click targets. Check hover, readability, cancellation and two independent players. For a screen that allocates TDs on open, exercise [partial allocation and reopening](references/budgets.md#test-allocation-failure-and-reopening). Verify that it stays closed after failure, keeps the HUD intact, frees its partial allocation and opens when there is room again. Distinguish static analysis from a live server test.
9. **Compile and verify the requested integration.** Follow the [integration guide](references/integration.md), edit the relevant gamemode files, connect existing events and build the entry point with the project compiler. Require zero errors and zero warnings for generated code. Verify both exported scopes when producing a reusable template. For standalone work, deliver an include, a usage example and notes on data and events. Leave the user's project untouched when they requested a separate file.

Compile each generated entry with its real SDK when available. Resolve tag mismatches, deprecated aliases, unused declarations and callback signatures. Record untested combinations if the matching compiler or headers are unavailable. For viewer overrides, test two viewers and an unaffected third viewer with --pawn-mode replay. See [API profiles](references/api.md).

## Tools

Run the [layout diagnostics](references/verification.md#check-contrast-and-box-drift) on the same state at multiple resolutions. Use `--export-pawn mixed` to preserve each layer's allocation pool when generating an include.

Asset lookup is optional. Start with text, boxes and sprites for ordinary UI controls. Use the project's model ID for a vehicle, skin or item preview when available. The [asset reference](references/assets.md) covers finding an unknown ID or comparing model angles.

Use paths relative to the skill directory or pass absolute script paths when working from a gamemode. The launcher installs the pinned CLI in the user cache on first use. If Python 3.10+ is missing, run the [PowerShell installer](references/installation.md) and use its returned Python interpreter for these commands.

Check the font profile, then render the English Pawn shop and its [Russian preview state](examples/shop/russian.json). The latter replaces only the six labels for a localization check.

```powershell
python -B scripts/lab.py --locate
python -B scripts/lab.py --font-profile sanltd --fonts
python -B scripts/lab.py examples/shop/shop_ui.inc --font-profile sanltd --size 1280x720 -o review/shop.png
python -B scripts/make_states.py review/shop.report.json examples/shop/russian.json --out review/states
python -B scripts/render_matrix.py review/states/russian.json --font-profile sanltd --targets examples/shop/targets.json --out review/matrix
python -B scripts/analyze_budget.py review/shop.report.json
```

The budget command returns `unknown` (exit 3) until you provide background usage. For this isolated demo only, append `--background 0 0 0 0`.

Set `TDLAB_EXE` to select an executable, `TDLAB_GAME` or `--game` to select the game directory, and `TDLAB_SANLTD` to select a separate font profile. For repeated edits, use `--stdio` with JSON Lines. Write graphics to files and keep stdout for structured data. Generate variants with `scripts/make_states.py` and the [shop state data](examples/shop/states.json). Run `python -B evals/smoke.py --out review/checks` for the [installation checks](references/verification.md).

## Handoff

Show the primary frame and link to the source files. Summarize the tested scenarios, global and per-player TD counts, texture slots, lowest click coverage and precision, compilation status and limitations. State assumptions about other HUDs, localization and models. Claim pixel accuracy only after comparing against a reference frame with the same profile. For analysis or planning alone, keep the response focused on the findings or plan.
