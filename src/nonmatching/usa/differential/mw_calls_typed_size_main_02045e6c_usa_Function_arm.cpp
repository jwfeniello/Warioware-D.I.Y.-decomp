typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
#define SCALE(k, v) ((u16)((s32)((k) * (v)) / 4096))
#define SET_POS(g, o) target_02046298(obj, (g) + (o), (g) + (o) + 4, (g) + (o) + 8, (g) + (o) + 12)

typedef void (*Handler)(void *, void *);

extern "C" {
extern u8 target_020c94f4[];
void target_0200df2c(void *);
int target_0200c4b8(s32, int, int, int, int);
void target_020468f8(void *, int);
int target_0200eed4(void *);
int target_0200eeec(void *);
void target_0204656c(void *, int, int, u32, u32, u32);
void target_02046620(void *, int, int, u32);
void target_0204668c(void *, int, int, u32, u32);
void target_02046700(void *, int, int, u32, u32);
void target_0200ea20(void *, int);
void target_0204647c(void *);
void target_02046298(void *, void *, void *, void *, void *);

void main_02045e6c_usa_Function(u8 *obj) {
  target_0200df2c(obj);
  u8 *g = target_020c94f4;
  g[0x258] = 0;
  S32(g, 0x25c) = 0;
  S32(g, 0x260) = 0;
  S32(g, 0x264) = 0;
  g[0x259] = 1;
  if (!(U8(obj, 0x20) & 8))
    return;
  if (!(U8(obj, 0x40) & 1))
    return;
  if (U8(obj, 0xc9) != 0) {
    int v = U8(obj, 0xcb) + 1;
    while (v > 1)
      v -= 2;
    while (v < 0)
      v += 2;
    U8(obj, 0xcb) = v;
    int t = 0x1000;
    switch (U8(obj, 0xc9)) {
    case 1:
      t = target_0200c4b8(S32(obj, 0xc), 0, S16(obj, 0xce) << 12, 0x1000, 0);
      break;
    case 2:
      t = target_0200c4b8(S32(obj, 0xc), 0, S16(obj, 0xce) << 12, 0, 0x1000);
      break;
    }
    target_020468f8(obj, -((0x1000 - t) * 8) / 4096);
    int k = t * -(1 - S16(obj, 0xd0)) + 0x1000;
    if (U8(obj, 0xc8) & 4) {
      switch (U8(obj, 0xca)) {
      case 0: {
        int a = target_0200eed4(obj);
        int b = target_0200eeec(obj);
        target_0204656c(obj, a, b, SCALE(k, U16(obj, 0x1a)), SCALE(k, U16(obj, 0x1c)),
                        SCALE(k, U16(obj, 0xcc)));
        break;
      }
      case 1: {
        int a = target_0200eed4(obj);
        int b = target_0200eeec(obj);
        target_02046620(obj, a, b, SCALE(k, U16(obj, 0xcc)));
        break;
      }
      case 2: {
        int a = target_0200eed4(obj);
        int b = target_0200eeec(obj);
        target_0204668c(obj, a, b, SCALE(k, U16(obj, 0x1a)), SCALE(k, U16(obj, 0x1c)));
        break;
      }
      case 3: {
        int a = target_0200eed4(obj);
        int b = target_0200eeec(obj);
        target_02046700(obj, a, b, SCALE(k, U16(obj, 0x1a)), SCALE(k, U16(obj, 0x1c)));
        break;
      }
      }
    }
    if (S32(obj, 0xc) >= S16(obj, 0xce) << 12) {
      if (U8(obj, 0xc9) == 2)
        target_0200ea20(obj, 0);
      U8(obj, 0xc9) = 0;
      u8 *self = PTR(obj, 0x58);
      if (self != 0 && PTR(obj, 0xb4) != 0) {
        s32 adj = S32(obj, 0xb8);
        u8 *th = self + (adj >> 1);
        Handler h;
        if (adj & 1)
          h = *(Handler *)(PTR(th, 0) + S32(obj, 0xb4));
        else
          h = (Handler)PTR(obj, 0xb4);
        h(th, obj);
      }
      U8(obj, 0x21) &= ~1;
    }
  } else {
    u8 *anim = obj + 0x24;
    if (anim != 0 && S32(anim, 0) > 0) {
      u8 *tbl = PTR(anim, 0x20);
      if (S32(anim, 0) < (U16(tbl, (S32(anim, 0x24) - 1) * 0xc) << 12))
        target_0204647c(obj);
    }
  }
  if (S32(obj, 0xd4) == 0)
    return;
  u8 f = U8(obj, 0xc8);
  if (f & 1) {
    if (f & 2)
      SET_POS(g, 0xd4);
    else
      SET_POS(g, 0xe4);
  } else {
    if (f & 2)
      SET_POS(g, 0x1fc);
    else
      SET_POS(g, 0x20c);
  }
}
}
