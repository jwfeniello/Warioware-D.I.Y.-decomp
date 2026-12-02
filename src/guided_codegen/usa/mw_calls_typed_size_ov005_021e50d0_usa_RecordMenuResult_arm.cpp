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
extern MemberCallbackRecord target_02206148, target_02205708;
extern unsigned target_021a59e8, target_021a59f0;
extern u8 target_021cad24[], target_021a2d24[];
void target_021fff00(u8 *),
    target_02038600(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    target_02201bec(u8 *, int, int), target_021fc71c(u8 *, int, int),
    target_02005bb0(u8 *, int), target_0202c25c(u8 *);
}

extern "C" void ov005_021e50d0_usa_RecordMenuResult(u8 *s) {
  target_021fff34(s, 1, 1, target_02205fa0[41]);
  target_021fc26c(s, target_02205708);
  target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x70096), s + 0x28610,
                  s + 0x28b4c);
  MemberCallbackRecord cb = target_02205fa0[39];
  cb.encodedThisAdjustment -= 112;
  target_02038514(s, cb, target_020bfc00);
  target_02005bb0(s + 0x4bb80, 15);
  {
    unsigned maximum = 9999;
    unsigned *const counter = &target_021a59e8;
    unsigned next;
    next = ++*counter;
    if (next > maximum)
      *counter = maximum;
  }
  target_021cad24[0xb08] = 1;
  target_0202c25c(target_021a2d24);
}
