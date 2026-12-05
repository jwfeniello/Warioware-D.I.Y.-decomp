typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

struct V2 {
  s32 x, y;
};

extern "C" {
extern u8 target_021a2760[];
extern u8 target_020c94f4[];
extern u8 target_021e7bd0[];
extern u8 target_021a0a6c[];
extern u8 target_021e7bdc[];
extern u8 target_021e7bec[];
extern u8 target_021e7bfc[];
extern u8 target_021e7c08[];
extern u8 target_021e7c18[];
extern u8 target_021e7c28[];
extern u8 target_021e7c38[];
extern u8 target_021a0ad0[];
extern u8 target_021e7c48[];
extern u8 target_021e7c58[];
extern u8 target_021e7c68[];
extern u8 target_021e7c7c[];
extern u8 target_021e7c8c[];
extern u8 target_021e7c98[];
extern u8 target_021e7ca4[];
extern u8 target_021e7cb0[];
extern u8 target_021e0328[];
extern u8 target_021e0128[];
extern u8 target_021e2190[];
extern u8 target_021e1ed8[];
extern u8 target_021e1d50[];
extern u8 target_021a2d24[];
extern u8 target_021a4d24[];
extern u8 target_021cad24[];
extern s8 target_021e00b0[];
extern V2 target_020bfc00;
extern u8 target_021e1920[];

void target_021df424(u8 *);
void target_02035678(u8 *);
void target_0200c2e0(void *, int);
void target_02003b50(void *);
void target_02003e9c(void *);
void target_0200136c(void *);
int target_02007eb0(int);
void target_02007a58(void *, void *, int);
void target_020088e0(int, void *, int, int);
void target_0200aff0(int, void *, int, int);
void target_02009b20(void *);
void target_02008e20(void *, int);
void target_02009380(void *, void *, int, int);
int target_0200b288(void *, void *, int);
int target_0200b360(void *, void *, int);
void target_020114b0(void *, void *, void *, int, void *, int, int, int);
void target_02010eb0(void *, void *);
void target_021df950(u8 *, u32, int, int);
int target_02028c98(void *);
void target_0200ea20(void *, int);
int target_021dffc8(u8 *, int);
int target_021dffe4(u8 *, int);
void target_0200aa2c(void *, int);
int target_021e0018(u8 *, int);
void target_021dfa3c(u8 *);
void target_0202c25c(void *);
void target_02012198(void *, int, int, int, int);
void *target_0200c3cc(void *, int);
void target_020388fc(u8 *, void *, void *, int, int, int, int, int);
void target_02038514(u8 *, V2, V2);
}

#define W(o) (*(s32 *)(self + (o)))
#define H(o) (*(u16 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define G(o) (*(s32 *)(target_020c94f4 + (o)))
#define D(o) (*(u32 *)(target_021a4d24 + (o)))
#define C(o) (*(u32 *)(target_021a2d24 + (o)))
#define MINU(v, m) ((v) > (u32)(m) ? (u32)(m) : (v))
#define BASE (self ? self + 0x38 : (u8 *)0)

typedef void (*VFn)(void *, int);

extern "C" void ov010_021dea88_usa_Function(u8 *self) {
  u8 *a = target_021a0ad0;
  int i;
  int flag;

  target_021df424(self);
  target_02035678(self);
  target_0200c2e0(target_021a2760, 0x39);
  target_02003b50(target_020c94f4);
  G(0x148) = 1;
  G(0x158) = 4;
  G(0x64) = 1;
  G(0x6c) = 2;
  G(0x18c) = 1;
  G(0x190) = 2;
  G(0x10) = 0x17;
  G(0x138) = 0x13;
  target_02003e9c(target_020c94f4);
  target_0200136c(target_021e7bd0);
  target_02007a58(target_021a0a6c + target_02007eb0(0x14) * 0xc, target_021e7bdc, 0);
  target_02007a58(target_021a0a6c + target_02007eb0(0x24) * 0xc, target_021e7bec, 0);
  target_02007a58(target_021a0a6c + target_02007eb0(0x18) * 0xc, target_021e7bfc, 0);
  target_02007a58(target_021a0a6c + target_02007eb0(0x28) * 0xc, target_021e7bfc, 0);
  target_020088e0(0x14, target_021e7c08, 0, 1);
  target_020088e0(0x24, target_021e7c18, 0, 1);
  target_020088e0(0x25, target_021e7c28, 0, 1);
  target_0200aff0(0x10, target_021e7c38, 0, 1);
  target_0200aff0(0x20, target_021e7c38, 0, 1);
  target_02009b20(a);
  for (i = 0; i < 8; i++)
    a[0x10 + i * 0x14] = 1;
  for (i = 1; i < 7; i++)
    target_02008e20(a + i * 0x14, 0);
  target_02009380(a, target_021e7c48, 0, 0);
  target_02009380(a + 0x28, target_021e7c58, 0, 0);
  target_02009380(a + 0x50, target_021e7c68, 0, 0);
  target_02009380(a + 0x64, target_021e7c7c, 0, 0);
  a[0x10] = 1;
  a[0x38] = 1;
  a[0x60] = 1;
  a[0x74] = 1;
  W(0x24c8) = target_0200b288(self + 0x24d0, target_021e7c8c, 0);
  W(0x24cc) = target_0200b360(self + 0x24d4, target_021e7c98, 0);
  target_0200136c(target_021e7ca4);
  target_02009380(self + 0x24d8, target_021e7cb0, 0, 0);

  target_020114b0(self + 0x28a4, self + 0x297c, target_021e0328, 0x21, BASE,
                  W(0x24d0), W(0x24d4), 0);
  target_020114b0(self + 0x58ec, self + 0x59c4, target_021e0128, 8, BASE,
                  W(0x24d0), W(0x24d4), 0);
  target_020114b0(self + 0x6544, self + 0x661c, target_021e2190, 0x169, BASE,
                  W(0x24d0), W(0x24d4), 0);
  target_020114b0(self + 0x26d0c, self + 0x26de4, target_021e1ed8, 3, BASE,
                  W(0x24d0), W(0x24d4), 0);
  target_020114b0(self + 0x24ec, self + 0x25c4, target_021e1d50, 2, BASE,
                  W(0x24d0), W(0x24d4), 0);
  target_02010eb0(self + 0x38, self + 0x28a4);
  target_02010eb0(self + 0x38, self + 0x58ec);
  target_02010eb0(self + 0x38, self + 0x6544);
  target_02010eb0(self + 0x38, self + 0x26d0c);
  target_02010eb0(self + 0x38, self + 0x24ec);
  target_02010eb0(self + 0x38, self + 0x19c);
  target_02010eb0(self + 0x38, self + 0x27234);
  *(u8 **)(self + 0x2728c) = BASE;
  B(0x27255) = (B(0x27255) & ~1) | 1;

  u32 c0 = C(0x6bc);
  u32 c1 = C(0x6c0);
  u32 c2 = C(0x6c4);
  u32 sum = c2 + (c0 + c1);
  target_021df950(self, MINU(D(0xcac), 0xf423f), 6, 0);
  target_021df950(self, MINU(sum, 0x1869f), 5, 0x12);
  target_021df950(self, MINU(c0, 0x270f), 4, 6);
  target_021df950(self, MINU(c1, 0x270f), 4, 0xa);
  target_021df950(self, MINU(c2, 0x270f), 4, 0xe);
  target_021df950(self, MINU(D(0xcc8), 0x3e7), 3, 0x17);
  target_021df950(self, MINU(D(0xcbc), 0x3e7), 3, 0x1a);
  target_021df950(self, MINU(D(0xcc0), 0x270f), 4, 0x1d);
  if (target_02028c98(target_021a2d24))
    target_021cad24[0xb08] = 1;
  W(0x27310) = 0;
  W(0x27314) = 0;
  target_0200ea20(self + 0x26f54, 0);
  W(0x27318) = 0;
  W(0x2731c) = 0;
  W(0x27320) = 0;
  W(0x27324) = 0;
  G(0xb8) = 0;

  u8 *objs = self + 0x661c;
  flag = 1;
  for (i = 0; i < 0x78; i++) {
    u8 *o;
    if (target_021dffc8(self, i)) {
      target_0200aa2c(objs + i * 0x170 + 0xc8, 0x24);
      flag = 0;
    }
    if (target_021dffe4(self, i)) {
      B(0x27328 + i) = 1;
      o = objs + (i + 0xf1) * 0x170;
      target_0200ea20(o, 1);
    } else {
      B(0x27328 + i) = 0;
      o = objs + (i + 0xf1) * 0x170;
      target_0200ea20(o, 0);
    }
    if (i > 0x1e) {
      target_0200ea20(objs + i * 0x170, 0);
      target_0200ea20(objs + (i + 0x79) * 0x170, 0);
      target_0200ea20(o, 0);
    }
  }
  if (target_021dffe4(self, 0)) {
    if (target_021a4d24[0xc31] == 1)
      target_021a4d24[0xc31] = 2;
    if (target_021a4d24[0xc31] == 3)
      target_021a4d24[0xc31] = 4;
    if (target_021a4d24[0xc31] == 5)
      target_021a4d24[0xc31] = 6;
    target_021cad24[0xb08] = 1;
  }
  target_0200ea20(self + 0x63d4, 0);
  if (target_021e0018(self, 0)) {
    int v = target_021e00b0[W(0x27314)];
    if (v >= 0) {
      target_0200aa2c(self + 0x649c, (s16)(v + 0xbb));
      target_0200ea20(self + 0x63d4, 1);
    }
  }
  H(0x5c98) = (H(0x5c98) & ~0xf000) | 0x3000;
  H(0x5e08) = (H(0x5e08) & ~0xf000) | 0x3000;
  H(0x5f78) = (H(0x5f78) & ~0xf000) | 0x3000;
  {
    u8 *o = self + 0x59c4;
    (*(VFn **)o)[4](o, 0xe000);
  }
  target_021dfa3c(self);
  if (target_021cad24[0xb08])
    target_0202c25c(target_021a2d24);
  target_02012198(self + 0x27234, 1, 0x10, 1, 1);
  W(0x272e8) = target_020bfc00.x;
  W(0x272ec) = target_020bfc00.y;
  if (flag && !(D(0xb2c) & 0x800)) {
    target_020388fc(self, self + 0x24d8,
                    target_0200c3cc(target_021a2760, 0x390000), 0x200, 1, 0xb,
                    0xc, 0x14);
    V2 p;
    p.x = *(s32 *)(target_021e1920 + 0xa8);
    p.y = *(s32 *)(target_021e1920 + 0xac) - 0x70;
    target_02038514(self, p, target_020bfc00);
  }
}
