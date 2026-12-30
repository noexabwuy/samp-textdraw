# TextDraw architecture for open.mp and SA-MP

What do different players see at the same time? Which properties of a single element can vary between them? Use the answers to choose a storage type and estimate ID usage.

## Choose a TextDraw type

| Scenario | Object | Update |
|---|---|---|
| Shared background, icon, title, or button | Global `Text:` | Create it once. Show or hide it for each viewer independently |
| One string changes for all viewers at once | Global `Text:` | Call `TextDrawSetString` when the shared state changes |
| Only the label varies by player and the shared style stays fixed | Global with a per-viewer override in open.mp | Show first, then call TextDrawSetStringForPlayer. Reapply on a fresh show. |
| Personal state that must persist across style or visibility changes | Per-player `PlayerText:` | Call `PlayerTextDrawSetString` for the affected player only |
| The same button can vary in position, color, style, model, or enabled state between players | Per-player `PlayerText:` | Apply the properties to the player's object. If visible, call `PlayerTextDrawShow` again |

Use TextDrawShowForPlayer and TextDrawHideForPlayer to choose the audience for a shared layer. In open.mp a single global label can display different strings to different viewers. Show it first and then apply TextDrawSetStringForPlayer. A new show or shared string update replaces that override. Keep the authoritative value in the gamemode. Use a PTD if properties vary, or if the target is legacy SA-MP.

SA-MP 0.3.7 has no built-in way to query a player's window dimensions for this layout. Design one set of coordinates and test it across several aspect ratios. Use built-in fonts, models, and textures available in a standard GTA SA installation.

## Draw order and budgets

The global pool has 2048 slots. Each player has 256 personal slots. The R5-1 client draws global slots before per-player slots. IDs determine order within each pool. With an empty pool, create elements from back to front. A running gamemode can reuse low IDs after objects are destroyed. Test critical overlaps with existing HUDs. Changing the order of show calls has no effect on draw order.

- If a personal background needs to cover a shared label, hide the label for that player or move its text into the same per-player set above the background.
- Use the gamemode's array index to identify an element's role. Store the ID returned at creation in that slot and compare clicks against the stored value. ID `0` is valid. Check for `INVALID_TEXT_DRAW` or `INVALID_PLAYER_TEXT_DRAW`.
- Hidden objects keep their IDs. Track allocated objects separately from sprites and previews visible at the same time. R5-1 allows 200 slots per frame for sprites and previews combined. See [budget calculations](budgets.md).

In the [shop example](../examples/shop/shop_ui.inc), the shared `ShopG` array uses five slots, including two for built-in textures. Each player who opens the shop adds four objects in `ShopP[playerid]`, including one sprite. With 80 players browsing, the shop still uses five global slots and four personal slots per viewer. Closing the shop frees that player's four slots.

## Data and states

Add a short tag near the creation call when it helps link the layout to code or verify the design. These comments document intent. Pawn needs no tag handler.

```pawn
// @ui shop_total | scope=player | source=ShopCredits,ShopWater | update=open,buy,drink | overflow=credits 0..100 and bag 0..3
// @action shop_buy | handler=Shop_Buy | guard=ShopOpen,ShopCredits,ShopWater
```

For each dynamic string, record its source, update event, longest value, and overflow behavior. Check the `format` buffer size including the terminating null, the byte count in the gamemode's encoding, and the rendered width. The client limits each string to 799 bytes. Restrict untrusted input before formatting, including control sequences such as `~n~`. Preserve significant digits in monetary amounts unless an agreed format allows shortening them.

| Shop event | Server state | Visible result |
|---|---|---|
| First opening | 100 credits, 0 bottles | `100 CR    BAG 0/3` and `READY` |
| Successful purchase | Deduct 25 credits and add one bottle | Updated balance and `WATER ADDED` |
| Purchase attempt with three bottles | Unchanged | `BAG FULL` |
| Space available, fewer than 25 credits | Unchanged | `NOT ENOUGH CREDITS` |
| Esc | Player leaves the menu. Balance and purchases persist until disconnect | Panel and cursor disappear |

Update strings on events. For changes to size, color, alignment, font, selectability, or preview, apply all properties and show the object again to its viewers. A string-only update needs no new show call. For asynchronous purchases, block repeat actions until the response arrives and verify the session is still current before updating the UI.

## Input

For a button with a visible background, make the background a selectable font 4 sprite. Set positive width and height with `TextSize` and enable `SetSelectable` before showing it. Add a nonselectable label on top. The hit area will stay fixed as the text changes. In the [example](../examples/shop/shop_ui.inc), `SHOP_BUY` is 174 wide and 28 high, and `SHOP_BUY_LABEL` displays the current price. In the [resolution matrix](verification.md), compare the integer `hit` bounds with the visible button and check for overlap with neighboring buttons.

Each player has one TextDraw selection mode shared across screens. Establish which screen owns it before calling `SelectTextDraw`. Validate the open menu, player, and button ID. Clear the ownership flag first when closing. Cancel selection only when closing your own menu programmatically. On Esc, handle `INVALID_TEXT_DRAW` in `OnPlayerClickTextDraw` and finish cleanup without cancelling again. This path also applies to menus with only per-player buttons.
