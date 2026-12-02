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
int target_02040060(u8 *), target_02040038(u8 *);
void target_021fc71c(u8 *, int, int), target_021e8054(u8 *);
}
extern "C" {
int target_021fa288(u8 *);
void target_021fa2b8(u8 *);
}

extern "C" void ov005_021fa0cc_usa_ShowTransferStatePrompt(u8 *s) {
  *(int *)(s + 0x25c4) = 1;
  if (!target_02040060(s + 0x191f4) && target_021fa288(s)) {
    u8 *save = *(u8 **)(s + 0x22bd4);
    if (!save[0x2c9a])
      save[0x2c9a] = 1;
  }
  if (target_02040060(s + 0x191f4)) {
    target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x7004c), s + 0x28610,
                    s + 0x28b60);
    MemberCallbackRecord next = target_02204fa0[291];
    next.encodedThisAdjustment -= 112;
    target_02038290(s, 0, next, target_020bfc00, target_020bfc00,
                    target_020bfc00, target_020bfc00);
    *(int *)(s + 0x25c4) = 0;
  } else if (target_02040038(s + 0x191f4)) {
    target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x7004c), s + 0x28610,
                    s + 0x28b60);
    MemberCallbackRecord next = target_02204fa0[290];
    next.encodedThisAdjustment -= 112;
    target_02038290(s, 0, next, target_020bfc00, target_020bfc00,
                    target_020bfc00, target_020bfc00);
  } else
    target_021fa2b8(s);
}
