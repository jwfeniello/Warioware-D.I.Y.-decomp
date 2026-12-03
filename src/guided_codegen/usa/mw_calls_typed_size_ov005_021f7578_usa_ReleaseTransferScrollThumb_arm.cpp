typedef unsigned char u8;
struct Scroll {
  int mode, visible, from, to, item, offset, frame;
  u8 pad[0x34 - 28];
  int count, total;
  u8 rest[0xa0 - 0x3c];
  int size, segments, origins[9], range, x, y, origin;
  u8 idle;
};
struct State {
  u8 pad[0xf64];
  Scroll list;
};
extern "C" {
extern State *target_021a2b90;
extern signed char target_02203af0[];
extern int target_02204fa0[], target_02204fa8;
void target_021f6f20(u8 *);
}
extern "C" {
extern u8 target_020c97d8[];
unsigned short *target_020059b4(void *);
void target_021f384c(int *, int, int), target_02005ba4(void *, int),
    target_02005bb0(void *, int);
}
#include "src/guided_codegen/usa/member_callback.h"
struct Widget {
  u8 body[0x170];
};
extern "C" {
extern MemberCallbackRecord target_020bfc00;
int target_021f2d08(u8 *);
void target_02011960(void *, int, int);
}

extern "C" void ov005_021f7578_usa_ReleaseTransferScrollThumb(u8 *s, u8 *w) {
  Scroll *p = &target_021a2b90->list;
  p->x = 0;
  p->from = p->visible;
  p->to = p->visible;
  if (p->offset) {
    p->from++;
    p->frame = ((40 - p->offset) * 5) / 40;
  }
  if (target_021f2d08(s))
    s[0x264c] |= 128;
  *(MemberCallbackRecord *)(w + 0x74) = target_020bfc00;
  *(MemberCallbackRecord *)(w + 0x5c) = target_020bfc00;
  for (int i = 0; i < 9; i++)
    target_02011960(&((Widget *)(s + 0x11bcc))[i + 13], 0, 0);
  target_02011960(s + 0x13b6c, 0, 0);
  target_02011960(s + 0x13cdc, 0, 0);
  target_02005bb0(s + 0x4bb88, 8);
  target_02005ba4(s + 0x4bb88, 45);
}
