/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupScenePrompt_021feae4 ov005_021feae4_usa_SetupScenePrompt
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigureTransferPrompt target_021fff34
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptWindow_02038514 target_02038514
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
class Receiver;
typedef void (Receiver::*Callback)();
extern "C" {
extern Callback target_022050d0;
extern MemberCallbackRecord target_02204fa0[];
void ExpandTextMarkers(u8 *, int);
void SetMessageArg(u8 *, int, int);
void StartTransferPromptAction(u8 *, Callback);
void ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *);
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord);
}
extern "C" void SetupScenePrompt_021feae4(u8 *editor) {
  StartTransferPromptAction(editor, target_022050d0);
  ConfigureTransferPrompt(editor, 1, 0, target_02204fa0[10]);
  SetMessageArg(editor + 0x28cc8, 0, *(int *)(editor + 0x39fb0));
  ExpandTextMarkers(editor + 0x28cc8,
                  GetMessageString(gMessageBank, *(int *)(editor + 0x28e54)));
  ShowTransferMenuPrompt(editor, *(int *)(editor + 0x28ccc), editor + 0x28610,
                  editor + 0x28b4c);
  MemberCallbackRecord pos0;
  pos0 = target_02204fa0[36];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_02038514(editor, pos0, gNoCallback);
}
