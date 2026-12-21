#include "wwdiy/makermatic.h"

void StartMotionDelay(SceneList *control, unsigned int frames);
void ShowButtonStateAndPlaySound(MakerMatic *scene, MakerMaticSprite *button, unsigned int a, int b, int c);

/* Press handler that renames the chosen slot's creation (probably the
 * slot's title): locks the screen for 8 frames, then
 * MAKERMATIC_CB_EDIT_TITLE opens the name entry on it. */
void PressMakerSlotRename(MakerMatic *scene, MakerMaticSprite *button) {
    ShowButtonStateAndPlaySound(scene, button, 0U, 1, 0);
    StartMotionDelay(&scene->base.control, 8U);
    MAKERMATIC_SET_CALLBACK(scene->base.control.done, MAKERMATIC_CB_EDIT_TITLE);
    MAKERMATIC_WIDGET0_ACTIVE_BYTE(scene) &= ~MAKERMATIC_ACTIVE_BIT;
}
