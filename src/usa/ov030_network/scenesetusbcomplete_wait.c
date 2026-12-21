#include "wwdiy/dwc_util.h"

void DWCUtilUsbDone_FadeOut(void);

/* Shows the notice for two seconds. */
void scenesetusbcomplete_wait(void) {
    gDwcUtilUsbDoneFrames = gDwcUtilUsbDoneFrames + 1;
    if (gDwcUtilUsbDoneFrames < 0x78) {
        return;
    }
    DWCi_ChangeScene(DWCUtilUsbDone_FadeOut);
}
