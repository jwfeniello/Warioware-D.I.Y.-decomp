/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e0694 ov014_021e0694_usa_UpdateSceneControls
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define DrawEditorPromptBackground target_02038ca0
#define ActivateButtonAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021a2c28[];
extern u8 target_021e2c00[];
void SetControlVisibility(u8 *, int);
void RestartControlAnimation(u8 *, int);
void DrawEditorPromptBackground(u8 *, u8 *, int);
}
extern "C" void UpdateSceneControls_021e0694(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  *(int *)(editor + 0x12964) = *(int *)(target_021a2c28);
  RestartControlAnimation(editor + 0x38, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e2c00 + 0x40);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xec) = callback;
  }
  *(u8 *)(editor + 0x58) = (*(u8 *)(editor + 0x58) | 128);
  SetControlVisibility(editor + 0xc84, 1);
  *(u8 *)(editor + 0xcb0) = ((*(u8 *)(editor + 0xcb0) & ~1) | 1);
  int result140 = GetMessageString(gMessageBank, 1703945);
  DrawEditorPromptBackground(editor, editor + 0x24d8, result140);
}
