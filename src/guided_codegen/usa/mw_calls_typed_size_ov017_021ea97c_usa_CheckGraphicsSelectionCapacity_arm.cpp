/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckGraphicsSelectionCapacity ov017_021ea97c_usa_CheckGraphicsSelectionCapacity
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define PlaySoundEffect target_02005ba4
#define SetSelectionPromptLayout target_02038880
#define ClosePromptAndRestoreState target_021eca38
#define GetObjectFrameTileCount target_0203127c
#define GetFreeObjectTileCount target_0203135c
#define CommitCanvasRectFill target_021f1d0c
#define ConfigurePromptWindow_02038514 target_02038514
#define GetObjectAnimationByte16 target_02031458
#define SetWidgetTextFromTable target_02037c78
#define ConfigurePromptActions_02038290 target_02038290
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define AnimatePromptTextFromTable target_02037cf8
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */

#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 gMessageBank[], *target_021cb850;
extern int target_021a2bcc, target_021a2c8c;
unsigned GetObjectFrameTileCount(u8 *, int), GetFreeObjectTileCount(u8 *);
void CommitCanvasRectFill(u8 *),
    ConfigurePromptWindow_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord);
int GetObjectAnimationByte16(u8 *, int, int), GetMessageString(u8 *, int);
void SetWidgetTextFromTable(u8 *, u8 *, int), PlaySoundEffect(u8 *, int),
    SetSelectionPromptLayout(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    ConfigurePromptActions_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord),
    ClosePromptAndRestoreState(u8 *);
}
extern "C" void CheckGraphicsSelectionCapacity(u8 *editor,
                                                                  u8 *control) {
  if (FinishGraphicsToolStep_021f4ea4(editor))
    return;
  u8 **context = &target_021cb850;
  if (GetObjectAnimationByte16(*context, target_021a2bcc, target_021a2c8c) == 4) {
    AnimatePromptTextFromTable(editor, control, 1, 0);
    PlaySoundEffect(editor + 0x2b64, 3);
    return;
  }
  u8 *data = *context;
  unsigned used = GetObjectFrameTileCount(data, target_021a2bcc);
  unsigned limit = GetFreeObjectTileCount(data);
  int fits = used <= limit;
  if (!fits) {
    PlaySoundEffect(editor + 0x2b64, 3);
    SetSelectionPromptLayout(editor, 2, 4, 28, 16, 3, 12, 26, 6, editor + 0x2b00,
                    GetMessageString(gMessageBank, 917505), 512, 0, 1, 2, 11,
                    12);
    MemberCallbackRecord p64, p113;
    p113 = target_02202600[113];
    p113.encodedThisAdjustment -= 112;
    p64 = target_02202600[64];
    p64.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(editor, p64, p113);
    ClosePromptAndRestoreState(editor);
    return;
  }
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  SetWidgetTextFromTable(editor, control, 0);
  CommitCanvasRectFill(editor);
  SetSelectionPromptLayout(editor, 2, 4, 28, 16, 3, 12, 26, 6, editor + 0x2b00,
                  GetMessageString(gMessageBank, 917504), 512, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord p132, p30, p111, p50;
  p50 = target_02202600[50];
  p50.encodedThisAdjustment -= 112;
  p111 = target_02202600[111];
  p111.encodedThisAdjustment -= 112;
  p30 = target_02202600[30];
  p30.encodedThisAdjustment -= 112;
  p132 = target_02202600[132];
  p132.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, p132, p30, p111, p50, target_020bfc00);
  ClosePromptAndRestoreState(editor);
}
