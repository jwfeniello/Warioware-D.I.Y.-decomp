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
struct Widget {
  u8 bytes[368];
};
extern "C" {
extern Action target_0220b5e0[];
extern u8 target_021a0ad0[], target_021a0b0c[];
void target_02037bd4(u8 *, u8 *, int, int, int), target_01ff8364(u8 *),
    target_021fcaf0(u8 *), target_0200ea20(u8 *, int),
    target_0200f084(u8 *, int, int, int, int), target_0200ee2c(u8 *, int),
    target_02008e20(u8 *, int);
}

extern "C" void ov019_021e872c_usa_ResetEditorToolbarSelection(u8 *s,
                                                               u8 *selected) {
  target_02037bd4(s, selected, 0, 1, 0);
  for (int i = 0; i < 15; ++i)
    target_01ff8364(s + 0x25f0 + i * 40);
  target_021fcaf0(s);
  *(int *)(s + 0x2b768) = -1;
  *(int *)(s + 0x2b814) = -1;
  s[0x58] |= 128;
  target_0200ea20(s + 0x21678, 0);
  target_0200f084(s + 0x21678, 0, 0, 8, 4);
  *(Binding *)(s + 0x2172c) = static_cast<Binding>(target_0220b5e0[100]);
  target_0200ea20(s + 0x22f28, 0);
  target_0200ee2c(s + 0xc84, 0);
  if (selected == s + 0x5308)
    target_0200ee2c(s + 0x5478, 0);
  else
    target_0200ee2c(s + 0x5308, 0);
  target_0200ee2c(s + 0x2ac8, 1);
  target_0200ee2c(s + 0x2c38, 1);
  target_0200ee2c(s + 0x3088, 1);
  target_0200ee2c(s + 0x31f8, 1);
  target_0200ee2c(s + 0x2f18, 0);
  target_0200ee2c(s + 0x4bd8, 1);
  target_0200ee2c(s + 0x4d48, 1);
  target_0200ee2c(s + 0x4eb8, 1);
  target_0200ee2c(s + 0x55e8, 1);
  target_02008e20(target_021a0ad0, 0);
  target_02008e20(target_021a0b0c, 0);
}
