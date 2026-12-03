#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 *target_021a2c1c;
extern int target_021a2bfc;
extern u8 target_0220b5dc[];
void target_021f66a4(u8 *, int), target_021f4584(u8 *, int, int),
    target_021f7238(u8 *, int, int), target_021f6550(u8 *, int),
    target_021f3460(u8 *, int), target_021f6f18(u8 *), target_021f3560(u8 *),
    target_021f5ba0(u8 *, int), target_021f38f0(u8 *), target_021f374c(u8 *),
    target_021f4464(u8 *, int, short, short), target_021f6df4(u8 *, int, int);
short target_021f44b0(u8 *, int);
}

extern "C" void ov018_021f178c_usa_MoveArrangementPattern(u8 *s, u8 *w) {
  s[88] &= ~128;
  s[0x22456] = 0;
  *(MemberCallbackRecord *)(w + 180) = target_020bfc00;
  int dst = (*(int *)(s + 0x1c60c));
  if (dst == -1) {
    target_021f66a4(s, 0);
    return;
  }
  target_021f4584(s, -1, dst);
  target_021f7238(s, (*(int *)(s + 0x1c608)), (*(int *)(s + 0x1c60c)));
  dst = (*(int *)(s + 0x1c60c));
  if ((*(int *)(s + 0x1c608)) < dst)
    target_021a2bfc = dst - 1;
  else
    target_021a2bfc = dst;
  target_021f6550(s, target_021a2bfc);
  target_021f3460(s, 1);
  target_021f6f18(s);
  target_021f3560(s);
  target_021f5ba0(s, target_021a2bfc);
  target_021f38f0(s);
  target_021f374c(s);
  target_021f66a4(s, 0);
  for (int i = 0; i < target_021a2c1c[6]; ++i) {
    short y = target_021f44b0(s, i);
    short x = *(short *)(target_0220b5dc + i * 64 + 0x642);
    target_021f4464(s, i, x, y);
  }
  target_021f6df4(s, target_021a2bfc, 0);
  target_021f5ba0(s, target_021a2bfc);
}
