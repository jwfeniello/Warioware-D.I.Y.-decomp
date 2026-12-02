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
extern MemberCallbackRecord target_02205e98, target_02205c00, target_02205c08;
void target_02201bec(u8 *, int, int), target_021ff694(u8 *, int, u8 *, int),
    target_021fae40(u8 *, int, int, int), target_021ea128(u8 *);
}

extern "C" void ov005_021e9f28_usa_UpdateMenuTransferStatus(u8 *s) {
  int status = *(int *)(s + 0x28e90);
  switch (status) {
  case 0:
    break;
  case 7: {
    target_021fae40(s, 2, 1, 0);
    u8 *window = target_021fc8ec(s, 9);
    target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x70048), window,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02204fa0[398];
    cb.encodedThisAdjustment -= 112;
    target_020386ec(s, window, cb);
    target_021fc26c(s, target_02205c08);
    target_021ea128(s);
    break;
  }
  case 8:
  case 9: {
    int index = *(volatile int *)(s + 0x25b8);
    u8 *data = *(u8 **)(s + 0x39fa4);
    target_021ff694(s, 0, index * 0x5b00 + data, 0x5b00);
    target_021fc26c(s, target_02205c00);
    target_021fae40(s, 2, 1, status == 9);
    *(int *)(s + 0x2614) = 0x5b00;
    s[0x261c] = 0;
    u8 *window = target_021fc8ec(s, 9);
    target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x70048), window,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02204fa0[395];
    cb.encodedThisAdjustment -= 112;
    target_020386ec(s, window, cb);
    break;
  }
  default:
    s[0x28e8c] = 1;
    break;
  }
}
