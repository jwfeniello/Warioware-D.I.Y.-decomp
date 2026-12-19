/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetStoreShelfButtons ov005_021f5a68_usa_SetTransferRecordActionButtons
#define SetFooterButton target_0220185c
#define GetStoreCellGame target_021f5b68
#define IsStoreGameOwned target_021f5cd0
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern CenterWork *gCenterWork;
int GetStoreCellGame(CenterScene *, int), IsStoreGameOwned(CenterScene *, int);
void SetFooterButton(CenterScene *, int button, int enabled, int atOnce);
}

/* Turns the buttons of the store's shelves on or off around a window:
 * "Receive" only for a game the player does not have, "Big Name Bio" only on
 * that shelf. */
extern "C" void SetStoreShelfButtons(CenterScene *scene, int enabled) {
    int cell = gCenterWork->store.cell;
    int selected = cell >= 0;
    int owned = 0;
    if (selected)
        owned = IsStoreGameOwned(scene, GetStoreCellGame(scene, cell));
    SetFooterButton(scene, CENTER_BUTTON_STORE_BACK, enabled, 0);
    SetFooterButton(scene, CENTER_BUTTON_STORE_RECEIVE, enabled && selected && !owned, 0);
    if (gCenterWork->store.tab == CENTER_TAB_BIG_NAMES)
        SetFooterButton(scene, CENTER_BUTTON_STORE_BIO, enabled && selected, 0);
}
