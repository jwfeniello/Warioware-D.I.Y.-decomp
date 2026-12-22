typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_graphics.h"

extern GraphicsAppState gSaveManagerHigh;
extern s32 gGraphicsEditObject; /* object being edited */
s32 GetObjectArtName(unsigned char *game, s32 object, s32 animation);
void DrawSpriteText_020376c4(void *, void *, s32);

/* Draws the name of the animation chosen in the frame picker and sets the
 * active bit of the two picker name widgets. */
void DrawPickerAnimationName(GraphicsEditor *editor) {
    s32 i;

    DrawSpriteText_020376c4(&editor->pickerWidgets[PICKER_NAME_WIDGETS + 1], (s32 *) GetObjectArtName(gSaveManagerHigh.game, gGraphicsEditObject, editor->pickerAnimation), 0xE);
    i = 0; /* do-while: a for loop compiles differently */
    do {
        SetMotionReverse(&editor->pickerWidgets[PICKER_NAME_WIDGETS + i], 1);
        i += 1;
    } while (i < 2);
}
