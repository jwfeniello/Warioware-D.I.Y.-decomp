/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sceneoptmovconfirm1_endScene2 ov030_02230a24_usa_context
#define sceneoptmovfailure_endScene2 ov030_02230f84_usa_context
#define DWCi_EFFlCheck target_022429bc
#define DWCi_GXlInvisible target_02243524
#define DWCi_SetParam_ target_0222de38
#define DWCi_ChangeScene target_0222de28
#define gDwcUtilMoveConfirmed target_02255718
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_SceneOptMenu target_0222f9c4
#define gDwcUtilMoveFailurePage target_02255720
#define DWCi_SceneOptMovConfirm target_02230564
#define DWCi_SceneOptMovWait target_02231424
/* NAMES END */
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
