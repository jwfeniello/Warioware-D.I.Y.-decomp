typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;

struct VObj;
typedef void (*VFunc)(VObj *, int);
struct VObj {
  u8 data[0x14];
  VFunc *vt;
};
struct Text {
  u8 data[0x10];
};
struct Pair {
  u32 a;
  u32 b;
};

extern "C" {
void target_021e009c(void *);
void target_02035678(void *);
void target_02003b50(void *);
void target_02003e9c(void *);
void target_0200136c(void *);
int target_02007eb0(int);
void target_02007a58(void *, void *, int);
void target_020088e0(int, void *, int, int);
void target_0200aff0(int, void *, int, int);
void target_02009b20(void *);
void target_02008ddc(void *, int, int);
void target_02008e20(void *, int);
void target_02009380(void *, void *, int, int);
int target_0200b288(void *, void *, int);
int target_0200b360(void *, void *, int);
void target_020085c0(int, int);
void target_020114b0(void *, void *, void *, int, void *, int, int, int);
void target_02010eb0(void *, void *);
void target_0200aa2c(void *, int);
int target_0202bddc(void *, void *, int, int, int);
void target_0202c1a4(void *, void *);
int target_0202da58(void *);
void target_020956d8(void *, void *, int);
void target_01ff82f0(void *, int, int);
void target_0208b098(VObj *, int, int, int, int);
void *target_02009d54(int);
void target_0208b14c(void *, int, int, int, int, int, int, int);
void target_0203734c(Text *, VObj *, void *, int, int);
void target_0202d44c(void *, u16 *);
void target_020175e4(Text *, int, int, int, int, void *);
void target_0200ea20(void *, int);
void target_021e39ac(void *, int);
void target_021e3be4(void *, int);
int target_021e2be8(void *, int, int, void *);
void target_021e30b0(void *);
void target_020346e8(void *, int);
void target_021e40bc(void *);
void target_0200906c(void *, int, int, int, int, void *, int, int);
void target_021e2c84(void *);
void target_0208b0c4(VObj *, int, int, int, int);
u64 target_020b3f68(int, int);
void target_020ab084(char *, void *, int, int, int);
void target_02012198(void *, int, int, int, int);

extern u8 target_020c94f4[];
extern u8 target_021e6e40[];
extern u8 target_021a0a6c[];
extern u8 target_021e6e4c[];
extern u8 target_021e6e58[];
extern u8 target_021e6e64[];
extern u8 target_021e6e74[];
extern u8 target_021a0ad0[];
extern u8 target_021e6e84[];
extern u8 target_021e6e90[];
extern u8 target_021e6ea4[];
extern u8 target_021e6eb0[];
extern u8 target_021e6ebc[];
extern u8 target_021e57c0[];
extern u8 target_021e59c0[];
extern u8 target_021e5c00[];
extern u8 target_021e5f00[];
extern u8 target_021e4240[];
extern u8 target_021e42c0[];
extern u8 target_021e4200[];
extern u8 target_021e44c0[];
extern u8 target_021e48c0[];
extern u8 target_021e4340[];
extern u8 target_021a5d24[];
extern u8 target_021a2d24[];
extern u8 target_021a0a38[];
extern Pair target_020bfc00;
extern s16 *target_021e5478[];
extern u8 target_021e6ec8[];
}

#define W(o) (*(s32 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define G(o) (*(s32 *)(target_020c94f4 + (o)))
#define BASE() (self ? self + 0x38 : (u8 *)0)
#define REG(a, tbl, n) \
  target_020114b0(self + (a), self + (a) + 0xd8, tbl, n, BASE(), W(0x24d0), W(0x24d4), 0)
#define SLOT(o) target_02010eb0(self + 0x38, self + (o))
#define LOADRES(id, name) \
  target_02007a58(target_021a0a6c + target_02007eb0(id) * 12, name, 0)
#define LAYER(o) (target_021a0ad0 + (o))
#define ROW(i) (self + (i) * 12)

extern "C" void ov007_021defec_usa_Function(u8 *self) {
  target_021e009c(self);
  target_02035678(self);
  target_02003b50(target_020c94f4);
  G(0x130) = 0;
  G(0x188) = 1;
  G(0x14c) = 0;
  G(0x158) = 4;
  G(0x190) = 1;
  G(0x64) = 1;
  G(0x174) = 0;
  G(0x60) = 1;
  G(0x70) = 3;
  G(0x10) = 0x19;
  G(0x138) = 0x11;
  target_02003e9c(target_020c94f4);
  target_0200136c(target_021e6e40);
  LOADRES(0x14, target_021e6e4c);
  LOADRES(0x24, target_021e6e4c);
  LOADRES(0x18, target_021e6e58);
  LOADRES(0x28, target_021e6e58);
  target_020088e0(0x14, target_021e6e64, 0, 1);
  target_020088e0(0x24, target_021e6e64, 0, 1);
  target_0200aff0(0x10, target_021e6e74, 0, 1);
  target_0200aff0(0x20, target_021e6e74, 0, 1);
  target_02009b20(LAYER(0));
  target_02008ddc(LAYER(0x64), 1, 0);
  for (int k = 0; k < 8; k++) {
    LAYER(0x10)[k * 0x14] = 1;
  }
  target_02008e20(LAYER(0x14), 0);
  target_02008e20(LAYER(0x28), 0);
  target_02008e20(LAYER(0x3c), 0);
  target_02008e20(LAYER(0x50), 0);
  target_02008e20(LAYER(0x64), 0);
  target_02008e20(LAYER(0x78), 0);
  target_02009380(LAYER(0), target_021e6e84, 0, 0);
  target_02009380(LAYER(0x3c), target_021e6e90, 0, 0);
  target_02009380(LAYER(0x50), target_021e6ea4, 0, 0);
  LAYER(0x10)[0] = 1;
  LAYER(0x4c)[0] = 1;
  LAYER(0x60)[0] = 1;
  target_02009380(self + 0x24d8, target_021e6e90, 0, 0);
  W(0x24c8) = target_0200b288(self + 0x24d0, target_021e6eb0, 0);
  W(0x24cc) = target_0200b360(self + 0x24d4, target_021e6ebc, 0);
  target_020085c0(0x14, 0);
  target_020085c0(0x15, 0);
  target_020085c0(0x16, 0);
  target_020085c0(0x17, 0);

  REG(0x24ec, target_021e57c0, 8);
  REG(0x3144, target_021e59c0, 9);
  REG(0x3f0c, target_021e5c00, 0xc);
  REG(0x5124, target_021e5f00, 0x3d);
  REG(0xa9ac, target_021e4240, 2);
  REG(0xad64, target_021e42c0, 2);
  REG(0xb11c, target_021e4200, 1);
  REG(0xb364, target_021e44c0, 0x10);
  REG(0xcb3c, target_021e48c0, 0x14);
  REG(0xe8d4, target_021e4340, 6);
  SLOT(0x24ec);
  SLOT(0x3144);
  SLOT(0x3f0c);
  SLOT(0x5124);
  SLOT(0xa9ac);
  SLOT(0xad64);
  SLOT(0xb11c);
  SLOT(0xb364);
  SLOT(0xcb3c);
  SLOT(0xe8d4);
  SLOT(0xf24c);

  *(u8 **)(self + 0xf2a4) = BASE();
  B(0xf26d) |= 1;

  for (int i = 0; i < 10; i++) {
    s32 kind = *(s32 *)(ROW(i) + 0xf360);
    if (kind != -1) {
      u8 *icon = self + 0x3fe4 + (i + 1) * 0x170 + 0xc8;
      if (kind == 0) {
        target_0200aa2c(icon, (s16)(*(s32 *)(ROW(i) + 0xf364) + 0x62));
      } else {
        target_0200aa2c(icon, (s16)(*(s32 *)(ROW(i) + 0xf364) + 0x67));
      }
    }
  }

  int any = 0;
  W(0xf3d8) = 0;
  for (int i = 0; i < 10; i++) {
    u8 *row = ROW(i);
    if (*(s32 *)(row + 0xf360) == -1) {
      continue;
    }
    int found = 0;
    u8 *f = target_021a5d24;
    u8 *nick = f + 0x5b;
    for (int j = 0; j < 0x12; j++) {
      VObj obj;
      Text text;
      u16 name[0x26];
      if (target_0202bddc(target_021a2d24, f, 1, *(s32 *)(row + 0xf360) == 1,
                          *(s32 *)(row + 0xf364) * 0x12 + j) == 0) {
        continue;
      }
      target_0202c1a4(target_021a2d24, f);
      if (target_0202da58(f) == 0) {
        continue;
      }
      u8 *slot = self + i * 0x32a + j * 0x2d;
      target_020956d8(f + 0x1c, slot + 0xf3dc, 0x19);
      target_020956d8(f + 0x48, slot + 0xf3f5, 0x13);
      slot[0xf408] = f[0xce];
      u8 *cell = self + (i * 0x12 + j) * 0x28;
      target_01ff82f0(cell + 0x17418, 0x18, 4);
      target_0208b098(&obj, *(s32 *)(cell + 0x1741c), 0x18, 4, 4);
      target_0208b14c(target_02009d54(0x24), 0x18, 4, 5, 0x14, 0x20, 0x180, 0);
      target_0203734c(&text, &obj, target_021a0a38, 0, 1);
      obj.vt[1](&obj, 1);
      f[0xa3] = 0;
      if (nick != 0 && *(s8 *)nick != 0) {
        target_0202d44c(nick, name);
        target_020175e4(&text, 0x60, 4, 0xf, 0x211, name);
      }
      found = 1;
    }
    if (found == 0) {
      u8 *icon = self + i * 0x170;
      *(u32 *)(icon + 0x41c0) = target_020bfc00.a;
      *(u32 *)(icon + 0x41c4) = target_020bfc00.b;
      target_0200ea20(self + 0x3fe4 + (i + 1) * 0x170, 0);
    } else {
      *(s32 *)(row + 0xf368) = W(0xf3d8);
      any = 1;
      W(0xf3d8) = W(0xf3d8) + 1;
    }
  }

  for (int i = 0; i < 10; i++) {
    s32 rank = *(s32 *)(ROW(i) + 0xf368);
    if (rank >= 0) {
      *(s16 *)(self + i * 0x170 + 0x4168) = target_021e5478[W(0xf3d8) - 1][rank];
      *(u8 *)(self + (i + 1) * 0x170 + 0x40c2) = *(s32 *)(ROW(i) + 0xf368) + 1;
    }
  }

  target_021e39ac(self, 0);
  target_021e3be4(self, B(0x11f3c));
  if (any) {
    /* r3 is not a real argument; the emulator reads the leftover from retail's conditional moveq/movne */
    if (target_021e2be8(self, *(s32 *)(self + W(0x11c40) * 4 + 0x11c44), 0, self + 0xf000) != 0) {
      target_021e30b0(self);
    }
    target_020346e8(self + 0x11f14, 0);
    W(0x11f18) = (*(u8 **)(self + 0x11fb0))[0x100];
    u32 t = (*(u8 **)(self + 0x11fb0))[0x101];
    W(0x11f1c) = t == 0xffffffff ? 0x78 : t * 10 + 0x3c;
    target_021e40bc(self);
  } else {
    B(0x2754) |= 0x80;
    B(0x28c4) |= 0x80;
    B(0x2a34) |= 0x80;
    B(0x2ba4) |= 0x80;
    B(0x2d14) |= 0x80;
    B(0x2e84) |= 0x80;
    B(0x2ff4) |= 0x80;
    B(0x3164) |= 0x80;
    B(0x3f2c) |= 0x80;
    B(0x5144) |= 0x80;
    target_0200ea20(self + 0x85bc, 0);
    target_0200ea20(self + 0x872c, 0);
    target_0200ea20(self + 0xe8d4, 0);
  }

  G(0xcc) = -4;
  G(0xd0) = -0x52;
  target_0200906c(LAYER(0x3c), 0, 0, 0x1d, 4, self + 0x24d8, 0, 0);
  target_0200906c(LAYER(0x3c), 0, 4, 0x1d, 4, self + 0x24d8, 0, 0);
  target_0200906c(LAYER(0x3c), 0, 8, 0x1d, 4, self + 0x24d8, 0, 0);
  target_0200906c(LAYER(0x3c), 0, 0xc, 0x1d, 4, self + 0x24d8, 0, 0);
  target_0200906c(LAYER(0x3c), 0, 0x1c, 0x1d, 4, self + 0x24d8, 0, 0);
  target_021e2c84(self);
  for (int k = 0x2b; k <= 0x2e; k++) {
    target_0200ea20(self + 0x51fc + k * 0x170, 0);
  }

  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 0x12; j++) {
      VObj obj;
      Text text;
      u8 *cell = self + (i * 0x12 + j) * 0x28;
      target_01ff82f0(cell + 0x11fb8, 0xa, 2);
      target_0208b0c4(&obj, *(s32 *)(cell + 0x11fbc), 0xa, 2, 4);
      obj.vt[1](&obj, 0);
      target_0203734c(&text, &obj, target_021a0a38, 0, 1);
      target_020175e4(&text, 0, 9, 1, 0x20a, self + 0xf3dc + i * 0x32a + j * 0x2d);
    }
  }

  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 0x12; j++) {
      VObj obj;
      Text text;
      char buf[8];
      u8 *cell = self + (i * 0x12 + j) * 0x28;
      target_01ff82f0(cell + 0x13bd8, 4, 2);
      int secs = *(u8 *)(self + i * 0x32a + j * 0x2d + 0xf408);
      int rem = (int)(target_020b3f68(secs, 0x3c) >> 32);
      int mins = (int)target_020b3f68(secs, 0x3c);
      int tens = (int)target_020b3f68(rem, 10);
      int ones = (int)(target_020b3f68(rem, 10) >> 32);
      target_020ab084(buf, target_021e6ec8, mins, tens, ones);
      target_0208b0c4(&obj, *(s32 *)(cell + 0x13bdc), 4, 2, 4);
      obj.vt[1](&obj, 0);
      target_0203734c(&text, &obj, target_021a0a38, 0, 1);
      target_020175e4(&text, 0x10, 9, 1, 0x212, buf);
    }
  }

  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 0x12; j++) {
      VObj obj;
      Text text;
      u8 *cell = self + (i * 0x12 + j) * 0x28;
      target_01ff82f0(cell + 0x157f8, 8, 2);
      target_0208b0c4(&obj, *(s32 *)(cell + 0x157fc), 8, 2, 4);
      obj.vt[1](&obj, 0);
      target_0203734c(&text, &obj, target_021a0a38, 0, 1);
      target_020175e4(&text, 0, 9, 1, 0x20a, self + 0xf3f5 + i * 0x32a + j * 0x2d);
    }
  }

  B(0xa9cc) &= ~0x20;
  B(0xad84) &= ~0x20;
  B(0xb13c) &= ~0x20;
  B(0xb384) &= ~0x20;
  B(0xcb5c) &= ~0x20;
  B(0xe8f4) &= ~0x20;
  target_02012198(self + 0xf24c, 1, 0x10, 1, 1);
  *(u32 *)(self + 0xf300) = target_020bfc00.a;
  *(u32 *)(self + 0xf304) = target_020bfc00.b;
}
