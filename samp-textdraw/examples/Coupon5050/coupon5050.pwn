#define FILTERSCRIPT
#include <open.mp>
#include "coupon5050.inc"

public OnFilterScriptInit()
{
    if (!Coupon5050_Init())
    {
        print("[5050] Coupon could not reserve all global textdraw handles.");
        return 0;
    }
    return 1;
}

public OnFilterScriptExit()
{
    Coupon5050_Exit();
    return 1;
}

public OnPlayerConnect(playerid)
{
    Coupon5050_Reset(playerid);
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    Coupon5050_Reset(playerid);
    return 1;
}

public OnPlayerCommandText(playerid, cmdtext[])
{
    if (strcmp(cmdtext, "/coupon", true) != 0) return 0;
    if (!Coupon5050_Open(playerid))
        SendClientMessage(playerid, 0xDD2444FF, "Coupon 5050 is unavailable.");
    return 1;
}

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    return Coupon5050_Click(playerid, clickedid);
}
