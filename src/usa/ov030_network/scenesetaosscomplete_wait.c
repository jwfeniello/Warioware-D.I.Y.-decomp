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
