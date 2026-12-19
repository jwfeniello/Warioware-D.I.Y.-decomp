/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sceneopterase_procConfirm ov030_0222f278_usa_typed
#define sceneopterase_procConfirm1 target_0222f2c8
#define DWCi_SNDlPlay target_0223d1e0
#define DWCi_WINlGet target_0223e804
#define gDwcUtilEraseConfirmed target_02255704
#define DWCi_WINlEnd target_0223e7c0
#define DWCi_ChangeScene target_0222de28
/* NAMES END */
#include "wwdiy/dwc_util.h"

void sceneopterase_procConfirm1(void);

/* "Data cannot be recovered once it has been erased. Are you sure?": notes
 * the answer and closes the message window. */
void sceneopterase_procConfirm(void) {
    switch (DWCi_WINlGet()) {
    case DWC_UTIL_WINDOW_SECOND:
        DWCi_SNDlPlay(DWC_UTIL_SOUND_ERASE);
        gDwcUtilEraseConfirmed = 1;
        break;
    case DWC_UTIL_WINDOW_FIRST:
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CANCEL);
        break;
    default:
        return;
    }
    DWCi_WINlEnd();
    DWCi_ChangeScene(sceneopterase_procConfirm1);
}
