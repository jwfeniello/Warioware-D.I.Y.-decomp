/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyMakerObjectWithoutRules ov012_021e6190_usa_point_update
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern SceneCallback gMakerCallbacks[];

/* Second button of "Do you also want to copy the AI for this object?":
 * the copy takes the object without its AI (copyRules 0); the copy
 * panel's OK button runs the copy step from its timer 0, with input
 * locked. */
void CopyMakerObjectWithoutRules(MicrogameMaker *scene) {
    scene->copyRules = 0;
    scene->copyPanelWidgets[COPY_BUTTON_OK].timer = 0;
    {
        SceneCallback step = gMakerCallbacks[MAKER_CB_COPY_STEP];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        scene->copyPanelWidgets[COPY_BUTTON_OK].step = step;
    }
    scene->base.control.flags |= MAKER_LOCKED;
}
