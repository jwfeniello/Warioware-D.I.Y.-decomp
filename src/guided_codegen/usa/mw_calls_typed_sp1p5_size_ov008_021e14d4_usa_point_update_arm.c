/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMakerSlotRename ov008_021e14d4_usa_point_update
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/makermatic.h"

void RestartControlAnimation(SceneList *control, unsigned int frames);
void ActivateButtonAndPlaySound(MakerMatic *scene, MakerMaticSprite *button, unsigned int a, int b, int c);

/* Press handler that renames the chosen slot's creation (probably the
 * slot's title): locks the screen for 8 frames, then
 * MAKERMATIC_CB_EDIT_TITLE opens the name entry on it. */
void PressMakerSlotRename(MakerMatic *scene, MakerMaticSprite *button) {
    ActivateButtonAndPlaySound(scene, button, 0U, 1, 0);
    RestartControlAnimation(&scene->base.control, 8U);
    MAKERMATIC_SET_CALLBACK(scene->base.control.done, MAKERMATIC_CB_EDIT_TITLE);
    MAKERMATIC_WIDGET0_ACTIVE_BYTE(scene) &= ~MAKERMATIC_ACTIVE_BIT;
}
