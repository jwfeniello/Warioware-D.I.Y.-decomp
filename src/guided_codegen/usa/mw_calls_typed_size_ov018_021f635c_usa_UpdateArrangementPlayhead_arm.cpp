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
extern "C" {
extern u8 target_021a2b6b, target_021a2b75;
void target_021f3d84(u8 *), target_021f5298(u8 *), target_021f4e44(u8 *),
    target_021f574c(u8 *), target_021f39e0(u8 *), target_021f374c(u8 *);
}
struct Visible {
  unsigned char pad : 3, shown : 1, hi : 4;
};

extern "C" void ov018_021f635c_usa_UpdateArrangementPlayhead(u8 *s) {
  int x;
  short y;
  int t;
  int sync = 1;
  if (I(0x1c600) != I(0x1c5f8))
    sync = 0;
  if (target_021f7928(s)) {
    if ((target_021a2b6b || target_021a2b75 || s[0x1c9e4]) && sync &&
        ((Visible *)(s + 0xdd14))->shown)
      target_021f3d84(s);
  } else if (target_021f7940(s))
    target_021f3d84(s);
  if (sync) {
    I(0x1c600) = I(0x1c5f8);
    if (target_021f7928(s))
      target_021f5298(s);
    else
      target_021f4e44(s);
  } else {
    int diff = I(0x1c5f8) - I(0x1c600), step = diff / 4;
    if (diff > 0) {
      if (step < 0x8000)
        step = 0x8000;
      I(0x1c600) += step;
      if (I(0x1c600) > I(0x1c5f8))
        I(0x1c600) = I(0x1c5f8);
    } else {
      if (step > -0x8000)
        step = -0x8000;
      I(0x1c600) += step;
      if (I(0x1c600) < I(0x1c5f8))
        I(0x1c600) = I(0x1c5f8);
    }
    target_021f574c(s);
  }
  t = I(0x1c5f8);
  target_021f39e0(s);
  x = 9;
  y = target_021f44b0(s, 0);
  if (t >= 0xb40000) {
    if (target_021f7928(s))
      y += 56;
    else
      y += 48;
  }
  x += (t % 0xb40000 / 4) * 240 / 0x2d0000;
  S(0x12e60) = x;
  S(0x12e62) = y;
  target_021f374c(s);
}
