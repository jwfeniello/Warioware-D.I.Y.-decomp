#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
void target_02012198(u8 *, int, int, int, int);
}

extern "C" void
ov005_02202800_usa_StartTransferPromptAnimation(u8 *s,
                                                MemberCallbackRecord cb) {
  s[0x264c] &= ~128;
  target_02012198(s + 0x287a0, 1, 16, 1, 1);
  MemberCallbackRecord action = cb;
  action.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x28854) = action;
}
