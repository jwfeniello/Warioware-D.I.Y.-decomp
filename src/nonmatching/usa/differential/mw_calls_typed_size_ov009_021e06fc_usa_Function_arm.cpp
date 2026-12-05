typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
extern u8 target_021a0a38[];
extern u8 target_021a2760[];
int target_0200aa84(void *);
void target_0208b0c4(void *, int, int, int, int);
void target_0203734c(void *, void *, void *, int, int);
s8 *target_0200c3cc(void *, int);
void target_0200bd84(void);
void target_0200bf04(void *, int, int, int, s8 *, void (*)(void), void *);
void target_02011960(void *, int, int);
void target_0200ea20(void *, int);
void target_020b68d0(void *, int);
}

typedef void (*VFn)(void *, int);

struct Frame {
  u8 pad0[0xc];
  s32 m[10];   /* 0x0c */
  u8 l[0x10];  /* 0x34 */
  u8 k[0x14];  /* 0x44 */
  VFn *kv;     /* 0x58 */
  s32 j[10];   /* 0x5c */
  u8 i[0x10];  /* 0x84 */
  u8 h[0x18];  /* 0x94 */
  s32 g[4];    /* 0xac */
  s32 f[10];   /* 0xbc */
  u8 e[0x10];  /* 0xe4 */
  u8 d[0x14];  /* 0xf4 */
  VFn *dv;     /* 0x108 */
  s32 c[10];   /* 0x10c */
  u8 b[0x10];  /* 0x134 */
  u8 a[0x14];  /* 0x144 */
  VFn *av;     /* 0x158 */
};

#define H(o) (*(s16 *)(self + (o)))
#define OBJ(n) (self + 0xe6e0 + (n) * 0x170)
#define VRAM(x) (0x6600000 + ((x) << 7))

extern "C" void ov009_021e06fc_usa_Function(u8 *self, int sel) {
  Frame fr;
  int count;
  int n;
  s8 *str;

  target_0208b0c4(fr.a, VRAM(target_0200aa84(self + 0xe7a8)), 0x14, 2, 4);
  fr.av[1](fr.a, 0);
  target_0203734c(fr.b, fr.a, target_021a0a38, 0, 1);
  target_0200bf04(fr.b, 0, 4, 1, target_0200c3cc(target_021a2760, sel + 0x210400),
                  target_0200bd84, fr.c);
  H(0xe6f4) = ((u32)(0xa0 - fr.c[2]) >> 1) + 0x80;

  count = 0;
  for (n = 0; n < 4; n++) {
    str = target_0200c3cc(target_021a2760, n + sel * 4 + 0x210200);
    if (str == 0 || *str == 0)
      break;
    target_0208b0c4(fr.d, VRAM(target_0200aa84(OBJ(n + 9) + 0xc8)), 6, 2, 4);
    fr.dv[1](fr.d, 0);
    target_0203734c(fr.e, fr.d, target_021a0a38, 0, 1);
    target_0200bf04(fr.e, 1, 4, 1, str, target_0200bd84, fr.f);
    int v = (s16)fr.f[1];
    if (v < 0)
      v = 0;
    if (v >= 0x14)
      v = 0x13;
    target_02011960(OBJ(n + 5), 0, v);
    count++;
  }

  for (n = 0; n < 4; n++) {
    int on = n < count;
    target_0200ea20(OBJ(n + 1), on);
    target_0200ea20(OBJ(n + 9), on);
    target_0200ea20(OBJ(n + 5), on);
    target_0200ea20(OBJ(n + 13), on);
  }

  target_020b68d0(fr.g, 0x10);
  for (n = 0; n < count; n++) {
    str = target_0200c3cc(target_021a2760, n + sel * 4 + 0x210000);
    if (str == 0 || *str == 0)
      continue;
    target_0208b0c4(fr.h, VRAM(target_0200aa84(self + 0x10018)), 0x18, 0x10, 4);
    target_0203734c(fr.i, fr.h, target_021a0a38, 0, 1);
    target_0200bf04(fr.i, 5, 3, 1, str, target_0200bd84, fr.j);
    fr.g[n] = fr.j[1];
  }

  target_0208b0c4(fr.k, VRAM(target_0200aa84(self + 0x10018)), 0x18, 0x10, 4);
  fr.kv[1](fr.k, 0);
  target_0203734c(fr.l, fr.k, target_021a0a38, 0, 0);
  int y = 2;
  for (n = 0; n < count; n++) {
    str = target_0200c3cc(target_021a2760, n + sel * 4 + 0x210000);
    if (fr.g[n] < 2)
      y += 6;
    target_0200bf04(fr.l, 5, y, 1, str, target_0200bd84, fr.m);
    y = (fr.g[n] - 1) * 0xb + y + 0x14;
    if (fr.g[n] < 2)
      y += 5;
  }

  y = 0x48;
  for (n = 0; n < count; n++) {
    *(s16 *)(OBJ(n + 13) + 0x16) = y;
    *(s16 *)(OBJ(n + 1) + 0x16) = y - 2;
    *(s16 *)(OBJ(n + 5) + 0x16) = y;
    *(s16 *)(OBJ(n + 9) + 0x16) = y - 3;
    if (fr.g[n] < 2) {
      target_02011960(OBJ(n + 13), 0, 0);
      y += 0x1f;
    } else {
      target_02011960(OBJ(n + 13), 0, fr.g[n] - 2);
      y += (fr.g[n] - 2) * 0xb + 0x1f;
    }
  }
}
