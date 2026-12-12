/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneControls_021e3e90 ov012_021e3e90_usa_ResetSceneControls
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define DrawEditorTextFieldSprites target_021e74ec
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021ecd00[];
void RestartControlAnimation(u8 *, int), SetAnimationActive(u8 *, int),
    DrawEditorTextFieldSprites(u8 *);
}

extern "C" void ResetSceneControls_021e3e90(u8 *s) {
  RestartControlAnimation(s + 0x1e854, 8);
  MemberCallbackRecord cb = *(MemberCallbackRecord *)(target_021ecd00 + 0x1a8);
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x1e908) = cb;
  SetAnimationActive(s + 0x29484, 0);
  SetAnimationActive(s + 0x29764, 0);
  s[0xcb0] &= ~1;
  if (*(short *)(s + 0x296a) == 2)
    DrawEditorTextFieldSprites(s);
}
