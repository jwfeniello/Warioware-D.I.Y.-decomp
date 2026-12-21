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
