
#include "generated/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares the tool helpers with u8 * parameters,
 * hence the casts at their calls. */
extern "C" {
extern MemberCallbackRecord gNoCallback; /* the empty callback */
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void PrepareEditorPrompt(GraphicsEditor *), ShowButtonHint(GraphicsEditor *, GraphicsWidget *, int),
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
 * callbacks FinishFontColorPrompt (entry 66) and CancelFontColorPrompt (136).
 * The cursor is placed on the button of the current colour. */
extern "C" void OpenTextColorPrompt(GraphicsEditor *editor,
                                                            GraphicsWidget *control) {
  ApplyGraphicsSelection((u8 *)editor);
  FinishGraphicsToolStep_021f4ea4((u8 *)editor);
  editor->toolStep = 0;
  ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
  ShowButtonHint(editor, control, 0);
  editor->subPanelToggle = editor->textColor;
  SetPromptLayout(editor, 5, 5, 22, 14, 6, 7, 20, 2, &editor->tilemaps[9],
                  GetMessageString(gMessageBank, 0xe0012), 512, 0, 1, 2, 95,
                  96);
  ShowPromptPair(editor, &editor->textColorList, panelCallback(66),
                  panelCallback(136), gNoCallback, gNoCallback);
  PrepareEditorPrompt(editor);
  GraphicsWidget *button = &editor->textColorWidgets[editor->textColor - 1];
  PlaceDisplayObject(&editor->textColorWidgets[TEXT_COLOR_CURSOR], button->x,
                  button->y);
}
