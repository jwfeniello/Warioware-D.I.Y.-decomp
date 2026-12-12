/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowGraphicsModePrompt ov017_021e8c9c_usa_ShowGraphicsModePrompt
#define ActivateButtonAndPlaySound target_02037bd4
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetWidgetTextFromTable target_02037c78
#define gNoCallback target_020bfc00
#define UpdateAnimationTimer target_0200d814
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define SetSpriteAnimationIndex target_0200aa2c
#define ClosePromptAndRestoreState target_021eca38
/* NAMES END */

#include "src/guided_codegen/usa/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares the tool helpers (ApplyGraphicsSelection,
 * FinishGraphicsToolStep_021f4ea4, ActivateButtonAndPlaySound, ...) with
 * u8 * parameters, hence the casts at their calls. */
extern "C" {
extern MemberCallbackRecord gNoCallback; /* the empty callback */
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SetWidgetTextFromTable(GraphicsEditor *, GraphicsWidget *, int),
    SetSelectionPromptLayout(GraphicsEditor *, int, int, int, int, int, int, int, int, GraphicsImageC *, int,
                    int, int, int, int, int, int),
    ConfigurePromptWindow_0203812c(GraphicsEditor *, GraphicsWidgetList *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    UpdateAnimationTimer(unsigned char *), SetSpriteAnimationIndex(unsigned char *, short),
    ClosePromptAndRestoreState(GraphicsEditor *);
}

/* Press handler of the sub-panel button: finishes the running tool step,
 * animates the button, loads the current tool's toggle and value into
 * subPanelToggle/subPanelValue (stamp, text or the other tools), and opens
 * the sub-panel prompt (subPanelList) with the tool's message. Its two
 * callbacks are ShowGraphicsEditorModePrompt (entry 22) and
 * OpenGraphicsEditorModeSubPanel (entry 139). The panel icon copies the
 * tool icon's animation. */
extern "C" void ShowGraphicsModePrompt(GraphicsEditor *editor,
                                                          GraphicsWidget *control) {
  ApplyGraphicsSelection((u8 *)editor);
  FinishGraphicsToolStep_021f4ea4((u8 *)editor);
  editor->toolStep = 0;
  int message;
  switch (editor->toolGroup.selected) {
  case GRAPHICS_TOOL_STAMP:
    ActivateButtonAndPlaySound((u8 *)editor, (u8 *)control, 0, 3, 0);
    SetWidgetTextFromTable(editor, control, 1);
    editor->subPanelToggle = editor->stampFlip;
    editor->subPanelValue = editor->stampRotation;
    message = GetMessageString(gMessageBank, 0xE0006);
    break;
  case GRAPHICS_TOOL_TEXT:
    ActivateButtonAndPlaySound((u8 *)editor, (u8 *)control, 0, 5, 0);
    SetWidgetTextFromTable(editor, control, 2);
    editor->subPanelToggle = editor->textToggle;
    editor->subPanelValue = editor->textValue;
    message = GetMessageString(gMessageBank, 0xE0004);
    break;
  default:
    ActivateButtonAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
    SetWidgetTextFromTable(editor, control, 0);
    editor->subPanelToggle = editor->optionToggle;
    editor->subPanelValue = editor->optionValue;
    message = GetMessageString(gMessageBank, 0xE0005);
    break;
  }
  SetSelectionPromptLayout(editor, 7, 4, 18, 16, 8, 6, 16, 2, &editor->tilemaps[9], message,
                  512, 0, 1, 2, 11, 12);
  MemberCallbackRecord showPrompt, openSubPanel;
  openSubPanel = target_02202600[139];
  openSubPanel.encodedThisAdjustment -= 112;
  showPrompt = target_02202600[22];
  showPrompt.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_0203812c(editor, &editor->subPanelList, showPrompt, openSubPanel, gNoCallback,
                  gNoCallback);
  ClosePromptAndRestoreState(editor);
  UpdateAnimationTimer(editor->toolPanel[3].motion);
  UpdateAnimationTimer(editor->subPanelWidgets[2].motion);
  SetSpriteAnimationIndex(editor->subPanelWidgets[2].image, editor->toolPanel[3].imageAnimation);
}
