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
extern int target_021ea77c[];
}
extern "C" {
extern u8 target_021a2b62, target_021f0fb4[], target_021f1094[],
    target_020ca010[];
extern Callback target_020bfc00;
void target_02005f30(u8 *, int), target_021e4eb4(u8 *, u8 *, int, int, int),
    target_021dea48(u8 *, int, int);
}
struct Bank {
  u8 bytes[20];
};

extern "C" void ov004_021e8964_usa_LoadMenuTransitionScreen(u8 *s) {
  target_0200136c(target_021f0db8);
  u8 *banks = (u8 *)(target_021a0ad0);
  if (target_021a2b62 == 1) {
    target_020088e0(37, target_021f0fb4, 0, 1);
    target_020088e0(22, target_021f0fb4, 0, 1);
    target_02008fac((u8 *)(banks + 100), 0, s + 0x2f98);
    target_02008fac((u8 *)(banks + 40), 0, s + 0x3024);
    target_02005f30(target_020ca010, 347);
  } else {
    target_020088e0(37, target_021f1094, 0, 1);
    target_020088e0(22, target_021f1094, 0, 1);
    target_02008fac((u8 *)(banks + 100), 0, s + 0x2fac);
    target_02008fac((u8 *)(banks + 40), 0, s + 0x3038);
    target_02005f30(target_020ca010, 348);
  }
  target_02012198(s + 0x239e0, 1, 12, 1, 0);
  *(Callback *)(s + 0x23a94) = target_020bfc00;
}
