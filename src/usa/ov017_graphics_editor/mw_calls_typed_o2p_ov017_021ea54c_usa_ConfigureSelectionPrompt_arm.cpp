/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTextColorPrompt ov017_021ea54c_usa_ConfigureSelectionPrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ClosePromptAndRestoreState target_021eca38
#define SetWidgetTextFromTable target_02037c78
#define PlaceDisplayObject target_0200ef44
#define SetPromptLayout target_02038880
#define ShowPromptPair target_0203812c
#define gPaintScreenCallbacks target_02202600
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define ShowButtonStateAndPlaySound target_02037bd4
/* NAMES END */

#include "generated/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares the tool helpers with u8 * parameters,
 * hence the casts at their calls. */
extern "C" {
extern MemberCallbackRecord gNoCallback; /* the empty callback */
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ClosePromptAndRestoreState(GraphicsEditor *), SetWidgetTextFromTable(GraphicsEditor *, GraphicsWidget *, int),
    PlaceDisplayObject(GraphicsWidget *, short, short),
    SetPromptLayout(GraphicsEditor *, int, int, int, int, int, int, int, int, GraphicsImageC *, int,
                    int, int, int, int, int, int),
    ShowPromptPair(GraphicsEditor *, GraphicsWidgetList *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord);
}
/* Entry index of the callback table at 02202600, with the this adjustment
 * of the scene's control at 0x38. */
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = gPaintScreenCallbacks[index];
  p.encodedThisAdjustment -= 112;
  return p;
}

/* Press handler of the text colour button: finishes the running tool step,
 * animates the button, keeps the current textColor in subPanelToggle and
 * opens the text colour prompt (message 0xE0012, textColorList) with the
 * callbacks ShowPromptText22 (entry 66) and ShowPromptAndRefresh (136).
 * The cursor is placed on the button of the current colour. */
extern "C" void OpenTextColorPrompt(GraphicsEditor *editor,
                                                            GraphicsWidget *control) {
  ApplyGraphicsSelection((u8 *)editor);
  FinishGraphicsToolStep_021f4ea4((u8 *)editor);
  editor->toolStep = 0;
  ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
  SetWidgetTextFromTable(editor, control, 0);
  editor->subPanelToggle = editor->textColor;
  SetPromptLayout(editor, 5, 5, 22, 14, 6, 7, 20, 2, &editor->tilemaps[9],
                  GetMessageString(gMessageBank, 0xe0012), 512, 0, 1, 2, 95,
                  96);
  ShowPromptPair(editor, &editor->textColorList, panelCallback(66),
                  panelCallback(136), gNoCallback, gNoCallback);
  ClosePromptAndRestoreState(editor);
  GraphicsWidget *button = &editor->textColorWidgets[editor->textColor - 1];
  PlaceDisplayObject(&editor->textColorWidgets[TEXT_COLOR_CURSOR], button->x,
                  button->y);
}
