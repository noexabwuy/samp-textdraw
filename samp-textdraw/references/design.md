# From reference to interface

## Before the first render

Decide what the player should grasp in a second, what they will do next, and what they need to know right now. For a HUD used on the move, keep labels short and digits steady. In a shop, make the product, price, selection, and final action easy to distinguish at a glance. For a phone, preserve the recognizable outline of the device and its inner screen area when the brief calls for them.

Use two or three levels of visual hierarchy. Choose a prominent focal element, body text, and supporting labels. Plan the outer margins, row spacing, price alignment, and a fixed position for the action. Leave empty space clear unless decoration serves a purpose.

## Working from a screenshot

1. Isolate the interface from screenshot borders, margins, the game background, system bars, and adjacent comparison images. Flag any assumptions about elements outside the visible area.
2. Measure the visible bounds of the heading, main image, data block, row, and bottom action. Compare them against a common unit such as the width of a button or card. Record widths, heights, line spacing, and the proportion of empty space. Ratios remain comparable across source images of different sizes.
3. Block out the largest shapes first. Compare the silhouette, optical center, relative size of the largest text, and density of the lower section. Then try different Font, LetterSize, and line spacing values. Adjust the ratio of horizontal to vertical letter scales when it noticeably improves fidelity and readability.
4. Choose available game artwork by silhouette, scale, and viewing angle. A simple icon may work better than a model that looks unlike the reference. If the task calls for an exact match, state any discrepancy. Never invent a custom texture to stand in for the contents of a promotional photo.
5. Inspect the entire game capture at native size as well as an enlarged crop. Measure the actual text pixels in the PNG. To isolate an element, compare frames with and without it against the same background. For a label, check the visible glyphs, padding, and selection area separately.
6. Compare the before and after images. For captures from different programs, compare proportions and hierarchy. Use a pixel diff only when the region, size, background, and client assets match. A large number of identical background pixels can conceal a serious text error.

## Quality checks

- Mentally reduce the interface to its silhouette. Can you still identify the key information and find the action?
- Compare the numbers, heading, product names, labels, and price. Use size and contrast alongside color to signal importance.
- Check the space around each line, shared alignment axes, gaps before dividers, and optical centering of arrows and numbers. Use the same spacing and alignment rules for equivalent rows.
- Test labels, hover areas, and dimming against light and dark backgrounds. Fix poor contrast directly and avoid excessive outlines.
- For each issue, identify the element, the measurement, and the change. Render again and recheck adjacent elements, including long strings and error states.

Without a reference, use recent interfaces from the project and the task requirements as your guide. Avoid applying one card template to every HUD.
