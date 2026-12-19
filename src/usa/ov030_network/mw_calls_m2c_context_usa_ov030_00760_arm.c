/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sceneopterase_endScene2 ov030_0222f1c0_usa_context
#define gDwcUtilEraseConfirmed target_02255704
#define DWCi_EFFlCheck target_022429bc
#define DWCi_GXlInvisible target_02243524
#define DWCi_SetParam_ target_0222de38
#define DWCi_ChangeScene target_0222de28
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_SceneOptMenu target_0222f9c4
#define DWCUtilInfoMenu_EraseSettings target_0222f2e8
/* NAMES END */
#include "wwdiy/dwc_util.h"

/* Once it is faded out, erases the settings if that was confirmed. */
void sceneopterase_endScene2(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if ((gDwcUtilEraseConfirmed == 0) && DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    if (gDwcUtilEraseConfirmed == 0) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    }
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    if (gDwcUtilEraseConfirmed == 0) {
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMenu);
        return;
    }
    DWCi_SetParam_(0, 1);
    DWCi_ChangeScene(DWCUtilInfoMenu_EraseSettings);
}
