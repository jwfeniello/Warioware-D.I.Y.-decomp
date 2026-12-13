/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectAnimationName ov019_021f1790_usa_m2c_sweep_dsi12_byte
#define gSaveWriteRecord target_021cb850
#define DrawSpriteText_020376c4 target_020376c4
#define GetObjectArtName target_02031018
#define IsObjectSlotUsed target_02030964
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

 DrawSpriteText_020376c4();
M2C_UNK * GetObjectArtName();
extern s32 gSaveWriteRecord;   /* CurrentGame: the game being edited */
s32 IsObjectSlotUsed();

/* Draws the name of art `art` of `object` into object info control 2, if the
 * object slot is in use. */
void DrawObjectAnimationName(MicrogameEditor *editor, s32 object, u32 art) {
    if (IsObjectSlotUsed(gSaveWriteRecord, object) == 0) {
        return;
    }
    DrawSpriteText_020376c4(&editor->objectInfoControls[2], GetObjectArtName(gSaveWriteRecord, object, art), 0xE);
}
