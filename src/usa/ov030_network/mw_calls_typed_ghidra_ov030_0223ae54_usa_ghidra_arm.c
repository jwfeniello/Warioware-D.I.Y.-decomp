/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetusbcomplete_wait ov030_0223ae54_usa_ghidra
#define gDwcUtilUsbDoneFrames target_02255788
#define DWCUtilUsbDone_FadeOut target_0223ada8
#define DWCi_ChangeScene target_0222de28
/* NAMES END */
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
