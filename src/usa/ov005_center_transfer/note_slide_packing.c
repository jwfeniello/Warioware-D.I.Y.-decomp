#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/main_menu_ui.h"

 SetControlVisibility();
 UpdateNote();

/* The note beside the case has slid in or out. Out with a new text waiting: it
 * slides in again with it; out otherwise: it is hidden. */
void FinishNoteSlide(CenterScene *scene) {
    int finished;
    int atStart;
    unsigned int forward;

    finished = IsAnimationFinished(scene->shelfInfoList.motion);
    if (*(int *) scene->shelfInfoList.motion <= 0) {
        atStart = 1;
    } else {
        atStart = 0;
    }
    forward = (unsigned int) (scene->shelfInfoList.motion[8] << 0x1F) >> 0x1F;
    if ((finished != 0) && (forward != 0)) {
        return;
    }
    if ((atStart != 0) && (forward == 0)) {
        return;
    }
    *(int *) &scene->shelfInfoList.receiver = 0;
    if (IsAnimationFinished(scene->shelfInfoList.motion) != 0) {
        if (scene->noteChanged != 0) {
            UpdateNote(scene, 1);
        } else {
            SetControlVisibility(&scene->shelfInfoList, 0);
        }
    }
    scene->noteChanged = 0U;
}

/* Whether the pack thread is still working. */
int IsPacking(CenterScene *scene) {
    int working;

    if (scene->packThreadStarted != 0) {
        if (OS_IsThreadTerminated(scene->pad4B1BC) == 0) {
            working = 1;
        } else {
            working = 0;
        }
        return working;
    }
    return 0;
}
