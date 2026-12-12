/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitEditedSceneText_021e0ae0 ov013_021e0ae0_usa_CommitEditedSceneText
#define WriteEditedText_0203b55c target_0203b55c
#define SetAnimationActive target_0200ee2c
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define DrawSceneEditTextLabels_021e1df0 target_021e1df0
#define RestartControlAnimation target_0200f274
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021cad24[];
extern MemberCallbackRecord SceneThunk_CallMember38Virtual08_021e3440[];
void WriteEditedText_0203b55c(u8 *, u8 *, int), DrawSceneEditTextLabels_021e1df0(u8 *),
    RestartControlAnimation(u8 *, int), SetAnimationActive(u8 *, int),
    PlaySoundEffect(u8 *, int);
}

extern "C" void CommitEditedSceneText_021e0ae0(u8 *s) {
  u8 text[25];
  WriteEditedText_0203b55c(s + 53208, text, 0);
  u8 *data = *(u8 **)(target_021cad24 + 0xb2c);
  data[0x34] = 0;
  WriteEditedText_0203b55c(s + 53208, data + 0x1c, 0);
  DrawSceneEditTextLabels_021e1df0(s);
  RestartControlAnimation(s + 53208, 8);
  MemberCallbackRecord cb = SceneThunk_CallMember38Virtual08_021e3440[23];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 53388) = cb;
  SetAnimationActive(s + 97656, 0);
  SetAnimationActive(s + 98024, 0);
  s[0xcb0] &= ~1;
}
