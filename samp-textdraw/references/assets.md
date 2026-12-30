# Find assets for a TextDraw

Run the scripts from the skill folder. Point `TDLAB_GAME` at your local R5-1 game directory before using the sprite or render commands.

```powershell
python -B scripts/assets.py models taxi --kind v
python -B scripts/assets.py models 411
python -B scripts/assets.py sprites LD_BEAT
python -B scripts/assets.py angles 411 --zoom 1.15 -o review/infernus.png
```

Search returns IDs and names. The model index is inherited from the original samp-textdraw project under the [MIT license](../LICENSE). Some entries may be absent from your GTA installation. Use the angle sheet to check margins and compare rotations with local game data. It renders eight Z-axis angles with fixed zoom and color. The model report includes clipping warnings. Lighting, glass, wheels and poses are approximate.

The sprite list comes from the game TXDs that the renderer recognizes. Check the exact name and transparency at the intended size.
