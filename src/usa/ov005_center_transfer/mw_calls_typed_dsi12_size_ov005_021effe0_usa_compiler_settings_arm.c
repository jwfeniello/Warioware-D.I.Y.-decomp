/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkStoreGameOutOfStock ov005_021effe0_usa_compiler_settings
#define SelectStoreCell target_021f43c0
/* NAMES END */
#include "wwdiy/center.h"
extern CenterWork *gCenterWork;
void SelectStoreCell();

/* The selected game cannot be received (damaged, or no longer on sale):
 * marks it "Out of Stock" and deselects it. */
void MarkStoreGameOutOfStock(CenterScene *scene) {
    int tab;
    int item;
    int states;
    CenterStore *store;

    states = 0;
    tab = gCenterWork->store.tab;
    store = &gCenterWork->store;
    switch (tab) {
    case CENTER_TAB_THEMES:
        states = (store->theme * CENTER_THEME_GAMES) + (int)store->themeStates;
        break;
    case CENTER_TAB_WEEKLY:
        states = (int)store->weeklyStates;
        break;
    case CENTER_TAB_BIG_NAMES:
        states = (int)store->bigNameStates;
        break;
    }
    if (states == 0) {
        return;
    }
    item = store->item;
    if (item < 0) {
        return;
    }
    *(unsigned char *)((unsigned char *)states + item) = CENTER_GAME_OUT_OF_STOCK;
    SelectStoreCell(scene, -1);
    scene->storeListDirty = 1;
}
