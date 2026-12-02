#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2bc8, target_021a2b84;
extern u8 *target_021a2b90;
extern u8 target_021a2b5f;
extern MemberCallbackRecord target_022053e0, target_022053d8;
void target_021f8c80(u8 *, int), target_02201a5c(u8 *, u8 *, int, int),
    target_021f8598(u8 *, int), target_0203b55c(u8 *, u8 *, int),
    target_020263b8(), target_020956d8(u8 *, u8 *, int),
    target_021fbd50(u8 *, int, MemberCallbackRecord, int);
int target_020ab570(u8 *, u8 *);
}

extern "C" void ov005_021f8b58_usa_CommitSavedEntryText(u8 *s) {
  target_021f8c80(s, 0);
  target_02201a5c(s, (u8 *)((unsigned)(s + 0x4adc) + 0x2e0), 1, 0);
  target_021f8598(s, 0);
  target_0203b55c(*(u8 **)(s + 0x22bd8), target_021a2b90 + 0x730, 0);
  target_020263b8();
  int i = target_021a2b84 + 5 * target_021a2bc8;
  u8 *data = target_021a2b90;
  if ((data + i)[0x69a]) {
    if (target_020ab570(data + 0x730, data + 0x2e4 + 19 * i)) {
      target_020956d8(data + 0x730, data + 0x2e4 + 19 * i, 19);
      target_021a2b5f = 1;
    }
    target_021fbd50(s, 0, target_022053e0, 0);
  } else
    target_021fbd50(s, 0, target_022053d8, 1);
}
