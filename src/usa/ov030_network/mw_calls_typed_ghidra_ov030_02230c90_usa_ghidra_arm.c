/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sceneoptmovdisconnect_wait ov030_02230c90_usa_ghidra
#define gDwcUtilMoveNoticeFrames target_0225571c
#define DWCUtilTimedNotice_FadeOut target_02230bf0
#define DWCi_ChangeScene target_0222de28
/* NAMES END */
#include "wwdiy/dwc_util.h"

void DWCUtilTimedNotice_FadeOut(void);

/* Shows the notice for two seconds. */
void sceneoptmovdisconnect_wait(void) {
    gDwcUtilMoveNoticeFrames = gDwcUtilMoveNoticeFrames + 1;
    if (gDwcUtilMoveNoticeFrames < 0x78) {
        return;
    }
    DWCi_ChangeScene(DWCUtilTimedNotice_FadeOut);
}
