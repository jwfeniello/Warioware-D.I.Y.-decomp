#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"
#include "wwdiy/decls/main_lib_c_runtime.h"

void PlaceDisplayObjectAt();
void FinishCreationLoad();
void LayoutShelf();
extern unsigned char gSaveWorkBuffer; /* SaveManager.workBuffers[0] */
extern SaveManagerHigh gSaveManagerHigh;
extern SaveManager gSaveManager;
short GetShelfSlotEntry();

/* Shelf.extraEntry, compared as an unsigned number with table entries. */
#define SHELF_ENTRY_999C(shelf) (*(unsigned short *)&(shelf)->extraEntry)
#define SHELF_ROW_PITCH 34
#define SHELF_FIRST_ROW_Y 81

/* Whether slot `slot` of the shelf holds the creation the shelf remembers
 * (extraEntry, the one in the extra slot when the shelf was set up). */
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
    FinishCreationLoad(&gSaveManager, &gSaveWorkBuffer);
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

/* Whether the player has shelf item `i` already (ShelfMedia.owned). The item is
 * addressed as the shelf plus i * 0x174, as in the retail code. */
int IsShelfItemOwned(int shelf, int i) {
    if (((Shelf *)((i * sizeof(ShelfMedia)) + shelf))->media[0].owned != 0) {
        return 1;
    }
    return 0;
}
