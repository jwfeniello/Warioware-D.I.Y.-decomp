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
extern "C" {
extern int target_021a2b34;
extern CB target_02205f88, target_02205f80, target_02205f78;
void target_0201d91c(int), target_021e6cbc(u8 *), target_021ff748(u8 *, int),
    target_021e7ab0(u8 *), target_021ff694(u8 *, int, u8 *, int),
    target_0200c250(u8 *, int, int), target_0200c084(u8 *, int),
    target_021fcb2c(u8 *, int, u8 *, u8 *), target_021fc26c(u8 *, CB),
    target_021ff5e0(u8 *, int, u8 *, int), target_020186dc(u8 *);
u8 target_021e5a34(u8 *, int);
}

extern "C" void ov005_021e69ec_usa_DispatchTransferResponse(u8 *s) {
  target_0201d91c(target_021a2b34);
  switch (target_021e5a34(*(u8 **)(s + 0x28e7c), 1)) {
  case 0:
    break;
  case 1:
    if (s[0x25a1] && s[0x25ad])
      break;
    s[0x25ad] = 0;
    target_021e6cbc(*(u8 **)(s + 0x28e7c));
    target_021ff748(s, 3);
    target_021e7ab0(s);
    return;
  case 2: {
    if (s[0x25a1] && s[0x25ad])
      break;
    s[0x25ad] = 0;
    target_021e6cbc(*(u8 **)(s + 0x28e7c));
    target_021ff748(s, 3);
    target_021ff694(s, 0, s + 0x25c0, 4);
    if (s[0x25af]) {
      s[0x25af] = 0;
      target_0200c250(s + 0x28cc8, 0, *(int *)(s + 0x39fb0));
      target_0200c084(s + 0x28cc8, target_0200c3cc(target_021a2760, 0x70039));
      target_021fcb2c(s, *(int *)(s + 0x28ccc), s + 0x28610, s + 0x28b4c);
    } else
      target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x7003b), s + 0x28610,
                      s + 0x28b4c);
    CB cb = target_02204fa0[511];
    cb.encodedThisAdjustment -= 112;
    target_02038514(s, cb, target_020bfc00);
    s[0x264c] |= 128;
    target_021fff34(s, 1, 1, target_02204fa0[510]);
    target_021fc26c(s, target_02205f88);
    return;
  }
  case 3:
    s[0x25ad] = 0;
    if (s[0x25aa])
      target_021fc26c(s, target_02205f80);
    else {
      *(int *)(s + 0x25c0) = *(int *)(s + 0x22b84);
      target_021ff5e0(s, 0, s + 0x25c0, 4);
      target_021fc26c(s, target_02205f78);
    }
    break;
  }
  u8 *state = *(u8 **)(s + 0x28e7c);
  switch (*(int *)(state + 0x9c)) {
  case 0:
    break;
  case 1:
    break;
  case 2:
    break;
  case 3:
    target_020186dc(state + 0x98);
    break;
  case 4:
    s[0x28e8c] = 1;
    target_020186dc(state + 0x98);
    break;
  }
}
