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
struct Palette {
  int id;
  unsigned short *colors;
  int other;
};
extern "C" {
extern Palette target_021a0a6c[];
void target_02037bd4(u8 *, u8 *, int, int, int),
    target_02011960(u8 *, int, int), target_021e42c0(u8 *, u8 *),
    target_02037d3c(u8 *, u8 *, int), target_01ff9d5c(u8 *),
    target_02033068(u8 *), target_021e9c3c(u8 *), target_0200f274(u8 *, int),
    target_0208c240(int, int);
int target_02007eb0(int);
}

extern "C" void ov019_021e40ac_usa_CloseEditorPreview(u8 *s, u8 *w) {
  if (w)
    target_02037bd4(s, w, 0, 1, 0);
  if (!s[0x2b9c1]) {
    target_02011960(s + 0x5830, 0, 0);
    target_021e42c0(s, 0);
  }
  if (w)
    target_02037d3c(s, w, 0);
  target_01ff9d5c(s + 0x2b99c);
  for (int i = 0; i < 15; ++i)
    target_02033068(s + 0x5db98 + i * 280);
  for (int i = 0; i < 16; ++i)
    target_021a0a6c[target_02007eb0(20)].colors[i + 16] = 0;
  target_0200ea20(s + 0x7bc8, 0);
  target_0200ea20(s + 0x6d28, 0);
  target_021e9c3c(s);
  s[0x58] |= 128;
  target_0200f274(s + 56, 16);
  *(Callback *)(s + 0xec) = static_cast<Callback>(target_0220b5e0[131]);
  for (int i = 0; i < 4; ++i)
    target_0208c240(i + 11, 0);
  target_0208c240(15, 0);
  target_02039d3c(s);
}
