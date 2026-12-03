#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern int target_021a2c24, target_021a2c90, target_021cb86c[];
extern u8 target_021a2760[], target_021e61a4[];
extern MemberCallbackRecord target_021e53f0[], target_020bfc00;
void target_0200c034(u8 *), target_0200c05c(u8 *),
    target_0200c084(u8 *, const u8 *), target_0200c250(u8 *, int, u8 *),
    target_020388fc(u8 *, u8 *, u8 *, int, int, int, int, int),
    target_020386ec(u8 *, int, MemberCallbackRecord),
    target_0200ea20(u8 *, int), target_0200f274(u8 *, int);
const u8 *target_0200c3cc(u8 *, int);
int target_020ab084(u8 *, const u8 *, ...);
}

extern "C" void ov016_021e242c_usa_ShowSceneRecordMessage(u8 *s) {
  u8 text[76];
  target_0200c034(text);
  switch (target_021a2c24) {
  case 0:
  case 3:
    target_0200c084(
        text, target_0200c3cc(target_021a2760, 0x90000 + target_021a2c90));
    break;
  case 2: {
    u8 number[8];
    target_020ab084(number, target_021e61a4,
                    target_021cb86c[target_021a2c90] + 1);
    target_0200c250(text, 6, number);
    target_0200c084(text, target_0200c3cc(target_021a2760, 0x90003));
    break;
  }
  }
  target_020388fc(s, s + 0x2614, *(u8 **)(text + 4), 0x300, 1, 11, 12, 0);
  target_020386ec(s, 0, target_020bfc00);
  target_0200ea20(s + 0x9058, 1);
  *(int *)(s + 0x9064) = 0;
  target_0200f274(s + 0x9058, 300);
  {
    MemberCallbackRecord action = target_021e53f0[2];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x90b4) = action;
  }
  {
    MemberCallbackRecord action = target_021e53f0[28];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x910c) = action;
  }
  target_0200c05c(text);
}
