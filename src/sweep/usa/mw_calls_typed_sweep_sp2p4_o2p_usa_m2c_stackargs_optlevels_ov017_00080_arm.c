/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPickerAnimationName ov017_021ec440_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define gSaveManagerHigh target_021cad24
#define gGraphicsEditObject target_021a2bcc
#define GetObjectArtName target_02031018
#define SetAnimationActive target_0200ee2c
#define DrawSpriteText_020376c4 target_020376c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

extern GraphicsAppState gSaveManagerHigh;
extern s32 gGraphicsEditObject; /* object being edited */
s32 GetObjectArtName(unsigned char *game, s32 object, s32 animation);
void SetAnimationActive(void *, s32);
void DrawSpriteText_020376c4(void *, M2C_UNK *, s32);

/* Draws the name of the animation chosen in the frame picker and sets the
 * active bit of the two picker name widgets. */
void DrawPickerAnimationName(GraphicsEditor *editor) {
    s32 i;

    DrawSpriteText_020376c4(&editor->pickerWidgets[PICKER_NAME_WIDGETS + 1], (s32 *) GetObjectArtName(gSaveManagerHigh.game, gGraphicsEditObject, editor->pickerAnimation), 0xE);
    i = 0; /* do-while: a for loop compiles differently */
    do {
        SetAnimationActive(&editor->pickerWidgets[PICKER_NAME_WIDGETS + i], 1);
        i += 1;
    } while (i < 2);
}
