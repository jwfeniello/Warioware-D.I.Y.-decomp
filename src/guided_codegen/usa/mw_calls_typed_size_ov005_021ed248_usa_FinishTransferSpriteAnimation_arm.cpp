#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Frame {
  unsigned short index, data, duration, reserved;
};
struct Sequence {
  unsigned short count, pad;
  int reserved[2];
  Frame *frames;
};
struct Sprite {
  u8 data[368];
};
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_020bfc00;
extern int target_021a2b80, target_021a2bd0;
int target_021fc1d8(u8 *);
Sequence *target_02088374(void *, int);
void target_021fc004(u8 *, int, MemberCallbackRecord),
    target_022026c4(u8 *, Sprite *);
}

extern "C" void ov005_021ed248_usa_FinishTransferSpriteAnimation(u8 *s) {
  if (!target_021fc1d8(s))
    return;
  u8 *selected = ((Sprite *)(s + 0x6e74))[14].data;
  Sequence *seq = target_02088374(*(void **)(selected + 0xe4),
                                  *(unsigned short *)(selected + 0x140));
  unsigned total = 0;
  unsigned i = 0;
  unsigned n = seq->count;
  for (; i < n; i++)
    total += seq->frames[i].duration;
  if (*(unsigned *)(s + 0x2534) < total)
    return;
  target_021fc004(s, 0, target_020bfc00);
  s[0x264c] &= ~128;
  target_022026c4(s, ((Sprite *)(s + 0x6e74)) +
                         ((target_021a2b80 + 14) + target_021a2bd0 * 3));
  MemberCallbackRecord action = target_02204fa0[271];
  action.encodedThisAdjustment -= 112;
  target_021fc004(s, 1, action);
}
