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
extern Callback target_020bfc00;
extern short target_020c0b5a, target_021a2b7e;
int target_0202a29c(u8 *, int), target_0202a328(u8 *), target_02029f7c(u8 *),
    target_021e3e34(u8 *), target_0202a0d0(u8 *), target_0202a260(u8 *);
void target_021e375c(u8 *), target_0202a224(u8 *), target_021e37e4(u8 *),
    target_02045e50(u8 *), target_020463c0(u8 *, int, int, int);
}
#define MSG (*(int *)(s + 0x2b50))
#define STATE (*(int *)(s + 0x2c38))
#define FLAGS (*(int *)(save + 0x2b2c))

extern "C" void ov004_021e3b8c_usa_CheckMenuStorageNotifications(u8 *s,
                                                                 int mode) {
  u8 *save = target_021a2d24;
  switch (mode) {
  case 0:
    if (s[0x2b48]) {
      if (!(FLAGS & 0x10000))
        MSG = 1;
      else if (!target_0202a4b4(save, 1, 0) &&
               (unsigned)target_0202a4b4(save, 0, 0) >= 7)
        MSG = 2;
      else if (!target_0202a4b4(save, 2, 0) &&
               (unsigned)target_0202a4b4(save, 1, 0) >= 2)
        MSG = 3;
    }
    break;
  case 2:
    if (target_0202a29c(save, 0))
      MSG = 4;
    else if (target_0202a29c(save, 1))
      MSG = 6;
    else if (target_0202a29c(save, 2))
      MSG = 7;
    else if (target_0202a328(save))
      MSG = 8;
    if (STATE == 2)
      MSG = 5;
    STATE = 0;
    break;
  case 1:
    if (target_02029f7c(save)) {
      short index = target_021e3e34(s) * 4;
      target_020c0b5a = index;
      target_021a2b7e = index;
      MSG = 9;
      target_021e375c(s);
    } else if (!(FLAGS & 512))
      target_0202a224(save);
    break;
  case 5:
    if (target_0202a0d0(save)) {
      MSG = 10;
      target_021e37e4(s);
    } else if (!(FLAGS & 1024) && target_0202a260(save))
      MSG = 11;
    break;
  }
  if (!MSG)
    return;
  target_02045e50(s + 0x3bb8);
  *(Parent **)(s + 0x3c10) = (Parent *)(Scene *)s;
  *(Callback *)(s + 0x3c6c) = target_020bfc00;
  s[0x3c80] &= ~4;
  target_020463c0(s + 0x3bb8, 1, 16, -1);
  s[0x58] |= 128;
}
