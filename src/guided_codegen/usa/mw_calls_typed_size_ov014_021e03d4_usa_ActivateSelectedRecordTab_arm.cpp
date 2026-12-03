#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Flags {
  u8 enabled : 1, other : 7;
};
extern "C" {
extern int target_021a2c10, target_021a2c28;
extern u8 target_020ca010[], target_021a2760[];
extern MemberCallbackRecord target_021e2c00[];
int target_021e25fc(u8 *, int), target_021e2648(u8 *);
void target_02037bd4(u8 *, u8 *, int, int, int),
    target_02012198(u8 *, int, int, int, int), target_02005f8c(u8 *, int),
    target_0200f274(u8 *, int), target_0200ea20(u8 *, int),
    target_02038ca0(u8 *, u8 *, u8 *);
u8 *target_0200c3cc(u8 *, int);
}

extern "C" void ov014_021e03d4_usa_ActivateSelectedRecordTab(u8 *s,
                                                             u8 *widget) {
  switch (target_021a2c10) {
  case 0:
    target_02037bd4(s, widget, 0, !target_021e25fc(s, target_021a2c28) ? 1 : 3,
                    0);
    target_02012198(s + 0x69c4, 2, 16, 1, 1);
    {
      MemberCallbackRecord action = target_021e2c00[35];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0x6a78) = action;
    }
    target_02005f8c(target_020ca010, 16);
    break;
  case 1:
    target_02037bd4(s, widget, 0, !target_021e2648(s) ? 1 : 3, 0);
    target_0200f274(s + 56, 8);
    {
      MemberCallbackRecord action = target_021e2c00[9];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0xec) = action;
    }
    s[88] |= 128;
    target_0200ea20(s + 0xc84, 1);
    ((Flags *)(s + 0xcb0))->enabled = 1;
    target_02038ca0(s, s + 0x24d8, target_0200c3cc(target_021a2760, 0x1a000a));
    break;
  }
}
