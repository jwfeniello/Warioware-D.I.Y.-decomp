typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/microgame_editor.h"

extern EditorCallback gNoCallback;   /* the empty callback */
void SlidePreviewPanelToBottom();

/* Slides previewPanel to y 147 with no callback when it arrives
 * (SlidePreviewPanelToBottom), clears CONTROL_ENABLED on the icon
 * controls EDB0[2] and EDB0[1] and clears byte 0x2B7F3. Returns 1. */
s32 CloseEditorPanelReset(MicrogameEditor *editor) {
    SlidePreviewPanelToBottom(editor, gNoCallback);
    editor->controlsEDB0[2].inputFlags = (u8) (editor->controlsEDB0[2].inputFlags & ~CONTROL_ENABLED);
    editor->controlsEDB0[1].inputFlags = (u8) (editor->controlsEDB0[1].inputFlags & ~CONTROL_ENABLED);
    editor->editingCondition = 0;
    return 1;
}

/* Slides previewPanel to y 147 with no callback when it arrives. Returns 1. */
s32 PositionEditorPanelDefault(MicrogameEditor *editor) {
    SlidePreviewPanelToBottom(editor, gNoCallback);
    return 1;
}
