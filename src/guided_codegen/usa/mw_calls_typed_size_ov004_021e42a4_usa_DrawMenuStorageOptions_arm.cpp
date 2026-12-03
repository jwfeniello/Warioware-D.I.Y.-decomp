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
void target_0200906c(u8 *, int, int, int, int, u8 *, int, int),
    target_021ded94(u8 *, int, int);
}

extern "C" void ov004_021e42a4_usa_DrawMenuStorageOptions(u8 *s, int selected) {
  u8 *banks = target_021a0ad0;
  u8 *save = target_021a2d24;
  switch (selected) {
  case 0:
    if (save[0x2b23]) {
      target_0200906c(banks + 60, 5, 6, 9, 10, s + 11424, 9, 0);
      target_0200906c(banks + 60, 18, 6, 9, 10, s + 11424, 0, 0);
      target_0200906c(banks + 60, 12, 18, 8, 4, s + 11424, 0, 10);
    } else {
      target_0200906c(banks + 60, 5, 6, 9, 10, s + 11404, 9, 0);
      target_0200906c(banks + 60, 18, 6, 9, 10, s + 11404, 0, 0);
    }
    target_021ded94(s + 69688, 4, 8);
    break;
  case 1:
    if (save[0x2b23]) {
      target_0200906c(banks + 60, 5, 6, 9, 10, s + 11424, 0, 0);
      target_0200906c(banks + 60, 18, 6, 9, 10, s + 11424, 9, 0);
      target_0200906c(banks + 60, 12, 18, 8, 4, s + 11424, 0, 10);
    } else {
      target_0200906c(banks + 60, 5, 6, 9, 10, s + 11404, 0, 0);
      target_0200906c(banks + 60, 18, 6, 9, 10, s + 11404, 9, 0);
    }
    target_021ded94(s + 70068, 4, 8);
    break;
  case 2:
    target_0200906c(banks + 60, 5, 6, 9, 10, s + 11424, 0, 0);
    target_0200906c(banks + 60, 18, 6, 9, 10, s + 11424, 0, 0);
    target_0200906c(banks + 60, 12, 18, 8, 4, s + 11424, 8, 10);
    break;
  }
}
