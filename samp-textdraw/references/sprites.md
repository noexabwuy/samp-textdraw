# Sprites and composite elements

Run `python -B scripts/lab.py --sprites` to get the local catalog. Search the `sprites` field in the response. In PowerShell, filter by family or keyword and keep the full catalog out of chat.

```powershell
$names = (python -B scripts/lab.py --sprites | ConvertFrom-Json).sprites
$names | Where-Object { $_ -match 'LD_SPAC:|LD_BEAT:' }
```

- Check the dictionary and sprite name in the active profile. A file on disk does not guarantee that the game client loads the dictionary. Verify that players have access to any unfamiliar custom sprite bank before using it.
- Try `LD_SPAC:white` with RGBA for fills and geometric shapes. For circular elements, inspect the actual visible disc of `LD_BEAT:chit`. Many sprites have transparent margins. The image rectangle can be several times larger than the visible shape.
- Compare icons at their actual TD size against the intended background. Look for a single suitable sprite first. Then try mirroring and recoloring before building a composite shape. Check that the source texture supports tinting. A negative dimension mirrors the content around the starting coordinate.
- When grouping parts, share coordinates and label each part. Extra detail consumes the shared pool and often disappears on a small screen. Avoid creating a separate TD for each pixel. Each visible TD uses its own slot even when several use the same sprite.
- Check rectangle coordinates, fill edges, and seams against light and dark backgrounds. The font queue may draw text after sprites. To cover a label with a modal, hide the label explicitly. An opaque panel alone may leave the text visible.
