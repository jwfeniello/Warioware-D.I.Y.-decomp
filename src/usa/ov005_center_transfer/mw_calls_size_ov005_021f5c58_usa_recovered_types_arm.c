/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetStoreGameState ov005_021f5c58_usa_recovered_types
/* NAMES END */
#include "wwdiy/center.h"
extern CenterWork *gCenterWork;

/* The enum CenterGameState of game `index` on the open store shelf. */
unsigned char GetStoreGameState(CenterScene *scene, int index) {
    int tab;
    CenterStore *store;

    tab = gCenterWork->store.tab;
    store = &gCenterWork->store;
    switch (tab) {
    case CENTER_TAB_WEEKLY:
        return store->weeklyStates[index];
    case CENTER_TAB_BIG_NAMES:
        return store->bigNameStates[index];
    case CENTER_TAB_THEMES:
        return store->themeStates[gCenterWork->store.theme][index];
    default:
        return 0U;
    }
}
