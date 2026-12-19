/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressObjectMenuExitButton ov017_021f9a3c_usa_m2c
#define ShowButtonStateAndPlaySound target_02037bd4
#define LeaveGraphicsObjectMenu target_021fc8c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/graphics_editor.h"

void ShowButtonStateAndPlaySound();
void LeaveGraphicsObjectMenu();

/* Button press on the object screen: activates the button, then restores
 * the tool controls. */
void PressObjectMenuExitButton(GraphicsObjectMenu *menu, GraphicsWidget *button) {
    ShowButtonStateAndPlaySound(menu, button, 0, 1, 0);
    LeaveGraphicsObjectMenu(menu);
}
