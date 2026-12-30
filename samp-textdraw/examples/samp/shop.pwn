#include <a_samp>
#include "shop_ui.inc"

#define SHOP_PRICE    25
#define SHOP_CAPACITY 3

new bool:ShopOpen[MAX_PLAYERS];
new ShopCredits[MAX_PLAYERS], ShopWater[MAX_PLAYERS];

main() {}

stock Shop_Update(playerid, const status[])
{
    new line[32];
    format(line, sizeof line, "%d CR    BAG %d/%d",
        ShopCredits[playerid], ShopWater[playerid], SHOP_CAPACITY);
    PlayerTextDrawSetString(playerid, ShopP[playerid][SHOP_TOTAL], line);
    PlayerTextDrawSetString(playerid, ShopP[playerid][SHOP_STATUS], status);
    return 1;
}

stock Shop_Open(playerid)
{
    if (ShopOpen[playerid]) return 1;
    if (ShopBuilt != SHOP_GLOBALS || !ShopUI_CreatePlayer(playerid))
    {
        SendClientMessage(playerid, 0xFFD58DFF, "Shop unavailable.");
        return 1;
    }
    new label[24];
    format(label, sizeof label, "BUY FOR %d CR", SHOP_PRICE);
    PlayerTextDrawSetString(playerid, ShopP[playerid][SHOP_BUY_LABEL], label);
    Shop_Update(playerid, "READY");
    for (new i = 0; i < SHOP_GLOBALS; ++i) TextDrawShowForPlayer(playerid, ShopG[i]);
    for (new i = 0; i < SHOP_PERSONAL; ++i) PlayerTextDrawShow(playerid, ShopP[playerid][i]);
    ShopOpen[playerid] = true;
    SelectTextDraw(playerid, 0x197167FF);
    return 1;
}

stock Shop_Close(playerid, bool:cancelSelection)
{
    if (!ShopOpen[playerid]) return 0;
    ShopOpen[playerid] = false;
    if (cancelSelection) CancelSelectTextDraw(playerid);
    for (new i = 0; i < SHOP_GLOBALS; ++i) TextDrawHideForPlayer(playerid, ShopG[i]);
    ShopUI_FreePlayer(playerid);
    return 1;
}

stock Shop_Buy(playerid)
{
    if (!ShopOpen[playerid]) return 0;
    if (ShopWater[playerid] >= SHOP_CAPACITY) return Shop_Update(playerid, "BAG FULL");
    if (ShopCredits[playerid] < SHOP_PRICE) return Shop_Update(playerid, "NOT ENOUGH CREDITS");
    ShopCredits[playerid] -= SHOP_PRICE;
    ++ShopWater[playerid];
    return Shop_Update(playerid, "WATER ADDED");
}

public OnGameModeInit()
{
    SetGameModeText("Corner Shop");
    AddPlayerClass(0, 2495.0, -1687.0, 13.5, 0.0, 0, 0, 0, 0, 0, 0);
    if (!ShopUI_Create()) print("Shop unavailable. Check global TextDraw capacity.");
    return 1;
}

public OnGameModeExit()
{
    for (new i = 0; i < MAX_PLAYERS; ++i)
    {
        if (ShopOpen[i] && IsPlayerConnected(i)) Shop_Close(i, true);
    }
    ShopUI_Free();
    return 1;
}

public OnPlayerConnect(playerid)
{
    ShopOpen[playerid] = false;
    ShopCredits[playerid] = 100;
    ShopWater[playerid] = 0;
    SendClientMessage(playerid, 0x63E7C3FF, "Use /shop to buy water and /drink to use one bottle.");
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    ShopOpen[playerid] = false;
    ShopUI_FreePlayer(playerid);
    return 1;
}

public OnPlayerDeath(playerid, killerid, reason)
{
    Shop_Close(playerid, true);
    return 1;
}

public OnPlayerCommandText(playerid, cmdtext[])
{
    if (!strcmp(cmdtext, "/shop", true)) return Shop_Open(playerid);
    if (!strcmp(cmdtext, "/drink", true))
    {
        if (ShopWater[playerid] == 0)
        {
            SendClientMessage(playerid, 0xFFD58DFF, "Your bag is empty.");
            return 1;
        }
        --ShopWater[playerid];
        if (ShopOpen[playerid]) Shop_Update(playerid, "WATER USED");
        SendClientMessage(playerid, 0xCBDEEDFF, "You drank one bottle of water.");
        return 1;
    }
    return 0;
}

public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
    if (!ShopOpen[playerid] || playertextid != ShopP[playerid][SHOP_BUY]) return 0;
    return Shop_Buy(playerid);
}

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    if (clickedid == INVALID_TEXT_DRAW && ShopOpen[playerid]) return Shop_Close(playerid, false);
    return 0;
}
