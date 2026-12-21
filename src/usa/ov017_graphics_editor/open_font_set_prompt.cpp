
#include "generated/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares the tool helpers with u8 * parameters,
 * hence the casts at their calls. */
extern "C" {
extern MemberCallbackRecord gNoCallback; /* the empty callback */
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void PrepareEditorPrompt(GraphicsEditor *), SetControlVisibility(GraphicsWidget *, int),
    ShowButtonHint(GraphicsEditor *, GraphicsWidget *, int),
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

/* Press handler of the font set button: finishes the running tool step,
 * animates the button (sound fontSet * 2 + 1), passes the current font
 * set's button to ShowButtonHint, keeps fontSet in subPanelToggle
 * and opens the font set prompt (message 0xE0007, fontList) with the
 * callbacks FinishFontStylePrompt (entry 57),
 * CancelFontStylePrompt (120) and StartFontStylePrompt (60).
 * The hint text and hint icon are hidden and their callbacks cleared; the
 * cursor is placed on the current font set's button. */
extern "C" void OpenFontSetPrompt(GraphicsEditor *editor,
                                                            GraphicsWidget *control) {
  ApplyGraphicsSelection((u8 *)editor);
  FinishGraphicsToolStep_021f4ea4((u8 *)editor);
  editor->toolStep = 0;
  ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)control, 0, editor->fontSet * 2 + 1, 0);
  ShowButtonHint(editor, &editor->fontWidgets[editor->fontSet],
                  0);
  editor->subPanelToggle = editor->fontSet;
  SetPromptLayout(editor, 3, 3, 26, 18, 6, 4, 20, 2, &editor->tilemaps[9],
                  GetMessageString(gMessageBank, 0xe0007), 512, 4, 1, 2, 98,
                  99);
  ShowPromptPair(editor, &editor->fontList, panelCallback(57),
                  panelCallback(120), panelCallback(60), gNoCallback);
  SetControlVisibility(&editor->fontWidgets[FONT_HINT_TEXT], 0);
  *(MemberCallbackRecord *)&editor->fontWidgets[FONT_HINT_TEXT].callbackA4 = gNoCallback;
  SetControlVisibility(&editor->fontWidgets[FONT_HINT_ICON], 0);
  *(MemberCallbackRecord *)&editor->fontWidgets[FONT_HINT_ICON].updateCallback = gNoCallback;
  PrepareEditorPrompt(editor);
  GraphicsWidget *button = &editor->fontWidgets[editor->fontSet];
  PlaceDisplayObject(&editor->fontWidgets[FONT_CURSOR], button->x,
                  button->y);
}
