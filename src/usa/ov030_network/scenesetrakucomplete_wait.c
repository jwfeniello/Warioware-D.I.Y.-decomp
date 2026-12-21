#include "wwdiy/dwc_util.h"

void scenesetrakucomplete_endScene(void);

/* Shows the notice for two seconds. */
void scenesetrakucomplete_wait(void) {
    gDwcUtilRakuDoneFrames = gDwcUtilRakuDoneFrames + 1;
    if (gDwcUtilRakuDoneFrames < 0x78) {
        return;
    }
    DWCi_ChangeScene(scenesetrakucomplete_endScene);
}
