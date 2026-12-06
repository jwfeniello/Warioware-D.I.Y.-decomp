typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
#include "src/guided_codegen/usa/prompt_char_canvas.h"

extern "C" {
extern u8 target_021a0a38[];
extern u8 target_021a2760[];
int target_0200aa84(void *);
void target_0208b0c4(CharCanvas *, u8 *, int, int, int);
void target_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
s8 *target_0200c3cc(void *, int);
void target_0200bd84(void);
void target_0200bf04(TextCanvas *, int, int, int, s8 *, void (*)(void), void *);
void target_02011960(void *, int, int);
void target_0200ea20(void *, int);
void target_020b68d0(void *, int);
}

struct Obj {
  u8 pad00[0x14];
  s16 x;
  s16 y;
  u8 pad18[0xc8 - 0x18];
  u8 cell[0x170 - 0xc8];
};

struct Self {
  u8 pad0[0xe6e0];
  Obj objs[17];
  u8 pad1[0x10018 - (0xe6e0 + 17 * 0x170)];
  u8 cell[4];
};

struct Metrics {
  s32 v[10];
};

extern "C" void ov009_021e06fc_usa_Function(Self *self, int sel) {
  CharCanvas a;
  TextCanvas b;
  Metrics c;
  CharCanvas d;
  TextCanvas e;
  Metrics f;
  s32 g[4];
  CharCanvas h;
  TextCanvas i;
  Metrics j;
  CharCanvas k;
  TextCanvas l;
  Metrics m;
  int count;
  s8 *str;
  u8 *vramp;
#define vram ((u32)vramp)

  int t0 = target_0200aa84(self->objs[0].cell);
  vramp = (u8 *)0x6600000;
  target_0208b0c4(&a, (u8 *)(vram + t0 * 128), 0x14, 2, 4);
  a.methods->clear(&a, 0);
  target_0203734c(&b, &a, target_021a0a38, 0, 1);
  target_0200bf04(&b, 0, 4, 1, target_0200c3cc(target_021a2760, sel + 0x210400),
                  target_0200bd84, &c);
  self->objs[0].x = ((u32)(0xa0 - c.v[2]) >> 1) + 0x80;

  count = 0;
  for (int n = 0; n < 4; n++) {
    str = target_0200c3cc(target_021a2760, n + (sel * 4 + 0x210200));
    if (str == 0 || *str == 0)
      break;
    target_0208b0c4(&d, (u8 *)(vram + target_0200aa84((u8 *)&self->objs[n + 9] + 0xc8) * 128), 6, 2, 4);
    d.methods->clear(&d, 0);
    target_0203734c(&e, &d, target_021a0a38, 0, 1);
    target_0200bf04(&e, 1, 4, 1, str, target_0200bd84, &f);
    int v = (s16)f.v[1];
    if (v < 0)
      v = 0;
    if (v >= 0x14)
      v = 0x13;
    target_02011960(&self->objs[n + 5], 0, v);
    count++;
  }

  for (int n = 0; n < 4; n++) {
    if (n < count) {
      target_0200ea20(&self->objs[n + 1], 1);
      target_0200ea20(&self->objs[n + 9], 1);
      target_0200ea20(&self->objs[n + 5], 1);
      target_0200ea20(&self->objs[n + 13], 1);
    } else {
      target_0200ea20(&self->objs[n + 1], 0);
      target_0200ea20(&self->objs[n + 9], 0);
      target_0200ea20(&self->objs[n + 5], 0);
      target_0200ea20(&self->objs[n + 13], 0);
    }
  }

  target_020b68d0(g, 0x10);
  for (int n = 0; n < count; n++) {
    str = target_0200c3cc(target_021a2760, n + (sel * 4 + 0x210000));
    if (str == 0 || *str == 0)
      continue;
    target_0208b0c4(&h, (u8 *)(vram + target_0200aa84(self->cell) * 128), 0x18, 0x10, 4);
    target_0203734c(&i, &h, target_021a0a38, 0, 1);
    target_0200bf04(&i, 5, 3, 1, str, target_0200bd84, &j);
    g[n] = j.v[1];
  }

  int y = 2;
  target_0208b0c4(&k, (u8 *)(vram + target_0200aa84(self->cell) * 128), 0x18, 0x10, 4);
  k.methods->clear(&k, 0);
  target_0203734c(&l, &k, target_021a0a38, 0, 0);
  for (int n = 0; n < count; n++) {
    str = target_0200c3cc(target_021a2760, n + (sel * 4 + 0x210000));
    if (g[n] < 2)
      y += 6;
    target_0200bf04(&l, 5, y, 1, str, target_0200bd84, &m);
    y = (g[n] - 1) * 0xb + y + 0x14;
    if (g[n] < 2)
      y += 5;
  }

  int yy = 0x48;
  for (int n = 0; n < count; n++) {
    self->objs[n + 13].y = yy;
    self->objs[n + 1].y = yy - 2;
    self->objs[n + 5].y = yy;
    self->objs[n + 9].y = yy - 3;
    if (g[n] < 2) {
      target_02011960(&self->objs[n + 13], 0, 0);
      yy += 0x1f;
    } else {
      target_02011960(&self->objs[n + 13], 0, g[n] - 2);
      yy += (g[n] - 2) * 0xb + 0x1f;
    }
  }
}