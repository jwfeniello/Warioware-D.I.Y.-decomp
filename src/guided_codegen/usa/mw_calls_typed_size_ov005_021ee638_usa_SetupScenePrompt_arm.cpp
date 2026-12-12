/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupScenePrompt_021ee638 ov005_021ee638_usa_SetupScenePrompt
#define GetTransferRecordInPair target_021ed528
#define ClearTransferPromptIfIdle target_021fc6c4
#define ShowTransferMenuPrompt target_021fcb2c
#define RouteTransferPrompt target_02200620
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptWindow_02038514 target_02038514
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021a2b80[];
extern u8 target_021a2bd0[];
extern MemberCallbackRecord target_02204fa0[];
extern MemberCallbackRecord target_022052c8[];
u8 *GetTransferRecordInPair(u8 *, int, int);
int ClearTransferPromptIfIdle(u8 *);
void ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *);
int RouteTransferPrompt(u8 *, MemberCallbackRecord, MemberCallbackRecord);
}
extern "C" void SetupScenePrompt_021ee638(u8 *editor) {
  if (ClearTransferPromptIfIdle(editor) != 0)
    return;
  if (RouteTransferPrompt(editor, target_022052c8[0], target_02204fa0[110]) != 0)
    return;
  u8 *selectedResource = GetTransferRecordInPair(editor, *(int *)(target_021a2b80),
                                         *(int *)(target_021a2bd0));
  *(int *)(selectedResource + 0x8) = 0;
  ShowTransferMenuPrompt(editor, GetMessageString(gMessageBank, 458816),
                  editor + 0x28610, editor + 0x28b4c);
  MemberCallbackRecord pos0;
  pos0 = target_02204fa0[109];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_02038514(editor, pos0, gNoCallback);
}
