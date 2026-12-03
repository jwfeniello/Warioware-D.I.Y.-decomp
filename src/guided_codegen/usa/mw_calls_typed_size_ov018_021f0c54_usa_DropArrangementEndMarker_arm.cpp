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
void target_0200aa2c(void *, int), target_021f6550(u8 *, int),
    target_021f4584(u8 *), target_021f38f0(u8 *), target_021f374c(u8 *),
    target_021f4510(u8 *);
}

extern "C" void ov018_021f0c54_usa_DropArrangementEndMarker(u8 *s, u8 *w) {
  target_02039864(s);
  CB(w, 0x74) = target_020bfc00;
  CB(w, 0x5c) = target_020bfc00;
  target_02005bb0(s + 0x25a0, 1);
  target_02005ba4(s + 0x25a0, 51);
  for (int i = 0; i < target_021a2c1c[6]; ++i)
    (s + (i + 25) * 368)[0xe74a] = 0;
  s[0xc5ba] = 0;
  s[0x12dba] = 0;
  s[0x12f2a] = 0;
  s[0xa9ea] = 0;
  s[0xab5a] = 0;
  s[0xcbba] = 0;
  s[0xcd2a] = 0;
  int at = I(0x1c614);
  short x = target_0220b5de[(at + 24) * 32];
  int y = target_021f44b0(s, at - 1) - 9;
  target_0200f084(s + 0x108ec, x + 8, y, 8, 4);
  MemberCallbackRecord cb = target_0220a244[51];
  cb.encodedThisAdjustment -= 112;
  CB(s, 0x109a0) = cb;
  target_0200aa2c(s + 0x109b4, 161);
  s[0x58] |= 128;
  target_021f66a4(s, 0);
  target_021f6550(s, I(0x1c614) - 1);
  if (I(0x1c614) != target_021a2c1c[2]) {
    target_021f4584(s);
    target_021a2c1c[2] = I(0x1c614);
    target_021f38f0(s);
    target_021f374c(s);
    target_021f4510(s);
  }
}
