typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void ShowBarTextThenDefault();
void ResetButtonAndStopSound();
void RefreshGraphicsEditorState();
void StartGraphicsEditorExit();
extern u8 gMessageBank[];
extern s32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
s32 GetMessageString();

/* Calls ResetButtonAndStopSound with the arguments this callback received
 * (they stay in r0 and r1). */
void CallResetButtonAndStopSoundA(void) {
    ResetButtonAndStopSound();
}

/* Opens the panel through StartGraphicsEditorExit, then sets
 * the active bit of slide panel widgets 1 and 2 and, when an object frame is
 * edited, of frame widgets 0 and 1. */
void EnableGraphicsEditorLayerFlags(GraphicsEditor *editor) {
    StartGraphicsEditorExit();
    if (gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT) {
        editor->frameWidgets[0].active = 1;
        editor->frameWidgets[1].active = 1;
    }
    editor->slideWidgets[1].active = 1;
    editor->slideWidgets[2].active = 1;
}

/* The same as CallResetButtonAndStopSoundA. */
void CallResetButtonAndStopSoundB(void) {
    ResetButtonAndStopSound();
}

/* Shows the message for the current tool, "You set the stamp orientation!"
 * (0xF0011), "... character ..." (0xF0012) or "... palette orientation!"
 * (0xF0010), and refreshes the editor. */
void ConfirmOrientation(GraphicsEditor *editor) {
    switch (editor->toolGroup.selected) {
    case GRAPHICS_TOOL_STAMP:
        ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, 0xF0011));
        break;
    case GRAPHICS_TOOL_TEXT:
        ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, 0xF0012));
        break;
    default:
        ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, 0xF0010));
        break;
    }
    RefreshGraphicsEditorState(editor);
}
