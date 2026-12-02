#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 *target_021cb850;
extern u8 target_021a0ae4[];
extern int target_021a2c64, target_021a2ba4;
extern MemberCallbackRecord target_02205524[];
int target_0203135c(u8 *), target_02031200(u8 *, int, int),
    target_02030fec(u8 *, int);
void target_02005ba4(u8 *, int), target_02008fe0(u8 *, int, int, u8 *),
    target_02037ad4(u8 *, int, int, int, int, int),
    target_02037970(u8 *, int, int, int, int, int),
    target_0203039c(u8 *, int, int), target_021fd148(u8 *, int, int),
    target_021fdd2c(u8 *, int, int, int), target_021ff4e0(u8 *, int),
    target_021ff348(u8 *, int),
    target_0200ee5c(u8 *, int, MemberCallbackRecord);
}

extern "C" int ov017_021fca90_usa_AnimateObjectCapacityRefund(u8 *s,
                                                              u8 *clock) {
  int frame;
  int available;
  int cost;
  u8 *data;
  u8 **const game = &target_021cb850;
  data = *game;
  frame = *(int *)(clock + 12) >> 12;
  available = target_0203135c(data);
  cost = target_02031200(data, target_021a2ba4, *(int *)(s + 0xfbd0));
  if (frame <= cost && (frame & 1))
    target_02005ba4(s + 0x2668, 39);
  if (frame > cost)
    frame = cost;
  u8 *const layer = target_021a0ae4;
  target_02008fe0(layer, 3, 5, s + 0x2640);
  target_02037ad4(layer, 9, 7, available + frame, 3, 15);
  target_02037970(layer, 17, 7, cost - frame, 3, 15);
  target_02037970(layer, 25, 7, available + cost, 3, 15);
  if (*(int *)(clock + 12) < (cost + 30) * 4096)
    return 0;
  target_0203039c(*game, target_021a2c64, *(int *)(s + 0xfbd0));
  target_021fd148(s, target_021a2ba4, *(int *)(s + 0xfbd0));
  int style = target_02030fec(*game, target_021a2c64);
  *(int *)(s + 0xfbd4) = target_021a2c64;
  target_021fdd2c(s, style, 0, 0);
  target_021ff4e0(s, style);
  target_021ff348(s, target_0203135c(*game));
  MemberCallbackRecord cb0 = target_02205524[26];
  cb0.encodedThisAdjustment -= 112;
  target_0200ee5c(s + 40648, 0, cb0);
  MemberCallbackRecord cb1 = target_02205524[25];
  cb1.encodedThisAdjustment -= 112;
  target_0200ee5c(s + 41600, 0, cb1);
  return 1;
}
