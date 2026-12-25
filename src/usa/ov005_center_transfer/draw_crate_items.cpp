#include "wwdiy/center.h"
typedef long long s64;

extern "C" int GetKindIndex(...);
extern "C" bool IsInCatalog(...);
extern "C" char *ExpandTextMarkers(...);
extern "C" char *GetMessageString(...);
extern "C" u8 gMessageBank[];
extern "C" int gCenterFriendRow;
extern "C" CenterWork *gCenterWork;
extern "C" u8 *gCenterCrateHeaders;
extern "C" int gCenterFriendPage;
extern "C" int gCenterCrateOwner;
extern "C" char str_center_empty[]; /* "" */
extern "C" char str_center_number[]; /* "%d" */
extern "C" CenterCrateSlot *GetOpenCrateSlot(...);
extern "C" void QueueCanvasToVram(...);
extern "C" void SetSpriteAnimationIndex(...);
extern "C" void SetMessageArg(...);
extern "C" void SetControlVisibility(...);
extern "C" void SetShelfMediaLook(...);
extern "C" void RTC_ConvertSecondToDateTime(...);
extern "C" void snprintf(...);
extern "C" void DrawBoardText(...);

/* What RTC_ConvertSecondToDateTime writes. */
struct CrateDate {
    int year, month, day, week;    /* year from 0 (2000) */
};

#pragma always_inline on
static inline MenuSprite *Card(CenterScene *scene, int index) { return &((MenuSprite *)scene->cards)[index]; }

/* Draws the six slots of the open crate: the doors (with resetDoors they
 * are closed again), the balloons with the date each product was shipped
 * ("{1}/{2}/{0}", 0x07009a), the products or "Empty", and on a friend's
 * crate the friend's name. Bit 0 of a product is set when the player has it
 * already. With show 0 it hides them all. */
extern "C" void DrawCrateItems(CenterScene *scene, int show, int resetDoors)
{
    CenterCrateSlot *crate;
    u8 *header;
    int kind, slot, card, filled;
    CenterCrateSlot *record;
    MenuSprite *door, *balloon;
    char *name;
    char yearText[16];
    char monthText[16];
    char dayText[16];
    CrateDate date;
    char time[12];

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
                RTC_ConvertSecondToDateTime(&date, time, seconds);
                snprintf(yearText, 0x10, str_center_number, date.year + CENTER_YEAR_BASE);
                yearText[15] = 0;
                SetMessageArg(&scene->textBuffer, 0, yearText);
                snprintf(monthText, 0x10, str_center_number, date.month);
                monthText[15] = 0;
                SetMessageArg(&scene->textBuffer, 1, monthText);
                snprintf(dayText, 0x10, str_center_number, date.day);
                dayText[15] = 0;
                SetMessageArg(&scene->textBuffer, 2, dayText);
                ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0x9A)));
                DrawBoardText(scene, scene->textBuffer.text, balloon->x, balloon->y, 0x12, 1);
            }
        }
    }
    name = str_center_empty;
    if (gCenterCrateOwner != CENTER_CRATE_OWN)
        name = gCenterWork->friendNames[gCenterFriendRow + gCenterFriendPage * CENTER_FRIEND_PAGE];
    DrawBoardText(scene, name, Card(scene, CENTER_CARD_CRATE_OWNER)->x,
                  Card(scene, CENTER_CARD_CRATE_OWNER)->y, 10, 1);
    QueueCanvasToVram(&scene->text28BD8, 0x16, 0x20);
    for (int row = 0; row < CENTER_CRATE_KINDS; row++) {
        for (slot = 0; slot < CENTER_CRATE_SLOTS; slot++) {
            crate = GetOpenCrateSlot(scene, row, slot);
            SetControlVisibility(&scene->crateItems[row][slot], show != 0 && crate->filled != 0);
            ShelfMedia *item = &scene->crateItems[row][slot];
            item->owned = 0;
            if (show != 0 && crate->filled != 0) {
                header = gCenterCrateHeaders + row * 0x200 + slot * SAVE_HEADER_SIZE;
                SetShelfMediaLook(item, header, GetKindIndex(row));
                if (gCenterCrateOwner != CENTER_CRATE_OWN)
                    item->owned = IsInCatalog(scene, row, header, 0);
            }
            SetControlVisibility(&scene->crateEmptyMarks[row][slot], show != 0 && crate->filled == 0);
        }
    }
}
