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
