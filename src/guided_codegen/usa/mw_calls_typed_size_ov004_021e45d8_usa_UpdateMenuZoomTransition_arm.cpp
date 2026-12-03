typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
extern "C" {
extern Action target_021eb480[];
extern u8 target_021f0db8[], target_021a0a6c[], target_021f0e5c[],
    target_021f0e84[], target_021a0ad0[], target_021a2b73, target_021a2b5d,
    target_021a2d24[], target_021cad24[];
void target_0200136c(u8 *), target_0203b2e8(u8 *),
    target_02007a58(u8 *, u8 *, int), target_020088e0(int, u8 *, int, int),
    target_02008fac(u8 *, int, u8 *), target_020116a4(u8 *, int),
    target_0200ea20(u8 *, int), target_021e27e0(u8 *, int),
    target_02012198(u8 *, int, int, int, int), target_0202c25c(u8 *),
    target_021e4cbc(u8 *, int);
int target_02007eb0(int), target_0202a4b4(u8 *, int, int);
}
extern "C" {
extern u8 target_020c97d8[], target_021a5d24[], target_021a4d24[];
extern short target_021a2b76;
extern int target_021a2c24;
void target_02002298(u8 *, int), target_0202be60(u8 *, u8 *, int, int, int),
    target_02005ba4(u8 *, int), target_02037bd4(u8 *, u8 *, int, int, int),
    target_0200f144(u8 *, u8 *, int, int), target_021e5a4c(u8 *, int, int),
    target_0202a434(u8 *, int, int, int), target_021e4764(u8 *, int);
short target_021ea560(u8 *, int), target_021ea4b8(u8 *, int),
    target_021e7c00(u8 *);
}
extern "C" {
extern u8 target_021a2b5c;
extern int target_020c94f4[];
int target_0208f6e8(int);
void target_021ea290(u8 *, int, short);
}
#define I(off) (*(int *)(s + (off)))
#define T (*(short *)(s + 0x2c3c))

extern "C" void ov004_021e45d8_usa_UpdateMenuZoomTransition(u8 *s) {
  if (T > 0) {
    int *display = target_020c94f4;
    switch (I(0x2c34)) {
    case 1:
      display[37] -= I(11112);
      display[40] -= I(11112);
      display[41] -= I(11104);
      display[42] -= I(11108);
      break;
    case 2:
      display[37] += I(11112);
      display[40] += I(11112);
      display[41] += I(11104);
      display[42] += I(11108);
      break;
    }
    --T;
    return;
  }
  if (!I(0x2c34))
    return;
  int *display = target_020c94f4;
  int scale = 0;
  switch (I(0x2c34)) {
  case 1:
    scale = target_0208f6e8(0x7000);
    break;
  case 2:
    display[41] = 128;
    display[42] = 96;
    scale = 4096;
    target_020116a4(s + 0xf6e0, 1);
    target_0200ea20(s + 0x10d58, 1);
    if (target_021a4d24[0xb23])
      target_0200ea20(s + 0x10ec8, 1);
    break;
  }
  display[37] = scale;
  display[38] = 0;
  display[39] = 0;
  display[40] = scale;
  target_021ea290(s, 0, 0);
}
