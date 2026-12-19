/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressThemeFlag ov005_021f38dc_usa_SelectTransferRecordFilter
#define HighlightControl target_02201a5c
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern CenterWork *gCenterWork;
void HighlightControl(CenterScene *, void *, int pressed, int);
void target_021f3d1c(CenterScene *, int tab, int keepPlace, int themeOnly); /* SelectStoreTab */
}

#define FLAGS(scene) (&(scene)->storeSprites[CENTER_STORE_THEME_NEXT])

/* A "#" flag of the theme shelf was pressed: shows that theme's winners. */
extern "C" void PressThemeFlag(CenterScene *scene, MenuSprite *flag) {
    CenterStore *store = &gCenterWork->store;
    int old = store->theme;
    for (int i = 0; i < CENTER_THEMES; ++i) {
        if (flag == &FLAGS(scene)[i]) {
            store->theme = i;
            break;
        }
    }
    if (flag && old == store->theme)
        return;
    for (int i = 0; i < CENTER_THEMES; ++i)
        HighlightControl(scene, &FLAGS(scene)[i], 0, 1);
    if (flag) {
        HighlightControl(scene, flag, 1, 1);
        int tab = store->tab;
        store->tab = CENTER_TAB_NONE;
        target_021f3d1c(scene, tab, 0, 1);
    }
}
