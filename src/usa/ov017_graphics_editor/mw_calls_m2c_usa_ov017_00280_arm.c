/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressObjectMenuExitButton ov017_021f9a3c_usa_m2c
#define ActivateButtonAndPlaySound target_02037bd4
#define LeaveGraphicsObjectMenu target_021fc8c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

void ActivateButtonAndPlaySound();
void LeaveGraphicsObjectMenu();

/* Button press on the object screen: activates the button, then restores
 * the tool controls. */
void PressObjectMenuExitButton(GraphicsObjectMenu *menu, GraphicsWidget *button) {
    ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
    LeaveGraphicsObjectMenu(menu);
}
