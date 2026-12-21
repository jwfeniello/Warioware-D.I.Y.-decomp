#include "wwdiy/dwc_util.h"

/* ---- "It will be erased on this system. Proceed?" (sceneoptmovconfirm1.c) ---- */

/* Once it is faded out, goes on, or back to the options menu. */
void sceneoptmovconfirm1_endScene2(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if ((gDwcUtilMoveConfirmed == 0) && DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    if (gDwcUtilMoveConfirmed == 0) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    }
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    if (gDwcUtilMoveConfirmed == 0) {
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMenu);
        return;
    }
    DWCi_SetParam_(0, 1);
    DWCi_ChangeScene(DWCi_SceneOptMovConfirm);
}

/* ---- The transfer failed: again? (sceneoptmovfailure.c) ---- */

/* Once it is faded out, tries again, or goes back to the options menu. */
void sceneoptmovfailure_endScene2(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    if (gDwcUtilMoveFailurePage.retry == 0) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    }
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    if (gDwcUtilMoveFailurePage.retry == 0) {
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMenu);
        return;
    }
    DWCi_SetParam_(0, 1);
    DWCi_ChangeScene(DWCi_SceneOptMovWait);
}
