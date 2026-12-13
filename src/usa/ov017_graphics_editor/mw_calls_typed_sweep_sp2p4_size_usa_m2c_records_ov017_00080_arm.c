/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFramePickerFrame ov017_021ec620_usa_m2c_records_sweep_sp2p4_natural_s
#define gGraphicsEditFrame target_021a2c88
#define gGraphicsEditAnimation target_021a2c8c
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern s32 gGraphicsEditFrame; /* frame being edited */
extern s32 gGraphicsEditAnimation; /* animation being edited */
void PlaySoundEffect(void *, s32);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void SetEntryAnimation(GraphicsWidget *, s32, s32);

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
    MoveSpriteToObjectPos(&editor->pickerWidgets[PICKER_CURSOR], button, 8U, 4);
    if ((gGraphicsEditAnimation == editor->pickerAnimation) && (gGraphicsEditFrame == editor->pickerFrame)) {
        mark = 2;
    } else {
        mark = 0;
    }
    SetEntryAnimation(&editor->pickerWidgets[PICKER_OK_BUTTON], 0, mark);
    PlaySoundEffect(&editor->soundEffects, 0xE);
}
