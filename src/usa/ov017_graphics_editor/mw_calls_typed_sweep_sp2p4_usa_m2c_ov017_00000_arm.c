/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorPanelControls ov017_021e47fc_usa_m2c_sweep_sp2p4_byte
#define ShowGraphicsControlAndAnimate ov017_021e485c_usa_m2c_sweep_sp2p4_byte
#define StopSoundForStates ov017_021e6cec_usa_m2c_sweep_sp2p4_byte
#define OnGraphicsShapeOptionSelected ov017_021e7378_usa_m2c_sweep_sp2p4_byte
#define OnGraphicsMode9OptionSelected ov017_021e77ec_usa_m2c_sweep_sp2p4_byte
#define MoveGraphicsToolHighlight ov017_021e7b9c_usa_m2c_sweep_sp2p4_natural
#define gGraphicsEditTarget target_021a2c94
#define SetControlVisibility target_0200ea20
#define SetMotionReverse target_0200ee2c
#define PlaySoundEffect target_02005ba4
#define GetDisplayChild target_0201168c
#define SetPromptTextFromTable target_02037cb4
#define ResetEditorIdleTimer target_02039d3c
#define StopSoundHandle_02005be0 target_02005be0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"

void PlaySoundEffect(GraphicsSound *, s32);
void StopSoundHandle_02005be0(GraphicsSound *, s32);
void SetSpriteAnimationIndex(void *, s32);
void SetControlVisibility(void *, s32);
void SetMotionReverse(void *, s32);
void SetControlPositionAndRefresh(void *, s16, s16);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s16, s32, s32);
void *GetDisplayChild(GraphicsButtonGroup *, s32);
void SetPromptTextFromTable(GraphicsEditor *, void *, s32);
void ResetEditorIdleTimer(GraphicsEditor *);
void ApplyGraphicsSelection(GraphicsEditor *);
void FinishGraphicsToolStep_021f4ea4(GraphicsEditor *);
extern const u8 target_021ffa28[]; /* brush masks, see GraphicsEditor.brushMask */
extern const u8 target_021ffb28[];
extern const u8 target_021ffc28[];
extern u32 gGraphicsEditTarget; /* enum GraphicsEditTarget */

/* Sets editorPanelOpen, hides main button 1 and deactivates button 0; for
 * the shape, stamp and text tools (5-7) button 2 is activated. */
void ShowEditorPanelControls(GraphicsEditor *editor) {
    s16 tool;

    editor->editorPanelOpen = 1;
    SetControlVisibility(&editor->buttons[1], 0);
    SetMotionReverse(&editor->buttons[0], 0);
    tool = editor->toolGroup.selected;
    if ((tool != 5) && (tool != GRAPHICS_TOOL_STAMP) && (tool != GRAPHICS_TOOL_TEXT)) {
        return;
    }
    SetMotionReverse(&editor->buttons[2], 1);
}

/* Undoes ShowEditorPanelControls: clears editorPanelOpen and shows main
 * button 1 again; button 2 is activated for tools 5-7. */
void ShowGraphicsControlAndAnimate(GraphicsEditor *editor) {
    s16 tool;

    editor->editorPanelOpen = 0;
    SetControlVisibility(&editor->buttons[1], 1);
    tool = editor->toolGroup.selected;
    if ((tool != 5) && (tool != GRAPHICS_TOOL_STAMP) && (tool != GRAPHICS_TOOL_TEXT)) {
        return;
    }
    SetMotionReverse(&editor->buttons[2], 1);
}

/* Stops the tool sound when the running step is 3 or 0x13, the two steps
 * that start the looping sound 0xB6 (OnGraphicsCanvasTouchDown). */
void StopSoundForStates(GraphicsEditor *editor) {
    s32 step;

    step = editor->toolStep;
    if ((step != 3) && (step != 0x13)) {
        return;
    }
    StopSoundHandle_02005be0(&editor->toolSound, 0);
}

/* Press handler of the tool 5 option buttons: finishes the running step,
 * shows the option's prompt and picks the brush mask (one of three, by
 * option modulo 3, for options 0-7). */
void OnGraphicsShapeOptionSelected(GraphicsEditor *editor) {
    s16 option;

    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
    SetPromptTextFromTable(editor, GetDisplayChild(&editor->shapeGroup, editor->shapeGroup.selected), 0);
    option = editor->shapeGroup.selected;
    switch (option) {
    default:
        break;
    case 0:
    case 3:
    case 6:
        editor->brushMask = target_021ffa28;
        break;
    case 1:
    case 4:
    case 7:
        editor->brushMask = target_021ffb28;
        break;
    case 2:
        editor->brushMask = target_021ffc28;
        break;
    }
    PlaySoundEffect(&editor->soundEffects, 5);
    ResetEditorIdleTimer(editor);
}

/* Press handler of the tool 9 option buttons: shows the option's prompt.
 * Option 4 on a record slot (edit target 2 or 5) uses prompt variant 1,
 * or 2 while a piece is edited (subEdit). */
void OnGraphicsMode9OptionSelected(GraphicsEditor *editor) {
    s32 isRecordSlot;
    s32 isRecordSlot2;
    s32 variant;
    u8 subEdit;

    subEdit = editor->subEdit;
    variant = 0;
    if (subEdit == 0) {
        isRecordSlot = 1;
        if ((gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL) && (gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL_PART)) {
            isRecordSlot = 0;
        }
        if ((isRecordSlot != 0) && (editor->tool9OptionGroup.selected == 4)) {
            variant = 1;
        }
    }
    if (subEdit != 0) {
        isRecordSlot2 = 1;
        if ((gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL) && (gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL_PART)) {
            isRecordSlot2 = 0;
        }
        if ((isRecordSlot2 != 0) && (editor->tool9OptionGroup.selected == 4)) {
            variant = 2;
        }
    }
    SetPromptTextFromTable(editor, GetDisplayChild(&editor->tool9OptionGroup, editor->tool9OptionGroup.selected), variant);
    PlaySoundEffect(&editor->soundEffects, 5);
    ResetEditorIdleTimer(editor);
}

/* Shows the highlight widget with the icon of `button` (a colour button)
 * and puts it on the button's screen position, offset by (0x80, 0xD0);
 * then slides it to 22 px above text glyph widget 3 of toolPanel. */
void MoveGraphicsToolHighlight(GraphicsEditor *editor, GraphicsWidget *button) {
    GraphicsWidget *anchor;

    anchor = &editor->toolPanel[3];
    SetControlVisibility(&editor->toolCursors[TOOL_HIGHLIGHT], 1);
    SetSpriteAnimationIndex(editor->toolCursors[TOOL_HIGHLIGHT].image, button->imageAnimation);
    SetControlPositionAndRefresh(&editor->toolCursors[TOOL_HIGHLIGHT], (s16) ((s16) (button->x + button->originX) + 0x80), (s16) ((s16) (button->y + button->originY) + 0xD0));
    MoveWidgetToAbsolutePositionAlt(&editor->toolCursors[TOOL_HIGHLIGHT], anchor->x, (s16) (anchor->y - 0x16), 0x18, 4);
}
