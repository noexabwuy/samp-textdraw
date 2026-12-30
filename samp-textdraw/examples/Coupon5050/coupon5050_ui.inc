#if defined _coupon5050_ui
    #endinput
#endif
#define _coupon5050_ui

// Fixed grid for open.mp. Raw Cyrillic must be baked for SanLtd before use.
#define C5_PANEL                  0
#define C5_CLOSE_BG               1
#define C5_CLOSE_X                2
#define C5_CLOSE                  3
#define C5_HEAD                   4
#define C5_CODE                   5
#define C5_OFFER                  6
#define C5_PROMO_BAR              7
#define C5_PROMO                  8
#define C5_TITLE                  9
#define C5_INFO                   10
#define C5_INFO_TWO               11
#define C5_NOTE                   12
#define C5_TERMS                  13
#define C5_TERMS_TWO              14
#define C5_DISH_ONE               15
#define C5_DISH_TWO               16
#define C5_DIV_0                  17
#define C5_DIV_1                  18
#define C5_DIV_2                  19
#define C5_DIV_3                  20
#define C5_DIV_4                  21
#define C5_MILD_SHADOW            22
#define C5_MILD_END               23
#define C5_MILD_BOTTOM            24
#define C5_MILD_PAPER             25
#define C5_MILD_FOLD              26
#define C5_MILD_BAND              27
#define C5_MILD_LIGHT             28
#define C5_MILD_BREAD             29
#define C5_MILD_RIM               30
#define C5_MILD_FILL              31
#define C5_MILD_SALAD             32
#define C5_MILD_SAUCE             33
#define C5_MILD_MEAT              34
#define C5_MILD_PEPPER            35
#define C5_MILD_CHEESE            36
#define C5_MILD_LABEL             37
#define C5_MILD_KIND              38
#define C5_MILD_EDGE              39
#define C5_MILD_HOLE              40
#define C5_MILD                   41
#define C5_HOT_SHADOW             42
#define C5_HOT_END                43
#define C5_HOT_BOTTOM             44
#define C5_HOT_PAPER              45
#define C5_HOT_FOLD               46
#define C5_HOT_BAND               47
#define C5_HOT_LIGHT              48
#define C5_HOT_BREAD              49
#define C5_HOT_RIM                50
#define C5_HOT_FILL               51
#define C5_HOT_SALAD              52
#define C5_HOT_SAUCE              53
#define C5_HOT_MEAT               54
#define C5_HOT_PEPPER             55
#define C5_HOT_CHEESE             56
#define C5_HOT_LABEL              57
#define C5_HOT_EDGE               58
#define C5_HOT_HOLE               59
#define C5_HOT                    60
#define C5_SECOND_SHADOW          61
#define C5_SECOND_END             62
#define C5_SECOND_BOTTOM          63
#define C5_SECOND_PAPER           64
#define C5_SECOND_FOLD            65
#define C5_SECOND_BAND            66
#define C5_SECOND_LIGHT           67
#define C5_SECOND_BREAD           68
#define C5_SECOND_RIM             69
#define C5_SECOND_FILL            70
#define C5_SECOND_SALAD           71
#define C5_SECOND_SAUCE           72
#define C5_SECOND_MEAT            73
#define C5_SECOND_PEPPER          74
#define C5_SECOND_CHEESE          75
#define C5_SECOND_LABEL           76
#define C5_SECOND_KIND            77
#define C5_SECOND_EDGE            78
#define C5_SECOND_HOLE            79
#define C5_SECOND                 80
#define C5_CTA_LT                 81
#define C5_CTA_LB                 82
#define C5_CTA_RT                 83
#define C5_CTA_RB                 84
#define C5_CTA_WIDE               85
#define C5_CTA_TALL               86
#define C5_CART_LABEL             87
#define C5_CART                   88
#define C5_MILD_DOT               89
#define C5_HOT_DOT                90
#define C5_SECOND_DOT             91
#define C5_PICK_FIRST             92
#define C5_PICK_SECOND            93
#define C5_ADDED                  94
#define C5_TOTAL                  95

new Text:C5Td[C5_TOTAL];
new C5Built;

stock C5_Free()
{
    while (C5Built > 0)
    {
        --C5Built;
        TextDrawDestroy(C5Td[C5Built]);
        C5Td[C5Built] = INVALID_TEXT_DRAW;
    }
}

stock C5_Build()
{
    if (C5Built == C5_TOTAL) return 1;

    C5Td[C5_PANEL] = TextDrawCreate(239.0, 8.0, "LD_SPAC:white");
    if (C5Td[C5_PANEL] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_PANEL], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_PANEL], 0xFFFFFFFF);
    TextDrawTextSize(C5Td[C5_PANEL], 162.0, 432.0);

    C5Td[C5_CLOSE_BG] = TextDrawCreate(379.5, 17.5, "LD_BEAT:chit");
    if (C5Td[C5_CLOSE_BG] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_CLOSE_BG], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_CLOSE_BG], 0xF1F1F1FF);
    TextDrawTextSize(C5Td[C5_CLOSE_BG], 18.0, 21.0);

    C5Td[C5_CLOSE_X] = TextDrawCreate(388.5, 21.65, "X");
    if (C5Td[C5_CLOSE_X] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_CLOSE_X], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_CLOSE_X], 0x525255FF);
    TextDrawLetterSize(C5Td[C5_CLOSE_X], 0.257, 1.21);
    TextDrawAlignment(C5Td[C5_CLOSE_X], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(C5Td[C5_CLOSE_X], 0);
    TextDrawSetOutline(C5Td[C5_CLOSE_X], 0);
    TextDrawSetProportional(C5Td[C5_CLOSE_X], true);
    TextDrawTextSize(C5Td[C5_CLOSE_X], 0.0, 340.0);

    // @action close | handler=Coupon5050_Click | enabled=C5Open[playerid]
    C5Td[C5_CLOSE] = TextDrawCreate(379.5, 17.5, "LD_SPAC:white");
    if (C5Td[C5_CLOSE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_CLOSE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_CLOSE], 0x00000000);
    TextDrawTextSize(C5Td[C5_CLOSE], 18.0, 21.0);
    TextDrawSetSelectable(C5Td[C5_CLOSE], true);

    C5Td[C5_HEAD] = TextDrawCreate(319.1, 12.85, "KY\x8C;OH");
    if (C5Td[C5_HEAD] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HEAD], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_HEAD], 0x080808FF);
    TextDrawLetterSize(C5Td[C5_HEAD], 0.64, 4.11);
    TextDrawAlignment(C5Td[C5_HEAD], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(C5Td[C5_HEAD], 0);
    TextDrawSetOutline(C5Td[C5_HEAD], 0);
    TextDrawSetProportional(C5Td[C5_HEAD], true);
    TextDrawTextSize(C5Td[C5_HEAD], 0.0, 340.0);

    C5Td[C5_CODE] = TextDrawCreate(319.1, 34.45, "5050");
    if (C5Td[C5_CODE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_CODE], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_CODE], 0x080808FF);
    TextDrawLetterSize(C5Td[C5_CODE], 0.922, 5.88);
    TextDrawAlignment(C5Td[C5_CODE], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(C5Td[C5_CODE], 0);
    TextDrawSetOutline(C5Td[C5_CODE], 0);
    TextDrawSetProportional(C5Td[C5_CODE], true);
    TextDrawTextSize(C5Td[C5_CODE], 0.0, 340.0);

    C5Td[C5_OFFER] = TextDrawCreate(319.1, 82.0, "2 \x8C;O \x89;EHE 1");
    if (C5Td[C5_OFFER] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_OFFER], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_OFFER], 0x080808FF);
    TextDrawLetterSize(C5Td[C5_OFFER], 0.29, 1.82);
    TextDrawAlignment(C5Td[C5_OFFER], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(C5Td[C5_OFFER], 0);
    TextDrawSetOutline(C5Td[C5_OFFER], 0);
    TextDrawSetProportional(C5Td[C5_OFFER], true);
    TextDrawTextSize(C5Td[C5_OFFER], 0.0, 340.0);

    C5Td[C5_PROMO_BAR] = TextDrawCreate(278.0, 103.0, "LD_SPAC:white");
    if (C5Td[C5_PROMO_BAR] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_PROMO_BAR], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_PROMO_BAR], 0xE0002BFF);
    TextDrawTextSize(C5Td[C5_PROMO_BAR], 82.0, 9.8);

    C5Td[C5_PROMO] = TextDrawCreate(319.0, 103.25, "\x8F;O\x87;\x92;KO \x8B; \x8C;P\x85;\x87;O\x84;EH\x85;\x85;");
    if (C5Td[C5_PROMO] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_PROMO], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_PROMO], 0xFFFFFFFF);
    TextDrawLetterSize(C5Td[C5_PROMO], 0.166, 0.91);
    TextDrawAlignment(C5Td[C5_PROMO], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(C5Td[C5_PROMO], 0);
    TextDrawSetOutline(C5Td[C5_PROMO], 0);
    TextDrawSetProportional(C5Td[C5_PROMO], true);
    TextDrawTextSize(C5Td[C5_PROMO], 0.0, 340.0);

    C5Td[C5_TITLE] = TextDrawCreate(246.0, 126.0, "KY\x8C;OH 5050");
    if (C5Td[C5_TITLE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_TITLE], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_TITLE], 0x080808FF);
    TextDrawLetterSize(C5Td[C5_TITLE], 0.342, 2.18);
    TextDrawAlignment(C5Td[C5_TITLE], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(C5Td[C5_TITLE], 0);
    TextDrawSetOutline(C5Td[C5_TITLE], 0);
    TextDrawSetProportional(C5Td[C5_TITLE], true);
    TextDrawTextSize(C5Td[C5_TITLE], 420.0, 1.0);

    C5Td[C5_INFO] = TextDrawCreate(246.0, 152.6, "Yc\xA3;e\x9D; \xA2;oc\xA3;o\x9E;\xA9;\x9F;o\xA2;a\xA6;\xA9;c\xAC; ko\x9A;o\xAF;! \x8F;o\x9E;\xA9;ko ce\x99;o\x9A;\xAE;\xAC;");
    if (C5Td[C5_INFO] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_INFO], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_INFO], 0x333338FF);
    TextDrawLetterSize(C5Td[C5_INFO], 0.1885, 1.08);
    TextDrawAlignment(C5Td[C5_INFO], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(C5Td[C5_INFO], 0);
    TextDrawSetOutline(C5Td[C5_INFO], 0);
    TextDrawSetProportional(C5Td[C5_INFO], true);
    TextDrawTextSize(C5Td[C5_INFO], 420.0, 1.0);

    C5Td[C5_INFO_TWO] = TextDrawCreate(246.0, 160.3, "2 \xA3;o \xA0;e\xAE;e 1.");
    if (C5Td[C5_INFO_TWO] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_INFO_TWO], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_INFO_TWO], 0x333338FF);
    TextDrawLetterSize(C5Td[C5_INFO_TWO], 0.1885, 1.08);
    TextDrawAlignment(C5Td[C5_INFO_TWO], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(C5Td[C5_INFO_TWO], 0);
    TextDrawSetOutline(C5Td[C5_INFO_TWO], 0);
    TextDrawSetProportional(C5Td[C5_INFO_TWO], true);
    TextDrawTextSize(C5Td[C5_INFO_TWO], 420.0, 1.0);

    C5Td[C5_NOTE] = TextDrawCreate(245.81, 170.58, "LD_BEAT:chit");
    if (C5Td[C5_NOTE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_NOTE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_NOTE], 0x333338FF);
    TextDrawTextSize(C5Td[C5_NOTE], 2.34, 2.64);

    C5Td[C5_TERMS] = TextDrawCreate(249.44, 168.0, "\x8B; \xAE;eko\xA6;op\xA8;x pec\xA6;opa\xAE;ax \xA3;po\x9A;yk\xA6;\xA8; \x9C; \xA0;e\xAE;\xA8;");
    if (C5Td[C5_TERMS] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_TERMS], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_TERMS], 0x333338FF);
    TextDrawLetterSize(C5Td[C5_TERMS], 0.1885, 1.08);
    TextDrawAlignment(C5Td[C5_TERMS], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(C5Td[C5_TERMS], 0);
    TextDrawSetOutline(C5Td[C5_TERMS], 0);
    TextDrawSetProportional(C5Td[C5_TERMS], true);
    TextDrawTextSize(C5Td[C5_TERMS], 420.0, 1.0);

    C5Td[C5_TERMS_TWO] = TextDrawCreate(246.0, 175.7, "\xAF;o\x99;y\xA6; o\xA6;\x9E;\x9C;\xA4;a\xA6;\xA9;c\xAC;.");
    if (C5Td[C5_TERMS_TWO] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_TERMS_TWO], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_TERMS_TWO], 0x333338FF);
    TextDrawLetterSize(C5Td[C5_TERMS_TWO], 0.1885, 1.08);
    TextDrawAlignment(C5Td[C5_TERMS_TWO], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(C5Td[C5_TERMS_TWO], 0);
    TextDrawSetOutline(C5Td[C5_TERMS_TWO], 0);
    TextDrawSetProportional(C5Td[C5_TERMS_TWO], true);
    TextDrawTextSize(C5Td[C5_TERMS_TWO], 420.0, 1.0);

    C5Td[C5_DISH_ONE] = TextDrawCreate(246.0, 199.1, "\x80;\x9E;\xAB;\x9A;o 1");
    if (C5Td[C5_DISH_ONE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_DISH_ONE], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_DISH_ONE], 0x080808FF);
    TextDrawLetterSize(C5Td[C5_DISH_ONE], 0.251, 1.39);
    TextDrawAlignment(C5Td[C5_DISH_ONE], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(C5Td[C5_DISH_ONE], 0);
    TextDrawSetOutline(C5Td[C5_DISH_ONE], 0);
    TextDrawSetProportional(C5Td[C5_DISH_ONE], true);
    TextDrawTextSize(C5Td[C5_DISH_ONE], 420.0, 1.0);

    C5Td[C5_DISH_TWO] = TextDrawCreate(246.0, 323.5, "\x80;\x9E;\xAB;\x9A;o 2");
    if (C5Td[C5_DISH_TWO] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_DISH_TWO], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_DISH_TWO], 0x080808FF);
    TextDrawLetterSize(C5Td[C5_DISH_TWO], 0.251, 1.39);
    TextDrawAlignment(C5Td[C5_DISH_TWO], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(C5Td[C5_DISH_TWO], 0);
    TextDrawSetOutline(C5Td[C5_DISH_TWO], 0);
    TextDrawSetProportional(C5Td[C5_DISH_TWO], true);
    TextDrawTextSize(C5Td[C5_DISH_TWO], 420.0, 1.0);

    C5Td[C5_DIV_0] = TextDrawCreate(246.0, 217.4, "LD_SPAC:white");
    if (C5Td[C5_DIV_0] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_DIV_0], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_DIV_0], 0xECECEEFF);
    TextDrawTextSize(C5Td[C5_DIV_0], 146.0, 0.65);

    C5Td[C5_DIV_1] = TextDrawCreate(246.0, 264.15, "LD_SPAC:white");
    if (C5Td[C5_DIV_1] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_DIV_1], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_DIV_1], 0xECECEEFF);
    TextDrawTextSize(C5Td[C5_DIV_1], 146.0, 0.65);

    C5Td[C5_DIV_2] = TextDrawCreate(246.0, 310.5, "LD_SPAC:white");
    if (C5Td[C5_DIV_2] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_DIV_2], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_DIV_2], 0xECECEEFF);
    TextDrawTextSize(C5Td[C5_DIV_2], 146.0, 0.65);

    C5Td[C5_DIV_3] = TextDrawCreate(246.0, 342.5, "LD_SPAC:white");
    if (C5Td[C5_DIV_3] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_DIV_3], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_DIV_3], 0xECECEEFF);
    TextDrawTextSize(C5Td[C5_DIV_3], 146.0, 0.65);

    C5Td[C5_DIV_4] = TextDrawCreate(246.0, 389.5, "LD_SPAC:white");
    if (C5Td[C5_DIV_4] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_DIV_4], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_DIV_4], 0xECECEEFF);
    TextDrawTextSize(C5Td[C5_DIV_4], 146.0, 0.65);

    C5Td[C5_MILD_SHADOW] = TextDrawCreate(242.2, 244.8125, "LD_BEAT:chit");
    if (C5Td[C5_MILD_SHADOW] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_SHADOW], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_SHADOW], 0xE7E1D9FF);
    TextDrawTextSize(C5Td[C5_MILD_SHADOW], 33.6, 2.475);

    C5Td[C5_MILD_END] = TextDrawCreate(262.1, 232.975, "LD_BEAT:chit");
    if (C5Td[C5_MILD_END] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_END], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_END], 0xCAC3B4FF);
    TextDrawTextSize(C5Td[C5_MILD_END], 12.0, 16.05);

    C5Td[C5_MILD_BOTTOM] = TextDrawCreate(252.0, 236.15, "LD_SPAC:white");
    if (C5Td[C5_MILD_BOTTOM] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_BOTTOM], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_BOTTOM], 0xDCD6C9FF);
    TextDrawTextSize(C5Td[C5_MILD_BOTTOM], 16.3, 10.25);

    C5Td[C5_MILD_PAPER] = TextDrawCreate(252.0, 235.55, "LD_SPAC:white");
    if (C5Td[C5_MILD_PAPER] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_PAPER], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_PAPER], 0xFAF2DFFF);
    TextDrawTextSize(C5Td[C5_MILD_PAPER], 16.3, 8.75);

    C5Td[C5_MILD_FOLD] = TextDrawCreate(261.75, 233.575, "LD_BEAT:chit");
    if (C5Td[C5_MILD_FOLD] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_FOLD], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_FOLD], 0xF7EEDAFF);
    TextDrawTextSize(C5Td[C5_MILD_FOLD], 11.7, 12.45);

    C5Td[C5_MILD_BAND] = TextDrawCreate(255.5, 239.0, "LD_SPAC:white");
    if (C5Td[C5_MILD_BAND] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_BAND], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_BAND], 0xB20E27FF);
    TextDrawTextSize(C5Td[C5_MILD_BAND], 15.9, 3.8);

    C5Td[C5_MILD_LIGHT] = TextDrawCreate(257.0, 239.1, "LD_SPAC:white");
    if (C5Td[C5_MILD_LIGHT] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_LIGHT], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_LIGHT], 0xE62F3CFF);
    TextDrawTextSize(C5Td[C5_MILD_LIGHT], 14.3, 1.25);

    C5Td[C5_MILD_BREAD] = TextDrawCreate(245.525, 232.8625, "LD_BEAT:chit");
    if (C5Td[C5_MILD_BREAD] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_BREAD], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_BREAD], 0xE3B36AFF);
    TextDrawTextSize(C5Td[C5_MILD_BREAD], 16.95, 16.275);

    C5Td[C5_MILD_RIM] = TextDrawCreate(244.725, 232.4125, "LD_BEAT:chit");
    if (C5Td[C5_MILD_RIM] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_RIM], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_RIM], 0xF9D488FF);
    TextDrawTextSize(C5Td[C5_MILD_RIM], 13.95, 17.175);

    C5Td[C5_MILD_FILL] = TextDrawCreate(245.8, 234.25, "LD_BEAT:chit");
    if (C5Td[C5_MILD_FILL] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_FILL], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_FILL], 0x924918FF);
    TextDrawTextSize(C5Td[C5_MILD_FILL], 11.1, 13.5);

    C5Td[C5_MILD_SALAD] = TextDrawCreate(246.4625, 235.4375, "LD_BEAT:chit");
    if (C5Td[C5_MILD_SALAD] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_SALAD], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_SALAD], 0x83A835FF);
    TextDrawTextSize(C5Td[C5_MILD_SALAD], 8.175, 5.325);

    C5Td[C5_MILD_SAUCE] = TextDrawCreate(249.75, 237.25, "LD_BEAT:chit");
    if (C5Td[C5_MILD_SAUCE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_SAUCE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_SAUCE], 0xDA3F1EFF);
    TextDrawTextSize(C5Td[C5_MILD_SAUCE], 5.7, 5.1);

    C5Td[C5_MILD_MEAT] = TextDrawCreate(245.5875, 239.25, "LD_BEAT:chit");
    if (C5Td[C5_MILD_MEAT] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_MEAT], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_MEAT], 0xDD8127FF);
    TextDrawTextSize(C5Td[C5_MILD_MEAT], 6.825, 6.6);

    C5Td[C5_MILD_PEPPER] = TextDrawCreate(250.6225, 241.45, "LD_BEAT:chit");
    if (C5Td[C5_MILD_PEPPER] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_PEPPER], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_PEPPER], 0x92AD33FF);
    TextDrawTextSize(C5Td[C5_MILD_PEPPER], 5.175, 3.9);

    C5Td[C5_MILD_CHEESE] = TextDrawCreate(247.7625, 239.3, "LD_BEAT:chit");
    if (C5Td[C5_MILD_CHEESE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_CHEESE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_CHEESE], 0xFFC957FF);
    TextDrawTextSize(C5Td[C5_MILD_CHEESE], 5.475, 4.2);

    C5Td[C5_MILD_LABEL] = TextDrawCreate(277.0, 230.05, "\x8E;e\x98;po\x9E;\x9E; \x83;e \x87;\xAB;kc");
    if (C5Td[C5_MILD_LABEL] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_LABEL], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_MILD_LABEL], 0x333338FF);
    TextDrawLetterSize(C5Td[C5_MILD_LABEL], 0.226, 1.258);
    TextDrawAlignment(C5Td[C5_MILD_LABEL], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(C5Td[C5_MILD_LABEL], 0);
    TextDrawSetOutline(C5Td[C5_MILD_LABEL], 0);
    TextDrawSetProportional(C5Td[C5_MILD_LABEL], true);
    TextDrawTextSize(C5Td[C5_MILD_LABEL], 420.0, 1.0);

    C5Td[C5_MILD_KIND] = TextDrawCreate(277.0, 238.75, "op\x9C;\x99;\x9C;\xAE;a\x9E;\xA9;\xAE;\xA8;\x9D;");
    if (C5Td[C5_MILD_KIND] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_KIND], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_MILD_KIND], 0x333338FF);
    TextDrawLetterSize(C5Td[C5_MILD_KIND], 0.226, 1.258);
    TextDrawAlignment(C5Td[C5_MILD_KIND], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(C5Td[C5_MILD_KIND], 0);
    TextDrawSetOutline(C5Td[C5_MILD_KIND], 0);
    TextDrawSetProportional(C5Td[C5_MILD_KIND], true);
    TextDrawTextSize(C5Td[C5_MILD_KIND], 420.0, 1.0);

    C5Td[C5_MILD_EDGE] = TextDrawCreate(378.025, 231.025, "LD_BEAT:chit");
    if (C5Td[C5_MILD_EDGE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_EDGE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_EDGE], 0xB9BABFFF);
    TextDrawTextSize(C5Td[C5_MILD_EDGE], 16.95, 19.95);

    C5Td[C5_MILD_HOLE] = TextDrawCreate(379.3375, 232.6075, "LD_BEAT:chit");
    if (C5Td[C5_MILD_HOLE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_HOLE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_HOLE], 0xFFFFFFFF);
    TextDrawTextSize(C5Td[C5_MILD_HOLE], 14.325, 16.785);

    // @action mild | handler=Coupon5050_Click | enabled=C5Open[playerid]
    C5Td[C5_MILD] = TextDrawCreate(246.0, 218.9, "LD_SPAC:white");
    if (C5Td[C5_MILD] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD], 0x00000000);
    TextDrawTextSize(C5Td[C5_MILD], 146.5, 44.2);
    TextDrawSetSelectable(C5Td[C5_MILD], true);

    C5Td[C5_HOT_SHADOW] = TextDrawCreate(242.2, 291.4625, "LD_BEAT:chit");
    if (C5Td[C5_HOT_SHADOW] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_SHADOW], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_SHADOW], 0xE7E1D9FF);
    TextDrawTextSize(C5Td[C5_HOT_SHADOW], 33.6, 2.475);

    C5Td[C5_HOT_END] = TextDrawCreate(262.1, 279.625, "LD_BEAT:chit");
    if (C5Td[C5_HOT_END] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_END], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_END], 0xC99450FF);
    TextDrawTextSize(C5Td[C5_HOT_END], 12.0, 16.05);

    C5Td[C5_HOT_BOTTOM] = TextDrawCreate(252.0, 282.8, "LD_SPAC:white");
    if (C5Td[C5_HOT_BOTTOM] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_BOTTOM], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_BOTTOM], 0xD49846FF);
    TextDrawTextSize(C5Td[C5_HOT_BOTTOM], 16.3, 10.25);

    C5Td[C5_HOT_PAPER] = TextDrawCreate(252.0, 282.2, "LD_SPAC:white");
    if (C5Td[C5_HOT_PAPER] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_PAPER], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_PAPER], 0xF1BE74FF);
    TextDrawTextSize(C5Td[C5_HOT_PAPER], 16.3, 8.75);

    C5Td[C5_HOT_FOLD] = TextDrawCreate(261.75, 280.225, "LD_BEAT:chit");
    if (C5Td[C5_HOT_FOLD] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_FOLD], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_FOLD], 0xF2C582FF);
    TextDrawTextSize(C5Td[C5_HOT_FOLD], 11.7, 12.45);

    C5Td[C5_HOT_BAND] = TextDrawCreate(255.5, 285.65, "LD_SPAC:white");
    if (C5Td[C5_HOT_BAND] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_BAND], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_BAND], 0xE9AE61FF);
    TextDrawTextSize(C5Td[C5_HOT_BAND], 15.9, 3.8);

    C5Td[C5_HOT_LIGHT] = TextDrawCreate(257.0, 285.75, "LD_SPAC:white");
    if (C5Td[C5_HOT_LIGHT] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_LIGHT], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_LIGHT], 0xFDD198FF);
    TextDrawTextSize(C5Td[C5_HOT_LIGHT], 14.3, 1.25);

    C5Td[C5_HOT_BREAD] = TextDrawCreate(245.525, 279.5125, "LD_BEAT:chit");
    if (C5Td[C5_HOT_BREAD] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_BREAD], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_BREAD], 0xE3B36AFF);
    TextDrawTextSize(C5Td[C5_HOT_BREAD], 16.95, 16.275);

    C5Td[C5_HOT_RIM] = TextDrawCreate(244.725, 279.0625, "LD_BEAT:chit");
    if (C5Td[C5_HOT_RIM] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_RIM], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_RIM], 0xF9D488FF);
    TextDrawTextSize(C5Td[C5_HOT_RIM], 13.95, 17.175);

    C5Td[C5_HOT_FILL] = TextDrawCreate(245.8, 280.9, "LD_BEAT:chit");
    if (C5Td[C5_HOT_FILL] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_FILL], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_FILL], 0x924918FF);
    TextDrawTextSize(C5Td[C5_HOT_FILL], 11.1, 13.5);

    C5Td[C5_HOT_SALAD] = TextDrawCreate(246.4625, 282.0875, "LD_BEAT:chit");
    if (C5Td[C5_HOT_SALAD] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_SALAD], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_SALAD], 0x83A835FF);
    TextDrawTextSize(C5Td[C5_HOT_SALAD], 8.175, 5.325);

    C5Td[C5_HOT_SAUCE] = TextDrawCreate(249.75, 283.9, "LD_BEAT:chit");
    if (C5Td[C5_HOT_SAUCE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_SAUCE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_SAUCE], 0xDA3F1EFF);
    TextDrawTextSize(C5Td[C5_HOT_SAUCE], 5.7, 5.1);

    C5Td[C5_HOT_MEAT] = TextDrawCreate(245.5875, 285.9, "LD_BEAT:chit");
    if (C5Td[C5_HOT_MEAT] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_MEAT], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_MEAT], 0xDD8127FF);
    TextDrawTextSize(C5Td[C5_HOT_MEAT], 6.825, 6.6);

    C5Td[C5_HOT_PEPPER] = TextDrawCreate(250.6225, 288.1, "LD_BEAT:chit");
    if (C5Td[C5_HOT_PEPPER] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_PEPPER], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_PEPPER], 0xB51D0AFF);
    TextDrawTextSize(C5Td[C5_HOT_PEPPER], 5.175, 3.9);

    C5Td[C5_HOT_CHEESE] = TextDrawCreate(247.7625, 285.95, "LD_BEAT:chit");
    if (C5Td[C5_HOT_CHEESE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_CHEESE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_CHEESE], 0xFFC957FF);
    TextDrawTextSize(C5Td[C5_HOT_CHEESE], 5.475, 4.2);

    C5Td[C5_HOT_LABEL] = TextDrawCreate(277.0, 281.1, "\x8E;e\x98;po\x9E;\x9E; \x83;e \x87;\xAB;kc oc\xA6;p\xA8;\x9D;");
    if (C5Td[C5_HOT_LABEL] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_LABEL], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_HOT_LABEL], 0x333338FF);
    TextDrawLetterSize(C5Td[C5_HOT_LABEL], 0.226, 1.258);
    TextDrawAlignment(C5Td[C5_HOT_LABEL], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(C5Td[C5_HOT_LABEL], 0);
    TextDrawSetOutline(C5Td[C5_HOT_LABEL], 0);
    TextDrawSetProportional(C5Td[C5_HOT_LABEL], true);
    TextDrawTextSize(C5Td[C5_HOT_LABEL], 420.0, 1.0);

    C5Td[C5_HOT_EDGE] = TextDrawCreate(378.025, 277.675, "LD_BEAT:chit");
    if (C5Td[C5_HOT_EDGE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_EDGE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_EDGE], 0xB9BABFFF);
    TextDrawTextSize(C5Td[C5_HOT_EDGE], 16.95, 19.95);

    C5Td[C5_HOT_HOLE] = TextDrawCreate(379.3375, 279.2575, "LD_BEAT:chit");
    if (C5Td[C5_HOT_HOLE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_HOLE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_HOLE], 0xFFFFFFFF);
    TextDrawTextSize(C5Td[C5_HOT_HOLE], 14.325, 16.785);

    // @action hot | handler=Coupon5050_Click | enabled=C5Open[playerid]
    C5Td[C5_HOT] = TextDrawCreate(246.0, 265.55, "LD_SPAC:white");
    if (C5Td[C5_HOT] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT], 0x00000000);
    TextDrawTextSize(C5Td[C5_HOT], 146.5, 44.2);
    TextDrawSetSelectable(C5Td[C5_HOT], true);

    C5Td[C5_SECOND_SHADOW] = TextDrawCreate(242.2, 370.0125, "LD_BEAT:chit");
    if (C5Td[C5_SECOND_SHADOW] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_SHADOW], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_SHADOW], 0xE7E1D9FF);
    TextDrawTextSize(C5Td[C5_SECOND_SHADOW], 33.6, 2.475);

    C5Td[C5_SECOND_END] = TextDrawCreate(262.1, 358.175, "LD_BEAT:chit");
    if (C5Td[C5_SECOND_END] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_END], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_END], 0xCAC3B4FF);
    TextDrawTextSize(C5Td[C5_SECOND_END], 12.0, 16.05);

    C5Td[C5_SECOND_BOTTOM] = TextDrawCreate(252.0, 361.35, "LD_SPAC:white");
    if (C5Td[C5_SECOND_BOTTOM] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_BOTTOM], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_BOTTOM], 0xDCD6C9FF);
    TextDrawTextSize(C5Td[C5_SECOND_BOTTOM], 16.3, 10.25);

    C5Td[C5_SECOND_PAPER] = TextDrawCreate(252.0, 360.75, "LD_SPAC:white");
    if (C5Td[C5_SECOND_PAPER] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_PAPER], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_PAPER], 0xFAF2DFFF);
    TextDrawTextSize(C5Td[C5_SECOND_PAPER], 16.3, 8.75);

    C5Td[C5_SECOND_FOLD] = TextDrawCreate(261.75, 358.775, "LD_BEAT:chit");
    if (C5Td[C5_SECOND_FOLD] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_FOLD], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_FOLD], 0xF7EEDAFF);
    TextDrawTextSize(C5Td[C5_SECOND_FOLD], 11.7, 12.45);

    C5Td[C5_SECOND_BAND] = TextDrawCreate(255.5, 364.2, "LD_SPAC:white");
    if (C5Td[C5_SECOND_BAND] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_BAND], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_BAND], 0xB20E27FF);
    TextDrawTextSize(C5Td[C5_SECOND_BAND], 15.9, 3.8);

    C5Td[C5_SECOND_LIGHT] = TextDrawCreate(257.0, 364.3, "LD_SPAC:white");
    if (C5Td[C5_SECOND_LIGHT] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_LIGHT], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_LIGHT], 0xE62F3CFF);
    TextDrawTextSize(C5Td[C5_SECOND_LIGHT], 14.3, 1.25);

    C5Td[C5_SECOND_BREAD] = TextDrawCreate(245.525, 358.0625, "LD_BEAT:chit");
    if (C5Td[C5_SECOND_BREAD] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_BREAD], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_BREAD], 0xE3B36AFF);
    TextDrawTextSize(C5Td[C5_SECOND_BREAD], 16.95, 16.275);

    C5Td[C5_SECOND_RIM] = TextDrawCreate(244.725, 357.6125, "LD_BEAT:chit");
    if (C5Td[C5_SECOND_RIM] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_RIM], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_RIM], 0xF9D488FF);
    TextDrawTextSize(C5Td[C5_SECOND_RIM], 13.95, 17.175);

    C5Td[C5_SECOND_FILL] = TextDrawCreate(245.8, 359.45, "LD_BEAT:chit");
    if (C5Td[C5_SECOND_FILL] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_FILL], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_FILL], 0x924918FF);
    TextDrawTextSize(C5Td[C5_SECOND_FILL], 11.1, 13.5);

    C5Td[C5_SECOND_SALAD] = TextDrawCreate(246.4625, 360.6375, "LD_BEAT:chit");
    if (C5Td[C5_SECOND_SALAD] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_SALAD], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_SALAD], 0x83A835FF);
    TextDrawTextSize(C5Td[C5_SECOND_SALAD], 8.175, 5.325);

    C5Td[C5_SECOND_SAUCE] = TextDrawCreate(249.75, 362.45, "LD_BEAT:chit");
    if (C5Td[C5_SECOND_SAUCE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_SAUCE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_SAUCE], 0xDA3F1EFF);
    TextDrawTextSize(C5Td[C5_SECOND_SAUCE], 5.7, 5.1);

    C5Td[C5_SECOND_MEAT] = TextDrawCreate(245.5875, 364.45, "LD_BEAT:chit");
    if (C5Td[C5_SECOND_MEAT] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_MEAT], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_MEAT], 0xDD8127FF);
    TextDrawTextSize(C5Td[C5_SECOND_MEAT], 6.825, 6.6);

    C5Td[C5_SECOND_PEPPER] = TextDrawCreate(250.6225, 366.65, "LD_BEAT:chit");
    if (C5Td[C5_SECOND_PEPPER] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_PEPPER], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_PEPPER], 0x92AD33FF);
    TextDrawTextSize(C5Td[C5_SECOND_PEPPER], 5.175, 3.9);

    C5Td[C5_SECOND_CHEESE] = TextDrawCreate(247.7625, 364.5, "LD_BEAT:chit");
    if (C5Td[C5_SECOND_CHEESE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_CHEESE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_CHEESE], 0xFFC957FF);
    TextDrawTextSize(C5Td[C5_SECOND_CHEESE], 5.475, 4.2);

    C5Td[C5_SECOND_LABEL] = TextDrawCreate(277.0, 355.25, "\x8E;e\x98;po\x9E;\x9E; \x83;e \x87;\xAB;kc");
    if (C5Td[C5_SECOND_LABEL] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_LABEL], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_SECOND_LABEL], 0x333338FF);
    TextDrawLetterSize(C5Td[C5_SECOND_LABEL], 0.226, 1.258);
    TextDrawAlignment(C5Td[C5_SECOND_LABEL], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(C5Td[C5_SECOND_LABEL], 0);
    TextDrawSetOutline(C5Td[C5_SECOND_LABEL], 0);
    TextDrawSetProportional(C5Td[C5_SECOND_LABEL], true);
    TextDrawTextSize(C5Td[C5_SECOND_LABEL], 420.0, 1.0);

    C5Td[C5_SECOND_KIND] = TextDrawCreate(277.0, 363.95, "op\x9C;\x99;\x9C;\xAE;a\x9E;\xA9;\xAE;\xA8;\x9D;");
    if (C5Td[C5_SECOND_KIND] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_KIND], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_SECOND_KIND], 0x333338FF);
    TextDrawLetterSize(C5Td[C5_SECOND_KIND], 0.226, 1.258);
    TextDrawAlignment(C5Td[C5_SECOND_KIND], TEXT_DRAW_ALIGN_LEFT);
    TextDrawSetShadow(C5Td[C5_SECOND_KIND], 0);
    TextDrawSetOutline(C5Td[C5_SECOND_KIND], 0);
    TextDrawSetProportional(C5Td[C5_SECOND_KIND], true);
    TextDrawTextSize(C5Td[C5_SECOND_KIND], 420.0, 1.0);

    C5Td[C5_SECOND_EDGE] = TextDrawCreate(378.025, 356.225, "LD_BEAT:chit");
    if (C5Td[C5_SECOND_EDGE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_EDGE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_EDGE], 0xB9BABFFF);
    TextDrawTextSize(C5Td[C5_SECOND_EDGE], 16.95, 19.95);

    C5Td[C5_SECOND_HOLE] = TextDrawCreate(379.3375, 357.8075, "LD_BEAT:chit");
    if (C5Td[C5_SECOND_HOLE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_HOLE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_HOLE], 0xFFFFFFFF);
    TextDrawTextSize(C5Td[C5_SECOND_HOLE], 14.325, 16.785);

    // @action second | handler=Coupon5050_Click | enabled=C5Open[playerid]
    C5Td[C5_SECOND] = TextDrawCreate(246.0, 344.1, "LD_SPAC:white");
    if (C5Td[C5_SECOND] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND], 0x00000000);
    TextDrawTextSize(C5Td[C5_SECOND], 146.5, 44.2);
    TextDrawSetSelectable(C5Td[C5_SECOND], true);

    C5Td[C5_CTA_LT] = TextDrawCreate(243.2, 399.575, "LD_BEAT:chit");
    if (C5Td[C5_CTA_LT] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_CTA_LT], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_CTA_LT], 0xE0002BFF);
    TextDrawTextSize(C5Td[C5_CTA_LT], 16.8, 19.65);

    C5Td[C5_CTA_LB] = TextDrawCreate(243.2, 416.775, "LD_BEAT:chit");
    if (C5Td[C5_CTA_LB] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_CTA_LB], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_CTA_LB], 0xE0002BFF);
    TextDrawTextSize(C5Td[C5_CTA_LB], 16.8, 19.65);

    C5Td[C5_CTA_RT] = TextDrawCreate(378.0, 399.575, "LD_BEAT:chit");
    if (C5Td[C5_CTA_RT] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_CTA_RT], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_CTA_RT], 0xE0002BFF);
    TextDrawTextSize(C5Td[C5_CTA_RT], 16.8, 19.65);

    C5Td[C5_CTA_RB] = TextDrawCreate(378.0, 416.775, "LD_BEAT:chit");
    if (C5Td[C5_CTA_RB] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_CTA_RB], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_CTA_RB], 0xE0002BFF);
    TextDrawTextSize(C5Td[C5_CTA_RB], 16.8, 19.65);

    C5Td[C5_CTA_WIDE] = TextDrawCreate(246.0, 409.3, "LD_SPAC:white");
    if (C5Td[C5_CTA_WIDE] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_CTA_WIDE], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_CTA_WIDE], 0xE0002BFF);
    TextDrawTextSize(C5Td[C5_CTA_WIDE], 146.0, 17.4);

    C5Td[C5_CTA_TALL] = TextDrawCreate(251.45, 402.85, "LD_SPAC:white");
    if (C5Td[C5_CTA_TALL] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_CTA_TALL], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_CTA_TALL], 0xE0002BFF);
    TextDrawTextSize(C5Td[C5_CTA_TALL], 135.1, 30.3);

    C5Td[C5_CART_LABEL] = TextDrawCreate(319.0, 410.5, "\x8B; kop\x9F;\x9C;\xAE;y 124 P");
    if (C5Td[C5_CART_LABEL] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_CART_LABEL], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_CART_LABEL], 0xFFFFFFFF);
    TextDrawLetterSize(C5Td[C5_CART_LABEL], 0.257, 1.42);
    TextDrawAlignment(C5Td[C5_CART_LABEL], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(C5Td[C5_CART_LABEL], 0);
    TextDrawSetOutline(C5Td[C5_CART_LABEL], 0);
    TextDrawSetProportional(C5Td[C5_CART_LABEL], true);
    TextDrawTextSize(C5Td[C5_CART_LABEL], 0.0, 340.0);

    // @action cart | handler=Coupon5050_Click | enabled=C5Open[playerid]
    C5Td[C5_CART] = TextDrawCreate(246.0, 402.85, "LD_SPAC:white");
    if (C5Td[C5_CART] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_CART], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_CART], 0x00000000);
    TextDrawTextSize(C5Td[C5_CART], 146.0, 30.3);
    TextDrawSetSelectable(C5Td[C5_CART], true);

    // @ui mild_dot | scope=global | visibility=per player | update=click
    C5Td[C5_MILD_DOT] = TextDrawCreate(381.4, 235.075, "LD_BEAT:chit");
    if (C5Td[C5_MILD_DOT] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_MILD_DOT], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_MILD_DOT], 0xE0002BFF);
    TextDrawTextSize(C5Td[C5_MILD_DOT], 10.2, 11.85);

    // @ui hot_dot | scope=global | visibility=per player | update=click
    C5Td[C5_HOT_DOT] = TextDrawCreate(381.4, 281.725, "LD_BEAT:chit");
    if (C5Td[C5_HOT_DOT] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_HOT_DOT], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_HOT_DOT], 0xE0002BFF);
    TextDrawTextSize(C5Td[C5_HOT_DOT], 10.2, 11.85);

    // @ui second_dot | scope=global | visibility=per player | update=click
    C5Td[C5_SECOND_DOT] = TextDrawCreate(381.4, 360.275, "LD_BEAT:chit");
    if (C5Td[C5_SECOND_DOT] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_SECOND_DOT], TEXT_DRAW_FONT_SPRITE_DRAW);
    TextDrawColour(C5Td[C5_SECOND_DOT], 0xE0002BFF);
    TextDrawTextSize(C5Td[C5_SECOND_DOT], 10.2, 11.85);

    // @ui pick_first | scope=global | visibility=per player | update=click
    C5Td[C5_PICK_FIRST] = TextDrawCreate(319.0, 410.5, "\x8B;\xA8;\x97;ep\x9C;\xA6;e \x97;\x9E;\xAB;\x9A;o 1");
    if (C5Td[C5_PICK_FIRST] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_PICK_FIRST], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_PICK_FIRST], 0xFFFFFFFF);
    TextDrawLetterSize(C5Td[C5_PICK_FIRST], 0.257, 1.42);
    TextDrawAlignment(C5Td[C5_PICK_FIRST], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(C5Td[C5_PICK_FIRST], 0);
    TextDrawSetOutline(C5Td[C5_PICK_FIRST], 0);
    TextDrawSetProportional(C5Td[C5_PICK_FIRST], true);
    TextDrawTextSize(C5Td[C5_PICK_FIRST], 0.0, 340.0);

    // @ui pick_second | scope=global | visibility=per player | update=click
    C5Td[C5_PICK_SECOND] = TextDrawCreate(319.0, 410.5, "\x8B;\xA8;\x97;ep\x9C;\xA6;e \x97;\x9E;\xAB;\x9A;o 2");
    if (C5Td[C5_PICK_SECOND] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_PICK_SECOND], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_PICK_SECOND], 0xFFFFFFFF);
    TextDrawLetterSize(C5Td[C5_PICK_SECOND], 0.257, 1.42);
    TextDrawAlignment(C5Td[C5_PICK_SECOND], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(C5Td[C5_PICK_SECOND], 0);
    TextDrawSetOutline(C5Td[C5_PICK_SECOND], 0);
    TextDrawSetProportional(C5Td[C5_PICK_SECOND], true);
    TextDrawTextSize(C5Td[C5_PICK_SECOND], 0.0, 340.0);

    // @ui added | scope=global | visibility=per player | update=click
    C5Td[C5_ADDED] = TextDrawCreate(319.0, 410.5, "\x8B; kop\x9F;\x9C;\xAE;e 124 P");
    if (C5Td[C5_ADDED] == INVALID_TEXT_DRAW) { C5_Free(); return 0; }
    ++C5Built;
    TextDrawFont(C5Td[C5_ADDED], TEXT_DRAW_FONT_1);
    TextDrawColour(C5Td[C5_ADDED], 0xFFFFFFFF);
    TextDrawLetterSize(C5Td[C5_ADDED], 0.257, 1.42);
    TextDrawAlignment(C5Td[C5_ADDED], TEXT_DRAW_ALIGN_CENTRE);
    TextDrawSetShadow(C5Td[C5_ADDED], 0);
    TextDrawSetOutline(C5Td[C5_ADDED], 0);
    TextDrawSetProportional(C5Td[C5_ADDED], true);
    TextDrawTextSize(C5Td[C5_ADDED], 0.0, 340.0);

    return 1;
}

// Initial visibility and disconnect-safe reset. Also the CLI entry state.
stock C5_ResetOverlays(playerid)
{
    TextDrawHideForPlayer(playerid, C5Td[C5_MILD_DOT]);
    TextDrawHideForPlayer(playerid, C5Td[C5_HOT_DOT]);
    TextDrawHideForPlayer(playerid, C5Td[C5_SECOND_DOT]);
    TextDrawHideForPlayer(playerid, C5Td[C5_PICK_FIRST]);
    TextDrawHideForPlayer(playerid, C5Td[C5_PICK_SECOND]);
    TextDrawHideForPlayer(playerid, C5Td[C5_ADDED]);
}
