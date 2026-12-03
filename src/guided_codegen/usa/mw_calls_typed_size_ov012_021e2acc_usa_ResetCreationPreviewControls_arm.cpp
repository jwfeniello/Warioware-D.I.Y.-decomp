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
extern Action target_021ecd00[];
extern Callback target_020bfc00;
extern u8 target_021a2d24[], target_021b5d24[], target_021a5d24[],
    target_021cad24[], target_021a2b66, target_020ca010[];
extern int target_021a2ca8, target_021a2c98;
void target_0202f1a8(u8 *, u8 *, int, int, u8 *),
    target_0200ee5c(u8 *, int, Callback), target_0200f274(u8 *, int),
    target_02012198(u8 *, int, int, int, int), target_02005f8c(u8 *, int);
}
extern "C" {
void target_0202efe4(u8 *, u8 *, int, int),
    target_02037bd4(u8 *, u8 *, int, int, int), target_02011960(u8 *, int, int),
    target_020346e8(u8 *, int), target_0200aa2c(u8 *, int),
    target_021e904c(u8 *), target_021e9d74(u8 *, int),
    target_0200ea20(u8 *, int);
extern u8 target_0219f010[];
}

extern "C" void ov012_021e2acc_usa_ResetCreationPreviewControls(u8 *s, u8 *w) {
  if (w)
    target_02037bd4(s, w, 0, 1, 0);
  target_02011960(s + 0x112e4, 0, 0);
  *(Callback *)(s + 0x11350) = static_cast<Callback>(target_021ecd00[71]);
  *(int *)(s + 0x1e81c) = 0;
  target_0219f010[0xd3] = 0;
  target_020346e8(s + 0x1e838, 0);
  *(int *)(s + 0x1e820) = 0;
  s[0x11558] |= 4;
  target_0200aa2c(s + 0x115f4, 115);
  target_021e904c(s);
  target_021e9d74(s, 0);
  for (int i = 44; i <= 48; ++i)
    target_0200ea20(s + 0x1152c + i * 368, 0);
}
