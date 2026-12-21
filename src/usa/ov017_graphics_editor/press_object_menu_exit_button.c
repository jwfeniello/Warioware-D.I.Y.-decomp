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
