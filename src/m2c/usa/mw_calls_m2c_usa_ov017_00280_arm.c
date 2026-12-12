/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitGraphicsToolScene ov017_021f9a3c_usa_m2c
#define ActivateButtonAndPlaySound target_02037bd4
#define RestoreGraphicsToolControls target_021fc8c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

void ActivateButtonAndPlaySound();
void RestoreGraphicsToolControls();

/* Button press on the object screen: activates the button, then restores
 * the tool controls. */
void InitGraphicsToolScene(GraphicsObjectMenu *menu, GraphicsWidget *button) {
    ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
    RestoreGraphicsToolControls(menu);
}
