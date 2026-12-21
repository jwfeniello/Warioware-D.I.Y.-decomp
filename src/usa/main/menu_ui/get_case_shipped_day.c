#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"

extern SaveManagerHigh gSaveManagerHigh;
extern SaveManager gSaveManager;
unsigned short GetItemObtainedDay(SaveManager *, int kind, int slot);

/* SaveManager.loadIndex through gSaveManagerHigh. */
#define SAVE_LOAD_INDEX (*(int *)&gSaveManagerHigh.pad28b14[0])

/* The day printed on a package: the day a creation was shipped, or, for the
 * ones built into the game, the day the player got it. */
unsigned short GetCaseShippedDay(CreationCase *box, CreationHeader *header) {
    unsigned char origin;

    origin = header->origin;
    switch (origin) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
        return header->shippedDay;
    case CREATION_BUILTIN:
        return GetItemObtainedDay(&gSaveManager, box->kind, SAVE_LOAD_INDEX);
    default:
        return header->addedDay;
    }
}
