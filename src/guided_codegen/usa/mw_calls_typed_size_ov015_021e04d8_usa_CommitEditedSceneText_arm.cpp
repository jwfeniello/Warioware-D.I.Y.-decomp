/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitEditedSceneText_021e04d8 ov015_021e04d8_usa_CommitEditedSceneText
#define WriteEditedText_0203b55c target_0203b55c
#define SetAnimationActive target_0200ee2c
#define gSaveManagerHigh target_021cad24
#define DrawSceneEditTextLabels_021e0d18 target_021e0d18
#define RestartControlAnimation target_0200f274
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 gSaveManagerHigh[];
extern MemberCallbackRecord target_021e3040[];
void WriteEditedText_0203b55c(u8 *, u8 *, int), DrawSceneEditTextLabels_021e0d18(u8 *),
    RestartControlAnimation(u8 *, int), SetAnimationActive(u8 *, int),
    PlaySoundEffect(u8 *, int);
}

extern "C" void CommitEditedSceneText_021e04d8(u8 *s) {
  u8 text[25];
  WriteEditedText_0203b55c(s + 91220, text, 0);
  u8 *data = *(u8 **)(gSaveManagerHigh + 0xb2c);
  data[0x34] = 0;
  WriteEditedText_0203b55c(s + 91220, data + 0x1c, 0);
  DrawSceneEditTextLabels_021e0d18(s);
  RestartControlAnimation(s + 91220, 8);
  MemberCallbackRecord cb = target_021e3040[21];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 91400) = cb;
  SetAnimationActive(s + 135668, 0);
  SetAnimationActive(s + 136036, 0);
  s[0xcb0] &= ~1;
  PlaySoundEffect(s + 0x125ac, 8);
}
