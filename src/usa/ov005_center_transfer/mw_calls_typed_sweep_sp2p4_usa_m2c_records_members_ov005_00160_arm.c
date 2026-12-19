/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AcceptStocking ov005_021e8054_usa_m2c_records_members_sweep_sp2p4_natural
#define gCenterStepSaveStocking target_02205e48
#define StartPlainStep target_021fc0dc
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepSaveStocking;
#define kSaveStocking gCenterStepSaveStocking  /* 021e80bc */

/* The product stays, or goes back: counts a kept one (up to 9999) in the
 * shelf's copy of the save record, then SaveStocking. */
void AcceptStocking(CenterScene *scene) {
    char *record;
    unsigned int next;

    if (scene->accepted != 0) {
        record = (char *)scene->shelf.record;
        /* the counter after SaveRecord.productsSentToFriends: received */
        next = *(unsigned int *)(record + 0x2cd0) + 1;
        *(unsigned int *)(record + 0x2cd0) = next;
        if (next > 9999U) {
            *(unsigned int *)(record + 0x2cd0) = 9999;
        }
    }
    scene->stocking = 0;
    scene->root.flags |= SCENE_CONTROL_LOCKED;
    StartPlainStep(scene, kSaveStocking);
}
