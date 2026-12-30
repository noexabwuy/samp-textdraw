#if defined TD_BUDGET_NPC
    main() {}
#else

#include <open.mp>

forward ShopExample_Init();
forward ShopExample_Connect(playerid);
#define OnGameModeInit ShopExample_Init
#define OnPlayerConnect ShopExample_Connect
#include "../examples/shop/shop.pwn"
#undef OnGameModeInit
#undef OnPlayerConnect

#define HUD_COUNT (256 - 2)

stock bool:CheckCapacity(bool:passed, const message[])
{
    if (!passed) printf("TD_BUDGET FAIL %s", message);
    return passed;
}

stock bool:CheckShopHidden(playerid)
{
    if (ShopOpen[playerid] || ShopPlayerBuilt[playerid] != 0) return false;
    for (new i = 0; i < SHOP_GLOBALS; ++i)
        if (IsTextDrawVisibleForPlayer(playerid, ShopG[i])) return false;
    return true;
}

stock RunShopCapacityTest(playerid)
{
    new PlayerText:hud[HUD_COUNT];
    for (new i = 0; i < sizeof hud; ++i)
    {
        hud[i] = CreatePlayerTextDraw(playerid, 20.0, 20.0, "HUD");
        if (!CheckCapacity(hud[i] != INVALID_PLAYER_TEXT_DRAW, "could not allocate the HUD")) return;
    }
    PlayerTextDrawShow(playerid, hud[0]);

    // Two slots are free. The four-layer shop has to roll back a partial allocation.
    Shop_Open(playerid);
    if (!CheckCapacity(CheckShopHidden(playerid), "partially opened the shop")) return;
    for (new i = 0; i < sizeof hud; ++i)
        if (!CheckCapacity(IsValidPlayerTextDraw(playerid, hud[i]), "destroyed a HUD ID")) return;
    if (!CheckCapacity(IsPlayerTextDrawVisible(playerid, hud[0]), "hid the HUD")) return;

    // Free exactly enough HUD IDs. Any leaked shop ID makes this retry fail.
    for (new i = 0; i < SHOP_PERSONAL - 2; ++i)
        PlayerTextDrawDestroy(playerid, hud[sizeof hud - 1 - i]);
    Shop_Open(playerid);
    if (!CheckCapacity(ShopOpen[playerid] && ShopPlayerBuilt[playerid] == SHOP_PERSONAL,
        "could not reopen at the pool limit")) return;
    for (new i = 0; i < SHOP_PERSONAL; ++i)
        if (!CheckCapacity(IsPlayerTextDrawVisible(playerid, ShopP[playerid][i]), "shop layer is hidden")) return;
    for (new i = 0; i < SHOP_GLOBALS; ++i)
        if (!CheckCapacity(IsTextDrawVisibleForPlayer(playerid, ShopG[i]), "shared shop layer is hidden")) return;
    if (!CheckCapacity(IsPlayerTextDrawVisible(playerid, hud[0]), "retry hid the HUD")) return;

    new PlayerText:shop[SHOP_PERSONAL];
    for (new i = 0; i < sizeof shop; ++i) shop[i] = ShopP[playerid][i];
    Shop_Close(playerid, true);
    if (!CheckCapacity(CheckShopHidden(playerid), "shop stayed open after close")) return;
    for (new i = 0; i < sizeof shop; ++i)
        if (!CheckCapacity(!IsValidPlayerTextDraw(playerid, shop[i]), "close leaked a shop ID")) return;
    print("TD_BUDGET PASS");
}

public OnGameModeInit()
{
    ShopExample_Init();
    if (CheckCapacity(ShopBuilt == SHOP_GLOBALS, "shop initialization failed"))
        CheckCapacity(ConnectNPC("TDBudget", "td_budget_npc") != 0, "could not start the test NPC");
    return 1;
}

public OnPlayerConnect(playerid)
{
    if (IsPlayerNPC(playerid))
    {
        ShopExample_Connect(playerid);
        RunShopCapacityTest(playerid);
    }
    return 1;
}
#endif
