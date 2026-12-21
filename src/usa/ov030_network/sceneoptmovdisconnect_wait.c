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
