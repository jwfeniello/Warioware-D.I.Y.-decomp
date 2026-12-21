typedef unsigned int u32;
typedef int s32;
#include "wwdiy/microgame_editor.h"

s32 DrawSpriteText_020376c4();
void * GetObjectArtName();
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
