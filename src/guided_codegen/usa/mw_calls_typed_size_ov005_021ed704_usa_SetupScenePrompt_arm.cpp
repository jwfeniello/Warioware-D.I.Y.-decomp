/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupScenePrompt_021ed704 ov005_021ed704_usa_SetupScenePrompt
#define gNoCallback target_020bfc00
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define GetCurrentTransferEntryName target_021ee154
#define ShowTransferMenuPrompt target_021fcb2c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[];
void ExpandTextMarkers(u8 *, int);
void SetMessageArg(u8 *, int, int);
u8 *GetCurrentTransferEntryName(u8 *);
void ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *);
}
extern "C" void SetupScenePrompt_021ed704(u8 *editor) {
  u8 *selectedResource = GetCurrentTransferEntryName(editor);
  SetMessageArg(editor + 0x28cc8, 11, (int)selectedResource);
  ExpandTextMarkers(editor + 0x28cc8, GetMessageString(gMessageBank, 458812));
  ShowTransferMenuPrompt(editor, *(int *)(editor + 0x28ccc), editor + 0x28610,
                  editor + 0x28b4c);
  MemberCallbackRecord pos0;
  pos0 = target_02204fa0[315];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, editor + 0x28610, pos0, gNoCallback,
                  gNoCallback, gNoCallback, gNoCallback);
}
