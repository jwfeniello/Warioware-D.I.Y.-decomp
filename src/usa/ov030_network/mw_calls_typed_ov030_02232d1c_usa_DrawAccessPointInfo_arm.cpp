/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetaplist_drawApInfo ov030_02232d1c_usa_DrawAccessPointInfo
#define gDwcUtilApListPage target_02255738
#define FX_DivS32 target_0208f7e8
#define scenesetaplist_drawAp target_02232dc4
#define scenesetaplist_drapApObj target_02232f3c
#define scenesetaplist_setOffset target_02232fc8
#define DWCi_FNTlClear target_022433a8
#define DWCi_FNTlRenewBg target_02243454
/* NAMES END */
#include "wwdiy/dwc_util.h"

extern "C" {
int FX_DivS32(int dividend, int divisor);
void scenesetaplist_drawAp(int entry, int row);
void scenesetaplist_drapApObj(int entry, int row);
void scenesetaplist_setOffset();
}

/* Draws the rows of the list that the scroll position shows. */
extern "C" void scenesetaplist_drawApInfo() {
    int count, entry, i, iconEntry, j;

    iconEntry = FX_DivS32(gDwcUtilApListPage.scroll, DWC_UTIL_AP_ROW_HEIGHT);
    count = gDwcUtilApListPage.list->count;
    DWCi_FNTlClear(gDwcUtilApListPage.list->text, 0);
    if (count > DWC_UTIL_AP_ROWS)
        count = DWC_UTIL_AP_ROWS;
    entry = iconEntry;
    for (i = 0; i < count; i++, entry++)
        scenesetaplist_drawAp(entry, i);
    for (j = 0; j < count; j++, iconEntry++)
        scenesetaplist_drapApObj(iconEntry, j);
    DWCi_FNTlRenewBg(gDwcUtilApListPage.list->text);
    scenesetaplist_setOffset();
}
