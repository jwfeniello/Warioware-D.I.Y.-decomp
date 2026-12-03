#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Screen;
typedef void (Screen::*Action)();
extern "C" {
extern Action target_020bfc00;
extern MemberCallbackRecord target_02204fa0[];
extern u8 *target_021a2b34;
int target_0201dc28(u8 *), target_0201daf4(u8 *), target_0220286c(u8 *),
    target_02202b54(u8 *), target_02202b90(u8 *), target_0201dc54(u8 *),
    target_021ff998(u8 *);
void target_0201db08(u8 *), target_021fc004(u8 *, int, Action),
    target_020387d4(u8 *), target_021ffddc(u8 *);
}

extern "C" void ov005_021ffc6c_usa_UpdateTransferConnectionActions(u8 *s) {
  int first, second;
  u8 *connection = target_021a2b34;
  if (!**(u8 **)(s + 0x28e7c) && target_0201dc28(connection)) {
    int idle = !target_0201daf4(connection);
    if (!idle)
      target_0201db08(connection);
  }
  if (s[0x28e81] && !s[0x28e8d] && target_0220286c(s) &&
      !*(int *)(s + 0x2544)) {
    first = target_02202b54(s);
    second = target_02202b90(s);
    if (first == 0 && second == 0)
      return;
    if (!target_0201dc54(connection)) {
      int valid = target_021ff998(s) >= 0;
      if (valid) {
        target_021fc004(s, 0, target_020bfc00);
        s[0x264c] &= ~0x80;
        if (first) {
          MemberCallbackRecord cb = target_02204fa0[34];
          cb.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(s + 0x158) = cb;
          target_020387d4(s);
          s[0x28e8d] = 1;
        } else if (second)
          target_021ffddc(s);
      }
    }
  }
}
