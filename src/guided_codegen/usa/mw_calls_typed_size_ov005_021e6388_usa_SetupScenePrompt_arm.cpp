/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupScenePrompt_021e6388 ov005_021e6388_usa_SetupScenePrompt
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
extern MemberCallbackRecord target_02205fa0[];
void ExpandTextMarkers(u8 *, int);
void SetMessageArg(u8 *, int, int);
void ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *);
u8 *GetTransferMessageBuffer(u8 *, int);
}
extern "C" void SetupScenePrompt_021e6388(u8 *editor) {
  u8 *selectedResource = GetTransferMessageBuffer(editor, *(int *)(editor + 0x25cc));
  if (selectedResource != 0) {
    SetMessageArg(editor + 0x28cc8, 11, (int)selectedResource);
    ExpandTextMarkers(
        editor + 0x28cc8,
        GetMessageString(gMessageBank,
                        (*(u8 *)(editor + 0x25aa) != 0 ? 458895 : 458889)));
    ShowTransferMenuPrompt(editor, *(int *)(editor + 0x28ccc), editor + 0x28610,
                    editor + 0x28b4c);
    MemberCallbackRecord pos0;
    pos0 = target_02205fa0[6];
    pos0.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(editor, editor + 0x28610, pos0, gNoCallback,
                    gNoCallback, gNoCallback, gNoCallback);
    *(int *)(editor + 0x2534) = 0;
  }
}
