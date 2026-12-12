/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressAddFrameButton ov017_021ea97c_usa_CheckGraphicsSelectionCapacity
#define gMessageBank target_021a2760
#define gGraphicsEditObject target_021a2bcc
#define GetMessageString target_0200c3cc
#define PlaySoundEffect target_02005ba4
#define SetSelectionPromptLayout target_02038880
#define ClosePromptAndRestoreState target_021eca38
#define gNoCallback target_020bfc00
#define gGraphicsEditAnimation target_021a2c8c
#define GetObjectFrameTileCount target_0203127c
#define GetFreeObjectTileCount target_0203135c
#define CommitCanvasRectFill target_021f1d0c
#define ConfigurePromptWindow_02038514 target_02038514
#define GetObjectArtFrameCount target_02031458
#define SetWidgetTextFromTable target_02037c78
#define ConfigurePromptActions_02038290 target_02038290
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define AnimatePromptTextFromTable target_02037cf8
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */

#include "src/guided_codegen/usa/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* An animation has at most this many frames. */
#define MAX_FRAMES 4

/* ov017_graphics_tool.h declares the tool helpers with u8 * parameters,
 * hence the casts at their calls. */
extern "C" {
extern MemberCallbackRecord gNoCallback; /* the empty callback */
extern u8 gMessageBank[], *target_021cb850; /* target_021cb850: the microgame being edited */
extern int gGraphicsEditObject, gGraphicsEditAnimation; /* object and animation being edited */
unsigned GetObjectFrameTileCount(u8 *, int), GetFreeObjectTileCount(u8 *);
void CommitCanvasRectFill(GraphicsEditor *),
    ConfigurePromptWindow_02038514(GraphicsEditor *, MemberCallbackRecord, MemberCallbackRecord);
int GetObjectArtFrameCount(u8 *, int, int), GetMessageString(u8 *, int);
void SetWidgetTextFromTable(GraphicsEditor *, GraphicsWidget *, int), PlaySoundEffect(GraphicsSound *, int),
    SetSelectionPromptLayout(GraphicsEditor *, int, int, int, int, int, int, int, int, GraphicsImageC *, int,
                    int, int, int, int, int, int),
    ConfigurePromptActions_02038290(GraphicsEditor *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord),
    ClosePromptAndRestoreState(GraphicsEditor *);
}

/* Press handler of the add frame button: unless a tool step is still
 * running, refuses (prompt 1, sound 3) when the animation already has
 * MAX_FRAMES frames. When one more frame of the object needs more tiles
 * than are free, plays sound 3 and shows message 0xE0001 with the
 * callbacks RefreshGraphicsEditorState (entry 64) and SetEnabledTrue (113).
 * Otherwise animates the button, commits a pending rectangle fill and asks
 * with message 0xE0000; its actions are ShowPromptText24 (132),
 * ShowPromptText23 (30), SetEnabledTrue (111) and
 * AnimateGraphicsFrameCreation (50). */
extern "C" void PressAddFrameButton(GraphicsEditor *editor,
                                                                  GraphicsWidget *control) {
  if (FinishGraphicsToolStep_021f4ea4((u8 *)editor))
    return;
  u8 **context = &target_021cb850;
  if (GetObjectArtFrameCount(*context, gGraphicsEditObject, gGraphicsEditAnimation) == MAX_FRAMES) {
    AnimatePromptTextFromTable((u8 *)editor, (u8 *)control, 1, 0);
    PlaySoundEffect(&editor->soundEffects, 3);
    return;
  }
  u8 *game = *context;
  unsigned frameTiles = GetObjectFrameTileCount(game, gGraphicsEditObject);
  unsigned freeTiles = GetFreeObjectTileCount(game);
  int fits = frameTiles <= freeTiles;
  if (!fits) {
    PlaySoundEffect(&editor->soundEffects, 3);
    SetSelectionPromptLayout(editor, 2, 4, 28, 16, 3, 12, 26, 6, &editor->tilemaps[9],
                    GetMessageString(gMessageBank, 0xE0001), 512, 0, 1, 2, 11,
                    12);
    MemberCallbackRecord refresh, enable;
    enable = target_02202600[113];
    enable.encodedThisAdjustment -= 112;
    refresh = target_02202600[64];
    refresh.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(editor, refresh, enable);
    ClosePromptAndRestoreState(editor);
    return;
  }
  ActivateButtonAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
  SetWidgetTextFromTable(editor, control, 0);
  CommitCanvasRectFill(editor);
  SetSelectionPromptLayout(editor, 2, 4, 28, 16, 3, 12, 26, 6, &editor->tilemaps[9],
                  GetMessageString(gMessageBank, 0xE0000), 512, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord prompt24, prompt23, enable, createFrame;
  createFrame = target_02202600[50];
  createFrame.encodedThisAdjustment -= 112;
  enable = target_02202600[111];
  enable.encodedThisAdjustment -= 112;
  prompt23 = target_02202600[30];
  prompt23.encodedThisAdjustment -= 112;
  prompt24 = target_02202600[132];
  prompt24.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, prompt24, prompt23, enable, createFrame, gNoCallback);
  ClosePromptAndRestoreState(editor);
}
