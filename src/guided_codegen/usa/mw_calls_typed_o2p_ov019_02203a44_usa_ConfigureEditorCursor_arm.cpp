#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_02034460(u8 *, int), target_021f908c(u8 *), target_020168f8(u8 *),
    target_021f7950(u8 *, int);
}
static inline MemberCallbackRecord cursorCallback(int i) {
  MemberCallbackRecord p = target_0220b5e0[i];
  p.encodedThisAdjustment -= 112;
  return p;
}

extern "C" void ov019_02203a44_usa_ConfigureEditorCursor(u8 *s) {
  target_02034460(s + 0x5ed08, 0);
  target_02034430(s + 0x5ed08, 1);
  target_0200ea20(s + 62320, 0);
  target_0200ea20(s + 63464, 0);
  target_0200ea20(s + 65064, 0);
  target_0200ea20(s + 69608, 0);
  target_0200ea20(s + 71664, 0);
  if ((*(int *)(s + 177968)) == 51 || (*(int *)(s + 177968)) == 52)
    target_02034430(s + 0x5ed08, 0);
  switch ((*(int *)(s + 177968))) {
  case 9:
  case 45:
  case 51:
  case 52:
    if (!s[0x2b82c])
      target_0200ea20(s + 0x5ed20 + (*(int *)(s + 178024)) * 280, 0);
    else
      target_021f908c(s);
    break;
  }
  target_020168f8(s + 0x2b984);
  target_021f7950(s, 0);
  target_02204164(s, target_020bfc00);
  switch ((*(int *)(s + 177968))) {
  case 9:
  case 22:
  case 45:
  case 51:
  case 52:
    *(MemberCallbackRecord *)(s + 0xec5c) = cursorCallback(90);
    break;
  default:
    *(MemberCallbackRecord *)(s + 0xec5c) = cursorCallback(88);
    break;
  }
  target_0200ea20(s + 0xec00, 1);
}
