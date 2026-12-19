/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowGraphicsModePrompt ov017_021e8c9c_usa_ShowGraphicsModePrompt
#define ShowButtonStateAndPlaySound target_02037bd4
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetWidgetTextFromTable target_02037c78
#define gNoCallback target_020bfc00
#define ClearMotion target_0200d814
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define SetPromptLayout target_02038880
#define ShowPromptPair target_0203812c
#define SetSpriteAnimationIndex target_0200aa2c
#define ClosePromptAndRestoreState target_021eca38
#define gPaintScreenCallbacks target_02202600
/* NAMES END */

#include "generated/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares the tool helpers (ApplyGraphicsSelection,
 * FinishGraphicsToolStep_021f4ea4, ShowButtonStateAndPlaySound, ...) with
 * u8 * parameters, hence the casts at their calls. */
extern "C" {
extern MemberCallbackRecord gNoCallback; /* the empty callback */
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SetWidgetTextFromTable(GraphicsEditor *, GraphicsWidget *, int),
    SetPromptLayout(GraphicsEditor *, int, int, int, int, int, int, int, int, GraphicsImageC *, int,
                    int, int, int, int, int, int),
    ShowPromptPair(GraphicsEditor *, GraphicsWidgetList *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    ClearMotion(unsigned char *), SetSpriteAnimationIndex(unsigned char *, short),
    ClosePromptAndRestoreState(GraphicsEditor *);
}

/* Press handler of the sub-panel button: finishes the running tool step,
 * animates the button, loads the current tool's toggle and value into
 * subPanelToggle/subPanelValue (stamp, text or the other tools), and opens
 * the sub-panel prompt (subPanelList) with the tool's message. Its two
 * callbacks are ConfirmOrientation (entry 22) and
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
    ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)control, 0, 3, 0);
    SetWidgetTextFromTable(editor, control, 1);
    editor->subPanelToggle = editor->stampFlip;
    editor->subPanelValue = editor->stampRotation;
    message = GetMessageString(gMessageBank, 0xE0006);
    break;
  case GRAPHICS_TOOL_TEXT:
    ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)control, 0, 5, 0);
    SetWidgetTextFromTable(editor, control, 2);
    editor->subPanelToggle = editor->textToggle;
    editor->subPanelValue = editor->textValue;
    message = GetMessageString(gMessageBank, 0xE0004);
    break;
  default:
    ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
    SetWidgetTextFromTable(editor, control, 0);
    editor->subPanelToggle = editor->optionToggle;
    editor->subPanelValue = editor->optionValue;
    message = GetMessageString(gMessageBank, 0xE0005);
    break;
  }
  SetPromptLayout(editor, 7, 4, 18, 16, 8, 6, 16, 2, &editor->tilemaps[9], message,
                  512, 0, 1, 2, 11, 12);
  MemberCallbackRecord showPrompt, openSubPanel;
  openSubPanel = gPaintScreenCallbacks[139];
  openSubPanel.encodedThisAdjustment -= 112;
  showPrompt = gPaintScreenCallbacks[22];
  showPrompt.encodedThisAdjustment -= 112;
  ShowPromptPair(editor, &editor->subPanelList, showPrompt, openSubPanel, gNoCallback,
                  gNoCallback);
  ClosePromptAndRestoreState(editor);
  ClearMotion(editor->toolPanel[3].motion);
  ClearMotion(editor->subPanelWidgets[2].motion);
  SetSpriteAnimationIndex(editor->subPanelWidgets[2].image, editor->toolPanel[3].imageAnimation);
}
