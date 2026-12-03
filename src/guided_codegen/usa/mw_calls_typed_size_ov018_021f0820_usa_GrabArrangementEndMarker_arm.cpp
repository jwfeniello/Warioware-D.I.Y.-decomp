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

extern "C" void ov018_021f0820_usa_GrabArrangementEndMarker(u8 *s, u8 *w) {
  if (!target_021f7a48(s) || target_021f7928(s) || target_021f7940(s) ||
      target_021f79a0(s))
    return;
  int tx = target_020059b4(target_020c97d8)[0],
      ty = target_020059b4(target_020c97d8)[1];
  int x = target_0200eed4(s + 0x108ec), y = target_0200eeec(s + 0x108ec);
  I(0x1c618) = tx - x;
  I(0x1c61c) = ty - y;
  if (I(0x1c618) < -8 || I(0x1c618) > 24 || I(0x1c61c) < -24 || I(0x1c61c) > -4)
    return;
  target_02005ba4(s + 0x25a0, 14);
  target_02039814(s, target_0200c3cc(target_021a2760, 0x170002));
  target_0200aa2c(s + 0x109b4, 162);
  MemberCallbackRecord a = target_0220a244[53];
  a.encodedThisAdjustment -= 112;
  CB(w, 0x74) = a;
  MemberCallbackRecord b = target_0220a244[52];
  b.encodedThisAdjustment -= 112;
  CB(w, 0x5c) = b;
  s[0x22457] = 1;
  target_02005ba4(s + 0x25a0, 50);
  I(0x2244c) = 0;
  I(0x22450) = 0;
  s[0x22454] = 0;
  I(0x1c614) = I(0x1c610) = target_021a2c1c[2];
  for (int i = 0; i < target_021a2c1c[6]; ++i)
    (s + (i + 25) * 368)[0xe74a] = 3;
  s[0xc5ba] = 2;
  s[0x12dba] = 2;
  s[0x12f2a] = 2;
  s[0xa9ea] = 1;
  s[0xab5a] = 1;
  s[0xcbba] = 1;
  s[0xcd2a] = 1;
  target_021f66a4(s, 4);
}
