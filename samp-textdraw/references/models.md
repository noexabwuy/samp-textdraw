# Font 5 models

Use models when their silhouette is recognizable and the viewing angle suits the design. Prefer stock sprites for buttons, simple symbols, and flat graphics. If the reference shows a food photo, avoid promising a photographic match with a GTA model.

- Look up the ID in project data or local IDE files. Verify that the stock client includes the model. By default, exclude server models that require a loader.
- Set the container size, background color, rotation on all three axes, zoom, and vehicle colors where applicable. Render a short series of the same object on a constant background, varying angle and zoom. Start with 0°, ±30°, and a side view. Change one parameter at a time. Increasing zoom usually moves the camera farther away.
- Inspect the silhouette within its rectangle, how much space it fills, its margins, and its balance with neighboring elements. Enlarging the outer rectangle cannot restore edges clipped inside the preview. Check thumbnail readability at 1024×768.
- Allow for a darker texture and slight changes in pose. If an item appears small or hard to recognize, make the label clear on its own. Preserve the shape of the product even when a different silhouette would look better.
- The lab uses local IMG, IDE, DFF, and TXD files and renders the 256×256 preview separately. You can assess composition, orientation, and size. Materials, lighting, poses, and vehicle details are approximate. Expect a Font 5 warning. Review every warning, leave other checks enabled, and avoid claiming a pixel-perfect match with the original.

## Framing in TextDrawLab

```powershell
python -B scripts/lab.py inventory.inc --size 1280x720 --preview-dir review/models -o review/inventory.png
```

- The 256×256 renders in `review/models` show the previews before stretching, mirroring, tinting, and blending with the interface. Use them to tell camera clipping apart from a poorly sized cell. Judge final readability in the full frame.
- For Font 5, inspect `layers[].preview`. Compare `bounds`, `touchesEdge`, `changedPixels`, `colors`, and `missing`. Bounds use local preview coordinates and exclude the right and bottom edges. Zero changed pixels indicate a visibility failure. Inspect any edge contact, which may be intentional for a close-up portrait. Check extreme values at the smallest size.
- With a color value of `-1`, the lab uses the first combination in carcols.dat. Set both indices explicitly if color matters to the design. Keep assumptions about the client's random color choice out of the game mode.
- Each frame in `matrix.json` contains a `models` array. For a blank preview, first check the angle, zoom, textures, and visible rectangle size. If the model is missing entirely, choose an ID available in a stock installation. Fix geometry errors first, then review warnings separately. With `--strict`, the Font 5 accuracy warning triggers exit code 2.
- Use `--model-mips` in `scripts/lab.py` to explore lower-resolution texture levels. The game mode cannot assume it knows the player's filtering settings. Use the lab's default mode for the main check.
