typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"

extern s32 gGraphicsEditAnimation; /* animation being edited */

/* Frame picker, frame button pressed: picks frame `id` when it differs from
 * the picked one and its button is visible, moves the picker cursor onto
 * it, marks it when it is the frame being edited, and plays sound effect
 * 0xE. */
void SelectFramePickerFrame(GraphicsEditor *editor, GraphicsWidget *button) {
    s32 mark;
    u8 frame;

    frame = button->id;
    if (editor->pickerFrame == frame) {
        return;
    }
    if (editor->pickerFrames[frame].visible == 0) {
        return;
    }
    editor->pickerFrame = frame;
    MoveDisplayObjectToObject(&editor->pickerWidgets[PICKER_CURSOR], button, 8U, 4);
    if ((gGraphicsEditAnimation == editor->pickerAnimation) && (gGraphicsEditFrame == editor->pickerFrame)) {
        mark = 2;
    } else {
        mark = 0;
    }
    SetEntryAnimation(&editor->pickerWidgets[PICKER_OK_BUTTON], 0, mark);
    PlaySoundEffect(&editor->soundEffects, 0xE);
}
