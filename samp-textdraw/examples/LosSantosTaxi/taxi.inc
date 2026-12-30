// Los Santos Taxi | open.mp | include <open.mp> first.
// Created from readable SanLtd literals. Do not convert these bytes twice.
#if defined _ls_cab_included
    #endinput
#endif
#define _ls_cab_included

#define CAB_HOVER (0x82E0C2FF)
#define CAB_MAX_TOTAL (999999)

enum { CAB_IDLE, CAB_MENU, CAB_PICKUP, CAB_TRIP, CAB_PAID };
enum E_CAB_ORDER
{
    cabPickup[24], cabTarget[24], cabRange, cabLength, cabPrice
};
// Fixed fixtures. All locations are pre-encoded, single-line labels.
// Distances in metres, fare in whole dollars. No account is credited.
static const CabOrders[][E_CAB_ORDER] =
{
    { "\x8C;\x9C;pc Ca\xAE;\xA6;a-Map\x9C;\xAC;", "A\xAA;po\xA3;op\xA6; \x87;C", 400, 3800, 1280 },
    { "\x8B;ok\x9F;a\x9E; \x94;\xAE;\x9C;\xA6;\x9C;", "Xo\x9E;\xAF;\xA8; \x8B;a\x9D;\xAE;\xA2;y\x9A;a", 900, 9800, 3888 },
    { "C\xA6;a\x9A;\x9C;o\xAE;", "\x8C;\x9E;\xAC;\x9B; \x8B;epo\xAE;a", 100, 1000, 180 }
};

enum {
    DShadow,
    DSky,
    DTopCloud,
    DMidCloud,
    DLowCloud,
    DDusk,
    DSun,
    DSunLineA,
    DSunLineB,
    DSunLineC,
    DFar0,
    DFar1,
    DFar2,
    DFar3,
    DFar4,
    DFar5,
    DFar6,
    DFar7,
    DFar8,
    DFar9,
    DFar10,
    DNear0,
    DNear1,
    DNear2,
    DNear3,
    DNear4,
    DNear5,
    DNear6,
    DNear7,
    DNear8,
    DNear9,
    DNear10,
    DNear11,
    DAntenna,
    DLight0,
    DLight1,
    DLight2,
    DLight3,
    DLight4,
    DLight5,
    DLight6,
    DLight7,
    DRoad,
    DRear,
    DShadowCar,
    DTaxi,
    DMark0,
    DMark1,
    DMark2,
    DMark3,
    DMark4,
    DMark5,
    DLogo,
    DBrand,
    DShift,
    DSheet,
    DPrev,
    DNext,
    DPrevMark,
    DNextMark,
    DRuleUp,
    DLink,
    DPoint,
    DDot,
    DFinish,
    DFinishInk,
    DWhereFrom,
    DWhereTo,
    DRuleDown,
    DRangeHead,
    DRouteHead,
    DFareHead,
    DClose,
    DAccept,
    DEsc,
    DAcceptLabel,
    HShadow,
    HBase,
    HColumn,
    HMark0,
    HMark1,
    HMark2,
    HMark3,
    HMark4,
    HMark5,
    HTrack,
    CabGlobalCount
};
enum {
    DCash,
    DIndex,
    DFrom,
    DTo,
    DRange,
    DRoute,
    DFare,
    HPhase,
    HPlace,
    HMoney,
    HLeft,
    HProgress,
    CabPlayerCount
};

static Text:CabG[CabGlobalCount];
static PlayerText:CabP[MAX_PLAYERS][CabPlayerCount];
static bool:CabReady;
static CabState[MAX_PLAYERS];
static CabPage[MAX_PLAYERS];
static CabTotal[MAX_PLAYERS];
static CabRemaining[MAX_PLAYERS];

static stock Cab_CreateDesk()
{
    CabG[DShadow] = TextDrawCreate(133.000, 116.000, "LD_SPAC:white");
    if (CabG[DShadow] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DShadow], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DShadow], 384.000, 232.000);
    TextDrawColour(CabG[DShadow], 0x06091760);

    CabG[DSky] = TextDrawCreate(128.000, 108.000, "LD_SPAC:white");
    if (CabG[DSky] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DSky], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DSky], 176.000, 232.000);
    TextDrawColour(CabG[DSky], 0x22223FFF);

    CabG[DTopCloud] = TextDrawCreate(128.000, 177.000, "LD_SPAC:white");
    if (CabG[DTopCloud] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DTopCloud], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DTopCloud], 176.000, 66.000);
    TextDrawColour(CabG[DTopCloud], 0x3F3058FF);

    CabG[DMidCloud] = TextDrawCreate(128.000, 195.000, "LD_SPAC:white");
    if (CabG[DMidCloud] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DMidCloud], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DMidCloud], 176.000, 47.000);
    TextDrawColour(CabG[DMidCloud], 0x743D67FF);

    CabG[DLowCloud] = TextDrawCreate(128.000, 213.000, "LD_SPAC:white");
    if (CabG[DLowCloud] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DLowCloud], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DLowCloud], 176.000, 31.000);
    TextDrawColour(CabG[DLowCloud], 0xB55165FF);

    CabG[DDusk] = TextDrawCreate(128.000, 227.000, "LD_SPAC:white");
    if (CabG[DDusk] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DDusk], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DDusk], 176.000, 27.000);
    TextDrawColour(CabG[DDusk], 0xFA7658FF);

    CabG[DSun] = TextDrawCreate(144.500, 150.500, "LD_BEAT:chit");
    if (CabG[DSun] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DSun], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DSun], 145.000, 159.000);
    TextDrawColour(CabG[DSun], 0xFFA94BFF);

    CabG[DSunLineA] = TextDrawCreate(167.000, 213.000, "LD_SPAC:white");
    if (CabG[DSunLineA] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DSunLineA], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DSunLineA], 100.000, 1.800);
    TextDrawColour(CabG[DSunLineA], 0xC9515FFF);

    CabG[DSunLineB] = TextDrawCreate(167.000, 220.000, "LD_SPAC:white");
    if (CabG[DSunLineB] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DSunLineB], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DSunLineB], 100.000, 2.400);
    TextDrawColour(CabG[DSunLineB], 0xDA5C5DFF);

    CabG[DSunLineC] = TextDrawCreate(167.000, 228.000, "LD_SPAC:white");
    if (CabG[DSunLineC] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DSunLineC], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DSunLineC], 100.000, 3.800);
    TextDrawColour(CabG[DSunLineC], 0xEA6A5BFF);

    CabG[DFar0] = TextDrawCreate(128.000, 221.000, "LD_SPAC:white");
    if (CabG[DFar0] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DFar0], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DFar0], 21.000, 41.000);
    TextDrawColour(CabG[DFar0], 0x723454FF);

    CabG[DFar1] = TextDrawCreate(148.000, 208.000, "LD_SPAC:white");
    if (CabG[DFar1] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DFar1], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DFar1], 15.000, 54.000);
    TextDrawColour(CabG[DFar1], 0x723454FF);

    CabG[DFar2] = TextDrawCreate(162.000, 235.000, "LD_SPAC:white");
    if (CabG[DFar2] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DFar2], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DFar2], 15.000, 27.000);
    TextDrawColour(CabG[DFar2], 0x723454FF);

    CabG[DFar3] = TextDrawCreate(176.000, 218.000, "LD_SPAC:white");
    if (CabG[DFar3] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DFar3], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DFar3], 12.000, 44.000);
    TextDrawColour(CabG[DFar3], 0x723454FF);

    CabG[DFar4] = TextDrawCreate(187.000, 231.000, "LD_SPAC:white");
    if (CabG[DFar4] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DFar4], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DFar4], 9.000, 31.000);
    TextDrawColour(CabG[DFar4], 0x723454FF);

    CabG[DFar5] = TextDrawCreate(195.000, 236.000, "LD_SPAC:white");
    if (CabG[DFar5] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DFar5], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DFar5], 12.000, 26.000);
    TextDrawColour(CabG[DFar5], 0x723454FF);

    CabG[DFar6] = TextDrawCreate(233.000, 227.000, "LD_SPAC:white");
    if (CabG[DFar6] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DFar6], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DFar6], 11.000, 35.000);
    TextDrawColour(CabG[DFar6], 0x723454FF);

    CabG[DFar7] = TextDrawCreate(243.000, 207.000, "LD_SPAC:white");
    if (CabG[DFar7] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DFar7], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DFar7], 13.000, 55.000);
    TextDrawColour(CabG[DFar7], 0x723454FF);

    CabG[DFar8] = TextDrawCreate(255.000, 226.000, "LD_SPAC:white");
    if (CabG[DFar8] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DFar8], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DFar8], 23.000, 36.000);
    TextDrawColour(CabG[DFar8], 0x723454FF);

    CabG[DFar9] = TextDrawCreate(277.000, 194.000, "LD_SPAC:white");
    if (CabG[DFar9] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DFar9], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DFar9], 10.000, 68.000);
    TextDrawColour(CabG[DFar9], 0x723454FF);

    CabG[DFar10] = TextDrawCreate(286.000, 205.000, "LD_SPAC:white");
    if (CabG[DFar10] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DFar10], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DFar10], 18.000, 57.000);
    TextDrawColour(CabG[DFar10], 0x723454FF);

    CabG[DNear0] = TextDrawCreate(128.000, 191.000, "LD_SPAC:white");
    if (CabG[DNear0] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DNear0], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DNear0], 13.000, 84.000);
    TextDrawColour(CabG[DNear0], 0x302442FF);

    CabG[DNear1] = TextDrawCreate(140.000, 236.000, "LD_SPAC:white");
    if (CabG[DNear1] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DNear1], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DNear1], 17.000, 39.000);
    TextDrawColour(CabG[DNear1], 0x302442FF);

    CabG[DNear2] = TextDrawCreate(156.000, 223.000, "LD_SPAC:white");
    if (CabG[DNear2] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DNear2], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DNear2], 18.000, 52.000);
    TextDrawColour(CabG[DNear2], 0x302442FF);

    CabG[DNear3] = TextDrawCreate(173.000, 246.000, "LD_SPAC:white");
    if (CabG[DNear3] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DNear3], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DNear3], 25.000, 29.000);
    TextDrawColour(CabG[DNear3], 0x302442FF);

    CabG[DNear4] = TextDrawCreate(197.000, 251.000, "LD_SPAC:white");
    if (CabG[DNear4] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DNear4], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DNear4], 23.000, 24.000);
    TextDrawColour(CabG[DNear4], 0x302442FF);

    CabG[DNear5] = TextDrawCreate(219.000, 238.000, "LD_SPAC:white");
    if (CabG[DNear5] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DNear5], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DNear5], 19.000, 37.000);
    TextDrawColour(CabG[DNear5], 0x302442FF);

    CabG[DNear6] = TextDrawCreate(237.000, 233.000, "LD_SPAC:white");
    if (CabG[DNear6] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DNear6], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DNear6], 17.000, 42.000);
    TextDrawColour(CabG[DNear6], 0x302442FF);

    CabG[DNear7] = TextDrawCreate(252.000, 211.000, "LD_SPAC:white");
    if (CabG[DNear7] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DNear7], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DNear7], 19.000, 64.000);
    TextDrawColour(CabG[DNear7], 0x302442FF);

    CabG[DNear8] = TextDrawCreate(257.000, 205.000, "LD_SPAC:white");
    if (CabG[DNear8] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DNear8], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DNear8], 9.000, 70.000);
    TextDrawColour(CabG[DNear8], 0x302442FF);

    CabG[DNear9] = TextDrawCreate(270.000, 246.000, "LD_SPAC:white");
    if (CabG[DNear9] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DNear9], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DNear9], 14.000, 29.000);
    TextDrawColour(CabG[DNear9], 0x302442FF);

    CabG[DNear10] = TextDrawCreate(283.000, 218.000, "LD_SPAC:white");
    if (CabG[DNear10] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DNear10], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DNear10], 21.000, 57.000);
    TextDrawColour(CabG[DNear10], 0x302442FF);

    CabG[DNear11] = TextDrawCreate(294.000, 181.000, "LD_SPAC:white");
    if (CabG[DNear11] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DNear11], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DNear11], 10.000, 94.000);
    TextDrawColour(CabG[DNear11], 0x302442FF);

    CabG[DAntenna] = TextDrawCreate(261.000, 189.000, "LD_SPAC:white");
    if (CabG[DAntenna] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DAntenna], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DAntenna], 1.000, 17.000);
    TextDrawColour(CabG[DAntenna], 0x302442FF);

    CabG[DLight0] = TextDrawCreate(128.000, 202.000, "LD_SPAC:white");
    if (CabG[DLight0] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DLight0], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DLight0], 9.000, 1.700);
    TextDrawColour(CabG[DLight0], 0xDE7B66FF);

    CabG[DLight1] = TextDrawCreate(128.000, 206.000, "LD_SPAC:white");
    if (CabG[DLight1] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DLight1], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DLight1], 9.000, 1.700);
    TextDrawColour(CabG[DLight1], 0xDE7B66FF);

    CabG[DLight2] = TextDrawCreate(158.000, 230.000, "LD_SPAC:white");
    if (CabG[DLight2] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DLight2], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DLight2], 10.000, 1.700);
    TextDrawColour(CabG[DLight2], 0xDE7B66FF);

    CabG[DLight3] = TextDrawCreate(255.000, 218.000, "LD_SPAC:white");
    if (CabG[DLight3] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DLight3], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DLight3], 12.000, 1.700);
    TextDrawColour(CabG[DLight3], 0xDE7B66FF);

    CabG[DLight4] = TextDrawCreate(255.000, 223.000, "LD_SPAC:white");
    if (CabG[DLight4] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DLight4], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DLight4], 12.000, 1.700);
    TextDrawColour(CabG[DLight4], 0xDE7B66FF);

    CabG[DLight5] = TextDrawCreate(289.000, 228.000, "LD_SPAC:white");
    if (CabG[DLight5] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DLight5], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DLight5], 15.000, 1.700);
    TextDrawColour(CabG[DLight5], 0xDE7B66FF);

    CabG[DLight6] = TextDrawCreate(298.000, 192.000, "LD_SPAC:white");
    if (CabG[DLight6] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DLight6], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DLight6], 6.000, 1.700);
    TextDrawColour(CabG[DLight6], 0xDE7B66FF);

    CabG[DLight7] = TextDrawCreate(298.000, 196.000, "LD_SPAC:white");
    if (CabG[DLight7] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DLight7], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DLight7], 6.000, 1.700);
    TextDrawColour(CabG[DLight7], 0xDE7B66FF);

    CabG[DRoad] = TextDrawCreate(128.000, 264.000, "LD_SPAC:white");
    if (CabG[DRoad] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DRoad], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DRoad], 176.000, 76.000);
    TextDrawColour(CabG[DRoad], 0x181929FF);

    CabG[DRear] = TextDrawCreate(119.000, 261.000, "LD_BEAT:chit");
    if (CabG[DRear] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DRear], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DRear], 158.000, 24.000);
    TextDrawColour(CabG[DRear], 0x070A18FF);

    CabG[DShadowCar] = TextDrawCreate(145.000, 277.000, "LD_BEAT:chit");
    if (CabG[DShadowCar] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DShadowCar], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DShadowCar], 172.000, 26.000);
    TextDrawColour(CabG[DShadowCar], 0x070A18FF);

    CabG[DTaxi] = TextDrawCreate(128.000, 157.000, "_");
    if (CabG[DTaxi] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DTaxi], TEXT_DRAW_FONT_MODEL_PREVIEW);
    TextDrawTextSize(CabG[DTaxi], 170.000, 193.000);
    TextDrawColour(CabG[DTaxi], 0xFFFFFFFF);
    TextDrawBackgroundColour(CabG[DTaxi], 0x00000000);
    TextDrawSetPreviewModel(CabG[DTaxi], 420);
    TextDrawSetPreviewRot(CabG[DTaxi], -11.0, 0.0, 53.0, 0.86);
    TextDrawSetPreviewVehicleColours(CabG[DTaxi], 6, 1);

    CabG[DMark0] = TextDrawCreate(144.000, 317.000, "LD_SPAC:white");
    if (CabG[DMark0] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DMark0], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DMark0], 5.000, 5.000);
    TextDrawColour(CabG[DMark0], 0xFFBE2DFF);

    CabG[DMark1] = TextDrawCreate(149.000, 322.000, "LD_SPAC:white");
    if (CabG[DMark1] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DMark1], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DMark1], 5.000, 5.000);
    TextDrawColour(CabG[DMark1], 0xFFBE2DFF);

    CabG[DMark2] = TextDrawCreate(154.000, 317.000, "LD_SPAC:white");
    if (CabG[DMark2] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DMark2], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DMark2], 5.000, 5.000);
    TextDrawColour(CabG[DMark2], 0xFFBE2DFF);

    CabG[DMark3] = TextDrawCreate(159.000, 322.000, "LD_SPAC:white");
    if (CabG[DMark3] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DMark3], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DMark3], 5.000, 5.000);
    TextDrawColour(CabG[DMark3], 0xFFBE2DFF);

    CabG[DMark4] = TextDrawCreate(164.000, 317.000, "LD_SPAC:white");
    if (CabG[DMark4] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DMark4], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DMark4], 5.000, 5.000);
    TextDrawColour(CabG[DMark4], 0xFFBE2DFF);

    CabG[DMark5] = TextDrawCreate(169.000, 322.000, "LD_SPAC:white");
    if (CabG[DMark5] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DMark5], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DMark5], 5.000, 5.000);
    TextDrawColour(CabG[DMark5], 0xFFBE2DFF);

    CabG[DLogo] = TextDrawCreate(216.000, 115.000, "Los Santos");
    if (CabG[DLogo] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DLogo], TEXT_DRAW_FONT_0);
    TextDrawLetterSize(CabG[DLogo], 0.670, 2.320);
    TextDrawTextSize(CabG[DLogo], 640.0, 640.0);
    TextDrawAlignment(CabG[DLogo], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(CabG[DLogo], 0);
    TextDrawSetOutline(CabG[DLogo], 0);
    TextDrawSetProportional(CabG[DLogo], true);
    TextDrawColour(CabG[DLogo], 0xFFF5D9FF);

    CabG[DBrand] = TextDrawCreate(216.000, 131.000, "TAXI");
    if (CabG[DBrand] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DBrand], TEXT_DRAW_FONT_1);
    TextDrawLetterSize(CabG[DBrand], 1.660, 5.200);
    TextDrawTextSize(CabG[DBrand], 640.0, 640.0);
    TextDrawAlignment(CabG[DBrand], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(CabG[DBrand], 0);
    TextDrawSetOutline(CabG[DBrand], 0);
    TextDrawSetProportional(CabG[DBrand], true);
    TextDrawColour(CabG[DBrand], 0xFFBE2DFF);

    CabG[DShift] = TextDrawCreate(180.000, 315.000, "\x88;a c\xAF;e\xAE;y");
    if (CabG[DShift] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DShift], TEXT_DRAW_FONT_2);
    TextDrawLetterSize(CabG[DShift], 0.260, 1.240);
    TextDrawTextSize(CabG[DShift], 640.0, 0.0);
    TextDrawAlignment(CabG[DShift], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(CabG[DShift], 0);
    TextDrawSetOutline(CabG[DShift], 0);
    TextDrawSetProportional(CabG[DShift], true);
    TextDrawColour(CabG[DShift], 0xD8CEE3FF);

    CabG[DSheet] = TextDrawCreate(304.000, 108.000, "LD_SPAC:white");
    if (CabG[DSheet] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DSheet], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DSheet], 208.000, 232.000);
    TextDrawColour(CabG[DSheet], 0xFFF8E6FF);

    // @action DPrev | handler=Cab_Move | guard=menu owner + live handle
    CabG[DPrev] = TextDrawCreate(427.000, 118.000, "LD_SPAC:white");
    if (CabG[DPrev] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DPrev], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DPrev], 32.000, 28.000);
    TextDrawColour(CabG[DPrev], 0xE9E1CDFF);
    TextDrawSetSelectable(CabG[DPrev], true);

    // @action DNext | handler=Cab_Move | guard=menu owner + live handle
    CabG[DNext] = TextDrawCreate(464.000, 118.000, "LD_SPAC:white");
    if (CabG[DNext] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DNext], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DNext], 32.000, 28.000);
    TextDrawColour(CabG[DNext], 0xE9E1CDFF);
    TextDrawSetSelectable(CabG[DNext], true);

    CabG[DPrevMark] = TextDrawCreate(443.000, 122.000, "<");
    if (CabG[DPrevMark] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DPrevMark], TEXT_DRAW_FONT_1);
    TextDrawLetterSize(CabG[DPrevMark], 0.540, 2.100);
    TextDrawTextSize(CabG[DPrevMark], 640.0, 640.0);
    TextDrawAlignment(CabG[DPrevMark], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(CabG[DPrevMark], 0);
    TextDrawSetOutline(CabG[DPrevMark], 0);
    TextDrawSetProportional(CabG[DPrevMark], true);
    TextDrawColour(CabG[DPrevMark], 0x181929FF);

    CabG[DNextMark] = TextDrawCreate(480.000, 122.000, ">");
    if (CabG[DNextMark] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DNextMark], TEXT_DRAW_FONT_1);
    TextDrawLetterSize(CabG[DNextMark], 0.540, 2.100);
    TextDrawTextSize(CabG[DNextMark], 640.0, 640.0);
    TextDrawAlignment(CabG[DNextMark], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(CabG[DNextMark], 0);
    TextDrawSetOutline(CabG[DNextMark], 0);
    TextDrawSetProportional(CabG[DNextMark], true);
    TextDrawColour(CabG[DNextMark], 0x181929FF);

    CabG[DRuleUp] = TextDrawCreate(320.000, 158.000, "LD_SPAC:white");
    if (CabG[DRuleUp] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DRuleUp], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DRuleUp], 176.000, 1.000);
    TextDrawColour(CabG[DRuleUp], 0xDAD1B9FF);

    CabG[DLink] = TextDrawCreate(326.000, 186.000, "LD_SPAC:white");
    if (CabG[DLink] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DLink], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DLink], 1.800, 43.000);
    TextDrawColour(CabG[DLink], 0xB0A99CFF);

    CabG[DPoint] = TextDrawCreate(317.500, 173.500, "LD_BEAT:chit");
    if (CabG[DPoint] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DPoint], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DPoint], 19.000, 21.000);
    TextDrawColour(CabG[DPoint], 0x181929FF);

    CabG[DDot] = TextDrawCreate(322.500, 179.000, "LD_BEAT:chit");
    if (CabG[DDot] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DDot], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DDot], 9.000, 10.000);
    TextDrawColour(CabG[DDot], 0xFFF8E6FF);

    CabG[DFinish] = TextDrawCreate(322.500, 222.000, "LD_SPAC:white");
    if (CabG[DFinish] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DFinish], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DFinish], 9.000, 10.000);
    TextDrawColour(CabG[DFinish], 0x181929FF);

    CabG[DFinishInk] = TextDrawCreate(325.000, 225.000, "LD_SPAC:white");
    if (CabG[DFinishInk] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DFinishInk], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DFinishInk], 4.000, 4.000);
    TextDrawColour(CabG[DFinishInk], 0xFFBE2DFF);

    CabG[DWhereFrom] = TextDrawCreate(342.000, 166.000, "\x8C;o\x9A;a\xA4;a");
    if (CabG[DWhereFrom] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DWhereFrom], TEXT_DRAW_FONT_2);
    TextDrawLetterSize(CabG[DWhereFrom], 0.246, 1.130);
    TextDrawTextSize(CabG[DWhereFrom], 640.0, 0.0);
    TextDrawAlignment(CabG[DWhereFrom], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(CabG[DWhereFrom], 0);
    TextDrawSetOutline(CabG[DWhereFrom], 0);
    TextDrawSetProportional(CabG[DWhereFrom], true);
    TextDrawColour(CabG[DWhereFrom], 0x69616AFF);

    CabG[DWhereTo] = TextDrawCreate(342.000, 206.000, "Ky\x9A;a");
    if (CabG[DWhereTo] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DWhereTo], TEXT_DRAW_FONT_2);
    TextDrawLetterSize(CabG[DWhereTo], 0.246, 1.130);
    TextDrawTextSize(CabG[DWhereTo], 640.0, 0.0);
    TextDrawAlignment(CabG[DWhereTo], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(CabG[DWhereTo], 0);
    TextDrawSetOutline(CabG[DWhereTo], 0);
    TextDrawSetProportional(CabG[DWhereTo], true);
    TextDrawColour(CabG[DWhereTo], 0x69616AFF);

    CabG[DRuleDown] = TextDrawCreate(320.000, 245.000, "LD_SPAC:white");
    if (CabG[DRuleDown] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DRuleDown], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DRuleDown], 176.000, 1.000);
    TextDrawColour(CabG[DRuleDown], 0xDAD1B9FF);

    CabG[DRangeHead] = TextDrawCreate(320.000, 254.000, "\x83;o k\x9E;\x9C;e\xAE;\xA6;a");
    if (CabG[DRangeHead] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DRangeHead], TEXT_DRAW_FONT_2);
    TextDrawLetterSize(CabG[DRangeHead], 0.205, 1.080);
    TextDrawTextSize(CabG[DRangeHead], 640.0, 0.0);
    TextDrawAlignment(CabG[DRangeHead], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(CabG[DRangeHead], 0);
    TextDrawSetOutline(CabG[DRangeHead], 0);
    TextDrawSetProportional(CabG[DRangeHead], true);
    TextDrawColour(CabG[DRangeHead], 0x69616AFF);

    CabG[DRouteHead] = TextDrawCreate(383.000, 254.000, "\x8C;oe\x9F;\x9A;ka");
    if (CabG[DRouteHead] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DRouteHead], TEXT_DRAW_FONT_2);
    TextDrawLetterSize(CabG[DRouteHead], 0.205, 1.080);
    TextDrawTextSize(CabG[DRouteHead], 640.0, 0.0);
    TextDrawAlignment(CabG[DRouteHead], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(CabG[DRouteHead], 0);
    TextDrawSetOutline(CabG[DRouteHead], 0);
    TextDrawSetProportional(CabG[DRouteHead], true);
    TextDrawColour(CabG[DRouteHead], 0x69616AFF);

    CabG[DFareHead] = TextDrawCreate(496.000, 254.000, "O\xA3;\x9E;a\xA6;a");
    if (CabG[DFareHead] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DFareHead], TEXT_DRAW_FONT_2);
    TextDrawLetterSize(CabG[DFareHead], 0.205, 1.080);
    TextDrawTextSize(CabG[DFareHead], 0.0, 0.0);
    TextDrawAlignment(CabG[DFareHead], TEXT_DRAW_ALIGN_RIGHT);
    TextDrawSetShadow(CabG[DFareHead], 0);
    TextDrawSetOutline(CabG[DFareHead], 0);
    TextDrawSetProportional(CabG[DFareHead], true);
    TextDrawColour(CabG[DFareHead], 0x69616AFF);

    // @action DClose | handler=Cab_Close | guard=menu owner + live handle
    CabG[DClose] = TextDrawCreate(320.000, 293.000, "LD_SPAC:white");
    if (CabG[DClose] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DClose], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DClose], 40.000, 28.000);
    TextDrawColour(CabG[DClose], 0xE9E1CDFF);
    TextDrawSetSelectable(CabG[DClose], true);

    // @action DAccept | handler=Cab_Accept | guard=menu owner + live handle
    CabG[DAccept] = TextDrawCreate(366.000, 293.000, "LD_SPAC:white");
    if (CabG[DAccept] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DAccept], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[DAccept], 130.000, 28.000);
    TextDrawColour(CabG[DAccept], 0xFFBE2DFF);
    TextDrawSetSelectable(CabG[DAccept], true);

    CabG[DEsc] = TextDrawCreate(340.000, 299.000, "ESC");
    if (CabG[DEsc] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DEsc], TEXT_DRAW_FONT_2);
    TextDrawLetterSize(CabG[DEsc], 0.298, 1.490);
    TextDrawTextSize(CabG[DEsc], 640.0, 640.0);
    TextDrawAlignment(CabG[DEsc], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(CabG[DEsc], 0);
    TextDrawSetOutline(CabG[DEsc], 0);
    TextDrawSetProportional(CabG[DEsc], true);
    TextDrawColour(CabG[DEsc], 0x181929FF);

    CabG[DAcceptLabel] = TextDrawCreate(431.000, 298.000, "\x8C;p\x9C;\xAE;\xAC;\xA6;\xA9; \x9F;aka\x9F;");
    if (CabG[DAcceptLabel] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[DAcceptLabel], TEXT_DRAW_FONT_1);
    TextDrawLetterSize(CabG[DAcceptLabel], 0.346, 1.655);
    TextDrawTextSize(CabG[DAcceptLabel], 640.0, 640.0);
    TextDrawAlignment(CabG[DAcceptLabel], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(CabG[DAcceptLabel], 0);
    TextDrawSetOutline(CabG[DAcceptLabel], 0);
    TextDrawSetProportional(CabG[DAcceptLabel], true);
    TextDrawColour(CabG[DAcceptLabel], 0x181929FF);
    return 1;
}

static stock Cab_CreateMeter()
{
    CabG[HShadow] = TextDrawCreate(206.000, 361.000, "LD_SPAC:white");
    if (CabG[HShadow] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[HShadow], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[HShadow], 234.000, 61.000);
    TextDrawColour(CabG[HShadow], 0x06091760);

    CabG[HBase] = TextDrawCreate(203.000, 357.000, "LD_SPAC:white");
    if (CabG[HBase] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[HBase], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[HBase], 234.000, 61.000);
    TextDrawColour(CabG[HBase], 0x181929FF);

    CabG[HColumn] = TextDrawCreate(358.000, 366.000, "LD_SPAC:white");
    if (CabG[HColumn] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[HColumn], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[HColumn], 1.000, 39.000);
    TextDrawColour(CabG[HColumn], 0x4C465BFF);

    CabG[HMark0] = TextDrawCreate(215.000, 369.000, "LD_SPAC:white");
    if (CabG[HMark0] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[HMark0], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[HMark0], 4.000, 4.000);
    TextDrawColour(CabG[HMark0], 0xFFBE2DFF);

    CabG[HMark1] = TextDrawCreate(219.000, 373.000, "LD_SPAC:white");
    if (CabG[HMark1] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[HMark1], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[HMark1], 4.000, 4.000);
    TextDrawColour(CabG[HMark1], 0xFFBE2DFF);

    CabG[HMark2] = TextDrawCreate(223.000, 369.000, "LD_SPAC:white");
    if (CabG[HMark2] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[HMark2], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[HMark2], 4.000, 4.000);
    TextDrawColour(CabG[HMark2], 0xFFBE2DFF);

    CabG[HMark3] = TextDrawCreate(227.000, 373.000, "LD_SPAC:white");
    if (CabG[HMark3] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[HMark3], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[HMark3], 4.000, 4.000);
    TextDrawColour(CabG[HMark3], 0xFFBE2DFF);

    CabG[HMark4] = TextDrawCreate(231.000, 369.000, "LD_SPAC:white");
    if (CabG[HMark4] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[HMark4], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[HMark4], 4.000, 4.000);
    TextDrawColour(CabG[HMark4], 0xFFBE2DFF);

    CabG[HMark5] = TextDrawCreate(235.000, 373.000, "LD_SPAC:white");
    if (CabG[HMark5] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[HMark5], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[HMark5], 4.000, 4.000);
    TextDrawColour(CabG[HMark5], 0xFFBE2DFF);

    CabG[HTrack] = TextDrawCreate(203.000, 414.000, "LD_SPAC:white");
    if (CabG[HTrack] == INVALID_TEXT_DRAW) return 0;
    TextDrawFont(CabG[HTrack], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawTextSize(CabG[HTrack], 234.000, 4.000);
    TextDrawColour(CabG[HTrack], 0x544866FF);
    return 1;
}

static stock Cab_CreateDeskData(playerid)
{
    // @ui DCash | scope=player | source=CabTotal | update=open | overflow=stop before $999999
    CabP[playerid][DCash] = CreatePlayerTextDraw(playerid, 288.000, 312.000, "$ 0");
    if (CabP[playerid][DCash] == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, CabP[playerid][DCash], TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(playerid, CabP[playerid][DCash], 0.366, 1.740);
    PlayerTextDrawTextSize(playerid, CabP[playerid][DCash], 0.0, 0.0);
    PlayerTextDrawAlignment(playerid, CabP[playerid][DCash], TEXT_DRAW_ALIGN_RIGHT);
    PlayerTextDrawSetShadow(playerid, CabP[playerid][DCash], 0);
    PlayerTextDrawSetOutline(playerid, CabP[playerid][DCash], 0);
    PlayerTextDrawSetProportional(playerid, CabP[playerid][DCash], true);
    PlayerTextDrawColour(playerid, CabP[playerid][DCash], 0xFFF5D9FF);

    // @ui DIndex | scope=player | source=CabPage | update=open,move | overflow=01..03
    CabP[playerid][DIndex] = CreatePlayerTextDraw(playerid, 320.000, 121.000, "\x88;aka\x9F; 01 / 03");
    if (CabP[playerid][DIndex] == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, CabP[playerid][DIndex], TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(playerid, CabP[playerid][DIndex], 0.457, 2.040);
    PlayerTextDrawTextSize(playerid, CabP[playerid][DIndex], 640.0, 0.0);
    PlayerTextDrawAlignment(playerid, CabP[playerid][DIndex], TEXT_DRAW_ALIGN_LEFT);
    PlayerTextDrawSetShadow(playerid, CabP[playerid][DIndex], 0);
    PlayerTextDrawSetOutline(playerid, CabP[playerid][DIndex], 0);
    PlayerTextDrawSetProportional(playerid, CabP[playerid][DIndex], true);
    PlayerTextDrawColour(playerid, CabP[playerid][DIndex], 0x181929FF);

    // @ui DFrom | scope=player | source=CabOrders | update=open,move | overflow=closed set
    CabP[playerid][DFrom] = CreatePlayerTextDraw(playerid, 342.000, 177.000, "\x8C;\x9C;pc Ca\xAE;\xA6;a-Map\x9C;\xAC;");
    if (CabP[playerid][DFrom] == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, CabP[playerid][DFrom], TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(playerid, CabP[playerid][DFrom], 0.448, 1.825);
    PlayerTextDrawTextSize(playerid, CabP[playerid][DFrom], 640.0, 0.0);
    PlayerTextDrawAlignment(playerid, CabP[playerid][DFrom], TEXT_DRAW_ALIGN_LEFT);
    PlayerTextDrawSetShadow(playerid, CabP[playerid][DFrom], 0);
    PlayerTextDrawSetOutline(playerid, CabP[playerid][DFrom], 0);
    PlayerTextDrawSetProportional(playerid, CabP[playerid][DFrom], true);
    PlayerTextDrawColour(playerid, CabP[playerid][DFrom], 0x181929FF);

    // @ui DTo | scope=player | source=CabOrders | update=open,move | overflow=closed set
    CabP[playerid][DTo] = CreatePlayerTextDraw(playerid, 342.000, 217.000, "A\xAA;po\xA3;op\xA6; \x87;C");
    if (CabP[playerid][DTo] == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, CabP[playerid][DTo], TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(playerid, CabP[playerid][DTo], 0.448, 1.825);
    PlayerTextDrawTextSize(playerid, CabP[playerid][DTo], 640.0, 0.0);
    PlayerTextDrawAlignment(playerid, CabP[playerid][DTo], TEXT_DRAW_ALIGN_LEFT);
    PlayerTextDrawSetShadow(playerid, CabP[playerid][DTo], 0);
    PlayerTextDrawSetOutline(playerid, CabP[playerid][DTo], 0);
    PlayerTextDrawSetProportional(playerid, CabP[playerid][DTo], true);
    PlayerTextDrawColour(playerid, CabP[playerid][DTo], 0x181929FF);

    // @ui DRange | scope=player | source=CabOrders | update=open,move | overflow=100..900 m
    CabP[playerid][DRange] = CreatePlayerTextDraw(playerid, 320.000, 264.000, "400 \xAF;");
    if (CabP[playerid][DRange] == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, CabP[playerid][DRange], TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(playerid, CabP[playerid][DRange], 0.353, 1.650);
    PlayerTextDrawTextSize(playerid, CabP[playerid][DRange], 640.0, 0.0);
    PlayerTextDrawAlignment(playerid, CabP[playerid][DRange], TEXT_DRAW_ALIGN_LEFT);
    PlayerTextDrawSetShadow(playerid, CabP[playerid][DRange], 0);
    PlayerTextDrawSetOutline(playerid, CabP[playerid][DRange], 0);
    PlayerTextDrawSetProportional(playerid, CabP[playerid][DRange], true);
    PlayerTextDrawColour(playerid, CabP[playerid][DRange], 0x181929FF);

    // @ui DRoute | scope=player | source=CabOrders | update=open,move | overflow=1.0..9.9 km
    CabP[playerid][DRoute] = CreatePlayerTextDraw(playerid, 383.000, 264.000, "3,8 k\xAF;");
    if (CabP[playerid][DRoute] == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, CabP[playerid][DRoute], TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(playerid, CabP[playerid][DRoute], 0.353, 1.650);
    PlayerTextDrawTextSize(playerid, CabP[playerid][DRoute], 640.0, 0.0);
    PlayerTextDrawAlignment(playerid, CabP[playerid][DRoute], TEXT_DRAW_ALIGN_LEFT);
    PlayerTextDrawSetShadow(playerid, CabP[playerid][DRoute], 0);
    PlayerTextDrawSetOutline(playerid, CabP[playerid][DRoute], 0);
    PlayerTextDrawSetProportional(playerid, CabP[playerid][DRoute], true);
    PlayerTextDrawColour(playerid, CabP[playerid][DRoute], 0x181929FF);

    // @ui DFare | scope=player | source=CabOrders | update=open,move | overflow=$1..9999
    CabP[playerid][DFare] = CreatePlayerTextDraw(playerid, 496.000, 261.000, "$ 1280");
    if (CabP[playerid][DFare] == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, CabP[playerid][DFare], TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(playerid, CabP[playerid][DFare], 0.433, 2.040);
    PlayerTextDrawTextSize(playerid, CabP[playerid][DFare], 0.0, 0.0);
    PlayerTextDrawAlignment(playerid, CabP[playerid][DFare], TEXT_DRAW_ALIGN_RIGHT);
    PlayerTextDrawSetShadow(playerid, CabP[playerid][DFare], 0);
    PlayerTextDrawSetOutline(playerid, CabP[playerid][DFare], 0);
    PlayerTextDrawSetProportional(playerid, CabP[playerid][DFare], true);
    PlayerTextDrawColour(playerid, CabP[playerid][DFare], 0x181929FF);
    return 1;
}

static stock Cab_CreateMeterData(playerid)
{
    // @ui HPhase | scope=player | source=CabState | update=accept,board,finish | overflow=3 labels
    CabP[playerid][HPhase] = CreatePlayerTextDraw(playerid, 246.000, 367.000, "K \xA3;acca\x9B;\x9C;py");
    if (CabP[playerid][HPhase] == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, CabP[playerid][HPhase], TEXT_DRAW_FONT_2);
    PlayerTextDrawLetterSize(playerid, CabP[playerid][HPhase], 0.266, 1.220);
    PlayerTextDrawTextSize(playerid, CabP[playerid][HPhase], 640.0, 0.0);
    PlayerTextDrawAlignment(playerid, CabP[playerid][HPhase], TEXT_DRAW_ALIGN_LEFT);
    PlayerTextDrawSetShadow(playerid, CabP[playerid][HPhase], 0);
    PlayerTextDrawSetOutline(playerid, CabP[playerid][HPhase], 0);
    PlayerTextDrawSetProportional(playerid, CabP[playerid][HPhase], true);
    PlayerTextDrawColour(playerid, CabP[playerid][HPhase], 0xFFBE2DFF);

    // @ui HPlace | scope=player | source=CabOrders | update=accept,board,finish | overflow=closed set
    CabP[playerid][HPlace] = CreatePlayerTextDraw(playerid, 215.000, 382.000, "\x8C;\x9C;pc Ca\xAE;\xA6;a-Map\x9C;\xAC;");
    if (CabP[playerid][HPlace] == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, CabP[playerid][HPlace], TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(playerid, CabP[playerid][HPlace], 0.424, 1.890);
    PlayerTextDrawTextSize(playerid, CabP[playerid][HPlace], 640.0, 0.0);
    PlayerTextDrawAlignment(playerid, CabP[playerid][HPlace], TEXT_DRAW_ALIGN_LEFT);
    PlayerTextDrawSetShadow(playerid, CabP[playerid][HPlace], 0);
    PlayerTextDrawSetOutline(playerid, CabP[playerid][HPlace], 0);
    PlayerTextDrawSetProportional(playerid, CabP[playerid][HPlace], true);
    PlayerTextDrawColour(playerid, CabP[playerid][HPlace], 0xFFF8E6FF);

    // @ui HMoney | scope=player | source=CabOrders | update=accept | overflow=$1..9999
    CabP[playerid][HMoney] = CreatePlayerTextDraw(playerid, 425.000, 365.000, "$ 1280");
    if (CabP[playerid][HMoney] == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, CabP[playerid][HMoney], TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(playerid, CabP[playerid][HMoney], 0.352, 1.520);
    PlayerTextDrawTextSize(playerid, CabP[playerid][HMoney], 0.0, 0.0);
    PlayerTextDrawAlignment(playerid, CabP[playerid][HMoney], TEXT_DRAW_ALIGN_RIGHT);
    PlayerTextDrawSetShadow(playerid, CabP[playerid][HMoney], 0);
    PlayerTextDrawSetOutline(playerid, CabP[playerid][HMoney], 0);
    PlayerTextDrawSetProportional(playerid, CabP[playerid][HMoney], true);
    PlayerTextDrawColour(playerid, CabP[playerid][HMoney], 0xFFBE2DFF);

    // @ui HLeft | scope=player | source=CabRemaining | update=distance,finish | overflow=0..9900 m
    CabP[playerid][HLeft] = CreatePlayerTextDraw(playerid, 425.000, 382.000, "400 \xAF;");
    if (CabP[playerid][HLeft] == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, CabP[playerid][HLeft], TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(playerid, CabP[playerid][HLeft], 0.392, 1.880);
    PlayerTextDrawTextSize(playerid, CabP[playerid][HLeft], 0.0, 0.0);
    PlayerTextDrawAlignment(playerid, CabP[playerid][HLeft], TEXT_DRAW_ALIGN_RIGHT);
    PlayerTextDrawSetShadow(playerid, CabP[playerid][HLeft], 0);
    PlayerTextDrawSetOutline(playerid, CabP[playerid][HLeft], 0);
    PlayerTextDrawSetProportional(playerid, CabP[playerid][HLeft], true);
    PlayerTextDrawColour(playerid, CabP[playerid][HLeft], 0xFFF8E6FF);

    // @ui HProgress | scope=player | source=CabRemaining | update=distance,finish | overflow=3..234
    CabP[playerid][HProgress] = CreatePlayerTextDraw(playerid, 203.000, 414.000, "LD_SPAC:white");
    if (CabP[playerid][HProgress] == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, CabP[playerid][HProgress], TEXT_DRAW_FONT_SPRITE_DRAW);
    PlayerTextDrawTextSize(playerid, CabP[playerid][HProgress], 3.000, 4.000);
    PlayerTextDrawColour(playerid, CabP[playerid][HProgress], 0xFFBE2DFF);
    return 1;
}

static stock Cab_ReleaseGlobals()
{
    for (new id; id < CabGlobalCount; ++id)
    {
        if (CabG[id] != INVALID_TEXT_DRAW)
        {
            TextDrawDestroy(CabG[id]);
            CabG[id] = INVALID_TEXT_DRAW;
        }
    }
    CabReady = false;
}

static stock Cab_ReleaseData(playerid)
{
    for (new id; id < CabPlayerCount; ++id)
    {
        if (CabP[playerid][id] != INVALID_PLAYER_TEXT_DRAW)
        {
            PlayerTextDrawDestroy(playerid, CabP[playerid][id]);
            CabP[playerid][id] = INVALID_PLAYER_TEXT_DRAW;
        }
    }
}

// Use only on boot, connect and disconnect. The server discards PTD on disconnect.
stock Cab_Reset(playerid)
{
    CabState[playerid] = CAB_IDLE;
    CabPage[playerid] = CabTotal[playerid] = CabRemaining[playerid] = 0;
    for (new i; i < CabPlayerCount; ++i)
        CabP[playerid][i] = INVALID_PLAYER_TEXT_DRAW;
}

stock Cab_Init()
{
    if (CabReady) return 1;
    for (new id; id < MAX_PLAYERS; ++id) Cab_Reset(id);
    for (new i; i < CabGlobalCount; ++i) CabG[i] = INVALID_TEXT_DRAW;
    if (!Cab_CreateDesk() || !Cab_CreateMeter())
    {
        Cab_ReleaseGlobals();
        return 0;
    }
    CabReady = true;
    return 1;
}

stock Cab_GetState(playerid)
{
    return CabState[playerid];
}

stock Cab_Close(playerid, bool:cancelSelection = true)
{
    new phase = CabState[playerid];
    if (phase == CAB_IDLE) return 0;
    CabState[playerid] = CAB_IDLE;
    CabRemaining[playerid] = 0;
    new first = (phase == CAB_MENU) ? 0 : HShadow;
    new last = (phase == CAB_MENU) ? HShadow : CabGlobalCount;
    for (new id = first; id < last; ++id)
        TextDrawHideForPlayer(playerid, CabG[id]);
    Cab_ReleaseData(playerid);
    if (phase == CAB_MENU && cancelSelection) CancelSelectTextDraw(playerid);
    return 1;
}

stock Cab_Shutdown()
{
    if (!CabReady) return 0;
    for (new id; id < MAX_PLAYERS; ++id)
    {
        if (IsPlayerConnected(id)) Cab_Close(id);
        Cab_Reset(id);
    }
    Cab_ReleaseGlobals();
    return 1;
}

static stock Cab_Distance(out[], size, metres)
{
    if (metres < 1000)
        format(out, size, "%d \xAF;", metres);
    else
        format(out, size, "%d,%d k\xAF;", metres / 1000, (metres % 1000) / 100);
}

static stock Cab_LoadOrder(playerid)
{
    new page = CabPage[playerid], line[32];
    format(line, sizeof line, "\x88;aka\x9F; %02d / %02d", page + 1, sizeof CabOrders);
    PlayerTextDrawSetString(playerid, CabP[playerid][DIndex], line);
    PlayerTextDrawSetString(playerid, CabP[playerid][DFrom], CabOrders[page][cabPickup]);
    PlayerTextDrawSetString(playerid, CabP[playerid][DTo], CabOrders[page][cabTarget]);
    Cab_Distance(line, sizeof line, CabOrders[page][cabRange]);
    PlayerTextDrawSetString(playerid, CabP[playerid][DRange], line);
    Cab_Distance(line, sizeof line, CabOrders[page][cabLength]);
    PlayerTextDrawSetString(playerid, CabP[playerid][DRoute], line);
    format(line, sizeof line, "$ %d", CabOrders[page][cabPrice]);
    PlayerTextDrawSetString(playerid, CabP[playerid][DFare], line);
}

// Caller grants exclusive ownership of SelectTextDraw before opening.
stock Cab_Open(playerid)
{
    if (!CabReady || !IsPlayerConnected(playerid)) return 0;
    if (CabState[playerid] == CAB_PAID) Cab_Close(playerid);
    if (CabState[playerid] != CAB_IDLE) return 0;
    if (!Cab_CreateDeskData(playerid))
    {
        Cab_ReleaseData(playerid);
        return 0;
    }
    new line[16];
    format(line, sizeof line, "$ %d", CabTotal[playerid]);
    PlayerTextDrawSetString(playerid, CabP[playerid][DCash], line);
    Cab_LoadOrder(playerid);
    CabState[playerid] = CAB_MENU;
    for (new id; id < HShadow; ++id) TextDrawShowForPlayer(playerid, CabG[id]);
    for (new id; id < HPhase; ++id) PlayerTextDrawShow(playerid, CabP[playerid][id]);
    SelectTextDraw(playerid, CAB_HOVER);
    return 1;
}

static stock Cab_Move(playerid, delta)
{
    CabPage[playerid] = (CabPage[playerid] + delta + sizeof CabOrders) % sizeof CabOrders;
    Cab_LoadOrder(playerid);
    return 1;
}

static stock Cab_LegLength(playerid)
{
    new page = CabPage[playerid];
    if (CabState[playerid] == CAB_PICKUP) return CabOrders[page][cabRange];
    return CabOrders[page][cabLength];
}

static stock Cab_DrawDistance(playerid, bool:refresh)
{
    new line[16], left = CabRemaining[playerid], length = Cab_LegLength(playerid);
    Cab_Distance(line, sizeof line, left);
    PlayerTextDrawSetString(playerid, CabP[playerid][HLeft], line);
    new Float:width = 3.0 + 231.0 * float(length - left) / float(length);
    PlayerTextDrawTextSize(playerid, CabP[playerid][HProgress], width, 4.0);
    if (refresh) PlayerTextDrawShow(playerid, CabP[playerid][HProgress]);
}

static stock Cab_Accept(playerid)
{
    if (CabState[playerid] != CAB_MENU) return 0;
    new page = CabPage[playerid];
    if (CabTotal[playerid] > CAB_MAX_TOTAL - CabOrders[page][cabPrice])
    {
        SendClientMessage(playerid, 0xFFBE2DFF, "Shift limit reached. Use /treset to start a new demo shift.");
        return 1;
    }
    Cab_Close(playerid);
    if (!Cab_CreateMeterData(playerid))
    {
        Cab_ReleaseData(playerid);
        SendClientMessage(playerid, 0xFFBE2DFF, "No free taxi display slots.");
        return 1;
    }
    CabState[playerid] = CAB_PICKUP;
    CabRemaining[playerid] = CabOrders[page][cabRange];
    new line[16];
    format(line, sizeof line, "$ %d", CabOrders[page][cabPrice]);
    PlayerTextDrawSetString(playerid, CabP[playerid][HMoney], line);
    PlayerTextDrawSetString(playerid, CabP[playerid][HPlace], CabOrders[page][cabPickup]);
    Cab_DrawDistance(playerid, false);
    for (new id = HShadow; id < CabGlobalCount; ++id) TextDrawShowForPlayer(playerid, CabG[id]);
    for (new id = HPhase; id < CabPlayerCount; ++id) PlayerTextDrawShow(playerid, CabP[playerid][id]);
    return 1;
}

stock Cab_Click(playerid, Text:clickedid)
{
    if (CabState[playerid] != CAB_MENU) return 0;
    if (clickedid == INVALID_TEXT_DRAW) return Cab_Close(playerid, false);
    if (clickedid == CabG[DClose]) return Cab_Close(playerid);
    if (clickedid == CabG[DPrev]) return Cab_Move(playerid, -1);
    if (clickedid == CabG[DNext]) return Cab_Move(playerid, 1);
    if (clickedid == CabG[DAccept]) return Cab_Accept(playerid);
    return 0;
}

// Feed authoritative metres for the current leg. Keep gameplay validation outside the UI.
stock Cab_UpdateDistance(playerid, metres)
{
    if (CabState[playerid] != CAB_PICKUP && CabState[playerid] != CAB_TRIP) return 0;
    if (metres < 0 || metres > Cab_LegLength(playerid)) return 0;
    if (metres == CabRemaining[playerid]) return 1;
    CabRemaining[playerid] = metres;
    Cab_DrawDistance(playerid, true);
    return 1;
}

stock Cab_Board(playerid)
{
    if (CabState[playerid] != CAB_PICKUP || CabRemaining[playerid] != 0) return 0;
    new page = CabPage[playerid];
    CabState[playerid] = CAB_TRIP;
    CabRemaining[playerid] = CabOrders[page][cabLength];
    PlayerTextDrawSetString(playerid, CabP[playerid][HPhase], "\x8B; \xA3;y\xA6;\x9C;");
    PlayerTextDrawSetString(playerid, CabP[playerid][HPlace], CabOrders[page][cabTarget]);
    Cab_DrawDistance(playerid, true);
    return 1;
}

stock Cab_Finish(playerid)
{
    if (CabState[playerid] != CAB_TRIP || CabRemaining[playerid] != 0) return 0;
    new fee = CabOrders[CabPage[playerid]][cabPrice], line[16];
    CabState[playerid] = CAB_PAID;
    CabTotal[playerid] += fee;
    format(line, sizeof line, "$ %d", fee);
    PlayerTextDrawSetString(playerid, CabP[playerid][HPhase], "\x88;aka\x9F; \xA2;\xA8;\xA3;o\x9E;\xAE;e\xAE;");
    PlayerTextDrawSetString(playerid, CabP[playerid][HMoney], "O\xA3;\x9E;a\xA6;a");
    PlayerTextDrawSetString(playerid, CabP[playerid][HLeft], line);
    return 1;
}

// Demo only. A second press completes the current leg.
stock Cab_DemoStep(playerid)
{
    new phase = CabState[playerid];
    if (phase != CAB_PICKUP && phase != CAB_TRIP) return 0;
    new half = Cab_LegLength(playerid) / 2;
    if (CabRemaining[playerid] > half) return Cab_UpdateDistance(playerid, half);
    Cab_UpdateDistance(playerid, 0);
    if (phase == CAB_PICKUP) return Cab_Board(playerid);
    return Cab_Finish(playerid);
}

stock Cab_NewShift(playerid)
{
    if (CabState[playerid] == CAB_MENU)
    {
        CabTotal[playerid] = CabPage[playerid] = 0;
        PlayerTextDrawSetString(playerid, CabP[playerid][DCash], "$ 0");
        Cab_LoadOrder(playerid);
        return 1;
    }
    Cab_Close(playerid);
    Cab_Reset(playerid);
    return Cab_Open(playerid);
}
