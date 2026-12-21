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
