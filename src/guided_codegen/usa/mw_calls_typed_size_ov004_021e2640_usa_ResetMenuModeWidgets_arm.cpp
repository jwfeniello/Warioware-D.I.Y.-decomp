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
struct Control {
  virtual void first();
  virtual void second();
  virtual void reset();
};
extern "C" {
extern Callback target_020bfc00;
extern u8 target_021a2b62;
int target_0202a4fc(u8 *, int, int);
void target_0202a4ec(u8 *, int, int, int);
}

extern "C" void ov004_021e2640_usa_ResetMenuModeWidgets(u8 *s, int mode) {
  switch (mode) {
  case 3:
    ((Control *)(s + 146308))->reset();
    break;
  case 1:
  case 4:
    ((Control *)(s + 146108))->reset();
    ((Control *)(s + 146308))->reset();
    for (int i = 0; i < 15; i++)
      *(Callback *)(s + i * 368 + 0x1868c) = target_020bfc00;
    break;
  case 5:
  case 6:
    ((Control *)(s + 146508))->reset();
    ((Control *)(s + 146708))->reset();
    ((Control *)(s + 146908))->reset();
    break;
  case 8: {
    u8 *save = target_021a2d24;
    ((Control *)(s + 146508))->reset();
    if (target_021a2b62 == 1 &&
        target_0202a4fc(save, 0, target_021a2b76) != 3) {
      target_0202a4ec(save, 0, target_021a2b76, 3);
      save[0x28b08] = 1;
    }
    if (target_021cad24[0xb08])
      target_0202c25c(target_021a2d24);
    break;
  }
  case 9:
    ((Control *)(s + 146508))->reset();
    break;
  }
}
