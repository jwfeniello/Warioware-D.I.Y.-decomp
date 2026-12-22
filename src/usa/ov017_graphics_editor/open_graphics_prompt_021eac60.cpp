
#include "generated/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"

/* ov017_graphics_tool.h declares the tool helpers with u8 * parameters,
 * hence the casts at their calls. */
extern "C" {
extern MemberCallbackRecord gNoCallback; /* the empty callback */
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsEditObject, gGraphicsEditAnimation; /* object and animation being edited */
int GetObjectArtFrameCount(u8 *, int, int);
void ShowButtonHint(GraphicsEditor *, GraphicsWidget *, int), SetPromptLayout(GraphicsEditor *, int, int, int, int, int, int, int, int, GraphicsImageC *, int,
                    int, int, int, int, int, int), ShowPromptChoice2(GraphicsEditor *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord), PrepareEditorPrompt(GraphicsEditor *);
}

/* Press handler of a frame button that needs two or more frames (probably
 * delete frame): unless a tool step is still running, refuses (prompt 1,
 * sound 3) for a one-frame animation; otherwise animates the button and
 * asks with message 0xE0003 in the tilemaps[10] window. The actions are
 * FinishDeleteCelPrompt (entry 49), CancelDeleteCelPrompt (48), SetEnabledFalse (47)
 * and AnimateGraphicsFrameDeletion (46). */
extern "C" void OpenGraphicsPrompt_021eac60(GraphicsEditor *editor, GraphicsWidget *control) {
  if (FinishGraphicsToolStep_021f4ea4((u8 *)editor))
    return;
  if (GetObjectArtFrameCount(gSaveManagerHigh.game, gGraphicsEditObject,
                      gGraphicsEditAnimation) == 1) {
    ShowTimedButtonHint((u8 *)editor, (u8 *)control, 1, 0);
    PlaySoundEffect(&editor->soundEffects, 3);
    return;
  }
  ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
  ShowButtonHint(editor, control, 0);
  SetPromptLayout(editor, 2, 4, 28, 16, 3, 12, 26, 6, &editor->tilemaps[10],
                  GetMessageString(gMessageBank, 0xe0003), 512, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord prompt26, prompt25, disable, action46;
  action46 = gPaintScreenCallbacks[46];
  action46.encodedThisAdjustment -= 112;
  disable = gPaintScreenCallbacks[47];
  disable.encodedThisAdjustment -= 112;
  prompt25 = gPaintScreenCallbacks[48];
  prompt25.encodedThisAdjustment -= 112;
  prompt26 = gPaintScreenCallbacks[49];
  prompt26.encodedThisAdjustment -= 112;
  ShowPromptChoice2(editor, 0, prompt26, prompt25, disable, action46, gNoCallback);
  PrepareEditorPrompt(editor);
}
