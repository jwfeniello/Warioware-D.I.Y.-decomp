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
struct Flags {
  u8 low : 3, focus : 1, rest : 4;
};
struct View {
  virtual void a();
  virtual void b();
  virtual void c();
  virtual void update(int);
};
extern "C" {
extern u8 target_021cc990[], target_020c94f4[], target_021a0b0c[];
extern int target_021a2bdc, target_021a2c04, target_020c0b64;
extern Action target_021ef7c0[];
int target_02034e88(u8 *);
void target_02038cf0(u8 *), target_021ec888(u8 *), target_020437b0(u8 *),
    target_020378f8(u8 *, int, int), target_02038d04(u8 *),
    target_0200ea20(u8 *, int), target_021eb3fc(u8 *), target_021eb3c0(u8 *),
    target_021eb1ec(u8 *, int, int), target_01ff87fc(u8 *, int, int, int, int),
    target_02008fac(u8 *, int, u8 *), target_0200d814(u8 *),
    target_0200d75c(u8 *, int, int, short, short, int),
    target_020116a4(u8 *, int), target_02037bd4(u8 *, u8 *, int, int, int),
    target_021e647c(u8 *, int, int);
}

extern "C" void ov002_021e1e38_usa_SlideToAdjacentMenuPage(u8 *s, u8 *button) {
  u8 *display = target_020c94f4;
  short dx = 0, dy = 0;
  int page = target_021a2bdc;
  switch (button[188] - 7) {
  case 0:
    dy = -192;
    page -= 2;
    break;
  case 1:
    dy = 192;
    page += 2;
    break;
  case 2:
    dx = -256;
    --page;
    break;
  case 3:
    dx = 256;
    ++page;
    break;
  }
  if (page < 0 || page >= 4)
    return;
  target_021eb1ec(s, 0, 0);
  target_021a2bdc = page;
  target_020c0b64 = page == 3 ? 3 : 2;
  if (page < 3)
    target_021a2c04 = page;
  else
    target_021a2c04 = 0;
  *(int *)(display + 0x8c) = 0;
  *(int *)(display + 0x90) = 0;
  *(int *)(display + 0xac) = -dx;
  *(int *)(display + 0xb0) = -dy;
  target_01ff87fc(s + 0x2598 + target_021a2bdc * 40, 23, 0, 0, 0x4000);
  target_02008fac(target_021a0b0c, 0, s + 0x26b0 + target_021a2bdc * 20);
  *(short *)(s + 0x17fac) = 0;
  *(short *)(s + 0x17fae) = 0;
  target_0200d814(s + 0x17fbc);
  target_0200d75c(s + 0x17fbc, 0, -1, dx, dy, 1);
  target_0200d75c(s + 0x17fbc, 9, -1, -dx / 8, -dy / 8, 0);
  s[0x18054] = button[188];
  *(Binding *)(s + 0x17ff4) = static_cast<Binding>(target_021ef7c0[13]);
  *(Binding *)(s + 0x1804c) = static_cast<Binding>(target_021ef7c0[130]);
  target_0200ea20(s + 0x642c, 0);
  target_020116a4(s + 0x4c54, 0);
  target_0200ea20(s + 0x62bc, 1);
  target_0200ea20(button, 1);
  target_02037bd4(s, button, 0, 1, 0);
  s[88] |= 128;
  target_021e647c(s, target_020c0b64, 0);
}
