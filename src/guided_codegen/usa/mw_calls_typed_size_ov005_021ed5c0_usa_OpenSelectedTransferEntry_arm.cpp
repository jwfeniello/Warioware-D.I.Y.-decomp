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
extern int target_021a2b80, target_021a2bd0;
extern MemberCallbackRecord target_022057d0;
u8 *target_021ed528(u8 *, int, int);
int target_021ee154(u8 *);
void target_0200c250(u8 *, int, int), target_0200c084(u8 *, int),
    target_0220276c(u8 *, MemberCallbackRecord, int, int, int),
    target_021fc004(u8 *, int, MemberCallbackRecord);
}

extern "C" void ov005_021ed5c0_usa_OpenSelectedTransferEntry(u8 *s) {
  if (*(int *)(target_021ed528(s, target_021a2b80, target_021a2bd0) + 8)) {
    int number = target_021ee154(s);
    if (number) {
      target_0200c250(s + 0x28cc8, 11, number);
      target_0200c084(s + 0x28cc8, target_0200c3cc(target_021a2760, 0x70041));
      target_021fcb2c(s, *(int *)(s + 0x28ccc), s + 0x28610, s + 0x28b4c);
      MemberCallbackRecord cb = target_02204fa0[317];
      cb.encodedThisAdjustment -= 112;
      target_02038290(s, s + 0x28610, cb, target_020bfc00, target_020bfc00,
                      target_020bfc00, target_020bfc00);
    }
  } else {
    target_0220276c(s, target_022057d0, 1, 0, 1);
    target_021fc004(s, 0, target_020bfc00);
  }
}
