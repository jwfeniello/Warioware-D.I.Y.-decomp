/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallResetButtonAndStopSoundA ov017_021eb89c_usa_m2c
#define EnableGraphicsEditorLayerFlags ov017_021ecac0_usa_m2c
#define CallResetButtonAndStopSoundB ov017_021eb934_usa_m2c
#define ShowGraphicsEditorModePrompt ov017_021ecb2c_usa_m2c
#define SetPromptTextImmediate target_02039814
#define ResetButtonAndStopSound target_021eb6fc
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define StartGraphicsEditorExit target_021f4fec
#define RefreshGraphicsEditorState target_021eca68
#define gGraphicsEditTarget target_021a2c94
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

void SetPromptTextImmediate();
void ResetButtonAndStopSound();
void RefreshGraphicsEditorState();
void StartGraphicsEditorExit();
extern M2C_UNK gMessageBank;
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

/* Shows the prompt for the current tool (stamp, text or any other) and
 * refreshes the editor. */
void ShowGraphicsEditorModePrompt(GraphicsEditor *editor) {
    switch (editor->toolGroup.selected) {
    case GRAPHICS_TOOL_STAMP:
        SetPromptTextImmediate(editor, GetMessageString(&gMessageBank, 0xF0011));
        break;
    case GRAPHICS_TOOL_TEXT:
        SetPromptTextImmediate(editor, GetMessageString(&gMessageBank, 0xF0012));
        break;
    default:
        SetPromptTextImmediate(editor, GetMessageString(&gMessageBank, 0xF0010));
        break;
    }
    RefreshGraphicsEditorState(editor);
}
