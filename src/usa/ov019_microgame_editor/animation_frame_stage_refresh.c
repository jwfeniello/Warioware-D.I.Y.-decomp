typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

s32 DrawObjectAnimationName();
s32 RefreshAnimationFrameControls();
s32 ResetEditorStageControls();

/* Draws the name of the chosen object's chosen art, enables `button` and
 * refreshes the animation frame controls. */
void RefreshAnimationFrameControls_021effb0(MicrogameEditor *editor, EditorControl *button) {
    DrawObjectAnimationName(editor, editor->chosenObject, editor->chosenArt);
    button->inputFlags = (u8) ((button->inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
    RefreshAnimationFrameControls(editor);
}

/* Draws the name of the art shown in the art preview, then enables object
 * info controls 1 and 2. */
void RefreshEditorAndShowWidgets(MicrogameEditor *editor) {
    DrawObjectAnimationName(editor, editor->chosenObject, editor->artPreview.art);
    editor->objectInfoControls[1].inputFlags = (u8) ((editor->objectInfoControls[1].inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
    editor->objectInfoControls[2].inputFlags = (u8) ((editor->objectInfoControls[2].inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
}

/* Runs ResetEditorStageControls(editor, draw), which disables the area
 * buttons and reloads the buffered tilemap; `draw` is set while referenceSprite
 * is hidden and decides whether tileGraphics[0] is drawn. Nothing here moves
 * a cursor or writes a flag bit, despite the names. */
void RefreshEditorStageControls(MicrogameEditor *editor) {
    s32 draw;

    /* Bit 3 is CONTROL_VISIBLE. The retail code extracts it with shifts (a
     * bit-field read); testing flags & CONTROL_VISIBLE compiles differently. */
    if (((u32) (editor->referenceSprite.flags << 28) >> 31) == 0) {
        draw = 1;
    } else {
        draw = 0;
    }
    ResetEditorStageControls(editor, draw);
}
