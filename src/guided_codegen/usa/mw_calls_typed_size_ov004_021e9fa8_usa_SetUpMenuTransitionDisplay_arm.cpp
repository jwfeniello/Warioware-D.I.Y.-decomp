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

extern "C" void ov004_021e9fa8_usa_SetUpMenuTransitionDisplay(u8 *s) {
  target_0200136c(target_021f0db8);
  target_0203b2e8(s + 0x3fa8);
  target_02007a58(target_021a0a6c + 12 * target_02007eb0(20), target_021f0e5c,
                  0);
  target_020088e0(20, target_021f0e84, 0, 1);
  target_02008fac(target_021a0ad0, 0, s + 0x2d18);
  target_020116a4(s + 0xfa40, 1);
  target_0200ea20(s + 0x15830, 0);
  target_021e27e0(s, target_021a2b73);
  target_02012198(s + 0x239e0, 1, 16, 1, 1);
  *(Callback *)(s + 0x23a94) = static_cast<Callback>(target_021eb480[121]);
}
