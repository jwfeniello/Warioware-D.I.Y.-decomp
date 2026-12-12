/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenFontSetPrompt ov017_021ea6e4_usa_ConfigureSelectionPrompt
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define SetWidgetTextFromTable target_02037c78
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ClosePromptAndRestoreState target_021eca38
#define SetControlPositionAndRefresh target_0200ef44
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */

#include "src/guided_codegen/usa/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares the tool helpers with u8 * parameters,
 * hence the casts at their calls. */
extern "C" {
extern MemberCallbackRecord gNoCallback; /* the empty callback */
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ClosePromptAndRestoreState(GraphicsEditor *), SetControlVisibility(GraphicsWidget *, int),
    SetWidgetTextFromTable(GraphicsEditor *, GraphicsWidget *, int),
    SetControlPositionAndRefresh(GraphicsWidget *, short, short),
    SetSelectionPromptLayout(GraphicsEditor *, int, int, int, int, int, int, int, int, GraphicsImageC *, int,
                    int, int, int, int, int, int),
    ConfigurePromptWindow_0203812c(GraphicsEditor *, GraphicsWidgetList *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord);
}
/* Entry index of the callback table at 02202600, with the this adjustment
 * of the scene's control at 0x38. */
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = target_02202600[index];
  p.encodedThisAdjustment -= 112;
  return p;
}

/* Press handler of the font set button: finishes the running tool step,
 * animates the button (sound fontSet * 2 + 1), passes the current font
 * set's button to SetWidgetTextFromTable, keeps fontSet in subPanelToggle
 * and opens the font set prompt (message 0xE0007, fontList) with the
 * callbacks RefreshGraphicsEditorPrompt (entry 57),
 * RefreshGraphicsEditorResources (120) and RestoreGraphicsHintTilemap (60).
 * The hint text and hint icon are hidden and their callbacks cleared; the
 * cursor is placed on the current font set's button. */
extern "C" void OpenFontSetPrompt(GraphicsEditor *editor,
                                                            GraphicsWidget *control) {
  ApplyGraphicsSelection((u8 *)editor);
  FinishGraphicsToolStep_021f4ea4((u8 *)editor);
  editor->toolStep = 0;
  ActivateButtonAndPlaySound((u8 *)editor, (u8 *)control, 0, editor->fontSet * 2 + 1, 0);
  SetWidgetTextFromTable(editor, &editor->fontWidgets[editor->fontSet],
                  0);
  editor->subPanelToggle = editor->fontSet;
  SetSelectionPromptLayout(editor, 3, 3, 26, 18, 6, 4, 20, 2, &editor->tilemaps[9],
                  GetMessageString(gMessageBank, 0xe0007), 512, 4, 1, 2, 98,
                  99);
  ConfigurePromptWindow_0203812c(editor, &editor->fontList, panelCallback(57),
                  panelCallback(120), panelCallback(60), gNoCallback);
  SetControlVisibility(&editor->fontWidgets[FONT_HINT_TEXT], 0);
  *(MemberCallbackRecord *)&editor->fontWidgets[FONT_HINT_TEXT].callbackA4 = gNoCallback;
  SetControlVisibility(&editor->fontWidgets[FONT_HINT_ICON], 0);
  *(MemberCallbackRecord *)&editor->fontWidgets[FONT_HINT_ICON].updateCallback = gNoCallback;
  ClosePromptAndRestoreState(editor);
  GraphicsWidget *button = &editor->fontWidgets[editor->fontSet];
  SetControlPositionAndRefresh(&editor->fontWidgets[FONT_CURSOR], button->x,
                  button->y);
}
