typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

struct Vec2 {
  s32 x;
  s32 y;
};
struct Receiver { u8 base[56]; };
struct Parent { int entry; };
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();

extern "C" void target_0200c034(void *);
extern "C" void target_0200c05c(void *);
extern "C" void target_0200c084(void *, int);
extern "C" void target_0200c250(void *, int, int);
extern "C" int target_0200c3cc(void *, int);
extern "C" int target_02030f94(int, int);
extern "C" int target_02030d4c(int, int);
extern "C" int target_02030d60(int, int);
extern "C" void target_021e31d0(void *, int);
extern "C" void target_02005be0(void *, int);
extern "C" void target_02005ba4(void *, int);
extern "C" void target_020388fc(void *, void *, int, int, int, int, int, int);
extern "C" void target_02038514(void *, Callback, Callback);
extern "C" void target_02037bd4(void *, int, int, int, int);
extern "C" void target_02038290(void *, int, Callback, Callback, Callback, Callback, Callback);
extern "C" void target_02039864(void *);
extern "C" int target_021cb850;
extern "C" u8 target_021a2760[];
extern "C" u8 target_0220b5e0[];
extern "C" Callback target_020bfc00;
#define CB(o) static_cast<Callback>(((Action *)target_0220b5e0)[(o) / 8])

#define SET(v, o)                                      v.x = I32(target_0220b5e0, o);                       v.y = I32(target_0220b5e0, (o) + 4) - 0x70

#define PLACE(self, s) \
  target_020388fc(self, self + 0x29b0, s, 0x280, 1, 0xb, 0xc, 0x14)

extern "C" void ov019_021e4be0_usa_Function(u8 *self, int arg) {
  u8 str[0x4c];
  target_0200c034(str);
  int *cb = &target_021cb850;
  target_0200c250(str, 2, target_02030f94(*cb, I32(self, 0x2b768)));
  target_021e31d0(self, 1);
  target_02005be0(self + 0x29e0, 0);
  switch (I32(self, 0x2b730)) {
  case 0: {
    int a = target_02030d4c(*cb, I32(self, 0x2b814));
    int b = target_02030d60(*cb, I32(self, 0x2b814));
    if (a != 0 || b != 0) {
      int id = 0x14000a;
      if (a == 0)
        id += 1;
      else if (b != 0)
        id += 2;
      target_0200c084(str, target_0200c3cc(target_021a2760, id));
      PLACE(self, I32(str, 4));
      target_02038514(self, CB(0x408), target_020bfc00);
      target_02005ba4(self + 0x29d8, 3);
    } else {
      target_02037bd4(self, arg, 0, 1, 0);
      target_0200c084(str, target_0200c3cc(target_021a2760, 0x140009));
      PLACE(self, I32(str, 4));
      target_02038290(self, 0, CB(0x400), CB(0x3f8), target_020bfc00, target_020bfc00, target_020bfc00);
    }
    break;
  }
  case 1: {
    target_02037bd4(self, arg, 0, 1, 0);
    PLACE(self, target_0200c3cc(target_021a2760, I32(self, 0x2b76c) + 0x140003));
    target_02038290(self, 0, CB(0x3f0), CB(0x850), target_020bfc00, target_020bfc00, target_020bfc00);
    break;
  }
  case 0xd: {
    target_02037bd4(self, arg, 0, 1, 0);
    if (I32(self, 0x2b808) < 6)
      PLACE(self, target_0200c3cc(target_021a2760, 0x140002));
    else
      PLACE(self, target_0200c3cc(target_021a2760, 0x140001));
    target_02038290(self, 0, CB(0x848), CB(0x830), target_020bfc00, target_020bfc00, target_020bfc00);
    break;
  }
  case 0x40: {
    target_02037bd4(self, arg, 0, 1, 0);
    PLACE(self, target_0200c3cc(target_021a2760, I32(self, 0x2b76c) + 0x14000e));
    target_02038290(self, 0, CB(0x828), CB(0x810), target_020bfc00, target_020bfc00, target_020bfc00);
    break;
  }
  case 0x41: {
    target_02037bd4(self, arg, 0, 1, 0);
    PLACE(self, target_0200c3cc(target_021a2760, 0x14000d));
    target_02038290(self, 0, CB(0x3c0), CB(0x3b8), target_020bfc00, target_020bfc00, target_020bfc00);
    break;
  }
  }
  target_02039864(self);
  target_02005be0(self + 0x29e0, 0);
  target_0200c05c(str);
}
