#if defined _shop_ui_included
    #endinput
#endif
#define _shop_ui_included

#define SHOP_PANEL    0
#define SHOP_STRIPE   1
#define SHOP_TITLE    2
#define SHOP_PRODUCT  3
#define SHOP_HINT     4
#define SHOP_GLOBALS  5

#define SHOP_TOTAL    0
#define SHOP_STATUS   1
#define SHOP_BUY      2
#define SHOP_BUY_LABEL 3
#define SHOP_PERSONAL 4

new Text:ShopG[SHOP_GLOBALS];
new PlayerText:ShopP[MAX_PLAYERS][SHOP_PERSONAL];
new ShopBuilt, ShopPlayerBuilt[MAX_PLAYERS];

stock ShopUI_Free()
{
    while (ShopBuilt > 0)
    {
        --ShopBuilt;
        TextDrawDestroy(ShopG[ShopBuilt]);
        ShopG[ShopBuilt] = INVALID_TEXT_DRAW;
    }
}

stock ShopUI_FreePlayer(playerid)
{
    while (ShopPlayerBuilt[playerid] > 0)
    {
        --ShopPlayerBuilt[playerid];
        PlayerTextDrawDestroy(playerid, ShopP[playerid][ShopPlayerBuilt[playerid]]);
        ShopP[playerid][ShopPlayerBuilt[playerid]] = INVALID_PLAYER_TEXT_DRAW;
    }
}

stock ShopUI_Create()
{
    if (ShopBuilt == SHOP_GLOBALS) return 1;

    // @ui shop_panel | scope=global | source=LD_SPAC:white | update=init | overflow=fixed
    ShopG[SHOP_PANEL] = TextDrawCreate(207.0, 131.0, "LD_SPAC:white");
    if (ShopG[SHOP_PANEL] == INVALID_TEXT_DRAW) return 0;
    ++ShopBuilt;
    TextDrawFont(ShopG[SHOP_PANEL], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(ShopG[SHOP_PANEL], 226.0, 183.0);
    TextDrawColour(ShopG[SHOP_PANEL], 0x101D2BF5);

    // @ui shop_stripe | scope=global | source=LD_SPAC:white | update=init | overflow=fixed
    ShopG[SHOP_STRIPE] = TextDrawCreate(207.0, 131.0, "LD_SPAC:white");
    if (ShopG[SHOP_STRIPE] == INVALID_TEXT_DRAW) { ShopUI_Free(); return 0; }
    ++ShopBuilt;
    TextDrawFont(ShopG[SHOP_STRIPE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(ShopG[SHOP_STRIPE], 226.0, 3.0);
    TextDrawColour(ShopG[SHOP_STRIPE], 0x63E7C3FF);

    // @ui shop_title | scope=global | source=literal | update=init | overflow=fixed
    ShopG[SHOP_TITLE] = TextDrawCreate(320.0, 146.0, "CORNER SHOP");
    if (ShopG[SHOP_TITLE] == INVALID_TEXT_DRAW) { ShopUI_Free(); return 0; }
    ++ShopBuilt;
    TextDrawFont(ShopG[SHOP_TITLE], TEXT_DRAW_FONT_2);
    TextDrawLetterSize(ShopG[SHOP_TITLE], 0.26, 1.18);
    TextDrawAlignment(ShopG[SHOP_TITLE], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(ShopG[SHOP_TITLE], 0);
    TextDrawColour(ShopG[SHOP_TITLE], 0x63E7C3FF);

    // @ui shop_product | scope=global | source=literal | update=init | overflow=fixed
    ShopG[SHOP_PRODUCT] = TextDrawCreate(320.0, 165.0, "Mineral water");
    if (ShopG[SHOP_PRODUCT] == INVALID_TEXT_DRAW) { ShopUI_Free(); return 0; }
    ++ShopBuilt;
    TextDrawFont(ShopG[SHOP_PRODUCT], TEXT_DRAW_FONT_1);
    TextDrawLetterSize(ShopG[SHOP_PRODUCT], 0.51, 2.15);
    TextDrawAlignment(ShopG[SHOP_PRODUCT], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(ShopG[SHOP_PRODUCT], 0);
    TextDrawColour(ShopG[SHOP_PRODUCT], 0xFFFFFFFF);

    // @ui shop_hint | scope=global | source=literal | update=init | overflow=fixed
    ShopG[SHOP_HINT] = TextDrawCreate(320.0, 285.0, "ESC TO CLOSE");
    if (ShopG[SHOP_HINT] == INVALID_TEXT_DRAW) { ShopUI_Free(); return 0; }
    ++ShopBuilt;
    TextDrawFont(ShopG[SHOP_HINT], TEXT_DRAW_FONT_2);
    TextDrawLetterSize(ShopG[SHOP_HINT], 0.21, 1.08);
    TextDrawAlignment(ShopG[SHOP_HINT], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(ShopG[SHOP_HINT], 0);
    TextDrawColour(ShopG[SHOP_HINT], 0xA7BDCEFF);
    return 1;
}

stock ShopUI_CreatePlayer(playerid)
{
    if (ShopPlayerBuilt[playerid] == SHOP_PERSONAL) return 1;

    // @ui shop_total | scope=player | source=ShopCredits,ShopWater | update=open,buy,drink | overflow=credits 0..100 and bag 0..3
    ShopP[playerid][SHOP_TOTAL] = CreatePlayerTextDraw(playerid, 320.0, 198.0, "100 CR    BAG 0/3");
    if (ShopP[playerid][SHOP_TOTAL] == INVALID_PLAYER_TEXT_DRAW) return 0;
    ++ShopPlayerBuilt[playerid];
    PlayerTextDrawFont(playerid, ShopP[playerid][SHOP_TOTAL], TEXT_DRAW_FONT_2);
    PlayerTextDrawLetterSize(playerid, ShopP[playerid][SHOP_TOTAL], 0.25, 1.23);
    PlayerTextDrawAlignment(playerid, ShopP[playerid][SHOP_TOTAL], TEXT_DRAW_ALIGN_CENTRE);
    PlayerTextDrawSetShadow(playerid, ShopP[playerid][SHOP_TOTAL], 0);
    PlayerTextDrawColour(playerid, ShopP[playerid][SHOP_TOTAL], 0xCBDEEDFF);

    // @ui shop_status | scope=player | source=Shop_Update | update=open,buy,drink | overflow=fixed phrases up to 18 ASCII characters
    ShopP[playerid][SHOP_STATUS] = CreatePlayerTextDraw(playerid, 320.0, 218.0, "READY");
    if (ShopP[playerid][SHOP_STATUS] == INVALID_PLAYER_TEXT_DRAW) { ShopUI_FreePlayer(playerid); return 0; }
    ++ShopPlayerBuilt[playerid];
    PlayerTextDrawFont(playerid, ShopP[playerid][SHOP_STATUS], TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(playerid, ShopP[playerid][SHOP_STATUS], 0.27, 1.21);
    PlayerTextDrawAlignment(playerid, ShopP[playerid][SHOP_STATUS], TEXT_DRAW_ALIGN_CENTRE);
    PlayerTextDrawSetShadow(playerid, ShopP[playerid][SHOP_STATUS], 0);
    PlayerTextDrawColour(playerid, ShopP[playerid][SHOP_STATUS], 0xFFD58DFF);

    // @ui shop_buy | scope=player | source=LD_SPAC:white | update=open | overflow=fixed
    // @action shop_buy | handler=Shop_Buy | guard=ShopOpen,ShopCredits,ShopWater
    ShopP[playerid][SHOP_BUY] = CreatePlayerTextDraw(playerid, 233.0, 241.5, "LD_SPAC:white");
    if (ShopP[playerid][SHOP_BUY] == INVALID_PLAYER_TEXT_DRAW) { ShopUI_FreePlayer(playerid); return 0; }
    ++ShopPlayerBuilt[playerid];
    PlayerTextDrawFont(playerid, ShopP[playerid][SHOP_BUY], TEXT_DRAW_FONT_SPRITE_DRAW);
    PlayerTextDrawTextSize(playerid, ShopP[playerid][SHOP_BUY], 174.0, 28.0);
    PlayerTextDrawColour(playerid, ShopP[playerid][SHOP_BUY], 0x136052FF);
    PlayerTextDrawSetSelectable(playerid, ShopP[playerid][SHOP_BUY], true);

    // @ui shop_buy_label | scope=player | source=SHOP_PRICE | update=open | overflow=two digits
    ShopP[playerid][SHOP_BUY_LABEL] = CreatePlayerTextDraw(playerid, 320.0, 247.0, "BUY FOR 25 CR");
    if (ShopP[playerid][SHOP_BUY_LABEL] == INVALID_PLAYER_TEXT_DRAW) { ShopUI_FreePlayer(playerid); return 0; }
    ++ShopPlayerBuilt[playerid];
    PlayerTextDrawFont(playerid, ShopP[playerid][SHOP_BUY_LABEL], TEXT_DRAW_FONT_2);
    PlayerTextDrawAlignment(playerid, ShopP[playerid][SHOP_BUY_LABEL], TEXT_DRAW_ALIGN_CENTRE);
    PlayerTextDrawLetterSize(playerid, ShopP[playerid][SHOP_BUY_LABEL], 0.31, 1.65);
    PlayerTextDrawColour(playerid, ShopP[playerid][SHOP_BUY_LABEL], 0xFFFFFFFF);
    PlayerTextDrawSetShadow(playerid, ShopP[playerid][SHOP_BUY_LABEL], 0);
    PlayerTextDrawSetSelectable(playerid, ShopP[playerid][SHOP_BUY_LABEL], false);
    return 1;
}
