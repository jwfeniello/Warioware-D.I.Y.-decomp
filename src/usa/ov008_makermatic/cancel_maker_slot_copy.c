#include "wwdiy/makermatic.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"


/* Press handler of the copy mode's cancel button: chooses the copy source
 * slot again and, after 9 frames, ends copy mode (MAKERMATIC_CB_COPY_END). */
void CancelMakerSlotCopy(MakerMatic *scene, MakerMaticSprite *button) {
    ShowButtonStateAndPlaySound(scene, button, 0U, 1, 0);
    gMakerMaticSlot = scene->copySource;
    SetMotionReverse(&scene->slotButtons[MAKERMATIC_SLOT_COPY_CANCEL], 0);
    MAKERMATIC_WIDGET0_ACTIVE_BYTE(scene) &= ~MAKERMATIC_ACTIVE_BIT;
    scene->base.control.flags |= SCENE_CONTROL_LOCKED;
    StartMotionDelay(&scene->base.control, 9U);
    MAKERMATIC_SET_CALLBACK(scene->base.control.done, MAKERMATIC_CB_COPY_END);
}
