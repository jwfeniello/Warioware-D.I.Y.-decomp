/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsStoreGameOwned ov005_021f5cd0_usa_recovered_types
/* NAMES END */
#include "wwdiy/center.h"
extern CenterWork *gCenterWork;

/* Does the player already have game `index` of the open store shelf? */
int IsStoreGameOwned(CenterScene *scene, int index) {
    int tab;
    int weekly;
    int bigName;
    int theme;
    CenterStore *store;

    tab = gCenterWork->store.tab;
    store = &gCenterWork->store;
    switch (tab) {
    case CENTER_TAB_WEEKLY:
        if (store->weeklyOwned[index] != 0) {
            weekly = 1;
        } else {
            weekly = 0;
        }
        return weekly;
    case CENTER_TAB_BIG_NAMES:
        if (store->bigNameOwned[index] != 0) {
            bigName = 1;
        } else {
            bigName = 0;
        }
        return bigName;
    case CENTER_TAB_THEMES:
        if (store->themeOwned[store->theme][index] != 0) {
            theme = 1;
        } else {
            theme = 0;
        }
        return theme;
    default:
        return 0;
    }
}
