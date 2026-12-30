# One layout across screen sizes

## What you can guarantee

A standard game mode has no access to the window size. Keep coordinates and sizes fixed in Pawn. Use the formulas below only for design and local tests. Preserve placement, hierarchy, readability, and usable click targets across aspect ratios. Shapes and absolute pixel measurements cannot stay identical at every aspect ratio.

```text
sx = width / 640
sy = height / 448
screenX = X * sx
screenY = Y * sy
```

At 1366×768, X=100 maps to 213.4375 px. An integer input can produce a fractional edge. A coordinate of 100.25 is valid if all final edges align. Avoid rounding every value before export. Compare the final Pawn output with the scene after Float rounding.

## Sprites and boxes

- For adjoining panels, bars, borders, and thin dividers, Font 4 with `LD_SPAC:white` and the desired RGBA usually works well. Derive adjacent edges from a shared boundary and calculate width by subtracting the left edge from the right. Check minimum line thickness in the smallest physical frame.
- For a large background fill with room to spare, consider UseBox, especially when texture slots are scarce. Account for draw order, wrapping, alignment, and the text used to draw the box. For a left-aligned single line with X=100, TextSizeX=200, and the text box enabled, the measured scene at 1280×720 gives box edges at 196 and 404 px. A sprite at X=100 with width=100 spans 200–400 px. At 1920×1080, the respective ranges are 296–604 and 300–600 px. The ±4 physical pixel offset stays fixed as the screen scales.
- For Font 0–3, the meaning of TextSize depends on alignment. For left-aligned text, the first parameter sets the wrap boundary. For centered text, the second parameter sets the available line width. For right-aligned text, check box size and RECT separately. For Font 4 and 5, the parameters give the rectangle's width and height. Use the formula for the relevant mode.
- Controlled overlap is acceptable for opaque composite shapes. Inspect seams at fractional scales. Identical translucent layers produce a denser color where they overlap. Avoid building a single translucent capsule from overlapping fills.
- Negative LetterSize and TextSize values allow deliberate mirroring. Preserve the sign in source files and reports. Normalize bounds when calculating the visible area and use the original `hit` for selection checks. A negative size can produce an empty RECT even when the image is visible.
- Actual text width depends on the atlas, font, scale, proportional spacing, outline, tags, and glyphs. Character count alone cannot predict it. Avoid placing text close to automatic wrap thresholds. Set explicit line breaks for fixed phrases.

## Icons and circles

For a square source sprite, use `h = w × (width/height) × (448/640)` to produce a physical square on one test screen. The factors for 4∶3, 16∶10, and 16∶9 are 0.9333, 1.1200, and 1.2444 respectively. No single factor keeps a circle perfectly round on every screen. If the shape is critical, choose a more stable alternative such as a rectangular status indicator. If some distortion is acceptable, review the entire test matrix before choosing a compromise. Avoid server-side branching by resolution.

## When to stop

Test the smallest and largest formats with the same source. Reject disappearing lines, overlapping glyphs, clipped prices, and unintended clicks. Record acceptable distortion of decorative shapes separately. See the [verification guide](verification.md).
