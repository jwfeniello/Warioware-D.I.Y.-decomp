#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[],
    target_02205e38;
void target_021fff34(u8 *, int, int, MemberCallbackRecord),
    target_021fc26c(u8 *, MemberCallbackRecord),
    target_021fcb2c(u8 *, int, u8 *, u8 *),
    target_020386ec(u8 *, u8 *, MemberCallbackRecord),
    target_02005ba4(u8 *, int), target_021ff748(u8 *, u8),
    target_021ff5e0(u8 *, int, u8 *, int);
u8 *target_021fc8ec(u8 *, int);
}
extern "C" {
extern int target_021a2b84, target_021a2bc8;
extern u8 *target_021a2b90;
void target_0200c250(u8 *, int, u8 *), target_0200c084(u8 *, int),
    target_02201a5c(u8 *, u8 *, int, int),
    target_02201b00(u8 *, u8 *, MemberCallbackRecord);
}

extern "C" void ov005_021eccdc_usa_SelectTransferSlotButton(u8 *s, u8 *button) {
  int slot = -1;
  for (int i = 0; i < 5; i++) {
    if (button == s + 0x9b44 + i * 0x170) {
      slot = i;
      break;
    }
  }
  if (slot < 0 || slot == target_021a2b84)
    return;
  int index = slot + target_021a2bc8 * 5;
  if (!(target_021a2b90 + index)[0x6cc]) {
    target_0200c250(s + 0x28cc8, 0, target_021a2b90 + 0x2e4 + index * 19);
    target_0200c084(
        s + 0x28cc8,
        target_0200c3cc(target_021a2760,
                        (target_021a2b90 + index)[0x6fe] ? 0x70044 : 0x70042));
    target_021fcb2c(s, *(int *)(s + 0x28ccc), s + 0x28610, s + 0x28b4c);
    target_02038514(s, target_020bfc00, target_020bfc00);
  } else {
    if (target_021a2b84 >= 0)
      target_02201a5c(s, s + 0x9b44 + target_021a2b84 * 0x170, 0, 1);
    target_021a2b84 = slot;
    target_02201b00(s, button, target_020bfc00);
  }
}
