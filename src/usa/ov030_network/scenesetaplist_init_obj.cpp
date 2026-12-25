#include "wwdiy/dwc_util.h"

extern "C" {
extern u8 PrepareAccessPointSprites_data_0224eaf8[];   /* cells of the security icons */
extern u8 PrepareAccessPointSprites_data_0224eafc[];   /* cells of the signal icons */

/* Makes the two icons of each row, and looks up the tiles of every icon by
 * setting each once. */
void scenesetaplist_initObj(void) {
    int count = gDwcUtilApListPage.list->count;
    if (count > DWC_UTIL_AP_ROWS)
        count = DWC_UTIL_AP_ROWS;
    for (int i = 0; i < count; i++) {
        gDwcUtilApListPage.list->securityIcons[i] = DWCi_CEINlSetExObj(DWC_UTIL_MAIN, 46);
        gDwcUtilApListPage.list->signalIcons[i] = DWCi_CEINlSetExObj(DWC_UTIL_MAIN, 24);
    }
    {
        const u8 *cells = PrepareAccessPointSprites_data_0224eaf8;
        for (u32 k = 0; k < 3; k++, cells++) {
            DWCi_CEINlSet(DWC_UTIL_MAIN, *cells, gDwcUtilApListPage.list->securityIcons[0]);
            gDwcUtilApListPage.list->securityTiles[k] =
                gDwcUtilApListPage.list->securityIcons[0]->tile & DWC_UTIL_SPRITE_TILE;
        }
    }
    {
        const u8 *cells = PrepareAccessPointSprites_data_0224eafc;
        for (u32 k = 0; k < 4; k++, cells++) {
            DWCi_CEINlSet(DWC_UTIL_MAIN, *cells, gDwcUtilApListPage.list->signalIcons[0]);
            gDwcUtilApListPage.list->signalTiles[k] =
                gDwcUtilApListPage.list->signalIcons[0]->tile & DWC_UTIL_SPRITE_TILE;
        }
    }
    for (int i = 0; i < count; i++) {               /* behind everything: priority 3 */
        gDwcUtilApListPage.list->securityIcons[i]->tile =
            (gDwcUtilApListPage.list->securityIcons[i]->tile & ~0xc00) | 0xc00;
        gDwcUtilApListPage.list->signalIcons[i]->tile =
            (gDwcUtilApListPage.list->signalIcons[i]->tile & ~0xc00) | 0xc00;
    }
}

}
