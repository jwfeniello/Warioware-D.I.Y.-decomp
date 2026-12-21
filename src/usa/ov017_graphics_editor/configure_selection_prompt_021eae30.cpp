
#include "generated/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares the tool helpers with u8 * parameters,
 * hence the casts at their calls. */
extern "C" {
extern MemberCallbackRecord gNoCallback; /* the empty callback */
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SizePromptToText(GraphicsEditor *, GraphicsImageC *, int, int, int, int, int, int),
    ShowPromptChoice2(GraphicsEditor *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord);
void PrepareEditorPrompt(GraphicsEditor *), SetControlVisibility(GraphicsWidget *, int);
}

/* Press handler that asks with message 0xE0002 (a prompt sized to its
 * text) whose two actions are InitEditorControlAnimAndPosition (entry 45,
 * which opens the frame picker) and CallRefreshGraphicsEditorState (44),
 * then hides both sweep widgets. Probably the button that copies another
 * frame. Does nothing while a tool step is running. */
extern "C" void ConfigureSelectionPrompt_021eae30(GraphicsEditor *editor,
                                                            GraphicsWidget *control) {
  if (FinishGraphicsToolStep_021f4ea4((u8 *)editor))
    return;
  ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
  SizePromptToText(editor, &editor->tilemaps[9],
                  GetMessageString(gMessageBank, 0xe0002), 512, 1, 11, 12,
                  20);
  MemberCallbackRecord initGrid, refresh;
  refresh = gPaintScreenCallbacks[44];
  refresh.encodedThisAdjustment -= 112;
  initGrid = gPaintScreenCallbacks[45];
  initGrid.encodedThisAdjustment -= 112;
  ShowPromptChoice2(editor, 0, initGrid, refresh, gNoCallback, gNoCallback,
                  gNoCallback);
  PrepareEditorPrompt(editor);
  for (int i = 0; i < 2; i++)
    SetControlVisibility(&editor->sweepWidgets[i], 0);
}
