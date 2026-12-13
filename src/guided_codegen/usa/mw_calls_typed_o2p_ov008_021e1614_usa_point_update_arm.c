/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMakerSlotCopy ov008_021e1614_usa_point_update
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/makermatic.h"

extern void SetAnimationActive(MakerMaticSprite *control, int active);
extern void RestartControlAnimation(SceneList *control, int frames);
extern void ActivateButtonAndPlaySound(MakerMatic *scene, MakerMaticSprite *button, char a, int b, int c);

/* Press handler of the copy button: greys out the back, edit and delete
 * buttons, shows the copy mode's two buttons, and locks the screen for 8
 * frames; then MAKERMATIC_CB_START_COPY starts copy mode. */
void PressMakerSlotCopy(MakerMatic *scene, MakerMaticSprite *button)
{
  ActivateButtonAndPlaySound(scene, button, '\0', 1, 0);
  SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_BACK], 0);
  SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_EDIT], 0);
  SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_DELETE], 0);
  SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_COPY_CANCEL], 1);
  SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_COPY_HERE], 1);
  MAKERMATIC_WIDGET0_ACTIVE_BYTE(scene) = MAKERMATIC_WIDGET0_ACTIVE_BYTE(scene) & ~0x1u;
  scene->base.control.flags = scene->base.control.flags | SCENE_CONTROL_LOCKED;
  RestartControlAnimation(&scene->base.control, 8);
  MAKERMATIC_SET_CALLBACK(scene->base.control.done, MAKERMATIC_CB_START_COPY);
  return;
}
