// Standalone open.mp filterscript. No game money, pickups or map changes.
#define FILTERSCRIPT
#include <open.mp>
#include "taxi.inc"

public OnFilterScriptInit()
{
    if (!Cab_Init())
    {
        print("[LS Taxi] Cannot allocate the global TextDraws.");
        return 0;
    }
    return 1;
}

public OnFilterScriptExit()
{
    Cab_Shutdown();
    return 1;
}

public OnPlayerConnect(playerid)
{
    Cab_Reset(playerid);
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    Cab_Reset(playerid);
    return 1;
}

public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
    #pragma unused killerid, reason
    Cab_Close(playerid);
    return 1;
}

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    return Cab_Click(playerid, clickedid);
}

public OnPlayerCommandText(playerid, cmdtext[])
{
    if (!strcmp(cmdtext, "/taxi", true))
    {
        if (!Cab_Open(playerid))
            SendClientMessage(playerid, 0xFFBE2DFF, "Taxi busy or unavailable. Use /tstep or /tclose.");
        else
            SendClientMessage(playerid, 0xFFBE2DFF, "Accept a ride, then use /tstep four times. /tclose cancels.");
        return 1;
    }
    if (!strcmp(cmdtext, "/tstep", true))
    {
        if (!Cab_DemoStep(playerid))
            SendClientMessage(playerid, 0xFFBE2DFF, "Use /taxi and accept a ride first.");
        return 1;
    }
    if (!strcmp(cmdtext, "/tclose", true))
    {
        Cab_Close(playerid);
        return 1;
    }
    if (!strcmp(cmdtext, "/treset", true))
    {
        if (!Cab_NewShift(playerid))
            SendClientMessage(playerid, 0xFFBE2DFF, "Taxi display unavailable.");
        return 1;
    }
    return 0;
}
