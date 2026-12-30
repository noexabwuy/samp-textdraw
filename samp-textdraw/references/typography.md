# Cyrillic text, fonts and numbers

Use SanLtd for Russian text. Source encoding determines the bytes in a Pawn file. The client font atlas determines which glyphs appear. Standard English GTA SA lacks the full Russian alphabet, so saving a file in CP1251 alone cannot produce correct Cyrillic.

## Verify the font pair and convert text

1. Run `python -B scripts/lab.py --fonts`. Inspect the game's own files separately with `--font-profile game --fonts`. Check the resolved paths and the `sanltd`, `stock` and `unpaired` flags. Report any missing or mismatched files. Leave the game installation intact.
2. TextDrawLab can read SanLtd from the game if installed. For a separate copy, place `SanLtd/models/fonts.txd` and `SanLtd/data/fonts.dat` beside the TextDrawLab folder or point `TDLAB_SANLTD` to the root containing `models` and `data`. Alternatively, pass both paths with `--font-txd` and `--font-dat`. Use `--font-profile sanltd` to require the verified pair. Treat an unknown atlas as unverified. Check the sample strings “Чай”, “Шефролл”, “Щука”, “Йод”, “ПОДЪЕЗД” and “Финансы”.
3. Identify the component that maps letters to client glyph slots. If the gamemode has a verified converter, call it once after formatting the string. Check individual letters, buffer limits and when the function runs. A name such as `RusToGame` gives no guarantee that the mapping matches SanLtd. Keep pre-encoded bytes out of the converter.
4. For standalone Pawn without plugins, run `python -B scripts/lab.py --encode-text "Шефролл"`. Use a JSON parser to extract `pawnLiteral`, which already includes quotation marks. Copying escaped backslashes from raw JSON into Pawn would double them.
5. For static Cyrillic source, write a separate final file with `python -B scripts/lab.py --bake-pawn menu.source.inc --out menu.inc`. The converter handles direct quoted labels, format strings and literal string arguments in `TextDrawCreate`, `CreatePlayerTextDraw`, `TextDrawSetString`, `TextDrawSetStringForPlayer` and `PlayerTextDrawSetString`. Check the conversion count and review macros, format strings, localized text and variables separately. The converter never executes Pawn. Include only the intended version in the gamemode.
6. Render the working source and final file with identical settings. Compare the PNGs with `--compare`. Check that Cyrillic survives reimport. Test boundary values separately for dynamic branches that the static render cannot exercise.

## Character and layout constraints

- Some SanLtd uppercase and lowercase letters look identical to ASCII glyphs. Check `pawnLiteral` when a glyph is ambiguous. SanLtd byte `0x98` represents lowercase “ф” even though CP1251 leaves that byte undefined. A semicolon terminates a hexadecimal Pawn escape.
- SanLtd reduces “Ё” and “ё” to “Е” and “е”. The tested Font 0 atlas leaves uppercase Ъ, Ы and Ь blank. Start with Font 1 for Russian body text, Font 2 for short categories and labels, and Font 3 for large accents. Remeasure when switching atlases.
- Inspect manually encoded single-byte strings before editing. When needed, use `--encoding cp1251` for direct input or explicit numeric escapes. The `translit` encoding produces a separate Latin version. Get agreement before switching the UI to transliteration.
- Count bytes after encoding, including tags. Prefer short phrases. Keep control tags within the first 255 bytes. The client drops strings of 800 bytes or more. Check that `~...~` tags are paired and all characters are supported, especially currency symbols and typographic punctuation. Validate any tags from game data before insertion.
- Hide an unused TD. Supply a nonempty placeholder during initialization. In strict mode the CLI checks for empty strings, excess bytes and unsafe format tags.
- Use proportional spacing for most names. For clocks, prices and counters, compare `1111`, `8888`, signs, maximum digit counts and wrapping. Right-align a value if its right edge must stay fixed. Split digits into separate TDs only when necessary.

## Footnotes and special characters

The SanLtd `rustext` table maps `*` to `0x5D` and `@` to `0x7C`. In the tested atlas, `0x5D` displays a star in Fonts 0 and 2 and a closing square bracket in Fonts 1 and 3. Byte `0x7C` looks like a degree sign.

Use a separate line without a footnote marker or choose a verified symbol. Literal bytes `\x2A;` and `\x40;` bypass substitution but may still display unexpected glyphs. Use “руб.” for Russian prices if the ruble sign has not been verified.
