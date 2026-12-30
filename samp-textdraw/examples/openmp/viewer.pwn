// Static event trace for --pawn-mode replay. IDs 7 and 8 are sample viewers.
// In a gamemode use connected player IDs and own the handle across UI events.
#include <open.mp>

main()
{
    new Text:Fare = TextDrawCreate(320.0, 194.0, "NO FARE");
    TextDrawFont(Fare, TEXT_DRAW_FONT_1);
    TextDrawAlignment(Fare, TEXT_DRAW_ALIGN_CENTRE);
    TextDrawLetterSize(Fare, 0.55, 2.8);
    TextDrawColour(Fare, 0xFFE9A2FF);
    TextDrawSetOutline(Fare, 1);
    TextDrawSetShadow(Fare, 0);
    TextDrawTextSize(Fare, 42.0, 184.0);
    TextDrawUseBox(Fare, true);
    TextDrawBoxColour(Fare, 0x15162CFF);
    TextDrawSetSelectable(Fare, true);
    TextDrawShowForAll(Fare);

    // @ui fare | scope=global | update=after show | text=per viewer
    TextDrawSetStringForPlayer(Fare, 7, "FARE %02d   $%d", 7, 1280);
    TextDrawSetStringForPlayer(Fare, 8, "FARE %02d   $%d", 8, 3888);
    new globalText[32];
    TextDrawGetString(Fare, globalText, sizeof globalText);
    printf("Shared string = %s", globalText);
    SelectTextDraw(7, 0x57E0C0FF);
}
