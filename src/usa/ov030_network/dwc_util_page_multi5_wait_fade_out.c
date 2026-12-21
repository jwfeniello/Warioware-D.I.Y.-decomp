#include "wwdiy/dwc_util.h"

/* Once it is faded out: back to the options menu, the failure page, or the
 * question of the transfer. */
void DWCUtilPageMulti5_WaitFadeOut(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if ((gDwcUtilMoveWaitResult == DWC_UTIL_MOVE_WAIT_CANCELLED) && DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    if ((gDwcUtilMoveWaitResult == DWC_UTIL_MOVE_WAIT_CANCELLED) && !DWCi_MOVlIsEnd()) {
        return;
    }
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    if (gDwcUtilMoveWaitResult == DWC_UTIL_MOVE_WAIT_CANCELLED) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    }
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    if (gDwcUtilMoveWaitResult == DWC_UTIL_MOVE_WAIT_CANCELLED) {
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMenu);
        return;
    }
    if (gDwcUtilMoveWaitResult == DWC_UTIL_MOVE_WAIT_FAILED) {
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMovFailure);
        return;
    }
    DWCi_SetParam_(0, 1);
    DWCi_ChangeScene(DWCi_SceneOptMovUser);
}
