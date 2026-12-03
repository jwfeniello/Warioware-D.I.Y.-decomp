#include "src/guided_codegen/usa/prompt_positions.h"
struct W {
  u8 data[368];
};
extern "C" {
extern MemberCallbackRecord target_0220a244[];
extern short target_0220b5de[];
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
extern int target_021a2bf4, target_021a2bfc;
int target_021ed3c8(u8 *, int), target_021f7958(u8 *);
void target_021f6550(u8 *, int), target_021f5ba0(u8 *, int),
    target_0200d814(void *), target_0200e560(void *, short, short),
    target_021f3af0(u8 *);
}

extern "C" void ov018_021f032c_usa_SelectArrangementBar(u8 *s, u8 *w) {
  if (target_021f7940(s) && !target_021f7928(s)) {
    int i = w[188] - 25;
    if (i < target_021a2c1c[2]) {
      target_021f6df4(s, i, 0);
      target_021a2bfc = i;
      target_020346e8(s + 0x1c5e4, i << 5);
    }
    return;
  }
  if (target_021f7928(s)) {
    int i = w[188] - 25;
    if (i != target_021a2bf4) {
      target_02011960(&((W *)(s + 0xe66c))[target_021a2bf4], 0, 0);
      target_021a2bf4 = i;
      target_02011960(&((W *)(s + 0xe66c))[i], 0, 1);
      short x = target_0220b5de[(target_021a2bf4 + 25) * 32];
      short y = target_021f44b0(s, target_021a2bf4);
      target_0200f084(s + 0x12cdc, x, y, 8, 4);
      target_021f6550(s, target_021a2bf4);
      target_02005ba4(s + 0x25a0, 14);
    }
    return;
  }
  int i = w[188] - 25;
  dst = i;
  if (I(0x1c5cc) == 2 && target_021ed3c8(target_021a2c1c, i))
    return;
  target_021f6550(s, i);
  if (I(0x1c5cc) == 2) {
    if (i != target_021a2bfc)
      target_02005ba4(s + 0x25a0, 14);
    target_021f6df4(s, i, 0);
    target_021f5ba0(s, i);
    return;
  }
  if (target_021ed3c8(target_021a2c1c, i)) {
    target_0200ea20(s + 0xb844, 1);
    target_0200ea20(s + 0xbd6c, 0);
    if (target_021f7958(s))
      target_0200ea20(s + 0xb91c, 1);
    else
      target_0200ea20(s + 0xb91c, 0);
  } else {
    target_0200ea20(s + 0xb844, 0);
    target_0200ea20(s + 0xbd6c, 1);
  }
  if (!target_021f7a8c(s, i) || !s[0x22455]) {
    if (i != target_021a2bfc)
      target_02005ba4(s + 0x25a0, 14);
    target_021f66a4(s, 0);
    if (!s[0x22455]) {
      if (target_021ed3c8(target_021a2c1c, i)) {
        target_0200ea20(s + 0xb844, 1);
        target_0200ea20(s + 0xbd6c, 0);
      } else {
        target_0200ea20(s + 0xb844, 0);
        target_0200ea20(s + 0xbd6c, 1);
      }
    }
  } else {
    target_02005ba4(s + 0x25a0, 14);
    int tx = target_020059b4(target_020c97d8)[0],
        ty = target_020059b4(target_020c97d8)[1];
    short x = target_0200eed4(w), y = target_0200eeec(w);
    I(0x1c618) = tx - x;
    I(0x1c61c) = ty - y;
    src = i;
    target_021f66a4(s, 3);
    target_0200d814(s + 0x12fe0);
    S(0x12fd0) = x + 10;
    S(0x12fd2) = y;
    target_0200e560(s + 0x12fbc, 0, 0);
    MemberCallbackRecord a = target_0220a244[55];
    a.encodedThisAdjustment -= 112;
    CB(w, 0x74) = a;
    MemberCallbackRecord b = target_0220a244[54];
    b.encodedThisAdjustment -= 112;
    CB(w, 0x5c) = b;
    s[0x22456] = 1;
    target_02005ba4(s + 0x25a0, 50);
    I(0x2244c) = 0;
    I(0x22450) = 0;
    s[0x22454] = 0;
    s[0x12f2a] = 2;
    s[0xa9ea] = 1;
    s[0xab5a] = 1;
    s[0xcbba] = 1;
    s[0xcd2a] = 1;
    target_02039814(s, target_0200c3cc(target_021a2760, 0x170003));
  }
  if (i == target_021a2bfc) {
    if (!target_021f7940(s) && !target_021f7928(s)) {
      target_0200aa2c(s + 0xdadc, 142);
      target_0200aa2c(s + 0xdc4c, 145);
      s[0xda40] |= 4;
      s[0xdbb0] |= 4;
    }
  } else {
    target_021f6df4(s, i, 0);
    target_021f3af0(s);
  }
}
