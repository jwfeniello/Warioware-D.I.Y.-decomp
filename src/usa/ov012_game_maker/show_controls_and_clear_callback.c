typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern SceneCallback gNoCallback;
void SetControlVisibility(void *, s32);

/* Animation end callback: shows art buttons 0 and 33 again, unlocks the
 * scene's input and clears the control's callback. */
void ShowControlsAndClearCallback(MicrogameMaker *scene, MakerList *control) {
    SetControlVisibility(&scene->artButtons[ART_BUTTON_BACKGROUND], 1);
    SetControlVisibility(&scene->artButtons[33], 1);
    scene->base.control.flags = (u8) (scene->base.control.flags & ~MAKER_LOCKED);
    control->done = gNoCallback;
}
