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

extern "C" void ov017_021fcf48_usa_UpdateObjectAnimationFrame(u8 *s,
                                                              u8 *clock) {
  if (!s[0xfbc8])
    return;
  int frame = *(int *)(clock + 12);
  if (frame < 0 && frame >= -32768)
    return;
  u8 **const game = &target_021cb850;
  int count =
      target_02031458(*game, *(int *)(s + 0xfbd4), *(int *)(s + 0xfbd0));
  int duration = target_022010b8[target_020310a4(*game, *(int *)(s + 0xfbd4),
                                                 *(int *)(s + 0xfbd0))];
  unsigned wrapped = (unsigned)frame % (duration * count);
  *(int *)(clock + 12) = wrapped;
  for (int i = 0; i < 4; i++) {
    u8 *widget = s + 0xbc88 + i * 0x170;
    target_0200ea20(widget, 1);
    target_0200aa2c(widget + 0xc8, (short)(130 + i));
  }
  for (int i = 0; i < 4; i++)
    target_0200ea20(s + 0xb088 + i * 0xd8, 0);
  int selected = (wrapped / duration) % count;
  target_0200ea20(s + 0xb088 + selected * 0xd8, 1);
  for (int i = 0; i < count; i++) {
    if (i == selected)
      target_0200aa2c((u8 *)((unsigned)(s + 0xbc88 + i * 0x170) + 0xc8),
                      (short)(126 + i));
    else
      target_0200aa2c((u8 *)((unsigned)(s + 0xbc88 + i * 0x170) + 0xc8),
                      (short)(122 + i));
  }
}
