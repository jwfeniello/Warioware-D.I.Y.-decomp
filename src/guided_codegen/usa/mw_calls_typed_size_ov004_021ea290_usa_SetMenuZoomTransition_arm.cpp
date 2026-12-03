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

struct Display {
  int pad[37];
  int scaleX, b, c, scaleY, x, y;
};

extern "C" void ov004_021ea290_usa_SetMenuZoomTransition(u8 *s, int kind,
                                                         short duration) {
  int *display = target_020c94f4;
  I(0x2c34) = kind;
  T = duration;
  switch (target_021a2b5c) {
  case 0:
    if (kind == 1) {
      display[41] = 128;
      display[42] = 96;
    } else if (kind == 2) {
      display[41] = 60;
      display[42] = 104;
    }
    I(0x2b60) = 68 / duration;
    I(0x2b64) = -8 / duration;
    break;
  case 1:
    if (kind == 1) {
      display[41] = 128;
      display[42] = 96;
    } else if (kind == 2) {
      display[41] = 204;
      display[42] = 104;
    }
    I(0x2b60) = -76 / duration;
    I(0x2b64) = -8 / duration;
    break;
  case 2:
    if (kind == 1) {
      display[41] = 128;
      display[42] = 96;
    } else if (kind == 2) {
      display[41] = 128;
      display[42] = 190;
    }
    I(0x2b60) = 0;
    I(0x2b64) = -94 / duration;
    break;
  }
  switch (kind) {
  case 0:
    break;
  case 1:
    display[37] = 4096;
    display[40] = 4096;
    break;
  case 2:
    display[37] = target_0208f6e8(0x7000);
    display[40] = target_0208f6e8(0x7000);
    break;
  }
  I(0x2b68) = (4096 - target_0208f6e8(0x7000)) / 16;
}
