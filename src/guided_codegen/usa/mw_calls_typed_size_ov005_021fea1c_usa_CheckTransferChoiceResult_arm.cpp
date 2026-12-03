#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b34;
extern MemberCallbackRecord target_02204fa0[], target_020bfc00;
int target_021fe940(u8 *, int, int, int), target_021ff5a0(u8 *),
    target_0201dc60(u8 *);
void target_021fff34(u8 *, int, int, MemberCallbackRecord),
    target_02005bb0(u8 *, int), target_0220137c(u8 *), target_021e9e20(u8 *),
    target_021ff748(u8 *, int);
}
struct Flags {
  unsigned char low : 3, active : 1, high : 4;
};
extern "C" {
void target_0201de60(u8 *), target_021ff8f0(u8 *);
int target_021e5a34(u8 *, int);
}

extern "C" int ov005_021fea1c_usa_CheckTransferChoiceResult(u8 *s, int close,
                                                            int mode,
                                                            int check) {
  if (target_021fe940(s, 1, mode, check)) {
    if (check) {
      int state = target_021e5a34(*(u8 **)(s + 0x28e7c), 1);
      if (state == 3)
        return 1;
      if (state == 4) {
        if (close) {
          target_02005bb0(s + 0x4bb80, 15);
          MemberCallbackRecord action = target_02204fa0[39];
          action.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(s + 0x158) = action;
          *(MemberCallbackRecord *)(s + 0x2588) = target_020bfc00;
        } else
          return 1;
      }
    } else
      return 1;
  }
  return 0;
}
