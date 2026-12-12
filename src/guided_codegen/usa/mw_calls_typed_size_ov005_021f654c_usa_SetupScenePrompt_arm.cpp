/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupScenePrompt_021f654c ov005_021f654c_usa_SetupScenePrompt
#define gNoCallback target_020bfc00
#define ClearTransferPromptIfIdle target_021fc6c4
#define ShowTransferMenuPrompt target_021fcb2c
#define RouteTransferPrompt target_02200620
#define ResetTransferRecordStatistics target_02202a14
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02205fa0[];
extern MemberCallbackRecord target_02206028[];
int ClearTransferPromptIfIdle(u8 *);
void ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *);
int RouteTransferPrompt(u8 *, MemberCallbackRecord, MemberCallbackRecord);
void ResetTransferRecordStatistics(u8 *, int);
}
extern "C" void SetupScenePrompt_021f654c(u8 *editor) {
  if (ClearTransferPromptIfIdle(editor) != 0)
    return;
  if (RouteTransferPrompt(editor, target_02206028[0], target_02205fa0[40]) != 0)
    return;
  ResetTransferRecordStatistics(editor, 0);
  ShowTransferMenuPrompt(editor, GetMessageString(gMessageBank, 458898),
                  editor + 0x28610, editor + 0x28b4c);
  MemberCallbackRecord pos0, pos1;
  pos1 = target_02205fa0[81];
  pos1.encodedThisAdjustment -= 112;
  pos0 = target_02205fa0[56];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, editor + 0x28610, pos0, pos1, gNoCallback,
                  gNoCallback, gNoCallback);
}
