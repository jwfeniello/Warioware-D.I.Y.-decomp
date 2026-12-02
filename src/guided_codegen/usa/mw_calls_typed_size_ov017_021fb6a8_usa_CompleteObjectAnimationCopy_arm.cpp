#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 *target_021cb850;
extern int target_021a2c64, target_021a2ba4, target_021a2ba0;
extern MemberCallbackRecord target_02205524[];
int target_0203135c(u8 *), target_02031200(u8 *, int, int);
void target_02005ba4(u8 *, int), target_021ff414(u8 *, int),
    target_0202f5e8(u8 *, int, int, int, int, int, int, int),
    target_0200ee5c(u8 *, int, MemberCallbackRecord),
    target_0200f084(u8 *, int, int, int, int), target_021fe5a8(u8 *),
    target_0200f274(u8 *, int);
}

extern "C" void ov017_021fb6a8_usa_CompleteObjectAnimationCopy(u8 *scene) {
  int frame;
  int cost;
  u8 **const game = &target_021cb850;
  u8 *s = scene;
  frame = *(int *)(s + 0x44) >> 12;
  cost = target_02031200(*game, target_021a2c64, *(int *)(s + 0xfbc4));
  if (frame <= cost && !(frame & 1))
    target_02005ba4(s + 0x2668, 39);
  if (frame > cost)
    frame = cost;
  target_021ff414(s, target_0203135c(*game) - frame);
  if (*(int *)(s + 0x44) >= (cost + 30) * 4096) {
    *(MemberCallbackRecord *)(s + 0x94) = target_020bfc00;
    target_0202f5e8(*game, target_021a2ba4, target_021a2ba4,
                    *(int *)(s + 0xfbc4), *(int *)(s + 0xfbd0), 1, 0, 0);
    target_0200ee5c(s + 0xc84, 0, target_020bfc00);
    target_0200f084(s + 0x35b0, 0, 0, 8, 4);
    target_0200ee5c(s + 0x9ec8, 0, target_020bfc00);
    target_0200ee5c(s + 0xa280, 0, target_020bfc00);
    target_0200f084(s + 0xa918, 0, 0, 8, 4);
    target_021a2ba0 = *(int *)(s + 0xfbd0);
    *(int *)(s + 0xfbc4) = -1;
    target_021fe5a8(s);
    target_0200f274(s + 0x38, 8);
    MemberCallbackRecord cb = target_02205524[96];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xec) = cb;
    target_02005ba4(s + 0x2668, 35);
  }
}
