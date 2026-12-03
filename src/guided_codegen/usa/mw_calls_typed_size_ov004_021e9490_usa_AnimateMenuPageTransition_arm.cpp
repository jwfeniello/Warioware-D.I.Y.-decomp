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
extern "C" {
void target_0200f084(u8 *, short, short, int, int),
    target_021e5928(u8 *, int, int);
}
#define FRAME (*(signed char *)(s + 0x2b42))

extern "C" void ov004_021e9490_usa_AnimateMenuPageTransition(u8 *s) {
  int phase = FRAME;
  if (target_021a2b5d == 6) {
    int start = *(int *)(s + 0x2b44);
    if (start) {
      int time = *(int *)(s + ((int *)*(u8 **)s)[-3] + 32) - start;
      if (time == 20) {
        FRAME = 1;
        target_0200f084(s + 0x23d14, 0, 0, 20, 4);
        target_0200f084(s + 0x23ddc, 0, 0, 20, 4);
        target_02005f30(target_020ca010, 343);
      } else if (time == 80) {
        target_02012198(s + 0x239e0, 2, 16, 1, 1);
        *(Callback *)(s + 0x23a94) = ACTION(149);
        target_02005f8c(target_020ca010, 16);
      }
    }
  }
  if (phase) {
    u8 *banks = target_021a0ad0;
    if (phase < 0)
      phase = -phase;
    switch (phase) {
    case 1:
      target_02008fac(banks + 100, 0, s + 11864);
      target_0200ea20(s + 136688, 0);
      target_0200ea20(s + 137056, 0);
      target_0200ea20(s + 138896, 0);
      target_0200ea20(s + 139264, 0);
      break;
    case 3:
      target_02008fac(banks + 100, 0, s + 11884);
      break;
    case 5:
      target_02008fac(banks + 100, 0, s + 11904);
      break;
    case 7:
      target_02008fac(banks + 100, 0, s + 11924);
      break;
    case 9:
      target_02008fac(banks + 100, 0, s + 11944);
      break;
    case 11:
      target_02008fac(banks + 100, 0, s + 11964);
      break;
    case 13:
      target_02008fac(banks + 100, 0, s + 11984);
      break;
    case 15:
      target_02008fac(banks + 100, 0, s + 12004);
      break;
    case 17:
      target_02008fac(banks + 100, 0, s + 12024);
      target_0200ea20(s + 136688, 0);
      target_0200ea20(s + 137056, 0);
      target_0200ea20(s + 138896, 0);
      target_0200ea20(s + 139264, 0);
      break;
    case 19:
      switch (target_021a2b5d) {
      case 5:
        target_02008fac(banks + 100, 0, s + 0x2f0c);
        target_021e5928(s, 5, target_021a2b76);
        break;
      case 6:
        target_02008fac(banks + 100, 0, s + 0x2f20);
        break;
      }
      break;
    }
    ++FRAME;
    if (FRAME > 20)
      FRAME = 0;
  }
}
