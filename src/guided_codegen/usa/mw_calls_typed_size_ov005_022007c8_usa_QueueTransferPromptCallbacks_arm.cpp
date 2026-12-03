#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Queue {
  int reserved, previous, current;
  MemberCallbackRecord first, second;
};
extern "C" {
extern Queue *target_021a2b90;
extern MemberCallbackRecord target_02204fa0[];
void target_021fc004(u8 *, int, MemberCallbackRecord);
}

extern "C" void ov005_022007c8_usa_QueueTransferPromptCallbacks(
    u8 *s, MemberCallbackRecord first, MemberCallbackRecord second, int mode) {
  target_021a2b90->current = mode;
  target_021a2b90->previous = target_021a2b90->current;
  target_021a2b90->first = first;
  target_021a2b90->second = second;
  MemberCallbackRecord action = target_02204fa0[32];
  action.encodedThisAdjustment -= 112;
  target_021fc004(s, 1, action);
  *(int *)(s + 0x2534) = 0;
  s[0x264c] |= 128;
}
