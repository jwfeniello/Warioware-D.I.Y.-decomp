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
extern int target_021a2b80;
extern u8 *target_021a2bb8;
u8 *target_021ed528(u8 *, int, int);
void target_021fc71c(u8 *, int, int),
    target_021f9d50(u8 *, int, int, int, int, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord);
}

extern "C" void ov005_021eed24_usa_PreviewTransferPair(u8 *s, int first,
                                                       int second, int mode) {
  *(u8 **)(s + 0x39fa8) = 0;
  for (int i = 0; i < 2; i++) {
    if (*(int *)(target_021ed528(s, target_021a2b80, i) + 8)) {
      int b = *(volatile int *)&target_021a2b80;
      u8 *p = target_021a2bb8;
      *(u8 **)(s + 0x39fa8) = p + b * 512 + i * 256;
      break;
    }
  }
  target_021f9d50(s, 1, first, second, mode, target_02204fa0[281],
                  target_020bfc00, target_02204fa0[280], target_02205fa0[124],
                  target_02205fa0[122]);
  *(u8 **)(s + 0x39fa8) = 0;
  target_021fc71c(s, target_0200c3cc(target_021a2760, 0x70009), 0);
}
