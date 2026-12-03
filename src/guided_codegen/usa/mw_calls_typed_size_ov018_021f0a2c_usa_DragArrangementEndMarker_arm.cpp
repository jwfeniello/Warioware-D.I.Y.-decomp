#include "src/guided_codegen/usa/prompt_positions.h"
struct W {
  u8 data[368];
};
extern "C" {
extern MemberCallbackRecord target_0220a244[];
extern const short target_0220b5de[];
extern const u8 target_0220b5dc[];
extern u8 *target_021a2c1c;
extern int target_021a2c24;
void target_02039864(u8 *), target_02005bb0(void *, int),
    target_02005ba4(void *, int), target_021f66a4(u8 *, int),
    target_021f6df4(u8 *, int, int),
    target_0200f084(void *, short, short, unsigned short, int);
int target_021f7928(u8 *), target_021f7a8c(u8 *, int);
short target_021f44b0(u8 *, int), target_0200eed4(void *),
    target_0200eeec(void *);
}
#define I(o) (*(int *)(s + (o)))
#define src I(0x1c608)
#define dst I(0x1c60c)
#define WIDGET(i) (&((W *)(s + 0xe66c))[(i) + 25])
#define CB(base, o) (*(MemberCallbackRecord *)((base) + (o)))
extern "C" {
extern u8 target_020c97d8[];
unsigned short *target_020059b4(void *);
int target_021f7a48(u8 *), target_021f7940(u8 *), target_021f79a0(u8 *);
void target_02039814(u8 *, int), target_0200aa2c(void *, int);
}
extern "C" {
extern u8 target_021a2b75;
extern int target_021a2c0c;
void target_02011960(void *, int, int), target_0200ea20(void *, int),
    target_020346e8(void *, int);
}
#define S(o) (*(short *)(s + (o)))

extern "C" void ov018_021f0a2c_usa_DragArrangementEndMarker(u8 *s) {
  int x = target_020059b4(target_020c97d8)[0] - I(0x1c618);
  int y = target_020059b4(target_020c97d8)[1] - I(0x1c61c);
  for (int i = 0; i < target_021a2c1c[6]; ++i) {
    int xx = *(const short *)(target_0220b5dc + i * 64 + 0x642);
    int yy = target_021f44b0(s, i) - 8;
    target_02011960(&((W *)(s + 0xe66c))[i], 0, 0);
    if (x >= xx - 9 && x <= xx + 9 && y >= yy - 18 && y <= yy + 18)
      I(0x1c614) = i + 1;
  }
  target_021f6df4(s, I(0x1c614) - 1, 0);
  S(0xda28) = 32;
  S(0xda2a) = 51;
  S(0xdb98) = 32;
  S(0xdb9a) = 51;
  S(0xdd08) = 31;
  if (target_021a2b75)
    S(0xdd0a) = target_021a2c0c * 20 + 70;
  else if (s[0x1c5d0] && s[0x1c5d2])
    S(0xdd0a) = I(0x209ec) * 20 + 70;
  else
    S(0xdd0a) = 110;
  for (int i = 0; i < 5; ++i)
    target_0200ea20(&((W *)(s + 0xce94))[i + 11], 0);
  s[0xda40] &= ~4;
  s[0xdbb0] &= ~4;
  target_020346e8(s + 0x1c5e4, (I(0x1c614) - 1) << 5);
  target_0200f084(s + 0x108ec, x, y, 0, 4);
  I(0x2244c) = x;
  I(0x22450) = y;
}
