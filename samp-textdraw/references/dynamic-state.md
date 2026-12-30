# Interface behavior

The game system owns the data. A TD stores the most recent display of that data. Never infer the balance, selected item, or permission to buy from a label or color.

## Document dynamic elements

In Pawn, add a short comment before each dynamic element with a stable name, the owner, and the actual data source. Specify when the value updates and how to handle overflow. Skip obvious position settings. For a clickable element, describe the action and its conditions.

```pawn
// @ui total | scope=player | source=cart.total | update=cart_changed | overflow=right, 7 digits
// @action buy | handler=Shop_Buy | enabled=available && !pending | state=checkout
```

Replace these placeholder names with the project's identifiers during integration. If an existing timer or callback updates the value, name it directly. Avoid inventing events.

## Decide what to update

- Shared text and static geometry can be global. In open.mp, a global object can display one string per viewer after it is shown. Reapply overrides after a shared update or a fresh show. See the [API guide](api.md). Use a PTD for a personal bar width, model or style. In legacy SA-MP use a PTD for personal strings too.
- Prepare the initial state before showing the screen. Then update it on events. Skip sending unchanged strings every tick. Use `SetString` for text. After changing a property that requires another `Show` call, send it only to the affected viewers.
- Reuse a fixed number of visible list rows. Store the mapping between row positions and item IDs separately. When changing pages, clear stale selection, images, and text, and disable empty rows. Revalidate the selection if the data set changes.
- Mark the action as pending before starting deferred work. Check that the player is still connected, the same session is open, the item exists, the price is current, and the operation is allowed. Prevent repeat clicks from duplicating the transaction. Let the player continue after an error.
- Test the sequence closed → open → selection → confirmation → result. Check Esc at every step, page changes, reopening, disconnects, and `playerid` reuse. If there are spectators, specify when their HUDs should update.

## Verify without running the game

Static Pawn import does not execute functions, loops, server-side data access, timers, or includes. Conditional branches can produce mutually exclusive assignments. Avoid importing an entire gamemode as one screen. For static layouts, supply a file with direct calls. For complex gamemodes, build a reproducible snapshot of the state using the same constants and layout.

1. Render the static layout. Compare element names, creation counts, and warnings with the source.
2. Take `scene` from the report, locate the existing element by `name`, and change only properties the actual event would update. Check that the test state matches the Pawn updates. Avoid maintaining a second set of base coordinates.
3. Prepare normal and boundary states. For menus, test a long name, the maximum price, missing data, a successful selection, and an unavailable option. For HUDs, test zero, minimum, maximum, a change in digit count, and a critical value.
4. Run the matrix for each significant state. For logic that requires a server, list the static checks that passed and the remaining risks. Give an action and an observable result for each manual check.

### Create snapshots from one layout

Run this example from the skill root. Only the shop data changes across the three states. In `low`, the player has run out of money and water. The script checks that each modified layer name exists and is unique. It requires a complete report containing `scene`. It does not evaluate variables or conditions in the source files.

```powershell
python -B scripts/lab.py examples/shop/shop_ui.inc --font-profile sanltd -o review/shop.png
python -B scripts/make_states.py review/shop.report.json examples/shop/states.json --out review/states
python -B scripts/render_matrix.py review/states/ready.json review/states/full.json review/states/low.json --targets examples/shop/targets.json --font-profile sanltd --strict --out review/qa
```

Define states in a JSON object. Start each state key with a lowercase Latin letter and use only lowercase Latin letters, digits, `-`, and `_`. Inner keys match layer names in the report. For example, `{"hover":{"ShopP[playerid][2]":{"selected":true}}}` changes only the hover state. Separately verify that the action is available and the hover color matches the `SelectTextDraw` call. If ownership or the TD count changes, capture another snapshot of the actual creation calls. Hiding and destroying objects affect the budget differently.
