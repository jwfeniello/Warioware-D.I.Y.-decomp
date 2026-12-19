/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCrateItems ov005_021eda80_usa_field_method_indexed_raw
#define SetControlVisibility target_0200ea20
#define SetMessageArg target_0200c250
#define snprintf target_020ab05c
#define GetOpenCrateSlot target_021ed528
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawBoardText target_02201974
#define GetKindIndex target_0220247c
#define IsInCatalog target_02202ae0
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define QueueCanvasToVram target_01ff87cc
#define SetShelfMediaLook target_0203d36c
#define RTC_ConvertSecondToDateTime target_0209d000
/* NAMES END */
#include "wwdiy/center.h"
typedef long long s64;

extern "C" int GetKindIndex(...);
extern "C" int IsInCatalog(...);
extern "C" char *ExpandTextMarkers(...);
extern "C" char *GetMessageString(...);
extern "C" u8 gMessageBank[];
extern "C" int gCenterFriendRow;
extern "C" CenterWork *gCenterWork;
extern "C" u8 *gCenterCrateHeaders;
extern "C" int gCenterFriendPage;
extern "C" int gCenterCrateOwner;
extern "C" char target_022082b0[]; /* "" */
extern "C" char target_02208450[]; /* "%d" */
extern "C" CenterCrateSlot *GetOpenCrateSlot(...);
extern "C" void QueueCanvasToVram(...);
extern "C" void SetSpriteAnimationIndex(...);
extern "C" void SetMessageArg(...);
extern "C" void SetControlVisibility(...);
extern "C" void SetShelfMediaLook(...);
extern "C" void RTC_ConvertSecondToDateTime(...);
extern "C" void snprintf(...);
extern "C" void DrawBoardText(...);

/* Draws the six slots of the open crate: the doors (with resetDoors they
 * are closed again), the balloons with the date each product was shipped
 * ("{1}/{2}/{0}", 0x07009a), the products or "Empty", and on a friend's
 * crate the friend's name. Bit 0 of a product is set when the player has it
 * already. With show 0 it hides them all. */
extern "C" void DrawCrateItems(CenterScene *scene, int show, int resetDoors)
{
    int kind, slot, card, filled, owned;
    CenterCrateSlot *record;
    MenuSprite *door, *balloon;
    char *name;
    ShelfMedia *item;
    char time[12];
    int date[3];
    char dayText[16];
    char monthText[16];
    char yearText[16];

    if (show != 0)
        CENTER_CANVAS_METHODS(&scene->text28BD8.charCanvas)->clear(&scene->text28BD8.charCanvas, 0);
    for (kind = 0; kind < CENTER_CRATE_KINDS; kind++) {
        for (slot = 0; slot < CENTER_CRATE_SLOTS; slot++) {
            record = GetOpenCrateSlot(scene, kind, slot);
            card = kind + slot * 3;
            filled = show != 0 && record->filled != 0;
            door = &scene->cards[card + CENTER_CARD_DOORS];
            SetControlVisibility(door, show);
            balloon = &scene->cards[card + CENTER_CARD_BALLOONS];
            SetControlVisibility(balloon, filled);
            SetSpriteAnimationIndex(balloon->image, 0x87);
            if (show != 0 && resetDoors != 0)
                SetSpriteAnimationIndex(door->image, gCenterCrateOwner == CENTER_CRATE_OWN ? 0x89 : 0x8c);
            if (filled) {
                s64 seconds = (int)(record->createTime - (unsigned)CENTER_EPOCH_2000);
                if (seconds < 0)
                    seconds = 0;
                RTC_ConvertSecondToDateTime(date, time, seconds);
                snprintf(yearText, 0x10, target_02208450, date[0] + CENTER_YEAR_BASE);
                yearText[15] = 0;
                SetMessageArg(&scene->textBuffer, 0, yearText);
                snprintf(monthText, 0x10, target_02208450, date[1]);
                monthText[15] = 0;
                SetMessageArg(&scene->textBuffer, 1, monthText);
                snprintf(dayText, 0x10, target_02208450, date[2]);
                dayText[15] = 0;
                SetMessageArg(&scene->textBuffer, 2, dayText);
                ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0x9A)));
                DrawBoardText(scene, scene->textBuffer.text, balloon->x, balloon->y, 0x12, 1);
            }
        }
    }
    name = target_022082b0;
    if (gCenterCrateOwner != CENTER_CRATE_OWN)
        name = gCenterWork->friendNames[gCenterFriendRow + gCenterFriendPage * CENTER_FRIEND_PAGE];
    DrawBoardText(scene, name, scene->cards[CENTER_CARD_CRATE_OWNER].x,
                           scene->cards[CENTER_CARD_CRATE_OWNER].y, 10, 1);
    QueueCanvasToVram(&scene->text28BD8, 0x16, 0x20);
    for (kind = 0; kind < CENTER_CRATE_KINDS; kind++) {
        for (slot = 0; slot < CENTER_CRATE_SLOTS; slot++) {
            record = GetOpenCrateSlot(scene, kind, slot);
            item = &scene->crateItems[kind][slot];
            SetControlVisibility(item, show != 0 && record->filled != 0);
            item->bit0 = 0;
            if (show != 0 && record->filled != 0) {
                u8 *header = gCenterCrateHeaders + kind * 0x200 + slot * SAVE_HEADER_SIZE;
                SetShelfMediaLook(item, header, GetKindIndex(kind));
                if (gCenterCrateOwner != CENTER_CRATE_OWN) {
                    owned = IsInCatalog(scene, kind, header, 0);
                    item->bit0 = owned;
                }
            }
            SetControlVisibility(&scene->crateEmptyMarks[kind][slot], show != 0 && record->filled == 0);
        }
    }
}
