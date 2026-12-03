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
extern Action target_0220b5e0[];
extern u8 target_01ffe200[];
int target_02206510(u8 *, int, int, int), target_01ff8024(u8 *);
void target_0200f144(u8 *, u8 *, int, int), target_0200ea20(u8 *, int),
    target_021f908c(u8 *), target_02005ba4(u8 *, int), target_02039d3c(u8 *);
}
#define I(n) (*(int *)(s + (n)))

extern "C" void ov019_021e90f0_usa_ApplyEditorSelectionMode(u8 *s, u8 *w) {
  if (target_02206510(s, I(0x2b768), I(0x2b76c), I(0x2b808)))
    return;
  I(0x2b820) = w[188];
  target_0200f144(s + 0x21150, w, 8, 4);
  switch (I(0x2b730)) {
  case 40:
  case 55:
    I(0xf37c) = 0;
    target_0200ea20(s + 0xf370, 0);
    *(Callback *)(s + 0xf3cc) = static_cast<Callback>(target_0220b5e0[95]);
    break;
  case 52:
    *(short *)(s + I(0x2b768) * 0x2a14 + 0x2ba30) =
        target_01ff8024(target_01ffe200);
    *(int *)(s + I(0x2b768) * 0x2a14 + 0x2ba08) = I(0x2b820);
    target_021f908c(s);
    break;
  }
  target_02005ba4(s + 0x29d8, 14);
  target_02039d3c(s);
}
