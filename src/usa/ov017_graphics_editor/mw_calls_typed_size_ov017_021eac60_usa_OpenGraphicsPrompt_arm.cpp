/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenGraphicsPrompt_021eac60 ov017_021eac60_usa_OpenGraphicsPrompt
#define gPaintScreenCallbacks target_02202600
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define gSaveManagerHigh target_021cad24
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
#define GetObjectArtFrameCount target_02031458
#define GetMessageString target_0200c3cc
#define SetWidgetTextFromTable target_02037c78
#define PlaySoundEffect target_02005ba4
#define SetPromptLayout target_02038880
#define ShowPromptChoice2 target_02038290
#define ClosePromptAndRestoreState target_021eca38
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define AnimatePromptTextFromTable target_02037cf8
#define ShowButtonStateAndPlaySound target_02037bd4
/* NAMES END */

#include "generated/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares the tool helpers with u8 * parameters,
 * hence the casts at their calls. */
extern "C" {
extern MemberCallbackRecord gNoCallback; /* the empty callback */
extern u8 gMessageBank[];
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsEditObject, gGraphicsEditAnimation; /* object and animation being edited */
int GetObjectArtFrameCount(u8 *, int, int), GetMessageString(u8 *, int);
void SetWidgetTextFromTable(GraphicsEditor *, GraphicsWidget *, int), PlaySoundEffect(GraphicsSound *, int),
    SetPromptLayout(GraphicsEditor *, int, int, int, int, int, int, int, int, GraphicsImageC *, int,
                    int, int, int, int, int, int),
    ShowPromptChoice2(GraphicsEditor *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord),
    ClosePromptAndRestoreState(GraphicsEditor *);
}

/* Press handler of a frame button that needs two or more frames (probably
 * delete frame): unless a tool step is still running, refuses (prompt 1,
 * sound 3) for a one-frame animation; otherwise animates the button and
 * asks with message 0xE0003 in the tilemaps[10] window. The actions are
 * ShowPromptText26 (entry 49), ShowPromptText25 (48), SetEnabledFalse (47)
 * and AnimateGraphicsFrameDeletion (46). */
extern "C" void OpenGraphicsPrompt_021eac60(GraphicsEditor *editor, GraphicsWidget *control) {
  if (FinishGraphicsToolStep_021f4ea4((u8 *)editor))
    return;
  if (GetObjectArtFrameCount(gSaveManagerHigh.game, gGraphicsEditObject,
                      gGraphicsEditAnimation) == 1) {
    AnimatePromptTextFromTable((u8 *)editor, (u8 *)control, 1, 0);
    PlaySoundEffect(&editor->soundEffects, 3);
    return;
  }
  ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
  SetWidgetTextFromTable(editor, control, 0);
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
  ClosePromptAndRestoreState(editor);
}
