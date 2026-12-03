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
struct State {
  u8 active : 1, other : 7;
};

extern "C" void ov002_021dfe30_usa_UpdateMenuPageScroll(u8 *s) {
  target_02038cf0(s);
  if (s[0x2ea1c])
    target_021ec888(s);
  target_020437b0(s + 0x23e8);
  ((View *)(s + 56))->update(*(int *)(s + (*(int **)s)[-3] + 28));
  target_020378f8(s, 16, *(int *)(s + (*(int **)s)[-3] + 28));
  if (*(int *)(s + 0x2324))
    target_02038d04(s);
  if (!target_02034e88(target_021cc990) && !((State *)(s + 0x1792c))->active)
    target_0200ea20(s + 0x17a70, ((Flags *)(s + 0x24b4))->focus);
  if ((*(int *)(s + 0x2dc7c)) == (*(int *)(s + 0x2dc78)))
    return;
  (*(int *)(s + 0x2dc7c)) += (*(int *)(s + 0x2dc80));
  target_021eb3fc(s);
  if (((*(int *)(s + 0x2dc80)) > 0 &&
       (*(int *)(s + 0x2dc7c)) >= (*(int *)(s + 0x2dc78))) ||
      ((*(int *)(s + 0x2dc80)) < 0 &&
       (*(int *)(s + 0x2dc7c)) <= (*(int *)(s + 0x2dc78)))) {
    (*(int *)(s + 0x2dc7c)) = (*(int *)(s + 0x2dc78));
    target_021eb3c0(s);
  }
}
