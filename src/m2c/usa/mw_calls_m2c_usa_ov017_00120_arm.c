/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitGraphicsFrameAndShowPrompt ov017_021ed890_usa_m2c
#define SetEnabledTrue ov017_021edb3c_usa_m2c
#define CallRefreshGraphicsEditorState ov017_021ee1e8_usa_m2c
#define SetEnabledFalse ov017_021ede4c_usa_m2c
#define RefreshGraphicsEditorState target_021eca68
#define DrawObjectSizeChange_021eda54 target_021eda54
#define SetObjectAnimationByte target_02031070
#define SetPromptTextImmediate target_02039814
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

void SetObjectAnimationByte();
void SetPromptTextImmediate();
void RefreshGraphicsEditorState();
void DrawObjectSizeChange_021eda54();
extern M2C_UNK gMessageBank;
extern GraphicsAppState target_021cad24;
extern s32 target_021a2bcc; /* object being edited */
extern s32 target_021a2c8c; /* its animation */
s32 GetMessageString();

/* Writes subPanelToggle into a byte of the edited animation
 * (SetObjectAnimationByte), shows prompt 0xF002C and refreshes the editor. */
void CommitGraphicsFrameAndShowPrompt(GraphicsEditor *editor) {
    SetObjectAnimationByte(target_021cad24.game, target_021a2bcc, target_021a2c8c, (u8) editor->subPanelToggle);
    SetPromptTextImmediate(editor, GetMessageString(&gMessageBank, 0xF002C));
    RefreshGraphicsEditorState(editor);
}

void SetEnabledTrue(GraphicsEditor *editor) {
    DrawObjectSizeChange_021eda54(editor, 1);
}

void CallRefreshGraphicsEditorState(void) {
    RefreshGraphicsEditorState();
}

void SetEnabledFalse(GraphicsEditor *editor) {
    DrawObjectSizeChange_021eda54(editor, 0);
}
