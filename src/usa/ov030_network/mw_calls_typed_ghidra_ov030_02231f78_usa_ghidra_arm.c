/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetaosscomplete_wait ov030_02231f78_usa_ghidra
#define gDwcUtilAossDoneFrames target_02255734
#define DWCUtilPageMulti4_FadeOut target_02231ecc
#define DWCi_ChangeScene target_0222de28
/* NAMES END */
#include "wwdiy/dwc_util.h"

void DWCUtilPageMulti4_FadeOut(void);

/* Shows the notice for two seconds. */
void scenesetaosscomplete_wait(void) {
    gDwcUtilAossDoneFrames = gDwcUtilAossDoneFrames + 1;
    if (gDwcUtilAossDoneFrames < 0x78) {
        return;
    }
    DWCi_ChangeScene(DWCUtilPageMulti4_FadeOut);
}
