/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSendingBox ov005_021e5cbc_usa_m2c_records_objects_sweep_sp2p4_args
#define gCenterStepResetBoxChoice target_02206030
#define SetSelectionMarkShape target_022025a8
#define SelectControl target_02201b00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepResetBoxChoice;
#define kResetBoxChoice gCenterStepResetBoxChoice  /* 021e5da0 */

/* Chooses the box ("Send", sending 1) or the catalog ("View", 0). */
void SetSendingBox(CenterScene *scene, void *box, unsigned char sending) {
    unsigned int frame;

    if (scene->sending == sending) {
        return;
    }
    scene->sending = sending;
    if (sending != 0) {
        frame = 6;
    } else {
        frame = 7;
    }
    SetSelectionMarkShape(scene, frame);
    SelectControl(scene, box, kResetBoxChoice);
    scene->timer = 0;
}
