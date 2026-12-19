/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCUtilPageMulti5_WaitFadeOut ov030_022316a8_usa_context
#define gDwcUtilMoveWaitResult target_02255728
#define DWCi_SetParam_ target_0222de38
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlCheck target_022429bc
#define DWCi_GXlInvisible target_02243524
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_MOVlIsEnd target_0222e1a8
#define DWCi_ANIMElEnd target_02229564
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_SceneOptMenu target_0222f9c4
#define DWCi_SceneOptMovFailure target_02230cc4
#define DWCi_SceneOptMovUser target_0223102c
/* NAMES END */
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
