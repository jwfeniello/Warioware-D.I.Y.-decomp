/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupScenePrompt_021f2144 ov005_021f2144_usa_SetupScenePrompt
#define gNoCallback target_020bfc00
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define ShowTransferMenuPrompt target_021fcb2c
#define GetTransferMessageBuffer target_02202524
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[];
void ExpandTextMarkers(u8 *, int);
void SetMessageArg(u8 *, int, int);
void ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *);
int GetTransferMessageBuffer(u8 *, int);
}
extern "C" void SetupScenePrompt_021f2144(u8 *editor) {
  SetMessageArg(editor + 0x28cc8, 11,
                  GetTransferMessageBuffer(editor, *(int *)(editor + 0x25cc)));
  ExpandTextMarkers(editor + 0x28cc8, GetMessageString(gMessageBank, 458886));
  ShowTransferMenuPrompt(editor, *(int *)(editor + 0x28ccc), editor + 0x28610,
                  editor + 0x28b4c);
  MemberCallbackRecord pos0;
  pos0 = target_02204fa0[227];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, editor + 0x28610, pos0, gNoCallback,
                  gNoCallback, gNoCallback, gNoCallback);
  *(int *)(editor + 0x2534) = 0;
}
