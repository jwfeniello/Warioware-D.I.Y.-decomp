/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenGraphicsEditorModeSubPanel ov017_021ecbbc_usa_m2c_records_sweep_sp2p4_natural
#define SelectGraphicsTextColor ov017_021ed4e0_usa_m2c_records_sweep_sp2p4_natural
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetPromptTextImmediate target_02039814
#define BuildTextToolImage target_021f0d50
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RefreshGraphicsEditorState target_021eca68
#define BuildRotatedStampImage target_021f0180
#define UpdateOptionToolIcon target_021f4250
#define UpdateTextToolIcon target_021f429c
#define UpdateStampToolIcon target_021f42e8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"

/* VRAM target of both engines' sprites (GRAPHICS_MAIN_ENGINE |
 * GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ in wwdiy/canvas.h), passed to the
 * tool image builders. */
#define BOTH_ENGINES_OBJ 0x38

extern u8 gMessageBank[];
s8 *GetMessageString(u8 *, s32);
void PlaySoundEffect(GraphicsSound *, s32);
void MoveWidgetToAbsolutePositionAlt(GraphicsWidget *, s16, s32, u16, u8);
void SetPromptTextImmediate(GraphicsEditor *, s32);
void RefreshGraphicsEditorState(GraphicsEditor *);
void target_021efc38(GraphicsEditor *, s32); /* tool image builder for tools other than 6 and 7 */
void BuildRotatedStampImage(GraphicsEditor *, s32);
void BuildTextToolImage(GraphicsEditor *, s32); /* text tool image builder (reads textOptionGroup, textCharSet) */
void UpdateOptionToolIcon(GraphicsEditor *);
void UpdateTextToolIcon(GraphicsEditor *);
void UpdateStampToolIcon(GraphicsEditor *);

/* Opens the sub-panel of the current tool: shows its prompt (0xF000E stamp,
 * 0xF000F text, 0xF000D others), copies subPanelToggle (as 0 or 1) and
 * subPanelValue into the tool's own toggle and value, updates the tool
 * icon, rebuilds the tool image, then refreshes the editor state. */
void OpenGraphicsEditorModeSubPanel(GraphicsEditor *editor) {
    switch (editor->toolGroup.selected) {
    case GRAPHICS_TOOL_STAMP:
        SetPromptTextImmediate(editor, (s32) GetMessageString(gMessageBank, 0xF000E));
        break;
    case GRAPHICS_TOOL_TEXT:
        SetPromptTextImmediate(editor, (s32) GetMessageString(gMessageBank, 0xF000F));
        break;
    default:
        SetPromptTextImmediate(editor, (s32) GetMessageString(gMessageBank, 0xF000D));
        break;
    }
    switch (editor->toolGroup.selected) {
    case GRAPHICS_TOOL_STAMP:
        editor->stampFlip = editor->subPanelToggle != 0;
        editor->stampRotation = editor->subPanelValue;
        UpdateStampToolIcon(editor);
        BuildRotatedStampImage(editor, BOTH_ENGINES_OBJ);
        break;
    case GRAPHICS_TOOL_TEXT:
        editor->textToggle = editor->subPanelToggle != 0;
        editor->textValue = editor->subPanelValue;
        UpdateTextToolIcon(editor);
        BuildTextToolImage(editor, BOTH_ENGINES_OBJ);
        break;
    default:
        editor->optionToggle = editor->subPanelToggle != 0;
        editor->optionValue = editor->subPanelValue;
        UpdateOptionToolIcon(editor);
        target_021efc38(editor, BOTH_ENGINES_OBJ);
        break;
    }
    RefreshGraphicsEditorState(editor);
}

/* Press handler of the buttons of textColorWidgets: unless the button is
 * already chosen, plays its press sound, stores its id + 1 in textColor,
 * rebuilds the text tool image and slides the cursor (textColorWidgets[14])
 * onto the button. */
void SelectGraphicsTextColor(GraphicsEditor *editor, GraphicsWidget *button) {
    if (editor->textColor == (button->id + 1)) {
        return;
    }
    PlaySoundEffect(&editor->soundEffects, (s32) button->info->pressSound);
    editor->textColor = button->id + 1;
    BuildTextToolImage(editor, BOTH_ENGINES_OBJ);
    MoveWidgetToAbsolutePositionAlt(&editor->textColorWidgets[14], button->x, (s32) button->y, 8U, 4);
}
