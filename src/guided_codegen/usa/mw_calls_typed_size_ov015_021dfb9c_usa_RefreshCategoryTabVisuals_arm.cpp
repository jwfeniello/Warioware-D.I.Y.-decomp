typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
struct SpriteAttr {
  unsigned short low : 10, mode : 2, high : 4;
};
struct Tab {
  u8 data[372];
};
extern "C" {
extern Action target_021e3040[];
extern int target_021a2c30;
extern u8 target_021a0ad0[], target_021a2760[];
void target_02008fac(u8 *, int, u8 *), target_0200ea20(u8 *, int),
    target_021e1954(u8 *), target_0200ee5c(u8 *, int, Binding),
    target_02017330(u8 *);
u8 *target_0200c3cc(u8 *, int);
}

extern "C" void ov015_021dfb9c_usa_RefreshCategoryTabVisuals(u8 *s) {
  target_021a2c30 = *(short *)(s + 0x1268a);
  for (int i = 0; i < 2; ++i) {
    int mode;
    if (i != target_021a2c30)
      mode = 1;
    else
      mode = 0;
    ((SpriteAttr *)(((u8 *)((Tab *)(s + 0x1269c))[i].data) + 0x164))->mode =
        (u8)mode;
  }
  target_02008fac(target_021a0ad0, 0, s + 0x12570 + target_021a2c30 * 20);
  switch (target_021a2c30) {
  case 0:
    target_0200ea20(s + 0x13e24, 1);
    target_0200ea20(s + 0x1576c, 0);
    *(u8 **)(s + 0x2324) = target_0200c3cc(target_021a2760, 3473408);
    target_021e1954(s);
    break;
  case 1:
    target_0200ea20(s + 0x13e24, 0);
    target_0200ea20(s + 0x1576c, 1);
    *(u8 **)(s + 0x2324) = target_0200c3cc(target_021a2760, 3473409);
    target_021e1954(s);
    break;
  }
  target_0200ee5c(s + 0x133d4, 0, static_cast<Binding>(target_021e3040[2]));
  target_02017330(s + 0x22e4);
  s[0x2334] = 1;
}
