/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetaplist_drapApObj ov030_02232f3c_usa_m2c_sweep_sp2p4_natural
#define gDwcUtilApListPage target_02255738
/* NAMES END */
#include "wwdiy/dwc_util.h"

/* Shows the security and the signal of an access point in a row. */
void scenesetaplist_drapApObj(s32 entry, s32 row) {
    DwcUtilSprite *security;
    DwcUtilSprite *signal;

    if (entry >= gDwcUtilApListPage.list->count) {
        return;
    }
    security = gDwcUtilApListPage.list->securityIcons[row];
    security->tile = (security->tile & ~DWC_UTIL_SPRITE_TILE) |
                     gDwcUtilApListPage.list->securityTiles[gDwcUtilApListPage.list->entries[entry].security];
    signal = gDwcUtilApListPage.list->signalIcons[row];
    signal->tile = (signal->tile & ~DWC_UTIL_SPRITE_TILE) |
                   gDwcUtilApListPage.list->signalTiles[gDwcUtilApListPage.list->entries[entry].signal];
}
