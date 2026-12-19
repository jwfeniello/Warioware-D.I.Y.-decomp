/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsShelfEntryInSlot main_02040094_usa_m2c
#define FollowShelfSprite9534 main_02040598_usa_m2c
#define LoadShelf main_0203d88c_usa_m2c
#define AbortShelfLoad main_020402b8_usa_m2c
#define GetShelfSlotY main_02040340_usa_m2c
#define IsSaveDirty main_020400c8_usa_m2c
#define IsShelfEntryInExtraSlot main_02040060_usa_m2c
#define HasShelfExtraItem main_02040038_usa_m2c
#define ClampInt_0203e654 main_0203e654_usa_m2c
#define GetShelfItemBit0 main_020400d8_usa_m2c
#define GetShelfSlotEntry target_0202a41c
#define PlaceDisplayObjectAt target_0200ef78
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define LayoutShelf target_0203d8a4
#define gSaveWorkBuffer target_021a5d24
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"

void PlaceDisplayObjectAt();
void CloseSceneFileAndWaitDevice();
void LayoutShelf();
extern unsigned char gSaveWorkBuffer; /* SaveManager.workBuffers[0] */
extern SaveManagerHigh gSaveManagerHigh;
extern SaveManager gSaveManager;
short GetShelfSlotEntry();
int _s32_div_f();

/* Shelf.unknown999C, compared as an unsigned number with table entries. */
#define SHELF_ENTRY_999C(shelf) (*(unsigned short *)&(shelf)->unknown999C)
#define SHELF_ROW_PITCH 34
#define SHELF_FIRST_ROW_Y 81

/* Whether slot `slot` of the shelf holds the creation the shelf remembers
 * (unknown999C, probably the one taken when the shelf was set up). */
int IsShelfEntryInSlot(Shelf *shelf, int slot) {
    if (SHELF_ENTRY_999C(shelf) == GetShelfSlotEntry(shelf->record, shelf->kind, slot)) {
        return 1;
    }
    return 0;
}

/* The step of the item in the extra slot (SHELF_HANDLER_EXTRA_SLOT_STEP): it
 * follows sprite9534. */
void FollowShelfSprite9534(int shelf, void *item) {
    PlaceDisplayObjectAt(item, shelf + 0x9534);
}

/* Loads a shelf: keeps the sprite set it is drawn with and lays it out. */
void LoadShelf(Shelf *shelf, int palette, int characters, short firstTile) {
    shelf->cells = palette;
    shelf->animations = characters;
    shelf->firstTile = firstTile;
    LayoutShelf();
}

/* Gives up loading the selected creation and waits until the card is idle. */
void AbortShelfLoad(void) {
    CloseSceneFileAndWaitDevice(&gSaveManager, &gSaveWorkBuffer);
}

/* The y of slot `slot` of a page on the strip; the extra slot's when `page`
 * is past the last one. */
short GetShelfSlotY(Shelf *shelf, unsigned char slot, int page) {
    if (page >= shelf->pageCount) {
        return SHELF_EXTRA_SLOT_Y;
    }
    return (short)((_s32_div_f(slot, SHELF_COLUMNS) * SHELF_ROW_PITCH) + SHELF_FIRST_ROW_Y);
}

/* SaveManager.dirty: the save record has changes that are not written yet. */
unsigned char IsSaveDirty(void) {
    return gSaveManagerHigh.dirty;
}

/* Whether the extra slot holds the creation the shelf remembers. */
int IsShelfEntryInExtraSlot(Shelf *shelf) {
    if (SHELF_ENTRY_999C(shelf) == GetShelfSlotEntry(shelf->record, shelf->kind, SHELF_EXTRA_SLOT_ENTRY)) {
        return 1;
    }
    return 0;
}

/* Whether there is a creation in the extra slot. */
int HasShelfExtraItem(Shelf *shelf) {
    if (GetShelfSlotEntry(shelf->record, shelf->kind, SHELF_EXTRA_SLOT_ENTRY) != 0) {
        return 1;
    }
    return 0;
}

/* Limits *value to minimum..maximum. */
void ClampInt_0203e654(int *value, int minimum, int maximum) {
    if (*value < minimum) {
        *value = minimum;
    }
    if (*value > maximum) {
        *value = maximum;
    }
}

/* Bit 0 of byte 0x172 of shelf item `i` (ShelfMedia.bit0). The item is
 * addressed as the shelf plus i * 0x174, as in the retail code. */
int GetShelfItemBit0(int shelf, int i) {
    if (((Shelf *)((i * sizeof(ShelfMedia)) + shelf))->media[0].bit0 != 0) {
        return 1;
    }
    return 0;
}
