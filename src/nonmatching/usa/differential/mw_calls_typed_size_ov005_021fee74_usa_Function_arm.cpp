typedef unsigned char u8;
typedef short s16;
typedef int s32;

struct Size {
  s32 w, h;
};
struct Color {
  u8 a, b;
};

extern "C" {
extern s32 target_021a2bc8;
extern u8 *target_021a2b90;
extern s32 target_021a2b84;
extern u8 target_021a2760[];
void target_0200b8a0(void);
void target_020b68d0(void *, int);
void target_02201a5c(u8 *, u8 *, int, int);
void target_0200ea20(void *, int);
void target_020956d8(void *, void *, int);
u8 *target_0200c3cc(void *, int);
void target_02011960(void *, int, int);
void target_021f84b0(u8 *);
Size target_021f7e90(void *, void *);
Color target_02037360(int);
void target_0208b9cc(void *, int, int, int, void *, void (*)(void), int,
                     Color);
void target_0200aa2c(void *, int);
void target_021fed60(u8 *, int, int, int);
int target_02202ae0(u8 *, int, u8 *, int);
void target_01ff87cc(void *, int, int);
void target_02202574(u8 *);
void target_022026c4(u8 *, u8 *);
}

typedef void (*VFunc)(void *, int);

#define W(o) (*(s32 *)(self + (o)))
#define H(p, o) (*(s16 *)((p) + (o)))
#define DATA target_021a2b90
#define SLOT(n, j, k) (*(s32 *)(DATA + (n) * 0xa8 + (j) * 0x38 + (k) * 0x1c + 0x1100))

extern "C" void ov005_021fee74_usa_Function(u8 *self, int b) {
  int none, i, j, k, n, anim, show, active, label, xoff, mode, vis, r;
  u8 *spr, *icon, *s;
  char buf[0x13];
  ((VFunc *)*(u8 **)(self + 0x28c14))[1](self + 0x28c00, 0);
  none = b == 0;
  for (i = 0; i < 5; i++) {
    spr = self + 0x9b44 + i * 0x170;
    target_020b68d0(buf, 0x13);
    show = 0;
    active = 0;
    n = i + target_021a2bc8 * 5;
    label = 0;
    anim = -1;
    target_02201a5c(self, spr, 0, 1);
    target_0200ea20(spr, 0);
    target_020956d8(DATA + 0x2e4 + n * 0x13, buf, 0x13);
    buf[0x12] = 0;
    if (DATA[n + 0x69a] == 0) {
      s = target_0200c3cc(target_021a2760, b != 0 ? 0x700a2 : 0x7009e);
      if (s != 0) {
        target_020956d8(s, buf, 0x13);
        buf[0x12] = 0;
      }
      if (b != 0)
        label = 1;
      if (b != 0) {
        active = 1;
        show = 1;
      }
    } else if (DATA[n + 0x6cc] == 0) {
      show = 1;
      anim = 0x9e;
      if (b != 0)
        active = 1;
    } else {
      active = 1;
      show = 1;
      anim = 0x9d;
    }
    if (show != 0) {
      target_0200ea20(spr, 1);
      if (active == 0)
        target_02011960(spr, 2, 0);
      if (target_021a2b84 < 0 && active != 0) {
        target_02201a5c(self, spr, 1, 0);
        target_021a2b84 = i;
        W(0x255c) = 0;
        if (b != 0)
          target_021f84b0(self);
      }
    }
    xoff = -0x1e;
    mode = 1;
    if (label != 0) {
      Size sz = target_021f7e90(self + 0x28c18, buf);
      xoff = -(sz.w / 2);
      mode = 3;
    }
    {
      int y = H(spr, 0x16) - 5;
      int x = H(spr, 0x14);
      Color c = target_02037360(W(0x28c1c));
      target_0208b9cc(self + 0x28c18, x + xoff, y, mode, buf,
                      target_0200b8a0, 0, c);
    }
    icon = self + 0xa274 + i * 0x170;
    if (anim >= 0)
      target_0200aa2c(icon + 0xc8, anim);
    target_0200ea20(icon, anim >= 0);
    target_021fed60(self, i, n, b);
    for (j = 0; j < 3; j++) {
      for (k = 0; k < 2; k++) {
        u8 *o = self + 0xb804 + i * 0x8a0 + j * 0x2e0 + k * 0x170;
        vis = (none && active && SLOT(n, j, k) != 0) ? 1 : 0;
        target_0200ea20(o, vis);
        if (none)
          r = SLOT(n, j, k) != 0;
        else
          r = 0;
        if (r != 0)
          r = target_02202ae0(self, j,
                              DATA + 0x31c8 + n * 0x600 + j * 0x200 + k * 0x100,
                              0);
        target_0200aa2c(o + 0xc8, (s16)((r != 0 ? 0xa4 : 0xa1) + j));
      }
    }
  }
  target_01ff87cc(self + 0x28bd8, 0x16, 0x20);
  target_02202574(self);
  if (target_021a2b84 >= 0)
    target_022026c4(self, self + 0x9b44 + target_021a2b84 * 0x170);
}
