/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishNoteSlide ov005_022031d0_usa_m2c_sweep_sp2p4_natural
#define IsPacking ov005_02203400_usa_m2c_sweep_sp2p4_byte
#define IsAnimationFinished target_02047940
#define SetControlVisibility target_0200ea20
#define UpdateNote target_02202f1c
#define OS_IsThreadTerminated target_02093410
/* NAMES END */
#include "wwdiy/center_exchange.h"

 SetControlVisibility();
 UpdateNote();
int IsAnimationFinished();
int OS_IsThreadTerminated();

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
