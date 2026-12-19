/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetrakucomplete_wait ov030_022384c4_usa_ghidra
#define gDwcUtilRakuDoneFrames target_02255760
#define scenesetrakucomplete_endScene target_02238418
#define DWCi_ChangeScene target_0222de28
/* NAMES END */
#include "wwdiy/dwc_util.h"

void scenesetrakucomplete_endScene(void);

/* Shows the notice for two seconds. */
void scenesetrakucomplete_wait(void) {
    gDwcUtilRakuDoneFrames = gDwcUtilRakuDoneFrames + 1;
    if (gDwcUtilRakuDoneFrames < 0x78) {
        return;
    }
    DWCi_ChangeScene(scenesetrakucomplete_endScene);
}
