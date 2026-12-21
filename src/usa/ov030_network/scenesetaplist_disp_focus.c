#include "wwdiy/dwc_util.h"

/* Left and right edges and y of each focus. */
extern u16 scenesetaplist_dispFocus_data_0224ead0[], scenesetaplist_dispFocus_data_0224ead4[], scenesetaplist_dispFocus_data_0224ead2[];

/* Puts the cursor around the row or the button in focus. */
void scenesetaplist_dispFocus(void) {
    u32 focus = gDwcUtilApListPage.focus;

    DWCi_FOCUSlDisp(focus < 4 ? 2 : 3, scenesetaplist_dispFocus_data_0224ead0[focus * 4],
                    scenesetaplist_dispFocus_data_0224ead4[focus * 4],
                            scenesetaplist_dispFocus_data_0224ead2[focus * 4]);
}
