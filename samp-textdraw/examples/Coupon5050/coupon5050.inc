#if defined _coupon5050
    #endinput
#endif
#define _coupon5050

#include "coupon5050_ui.inc"

#define C5_NONE        0
#define C5_ORIGINAL    1
#define C5_SPICY       2
#define C5_PRICE       124
#define C5_HOVER       0x74132B28

// All handles are shared. Visibility, draft and cart are per player.
// A single cart line encodes dish 1. Dish 2 is always original.
new bool:C5Open[MAX_PLAYERS];
new C5First[MAX_PLAYERS], bool:C5Second[MAX_PLAYERS];
new C5Saved[MAX_PLAYERS], C5Caption[MAX_PLAYERS];

stock Coupon5050_Init()
{
    return C5_Build();
}

stock Coupon5050_GetCart(playerid, &first, &second, &price)
{
    first = C5Saved[playerid];
    second = first == C5_NONE ? C5_NONE : C5_ORIGINAL;
    price = first == C5_NONE ? 0 : C5_PRICE;
    return first != C5_NONE;
}

// Use on connection and disconnect. No native calls on a stale player ID.
stock Coupon5050_Reset(playerid)
{
    C5Open[playerid] = false;
    C5First[playerid] = C5_NONE;
    C5Second[playerid] = false;
    C5Saved[playerid] = C5_NONE;
    C5Caption[playerid] = C5_CART_LABEL;
}

stock C5_SetCaption(playerid, index)
{
    if (index == C5Caption[playerid]) return;
    TextDrawHideForPlayer(playerid, C5Td[C5Caption[playerid]]);
    C5Caption[playerid] = index;
    TextDrawShowForPlayer(playerid, C5Td[index]);
}

stock C5_NormalCaption(playerid)
{
    if (C5Second[playerid] && C5First[playerid] != C5_NONE
        && C5Saved[playerid] == C5First[playerid])
        return C5_ADDED;
    return C5_CART_LABEL;
}

// Caller must own cursor selection before opening or closing this interface.
stock Coupon5050_Open(playerid)
{
    if (C5Open[playerid]) return 1;
    if (!IsPlayerConnected(playerid) || C5Built != C5_TOTAL) return 0;

    C5First[playerid] = C5Saved[playerid];
    C5Second[playerid] = (C5Saved[playerid] != C5_NONE);
    C5Caption[playerid] = C5_NormalCaption(playerid);
    C5Open[playerid] = true;
    C5_ResetOverlays(playerid);
    for (new i; i < C5_MILD_DOT; ++i)
    {
        if (i != C5_CART_LABEL)
            TextDrawShowForPlayer(playerid, C5Td[i]);
    }
    TextDrawShowForPlayer(playerid, C5Td[C5Caption[playerid]]);
    if (C5Second[playerid])
    {
        new dot = C5First[playerid] == C5_ORIGINAL ? C5_MILD_DOT : C5_HOT_DOT;
        TextDrawShowForPlayer(playerid, C5Td[dot]);
        TextDrawShowForPlayer(playerid, C5Td[C5_SECOND_DOT]);
    }
    SelectTextDraw(playerid, C5_HOVER);
    return 1;
}

stock Coupon5050_Close(playerid, bool:cancelSelection = true)
{
    if (!C5Open[playerid]) return 0;
    C5Open[playerid] = false;
    for (new i; i < C5Built; ++i)
        TextDrawHideForPlayer(playerid, C5Td[i]);
    if (cancelSelection) CancelSelectTextDraw(playerid);
    return 1;
}

stock C5_SetFirst(playerid, value)
{
    if (C5First[playerid] == value) return 1;
    new show = value == C5_ORIGINAL ? C5_MILD_DOT : C5_HOT_DOT;
    new hide = value == C5_ORIGINAL ? C5_HOT_DOT : C5_MILD_DOT;
    TextDrawHideForPlayer(playerid, C5Td[hide]);
    TextDrawShowForPlayer(playerid, C5Td[show]);
    C5First[playerid] = value;
    C5_SetCaption(playerid, C5_NormalCaption(playerid));
    return 1;
}

stock C5_AddDemo(playerid)
{
    if (C5First[playerid] != C5_ORIGINAL && C5First[playerid] != C5_SPICY)
    {
        C5_SetCaption(playerid, C5_PICK_FIRST);
        return 1;
    }
    if (!C5Second[playerid])
    {
        C5_SetCaption(playerid, C5_PICK_SECOND);
        return 1;
    }
    // A changed pair replaces the single demo line. Repeated clicks do nothing.
    if (C5Saved[playerid] != C5First[playerid])
        C5Saved[playerid] = C5First[playerid];
    C5_SetCaption(playerid, C5_ADDED);
    return 1;
}

stock Coupon5050_Click(playerid, Text:clickedid)
{
    if (!C5Open[playerid]) return 0;
    if (clickedid == INVALID_TEXT_DRAW) return Coupon5050_Close(playerid, false);
    if (clickedid == C5Td[C5_CLOSE]) return Coupon5050_Close(playerid);
    if (clickedid == C5Td[C5_MILD]) return C5_SetFirst(playerid, C5_ORIGINAL);
    if (clickedid == C5Td[C5_HOT]) return C5_SetFirst(playerid, C5_SPICY);
    if (clickedid == C5Td[C5_SECOND])
    {
        if (!C5Second[playerid])
        {
            C5Second[playerid] = true;
            TextDrawShowForPlayer(playerid, C5Td[C5_SECOND_DOT]);
            C5_SetCaption(playerid, C5_NormalCaption(playerid));
        }
        return 1;
    }
    if (clickedid == C5Td[C5_CART]) return C5_AddDemo(playerid);
    return 0;
}

stock Coupon5050_Exit()
{
    for (new i; i < MAX_PLAYERS; ++i)
    {
        if (C5Open[i] && IsPlayerConnected(i)) Coupon5050_Close(i);
        Coupon5050_Reset(i);
    }
    C5_Free();
}
