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
extern u8 target_021a2760[], target_020ca010[];
extern Callback target_020bfc00;
int target_0202966c(u8 *, int), target_0200c3cc(u8 *, int);
void target_020388fc(u8 *, u8 *, int, int, int, int, int, int),
    target_02038514(u8 *, Callback, Callback), target_02005f8c(u8 *, int);
}
extern "C" {
extern u8 target_021a2b71;
void target_021ea188(u8 *, int), target_021ea1f0(u8 *, int),
    target_0200ef44(u8 *, short, short),
    target_0200f084(u8 *, short, short, int, int), target_021e5214(u8 *, int);
}
#define I(o) (*(int *)(s + (o)))
#define S(o) (*(short *)(s + (o)))
#define U(o) (*(unsigned short *)(s + (o)))

extern "C" void ov004_021e8618_usa_AdvanceMenuListScroll(u8 *s, u8 *w) {
  u8 mode = target_021a2b5d;
  for (int i = 0; i < U(0x2b6c); ++i) {
    switch (I(0x2b54)) {
    case 0:
      break;
    case 1:
      target_021ea188(s, mode);
      S(0x198f6) -= 32;
      S(0x19a66) -= 32;
      break;
    case 2:
      target_021ea1f0(s, mode);
      S(0x198f6) += 32;
      S(0x19a66) += 32;
      break;
    }
  }
  U(0x2b6c) = 1;
  I(0x2b54) = 3;
  target_0200ef44(w, 0, -4);
  switch (mode) {
  case 1:
    target_021e4764(s, target_021ea4b8(s, mode));
    break;
  case 4:
    target_021e5214(s, target_021ea4b8(s, mode));
    break;
  }
  if (S(0x2b6e) > 0) {
    if (target_021ea4b8(s, mode) != 0) {
      I(0x2b54) = 2;
      target_0200f084(s + 0x23abc, 0, 28, 3, 1);
    }
    --S(0x2b6e);
  } else if (S(0x2b6e) < 0) {
    if (s[0x2b3f] != target_021ea4b8(s, mode)) {
      I(0x2b54) = 1;
      target_0200f084(s + 0x23abc, 0, -36, 3, 1);
    }
    ++S(0x2b6e);
  }
}
