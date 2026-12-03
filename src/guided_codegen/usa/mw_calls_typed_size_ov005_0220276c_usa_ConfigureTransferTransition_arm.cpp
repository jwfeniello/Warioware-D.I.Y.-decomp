#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" void target_02012198(u8 *, int, int, int, int);

extern "C" void
ov005_0220276c_usa_ConfigureTransferTransition(u8 *s, MemberCallbackRecord cb,
                                               int fast, u8 first, u8 second) {
  *(int *)(s + 0x28868) = (first ? 32 : 0) | (second ? 16 : 0);
  target_02012198(s + 0x287a0, 2, 16, fast ? 8 : 1, 1);
  MemberCallbackRecord action = cb;
  action.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x28854) = action;
}
