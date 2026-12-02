#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 *target_021cb850;
extern int target_022010b8[], target_021a2ba0;
extern u8 target_021cad24[], target_021a0ad0[];
extern MemberCallbackRecord target_02205524[];
int target_02031458(u8 *, int, int), target_020310a4(u8 *, int, int),
    target_02031868(int), target_0203135c(u8 *);
void target_0200ea20(u8 *, int), target_0200aa2c(u8 *, short),
    target_02005ba4(u8 *, int), target_02037ad4(u8 *, int, int, int, int, int),
    target_0200ee5c(u8 *, int, MemberCallbackRecord),
    target_0200ee2c(u8 *, int), target_0200f274(u8 *, int);
}

extern "C" void ov017_021fc7a0_usa_AnimateObjectOptionCost(u8 *s) {
  int frame = *(int *)(s + 0x44) >> 12;
  int cost = target_02031868(s[0xfbc0]);
  if (frame <= cost && (frame & 1))
    target_02005ba4(s + 0x2668, 39);
  if (frame > cost)
    frame = cost;
  int balance =
      cost + target_0203135c(*(u8 **)(target_021cad24 + 0xb2c)) - frame;
  target_02037ad4(target_021a0ad0, 23, 6, balance, 3, 15);
  if (*(int *)(s + 0x44) >= (cost + 30) * 4096) {
    *(MemberCallbackRecord *)(s + 0x94) = target_020bfc00;
    target_021a2ba0 = 0;
    target_0200ee5c(s + 0xc84, 0, target_020bfc00);
    target_0200ee2c(s + 0x1a978, 1);
    s[0x58] |= 128;
    target_0200f274(s + 0x38, 8);
    MemberCallbackRecord cb = target_02205524[28];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xec) = cb;
  }
}
