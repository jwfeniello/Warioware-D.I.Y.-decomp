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
extern u8 target_021a2b71;
void target_0200ef44(u8 *, short, short);
}

extern "C" void ov004_021e634c_usa_PositionMenuListCursor(u8 *s, int top) {
  u8 mode = target_021a2b5d, group = target_021a2b71;
  switch (mode) {
  case 1:
    break;
  case 4:
    if (group == 2 && s[11066] && s[11066] != 9) {
      target_0200ef44(s + 0x19a50, 120, (s[11066] - top) * 32 + 16);
      target_0200ea20(s + 0x19a50, 1);
      return;
    }
    if (group == 1 && s[11065] && s[11065] != 9) {
      target_0200ef44(s + 0x19a50, 120, (s[11065] - top) * 32 + 16);
      target_0200ea20(s + 0x19a50, 1);
      return;
    }
    if (group == 0 && s[11064] && s[11064] != 7) {
      target_0200ef44(s + 0x19a50, 120, (s[11064] - top) * 32 + 16);
      target_0200ea20(s + 0x19a50, 1);
    }
    break;
  }
}
