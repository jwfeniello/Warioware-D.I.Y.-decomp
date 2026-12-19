/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetusbready_endScene2 ov030_0223b15c_usa_context
#define gDwcUtilUsbReadyConfirmed target_0225578c
#define DWCi_EFFlCheck target_022429bc
#define DWCi_GXlInvisible target_02243524
#define DWCi_SetParam_ target_0222de38
#define DWCi_ChangeScene target_0222de28
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_SceneSetSelectAp target_02238e70
#define DWCi_SceneSetUsbReady1 target_0223b234
/* NAMES END */
#include "wwdiy/dwc_util.h"

/* Once it is faded out, looks for the USB Connector, or goes back to the
 * connections. */
void scenesetusbready_endScene2(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if ((gDwcUtilUsbReadyConfirmed == 0) && DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    if (gDwcUtilUsbReadyConfirmed == 0) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    }
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    if (gDwcUtilUsbReadyConfirmed == 0) {
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectAp);
        return;
    }
    DWCi_SetParam_(2, 1);
    DWCi_ChangeScene(DWCi_SceneSetUsbReady1);
}
