/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorPlaybackSpeedWidget ov019_021e9a38_usa_pointees
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern u8 target_0220cd30[];   /* probably the editor's control layout; +0xC2 is the x of the speed slider */
void SetEntryAnimation(EditorControl *, s32, s32);

#define SPEED_SLIDER_X (*(s16 *)(target_0220cd30 + 0xC2))
/* Pixels between two speed marks. */
#define SPEED_MARK_SPACING 25
/* The knob of the playback speed slider. */
#define SPEED_KNOB controls56C0[7]

/* Places the speed slider knob at the mark of playbackSpeed (the middle
 * speed at the slider's x), nudges it 2 pixels up at the middle speed and
 * 1 down while `held`, and sets its animation to the speed. */
void SetEditorPlaybackSpeedWidget(MicrogameEditor *editor, s32 held) {
    int offset;
    s16 offsetY;

    editor->SPEED_KNOB.x = ((editor->playbackSpeed - 1) * SPEED_MARK_SPACING) + SPEED_SLIDER_X;
    if (editor->playbackSpeed == 1) {
        offset = -2;
    } else {
        offset = 0;
    }
    offsetY = offset;
    if (held != 0) {
        offsetY += 1;
    }
    editor->SPEED_KNOB.originY = offsetY;
    SetEntryAnimation(&editor->SPEED_KNOB, 0, editor->playbackSpeed);
}
