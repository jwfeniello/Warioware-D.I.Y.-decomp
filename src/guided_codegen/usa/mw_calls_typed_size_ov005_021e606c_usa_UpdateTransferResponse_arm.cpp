#include "src/guided_codegen/usa/prompt_positions.h"
typedef MemberCallbackRecord CB;
struct Widget {
  u8 data[0x170];
};
extern "C" {
extern CB target_02204fa0[];
void target_021fb9c4(u8 *), target_02201bec(u8 *, int, int),
    target_0220185c(u8 *, int, int, int), target_022025a8(u8 *, int),
    target_021e6cbc(u8 *), target_021fa784(u8 *, int),
    target_0200ea20(void *, int), target_021fff34(u8 *, int, int, CB),
    target_021e8744(u8 *), target_021e8788(u8 *, void *);
}
struct Status {
  unsigned char low : 3;
  unsigned char shown : 1;
};
extern "C" {
int target_0220286c(u8 *), target_02047940(void *), target_02202b54(u8 *);
u8 target_021e5a34(u8 *, int);
void target_021e69ec(u8 *), target_020387d4(u8 *), target_020360ac(u8 *),
    target_02005bb0(u8 *, int);
}

extern "C" void ov005_021e606c_usa_UpdateTransferResponse(u8 *s) {
  if (!target_0220286c(s))
    return;
  int index = s[0x25aa] ? 3 : 4;
  u8 *w = s + 0x4adc + index * 0x170;
  if (*(int *)(w + 0x24) > 0 && !target_02047940(w + 0x24))
    return;
  if (((Status *)(s + 0x1bc))->shown) {
    u8 result = target_021e5a34(*(u8 **)(s + 0x28e7c), 0);
    if (!target_02202b54(s) || s[0x25ae])
      return;
    if (s[0x25ad]) {
      if ((unsigned)(result - 1) <= 1) {
        if (s[0x25a1] && s[0x25ad])
          goto end;
        if (*(int *)(s + 0x2534) < 60)
          return;
        target_020387d4(s);
        s[0x25ae] = 1;
        *(int *)(s + 0x25b0) = result;
        target_02005bb0(s + 0x4bb80, 15);
        return;
      }
    } else {
      if ((unsigned)(result - 1) > 1 || *(int *)(s + 0x2534) < 60)
        return;
      target_020360ac(s);
      target_02005bb0(s + 0x4bb80, 15);
      s[0x264c] |= 128;
      return;
    }
  }
end:
  target_021e69ec(s);
}
