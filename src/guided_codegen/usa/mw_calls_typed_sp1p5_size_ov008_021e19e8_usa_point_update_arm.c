/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelMakerSlotCopy ov008_021e19e8_usa_point_update
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/makermatic.h"

extern void SetAnimationActive(MakerMaticSprite *control, int active);
extern void RestartControlAnimation(SceneList *control, unsigned int frames);
extern void ActivateButtonAndPlaySound(MakerMatic *scene, MakerMaticSprite *button, unsigned int a, int b, int c);

/* Press handler of the copy mode's cancel button: chooses the copy source
 * slot again and, after 9 frames, ends copy mode (MAKERMATIC_CB_COPY_END). */
void CancelMakerSlotCopy(MakerMatic *scene, MakerMaticSprite *button) {
    ActivateButtonAndPlaySound(scene, button, 0U, 1, 0);
    gMakerMaticSlot = scene->copySource;
    SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_COPY_CANCEL], 0);
    MAKERMATIC_WIDGET0_ACTIVE_BYTE(scene) &= ~MAKERMATIC_ACTIVE_BIT;
    scene->base.control.flags |= SCENE_CONTROL_LOCKED;
    RestartControlAnimation(&scene->base.control, 9U);
    MAKERMATIC_SET_CALLBACK(scene->base.control.done, MAKERMATIC_CB_COPY_END);
}
