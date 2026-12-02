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
extern u8 *target_021a2b90;
extern MemberCallbackRecord target_02205af0, target_02205ad8;
int target_021fc6c4(u8 *),
    target_02200620(u8 *, MemberCallbackRecord, MemberCallbackRecord);
void target_0220276c(u8 *, MemberCallbackRecord, int, int, int),
    target_021fc004(u8 *, int, MemberCallbackRecord);
}
extern "C" {
extern int target_021a2b84, target_021a2bc8;
extern u8 *target_021a2bb8;
extern MemberCallbackRecord target_022059b0;
void target_020956d8(u8 *, u8 *, int);
}

extern "C" void ov005_021ece70_usa_CopyTransferSlotRecords(u8 *s) {
  for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 2; col++) {
      int slot = target_021a2b84 + target_021a2bc8 * 5;
      u8 *src = target_021a2b90 + 0x10f8 + slot * 168 + row * 56 + col * 28;
      u8 *dst = target_021a2b90 + 0x770 + row * 56 + col * 28;
      *dst = *src;
      *(int *)(dst + 4) = *(int *)(src + 4);
      *(int *)(dst + 8) = *(int *)(src + 8);
      *(int *)(dst + 12) = *(int *)(src + 12);
      *(int *)(dst + 16) = *(int *)(src + 16);
      *(int *)(dst + 20) = *(int *)(src + 20);
      *(int *)(dst + 24) = *(int *)(src + 24);
      slot = target_021a2b84 + target_021a2bc8 * 5;
      target_020956d8(target_021a2b90 + 0x31c8 + slot * 1536 + row * 512 +
                          col * 256,
                      target_021a2bb8 + row * 512 + col * 256, 256);
    }
  }
  target_0220276c(s, target_022059b0, 1, 0, 1);
  target_021fc004(s, 0, target_020bfc00);
}
