/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectAnimationName ov019_021f1790_usa_m2c_sweep_dsi12_byte
#define DrawSpriteText_020376c4 target_020376c4
#define GetObjectNameString target_02031018
#define IsObjectSlotUsed target_02030964
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

 DrawSpriteText_020376c4();
M2C_UNK * GetObjectNameString();
extern s32 target_021cb850;   /* CurrentGame: the game being edited */
s32 IsObjectSlotUsed();

/* Draws the name of art `art` of `object` into object info control 2, if the
 * object slot is in use. */
void DrawObjectAnimationName(MicrogameEditor *editor, s32 object, u32 art) {
    if (IsObjectSlotUsed(target_021cb850, object) == 0) {
        return;
    }
    DrawSpriteText_020376c4(&editor->objectInfoControls[2], GetObjectNameString(target_021cb850, object, art), 0xE);
}
