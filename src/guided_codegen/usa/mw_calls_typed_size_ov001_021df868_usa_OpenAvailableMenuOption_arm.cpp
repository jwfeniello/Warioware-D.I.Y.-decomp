#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern int target_021a2b88, target_021e037c[], target_020c94f4[];
extern u8 target_021a5840[], target_020ca010[];
extern MemberCallbackRecord target_021e0580[], target_020bfc00;
void target_02005f8c(u8 *, int), target_02037bd4(u8 *, u8 *, int, int, int),
    target_02012198(u8 *, int, int, int, int),
    target_0200ee5c(u8 *, int, MemberCallbackRecord);
}

extern "C" void ov001_021df868_usa_OpenAvailableMenuOption(u8 *s, u8 *widget) {
  if (!target_021a5840[target_021e037c[target_021a2b88]])
    return;
  target_02005f8c(target_020ca010, 16);
  target_02037bd4(s, widget, 0, 1, 0);
  target_02012198(s + 0x409c, 2, 16, 1, 1);
  {
    MemberCallbackRecord action = target_021e0580[11];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x40f8) = action;
  }
  {
    MemberCallbackRecord action = target_021e0580[2];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x4150) = action;
  }
  target_020c94f4[78] = 29;
  target_0200ee5c(s + 0x3f2c, 0, target_020bfc00);
  *(int *)(s + 0x4494) = 0;
}
