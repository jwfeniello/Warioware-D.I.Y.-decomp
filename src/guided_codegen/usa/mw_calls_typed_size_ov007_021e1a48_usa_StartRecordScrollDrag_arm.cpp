#include "src/guided_codegen/usa/prompt_positions.h"
typedef MemberCallbackRecord CB;
struct Widget {
  u8 data[0x170];
};
extern "C" {
extern CB target_021e5260[];
void target_021fb9c4(u8 *), target_02201bec(u8 *, int, int),
    target_0220185c(u8 *, int, int, int), target_022025a8(u8 *, int),
    target_021e6cbc(u8 *), target_021fa784(u8 *, int),
    target_0200ea20(void *, int), target_021fff34(u8 *, int, int, CB),
    target_021e8744(u8 *), target_021e8788(u8 *, void *);
}
struct Drag {
  u8 pad[0xd0];
  int x, y, origin;
  u8 moved;
};
struct Store {
  u8 pad[0xf64];
  Drag scroll;
};
extern "C" {
extern Store *target_021a2b90;
extern u8 target_020c97d8[];
void target_02005ba4(void *, int), target_02011960(void *, int, int),
    target_021f43c0(u8 *, int);
unsigned short *target_020059b4(void *);
}

extern "C" void ov007_021e1a48_usa_StartRecordScrollDrag(u8 *s, u8 *w) {
  target_02005ba4(s + 0xf350, 5);
  {
    CB cb = target_021e5260[37];
    cb.encodedThisAdjustment -= 112;
    *(CB *)(w + 0x74) = cb;
  }
  {
    CB cb = target_021e5260[39];
    cb.encodedThisAdjustment -= 112;
    *(CB *)(w + 0x5c) = cb;
  }
  *(int *)(s + 0x11964) = 1;
  *(int *)(s + 0x11f54) = target_020059b4(target_020c97d8)[0];
  *(int *)(s + 0x11f58) = target_020059b4(target_020c97d8)[1];
  for (int i = 0; i < 9; i++)
    target_02011960(&((Widget *)(s + 0x51fc))[i + 50], 0, 1);
  target_02011960(s + 0xa6cc, 0, 1);
  target_02011960(s + 0xa83c, 0, 1);
  *(int *)(s + 0x11f68) = *(short *)(s + 0x99f2);
  target_02005ba4(s + 0xf350, 44);
  target_02005ba4(s + 0xf350, 46);
  s[0x19038] = 0;
}
