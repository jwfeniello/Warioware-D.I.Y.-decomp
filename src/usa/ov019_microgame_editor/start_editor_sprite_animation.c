typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern EditorCallback gNoCallback;   /* the empty callback */
s16 GetEditorToolbarOffset();
void PlayMotionWithCallback();
void MoveDisplayObjectTo();

/* Slides objectInfoPanel off the right edge (x 256, at the y given by
 * GetEditorToolbarOffset) over 8 frames and clears its animation
 * callback. Returns 1. */
s32 StartEditorSpriteAnimation(MicrogameEditor *editor) {
    s16 y;

    y = GetEditorToolbarOffset(editor);
    MoveDisplayObjectTo(&editor->objectInfoPanel, 256, (s32) y, 8, 4);
    PlayMotionWithCallback(&editor->objectInfoPanel, 0, gNoCallback);
    return 1;
}
