/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetaplist_dispFocus ov030_02233234_usa_dispFocus
#define scenesetaplist_dispFocus_data_0224ead0 target_0224ead0
#define scenesetaplist_dispFocus_data_0224ead4 target_0224ead4
#define scenesetaplist_dispFocus_data_0224ead2 target_0224ead2
#define gDwcUtilApListPage target_02255738
#define DWCi_FOCUSlDisp target_0222a0a8
/* NAMES END */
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
