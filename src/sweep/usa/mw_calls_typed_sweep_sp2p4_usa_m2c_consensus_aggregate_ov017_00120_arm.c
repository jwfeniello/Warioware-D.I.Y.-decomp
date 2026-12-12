/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAnimationAndClearSceneFlag_021eec68 ov017_021eec68_usa_m2c_consensus_sweep_sp2p4_aggregate
#define OpenEditorSubPanelForMode ov017_021eeca0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define UpdateAnimationTimer target_0200d814
#define BuildRotatedStampImage target_021f0180
#define BuildTextToolImage target_021f0d50
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

extern GraphicsCallback gNoCallback; /* the empty callback */
void UpdateAnimationTimer(void *);
void target_021efc38(GraphicsEditor *, s32);
void BuildRotatedStampImage(GraphicsEditor *, s32);
void BuildTextToolImage(GraphicsEditor *, s32);

/* Callback: clears the button's callback, updates its animation timer and
 * clears the scene's busy flag. */
void ResetAnimationAndClearSceneFlag_021eec68(GraphicsEditor *editor, GraphicsWidget *button) {
    button->callbackA4 = gNoCallback;
    UpdateAnimationTimer(button->motion);
    editor->controlFlags &= ~GRAPHICS_SCENE_BUSY;
}

/* Callback: clears the button's callback and rebuilds the sub-panel of the
 * current tool: the stamp image for the stamp tool, 021f0d50 for the text
 * tool and 021efc38 for the others. */
void OpenEditorSubPanelForMode(GraphicsEditor *editor, GraphicsWidget *button) {
    button->callbackA4 = gNoCallback;
    switch (editor->toolGroup.selected) {
    case GRAPHICS_TOOL_STAMP:
        BuildRotatedStampImage(editor, 0x38);
        return;
    case GRAPHICS_TOOL_TEXT:
        BuildTextToolImage(editor, 0x38);
        return;
    default:
        target_021efc38(editor, 0x38);
        return;
    }
}
