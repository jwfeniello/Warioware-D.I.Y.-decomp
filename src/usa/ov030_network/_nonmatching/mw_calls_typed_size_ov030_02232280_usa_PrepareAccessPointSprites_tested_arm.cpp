/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetaplist_initObj ov030_02232280_usa_PrepareAccessPointSprites
#define gDwcUtilApListPage target_02255738
#define PrepareAccessPointSprites_data_0224eaf8 target_0224eaf8
#define PrepareAccessPointSprites_data_0224eafc target_0224eafc
#define DWCi_CEINlSetExObj target_022427ac
#define DWCi_CEINlSet target_02242718
/* NAMES END */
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
        unsigned k;
        u8 *cells;
        cells = PrepareAccessPointSprites_data_0224eaf8;
        for (k = 0; k < 3; ++k) {
            DWCi_CEINlSet(DWC_UTIL_MAIN, *cells++, gDwcUtilApListPage.list->securityIcons[0]);
            gDwcUtilApListPage.list->securityTiles[k] =
                gDwcUtilApListPage.list->securityIcons[0]->tile & DWC_UTIL_SPRITE_TILE;
        }
    }
    {
        unsigned k;
        u8 *cells;
        cells = PrepareAccessPointSprites_data_0224eafc;
        for (k = 0; k < 4; ++k) {
            DWCi_CEINlSet(DWC_UTIL_MAIN, *cells++, gDwcUtilApListPage.list->signalIcons[0]);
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
