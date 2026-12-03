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
extern "C" {
extern u8 target_021a2760[], target_020ca010[];
extern Callback target_020bfc00;
int target_0202966c(u8 *, int), target_0200c3cc(u8 *, int);
void target_020388fc(u8 *, u8 *, int, int, int, int, int, int),
    target_02038514(u8 *, Callback, Callback), target_02005f8c(u8 *, int);
}
extern "C" {
extern u8 target_021a2b62;
void target_02038290(u8 *, int, Callback, Callback, Callback, Callback,
                     Callback),
    target_02005f30(u8 *, int);
}
#define ACTION(i) static_cast<Callback>(target_021eb480[i])

extern "C" void ov004_021e98b8_usa_AdvanceTimedMenuSequence(u8 *s) {
  u8 *banks = target_021a0ad0;
  u8 frame = 1;
  if (!s[0x2b4b])
    frame = *(int *)(s + ((int *)*(u8 **)s)[-3] + 32) - *(int *)(s + 0x2b44);
  if (frame == 255)
    s[0x2b4b] = 1;
  int tick = frame % 30;
  if (tick == 0) {
    target_02008fac(banks + 80, 0, s + 0x2fc0);
    target_02008fac(banks, 0, s + 0x304c);
  } else if (tick == 15) {
    target_02008fac(banks + 80, 0, s + 0x2fd4);
    target_02008fac(banks, 0, s + 0x3060);
  }
  switch (frame) {
  case 23:
    target_02012198(s + 0x239e0, 2, 8, 1, 1);
    *(Callback *)(s + 0x23a94) = ACTION(17);
    target_02005f8c(target_020ca010, 16);
    return;
  case 54:
    target_02012198(s + 0x239e0, 2, 8, 1, 1);
    *(Callback *)(s + 0x23a94) = ACTION(26);
    target_02005f8c(target_020ca010, 16);
    return;
  case 100:
    target_02012198(s + 0x239e0, 2, 8, 1, 1);
    *(Callback *)(s + 0x23a94) = ACTION(7);
    target_02005f8c(target_020ca010, 16);
    return;
  case 213:
    if (target_021a2b62 == 1) {
      s[0x23a9c] = 9;
      target_02012198(s + 0x239e0, 2, 16, 1, 1);
      *(Callback *)(s + 0x23a94) = ACTION(134);
      target_02005f8c(target_020ca010, 16);
      return;
    }
    target_020388fc(s, s + 0x30c4, target_0200c3cc(target_021a2760, 0x800e2),
                    0x240, 1, 11, 12, 20);
    target_02038290(s, 0, ACTION(130), ACTION(95), target_020bfc00,
                    target_020bfc00, target_020bfc00);
    target_02005f8c(target_020ca010, 16);
    target_02005f30(target_020ca010, 350);
    return;
  }
}
