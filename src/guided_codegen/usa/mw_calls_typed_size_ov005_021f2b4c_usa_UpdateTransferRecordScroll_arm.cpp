#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
struct State {
  u8 pad[0xf64];
  int mode, visible, from, to, reserved, offset, frame;
  u8 rest[0x1034 - 0xf80];
  int lock;
};
extern "C" {
extern State *target_021a2b90;
extern CB target_02204fa0[], target_02205b28;
int target_021fc1d8(u8 *), target_021f2d08(u8 *), target_020a7c48(int),
    target_021f5d6c(u8 *), target_021f478c(u8 *, int, int),
    target_022005a0(u8 *, CB, CB);
void target_021f6f20(u8 *), target_021f5654(u8 *), target_021f2db0(u8 *, int);
}

extern "C" void ov005_021f2b4c_usa_UpdateTransferRecordScroll(u8 *s) {
  long value;
  if (!target_021fc1d8(s))
    return;
  int active = target_021f2d08(s);
  if (active) {
    value = (long)target_021a2b90;
    int duration = 5;
    if (target_020a7c48(((State *)value)->to - ((State *)value)->from) >= 2)
      duration *= 2;
    s[0x25dc] = 1;
    ++((State *)value)->frame;
    ((State *)value)->offset =
        ((State *)value)->frame *
        ((((State *)value)->to - ((State *)value)->from) * 40) / duration;
    ((State *)value)->visible = ((State *)value)->from;
    while (target_021f5d6c(s) == 1 && ((State *)value)->offset < 0) {
      ((State *)value)->offset += 40;
      --((State *)value)->visible;
    }
    while (target_021f5d6c(s) == 2 && ((State *)value)->offset >= 40) {
      ((State *)value)->offset -= 40;
      ++((State *)value)->visible;
    }
    if (((State *)value)->frame == duration) {
      ((State *)value)->from = ((State *)value)->to;
      ((State *)value)->offset = 0;
      ((State *)value)->frame = 0;
      s[0x264c] &= ~128;
    }
    target_021f6f20(s);
  }
  if (target_021a2b90->mode == 2)
    target_021f5654(s);
  value = (long)target_021f478c(s, 1, 0);
  if (!target_022005a0(s, target_02205b28, target_02204fa0[376]) && !active &&
      !value)
    target_021f2db0(s, 0);
}
