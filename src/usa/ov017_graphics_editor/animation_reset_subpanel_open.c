typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_graphics.h"

extern GraphicsCallback gNoCallback; /* the empty callback */
void DrawPatternToolIcon(GraphicsEditor *, s32);
void BuildRotatedStampImage(GraphicsEditor *, s32);
void BuildTextToolImage(GraphicsEditor *, s32);

/* Callback: clears the button's callback, updates its animation timer and
 * clears the scene's busy flag. */
void ResetAnimationAndClearSceneFlag_021eec68(GraphicsEditor *editor, GraphicsWidget *button) {
    button->callbackA4 = gNoCallback;
    ClearMotion(button->motion);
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
        DrawPatternToolIcon(editor, 0x38);
        return;
    }
}
