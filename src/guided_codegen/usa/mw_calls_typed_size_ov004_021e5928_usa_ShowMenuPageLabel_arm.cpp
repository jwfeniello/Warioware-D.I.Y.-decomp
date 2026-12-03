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

extern "C" void ov004_021e5928_usa_ShowMenuPageLabel(u8 *s, int mode, int id) {
  switch (mode) {
  case 5:
    target_0200ea20(s + 136688, 1);
    target_0200ea20(s + 137056, 1);
    target_021e4eb4(s, s + 136688, id + 1, 1, 1);
    break;
  case 6:
    target_0200ea20(s + 138896, 1);
    target_0200ea20(s + 139264, 1);
    target_021e4eb4(s, s + 138896, id + 1, 1, 1);
    break;
  }
  target_021dea48(s + 0x3160, 37, ((int *)(s + 0x25b8))[id]);
  target_021de738(s + 0x3160, 37, 896, ((int *)(s + 0x2638))[id], 6, 12, 20, 5,
                  12, 2, 0, 4, 0, 0);
}
