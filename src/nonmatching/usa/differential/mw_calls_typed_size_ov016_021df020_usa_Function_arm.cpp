typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define P(o) ((u8 *)self + (o))
#define BASE (self ? (u8 *)self + 0x38 : (u8 *)0)
#define PAL(p, o, v) U16(p, o) = (u16)((U16(p, o) & ~0xf000) | (((u32)(v) << 28) >> 16))
#define SETUP(dst, src, tbl, n, ka, kb) \
  target_020114b0(P(dst), P(src), tbl, n, BASE, I32(self, ka), I32(self, ka + 4), 0)
#define ATTACH(dst, field) \
  I32(self, field) = (s32)BASE; \
  target_0200ea20(P(dst), 0)
#define G90 (*(s32 *)&target_021a2c90)

typedef unsigned int u32;

extern "C" void target_021e0340(void *);
extern "C" void target_02035678(void *);
extern "C" void target_0200c2e0(void *, int);
extern "C" void target_02003b50(void *);
extern "C" void target_02003e9c(void *);
extern "C" void target_0200136c(void *);
extern "C" void target_02007f08(void *, int, void *, int);
extern "C" void target_020088e0(int, int, int, int);
extern "C" void target_0200aff0(int, void *, int, int);
extern "C" void target_01ff82f0(void *, int, int);
extern "C" void target_02009b20(void *);
extern "C" void target_02008d08(void *, int);
extern "C" void target_02009b8c(void *);
extern "C" void target_02009380(void *, int, int, int);
extern "C" void target_02008fac(void *, int, void *);
extern "C" int target_0200b288(void *, void *, int);
extern "C" int target_0200b360(void *, void *, int);
extern "C" void target_01ff8540(void *, void *, int, int);
extern "C" void target_020114b0(void *, void *, void *, int, void *, int, int, int);
extern "C" void target_0200ea20(void *, int);
extern "C" void target_02037bd4(void *, void *, int, int, int);
extern "C" int target_021e3890(void *);
extern "C" int target_021e38b8(void *);
extern "C" void target_02040a8c(void *, int, int, int);
extern "C" void target_020423f4(void *);
extern "C" void target_02040bd0(void *);
extern "C" void target_02042af0(void *, void *);
extern "C" void target_02042b08(void *, void *);
extern "C" void target_02042b20(void *, void *);
extern "C" void target_02042b3c(void *, void *);
extern "C" void target_02042b54(void *, void *);
extern "C" void target_02042b6c(void *, int, void *);
extern "C" void target_02042b98(void *, int, void *);
extern "C" void target_02042bc4(void *, void *, void *, void *);
extern "C" void target_02041238(void *, int, int, int, int);
extern "C" void target_02042790(void *, int);
extern "C" void target_0200f67c(void *, int);
extern "C" void target_0200f5e0(void *, int);
extern "C" void target_02011960(void *, int, int);
extern "C" void target_02010eb0(void *, void *);
extern "C" void target_0203ac8c(void *, int, int, int, int);
extern "C" void target_0200aa2c(void *, int);
extern "C" void target_020118bc(void *, int, int, int);
extern "C" int target_02046d6c(void *);
extern "C" void target_02039d9c(void *);
extern "C" void target_02046ca8(void *, int, int, int, int);
extern "C" void target_021e3fac(void *, int, int);
extern "C" void target_0200604c(void *, int);
extern "C" void target_02005f30(void *, int);

extern "C" u8 target_021a2760[];
extern "C" u8 target_020c94f4[];
extern "C" s32 target_021a2ca0;
extern "C" s32 target_021a2c90;
extern "C" s32 target_021a2c24;
extern "C" s32 target_021cb850;
extern "C" u8 target_020c0b54[];
extern "C" u8 target_021e6108[];
extern "C" u8 target_021a0a6c[];
extern "C" u8 target_021e4224[];
extern "C" u8 target_021e6114[];
extern "C" u8 target_021e419c[];
extern "C" u8 target_021e6120[];
extern "C" u8 target_021e6130[];
extern "C" u8 target_021a0ad0[];
extern "C" s32 target_021e41c0[];
extern "C" u8 target_021e6140[];
extern "C" u8 target_021e614c[];
extern "C" u8 target_021e6158[];
extern "C" u8 target_021e6164[];
extern "C" u8 target_021e6170[];
extern "C" u8 target_021e617c[];
extern "C" u8 target_021e6190[];
extern "C" u8 target_021e43f0[];
extern "C" u8 target_021e49f0[];
extern "C" u8 target_021e58d0[];
extern "C" u8 target_021e47b0[];
extern "C" u8 target_021e5e88[];
extern "C" u8 target_021e5c48[];
extern "C" u16 target_021e41a6[];
extern "C" u8 target_021e5990[];
extern "C" u8 target_021e4570[];
extern "C" u8 target_021e4270[];
extern "C" u8 target_021e42b0[];
extern "C" u8 target_021e4230[];
extern "C" u8 target_021e42f0[];
extern "C" u8 target_021e4370[];
extern "C" u8 target_021e53f0[];
extern "C" u8 target_020ca010[];

typedef void (*VFunc)(void *, void *, void *);
#define VCALL(obj, arg) ((VFunc)(*(void ***)(obj))[0x38 / 4])(obj, arg, BASE)

extern "C" void ov016_021df020_usa_Function(u8 *self) {
  target_021e0340(self);
  target_02035678(self);
  target_0200c2e0(target_021a2760, 9);
  target_0200c2e0(target_021a2760, 0x1c);
  u8 *g = target_020c94f4;
  target_02003b50(g);
  I32(g, 0x130) = 1;
  I32(g, 0x138) = 0x11;
  I32(g, 0x190) = 0;
  I32(g, 0x194) = 1;
  I32(g, 0x198) = 2;
  I32(g, 0x18c) = 3;
  switch (target_021a2ca0) {
  case 0:
    I32(g, 0x13c) = 0;
    I32(g, 0x14c) = 0;
    I32(g, 0x15c) = 0;
    I32(g, 0x178) = 1;
    I32(g, 0x148) = 1;
    I32(g, 0x158) = 1;
    I32(g, 0x170) = 3;
    I32(g, 0x188) = 5;
    break;
  case 1:
    I32(g, 0x13c) = 2;
    I32(g, 0x14c) = 0;
    I32(g, 0x15c) = 0;
    I32(g, 0x178) = 1;
    I32(g, 0x148) = 1;
    I32(g, 0x158) = 1;
    I32(g, 0x170) = 5;
    I32(g, 0x188) = 5;
    break;
  }
  I32(g, 0x1cc) = 0x81;
  I32(g, 0x1d0) = 0x58;
  I32(g, 0x23c) = 0;
  I32(g, 4) = 0;
  I32(g, 0x10) = 0x11;
  I32(g, 0x68) = 0;
  I32(g, 0x70) = 1;
  I32(g, 0x6c) = 2;
  I32(g, 0x64) = 3;
  {
    s32 m = target_021a2ca0;
    if (m == 0) {
      I32(g, 0x14) = 0;
      I32(g, 0x24) = 0;
      I32(g, 0x34) = 0;
      I32(g, 0x4c) = 0;
    } else if (m == 1) {
      I32(g, 0x14) = 2;
      I32(g, 0x24) = 0;
      I32(g, 0x34) = 0;
      I32(g, 0x4c) = 2;
    }
  }
  I32(g, 0x20) = 1;
  I32(g, 0x30) = 1;
  I32(g, 0x48) = 3;
  I32(g, 0x60) = 5;
  I32(g, 0x114) = 0;
  target_02003e9c(g);
  target_0200136c(target_021e6108);
  target_02007f08(target_021a0a6c, 0x34, target_021e4224, 0);
  target_02007f08(target_021a0a6c, 0x38, target_021e6114, 0);
  {
    s32 v = I32(target_021e419c, 0x18);
    target_020088e0(0x14, v, 0, 1);
    target_020088e0(0x16, v, 0, 1);
    target_020088e0(0x17, v, 0, 1);
    target_020088e0(0x24, v, 0, 1);
    target_020088e0(0x26, v, 0, 1);
  }
  target_0200aff0(0x10, target_021e6120, 0, 1);
  target_0200aff0(0x20, target_021e6130, 0, 1);
  target_01ff82f0(P(0x2510), 0x18, 3);
  if (target_021a2ca0 == 0) {
    s32 v = I32(target_021e419c, 0x1c);
    target_020088e0(0x24, v, 0, 1);
    target_020088e0(0x27, I32(target_021e419c, 0x20), 0, 1);
    if (target_020c0b54[0] == 0)
      target_020088e0(0x14, v, 0, 1);
  } else {
    target_020088e0(0x17, I32(target_021e419c, 0x1c), 0, 1);
  }
  u8 *h = target_021a0ad0;
  target_02009b20(h);
  if (target_021a2ca0 == 1)
    target_02008d08(h + 0x50, 2);
  target_02009b8c(h);
  target_02009380(h + 0x50, I32(target_021e419c, 0x54), 0, 0);
  target_02009380(h + 0x8c, I32(target_021e419c, 0x50), 0, 0);
  target_02009380(h, I32(target_021e419c, 0x58), 0, 0);
  h[0x10] = 1;
  h[0x24] = 1;
  h[0x38] = 1;
  h[0x4c] = 1;
  h[0x60] = 1;
  h[0x88] = 1;
  h[0x9c] = 1;
  if (target_021a2ca0 == 1) {
    for (int i = 0; i < 11; i++)
      target_02009380(P(0x2538) + i * 0x14, target_021e41c0[i], 0, 0);
    target_02008fac(h + 0x3c, 0, P(0x2600));
  }
  I32(self, 0x24c8) = target_0200b288(P(0x24d0), target_021e6140, 0);
  I32(self, 0x24cc) = target_0200b360(P(0x24d4), target_021e614c, 0);
  I32(self, 0x24d8) = target_0200b288(P(0x24e0), target_021e6158, 0);
  I32(self, 0x24dc) = target_0200b360(P(0x24e4), target_021e6164, 0);
  target_0200136c(target_021e6170);
  target_01ff8540(P(0x24e8), target_021e617c, 0, 0);
  target_02009380(P(0x2614), (s32)target_021e6190, 0, 0);

  switch (target_021a2ca0) {
  case 0: {
    SETUP(0x5b40, 0x5c18, target_021e43f0, 6, 0x24d0, 0x24d4);
    ATTACH(0x5b40, 0x5b98);
    PAL(self, 0x5eec, I32(self, 0xc6c8));
    PAL(self, 0x605c, I32(self, 0xc6c8));
    PAL(self, 0x61cc, I32(self, 0xc6c8));
    target_02037bd4(self, P(0x5c18), G90, 0, 0);
    target_02037bd4(self, P(0x5d88), G90, 0, 0);
    target_02037bd4(self, P(0x5ef8), G90, 0, 0);
    target_02037bd4(self, P(0x6068), G90, I32(self, 0xc6cc) % 8, 0);
    {
      int r = target_021e3890(self);
      target_02037bd4(self, P(0x61d8), G90, r, 0);
    }
    target_02040a8c(P(0x94d8), 0x26, 1, G90);
    target_020423f4(P(0x94d8));
    I32(self, 0x9788) = (s32)BASE;
    target_02040bd0(P(0x94d8));
    SETUP(0x94d8, 0x9794, target_021e49f0, 0x1d, 0x24d0, 0x24d4);
    target_02042af0(P(0x94d8), P(0x9794));
    target_02042b08(P(0x94d8), P(0x9904));
    target_02042b20(P(0x94d8), P(0x9a74));
    target_02042b3c(P(0x94d8), P(0x9d54));
    target_02042b54(P(0x94d8), P(0x9be4));
    for (int i = 8; i <= 0x16; i++)
      target_02042b6c(P(0x94d8), i - 8, P(0x9794) + i * 0x170);
    for (int i = 0x17; i <= 0x1c; i++)
      target_02042b98(P(0x94d8), i - 0x17, P(0x9794) + i * 0x170);
    target_02042bc4(P(0x94d8), P(0x9ec4), P(0xa034), P(0xa1a4));
    U16(self, 0x9510) = 0x100;
    target_02041238(P(0x94d8), G90, target_021cb850, -1, 1);
    if (G90 == 0)
      target_02042790(P(0x94d8), target_021cb850);
    SETUP(0x5618, 0x56f0, target_021e58d0, 3, 0x24e0, 0x24e4);
    ATTACH(0x5618, 0x5670);
    target_0200ea20(P(0x56f0), target_021a2c24 != 3);
    target_0200f67c(P(0x56f0), 0x30);
    target_0200f67c(P(0x5860), 0x30);
    target_0200f5e0(P(0x59d0), 0x30);
    SETUP(0x2628, 0x2700, target_021e47b0, 9, 0x24e0, 0x24e4);
    ATTACH(0x2628, 0x2680);
    SETUP(0x33f0, 0x34c8, target_021e5e88, 10, 0x24e0, 0x24e4);
    ATTACH(0x33f0, 0x3448);
    SETUP(0x4328, 0x4400, target_021e5c48, 9, 0x24e0, 0x24e4);
    ATTACH(0x4328, 0x4380);
    {
      s32 m = G90;
      for (int i = 0; i < 8; i++) {
        u8 *p = P(0x4400) + i * 0x170;
        U16(p, 0x1a) = target_021e41a6[m * 2];
        U16(p, 0x1c) = target_021e41a6[m * 2 + 1];
      }
    }
    target_02037bd4(self, P(0x4f80), G90, 0, 0);
    SETUP(0x50f0, 0x51c8, target_021e5990, 3, 0x24e0, 0x24e4);
    ATTACH(0x50f0, 0x5148);
    target_02011960(P(0x51c8), G90, 0);
    target_02011960(P(0x5338), G90, 0);
    target_0200ea20(P(0xc84), 0);
    target_02010eb0(P(0x38), P(0x2628));
    target_02010eb0(P(0x38), P(0x33f0));
    target_02010eb0(P(0x38), P(0x4328));
    target_02010eb0(P(0x38), P(0x50f0));
    target_02010eb0(P(0x38), P(0x5618));
    target_02010eb0(P(0x38), P(0x5b40));
    target_02010eb0(P(0x38), P(0x94d8));
    target_02010eb0(P(0x38), P(0xc84));
    target_02010eb0(P(0x38), P(0xc6f4));
    I32(self, 0xc74c) = (s32)BASE;
    target_0203ac8c(P(0xc6f4), 0x370, 0x24, 0x27, 0x2d);
    U8(self, 0x17d1a) = 1;
    U16(self, 0x17d1e) = 4;
    target_0200aa2c(P(0x1755c), 4);
    target_0200ea20(P(0xc6f4), 0);
    break;
  }
  case 1: {
    SETUP(0x64b8, 0x6590, target_021e4570, 9, 0x24d0, 0x24d4);
    ATTACH(0x64b8, 0x6510);
    PAL(self, 0x6864, I32(self, 0xc6c8));
    PAL(self, 0x7104, I32(self, 0xc6c8));
    {
      int r = target_021e38b8(self);
      PAL(self, 0x69d4, r);
    }
    {
      int r = target_021e38b8(self);
      PAL(self, 0x7274, r);
    }
    target_02037bd4(self, P(0x6700), G90, I32(self, 0xc6cc) % 8, 0);
    target_02037bd4(self, P(0x6fa0), G90, I32(self, 0xc6cc) % 8, 0);
    {
      int r = target_021e3890(self);
      target_02037bd4(self, P(0x6870), G90, r, 0);
    }
    {
      int r = target_021e3890(self);
      target_02037bd4(self, P(0x7110), G90, r, 0);
    }
    ATTACH(0x7280, 0x72d8);
    for (int i = 0; i < 8; i++) {
      u8 *p = P(0x7358) + i * 2 * 0x170;
      target_020118bc(p, I32(self, 0x24e0), I32(self, 0x24e4), 0);
      VCALL(p, target_021e4270);
      S16(p, 0x16) -= 0xc0;
      PAL(p, 0x164, I32(self, 0xc6c8));
      target_02037bd4(self, p, G90, I32(self, 0xc6cc) % 8, 0);
      target_02010eb0(P(0x7280), p);
      u8 *q = P(0x7358) + (i * 2 + 1) * 0x170;
      target_020118bc(q, I32(self, 0x24e0), I32(self, 0x24e4), 0);
      VCALL(q, target_021e42b0);
      S16(q, 0x16) -= 0xc0;
      {
        int r = target_021e38b8(self);
        PAL(q, 0x164, r);
      }
      {
        int r = target_021e3890(self);
        target_02037bd4(self, q, G90, r, 0);
      }
      target_02010eb0(P(0x7280), q);
    }
    SETUP(0x8a58, 0x8b30, target_021e4230, 1, 0x24e0, 0x24e4);
    ATTACH(0x8a58, 0x8ab0);
    SETUP(0x8ca0, 0x8d78, target_021e42f0, 2, 0x24e0, 0x24e4);
    ATTACH(0x8ca0, 0x8cf8);
    SETUP(0x9120, 0x91f8, target_021e4370, 2, 0x24e0, 0x24e4);
    ATTACH(0x9120, 0x9178);
    target_02010eb0(P(0x38), P(0x64b8));
    target_02010eb0(P(0x38), P(0x7280));
    target_02010eb0(P(0x38), P(0x8a58));
    target_02010eb0(P(0x38), P(0x8ca0));
    target_02010eb0(P(0x38), P(0x9120));
    break;
  }
  }

  target_02010eb0(P(0x38), P(0x9058));
  target_02010eb0(P(0x38), P(0xc144));
  target_02010eb0(P(0x38), P(0x19c));
  target_02010eb0(P(0x38), P(0xc2d4));
  target_02010eb0(P(0x38), P(0xc3b0));
  I32(self, 0x90b0) = (s32)BASE;
  target_020118bc(P(0xc144), I32(self, 0x24e0), I32(self, 0x24e4), 0);
  U16(self, 0xc158) = 0x80;
  U16(self, 0xc15a) = 0x74;
  I32(self, 0xc19c) = (s32)BASE;
  I32(self, 0xc1f8) = I32(target_021e53f0, 0x1d8);
  I32(self, 0xc1fc) = I32(target_021e53f0, 0x1dc) - 0x70;
  target_0200ea20(P(0xc144), 0);
  I32(self, 0xc32c) = (s32)BASE;
  U8(self, 0xc2f5) |= 1;
  if (target_02046d6c(P(0xc3b0))) {
    target_02039d9c(self);
    target_02046ca8(P(0xc3b0), I32(self, 0x24e0), I32(self, 0x24e4), 0, 0);
    I32(self, 0xc408) = (s32)BASE;
    I32(self, 0xc4c8) = (s32)P(0xc2d4);
    I32(self, 0xc4cc) = (s32)P(0xedc);
    I32(self, 0xc4c4) = (s32)P(0x19c);
  }
  target_021e3fac(self, 0x1000, 0x1000);
  target_0200604c(target_020ca010, 0x14);
  target_02005f30(target_020ca010, 0x170);
}
