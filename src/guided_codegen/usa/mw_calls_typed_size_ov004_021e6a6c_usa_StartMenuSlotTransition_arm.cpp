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
void target_021de738(u8 *, int, int, int, int, int, int, int, int, int, int,
                     int, int, int),
    target_021deb3c(u8 *, int, u8 *, int, int, int);
extern const int target_021ea6fc[];
}
extern "C" {
extern u8 target_021a2b62, target_021a2b5c, target_021a2cd4[],
    target_020ca010[];
int target_0202a4d8(u8 *, int, int), target_0202a448(u8 *, int, int),
    target_0202a29c(u8 *, int), target_0202a328(u8 *);
void target_021dfe7c(u8 *), target_021e612c(u8 *, int),
    target_02005f8c(u8 *, int);
}

extern "C" void ov004_021e6a6c_usa_StartMenuSlotTransition(u8 *s, u8 *w) {
  signed char next = 0;
  u8 mode = target_021a2b5c;
  target_02037bd4(s, w, 0, 1, 0);
  switch (mode) {
  case 2:
    next = 5;
    break;
  case 0:
    next = 2;
    break;
  case 1:
    next = 1;
    break;
  }
  s[0x23a9c] = next;
  target_02037bd4(s, w, 0, 1, 0);
  target_021e612c(s, 1);
  target_02012198(s + 0x239e0, 2, 16, 1, 1);
  *(Callback *)(s + 0x23a94) = static_cast<Callback>(target_021eb480[94]);
  target_02005f8c(target_020ca010, 16);
}
