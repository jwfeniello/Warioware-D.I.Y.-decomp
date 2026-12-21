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
