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
extern "C" {
extern Action target_0220a244[];
extern u8 target_021a2b75, target_021a2b6b, *target_021a2bf8, *target_021a2c1c,
    target_021a5d24[];
extern int target_021a2be4, target_021a2bf4, target_021a2c9c, target_021a2bfc,
    target_021a2c20, target_021a2c08;
void target_02012198(u8 *, int, int, int, int), target_021f4430(u8 *, int),
    target_020956d8(u8 *, u8 *, int), target_02031e70(u8 *, u8 *, int, int),
    target_02031ebc(u8 *), target_0200f274(u8 *, int);
}

extern "C" void ov018_021eff44_usa_ConfirmSoundEditorSaveRoute(u8 *s) {
  if (target_021a2b75) {
    target_02012198(s + 0x1bc84, 2, 16, 1, 1);
    *(Binding *)(s + 0x1bd38) = static_cast<Binding>(target_0220a244[59]);
    s[0xa854] &= ~128;
    target_021f4430(s, 16);
    target_021a2be4 = target_021a2bf4;
    return;
  }
  if (s[0x1c9e4]) {
    target_02012198(s + 0x1bc84, 2, 16, 1, 1);
    *(Binding *)(s + 0x1bd38) = static_cast<Binding>(target_0220a244[13]);
    s[0xa854] &= ~128;
    target_021f4430(s, 16);
    target_021a2c9c = target_021a2bf4;
    return;
  }
  target_020956d8(target_021a2bf8, s + 0x1c9e8, 0x19e7);
  s[0x209e8] = 1;
  target_02031e70(target_021a2bf8, target_021a2c1c, target_021a2bf4,
                  target_021a2bfc);
  target_021a2c20 = target_021a2c08;
  target_021a2c1c = target_021a2bf8;
  target_021a2b6b = 0;
  target_02031ebc(target_021a5d24);
  target_0200f274(s + 56, 32);
  *(Binding *)(s + 0xec) = static_cast<Binding>(target_0220a244[27]);
  target_02012198(s + 0x1bc84, 2, 16, 1, 1);
}
