typedef unsigned char u8;
typedef short s16;
typedef int s32;

struct Pair {
  s32 x, y;
};
struct Sprite {
  u8 pad[0x14];
  s16 x, y;
  u8 pad2[8];
  u8 low : 7, hidden : 1;
  u8 rest[0xc8 - 0x21];
  u8 label[0x170 - 0xc8];
};

extern "C" {
extern u8 *target_021a2b34;
extern u8 target_02204fa0[];
extern u8 target_021a2760[];
extern Pair target_022055f8;
void target_021ff3b8(u8 *);
int target_0201dc78(u8 *);
void target_021fff34(u8 *, int, int, Pair);
void target_021ff934(u8 *);
int target_021ff568(u8 *);
void target_0201de8c(u8 *, int);
u8 *target_0201dfa8(u8 *, int);
int target_0201dc54(u8 *);
void target_020b68d0(void *, int);
u8 *target_0200c3cc(void *, int);
void target_0200aa2c(void *, int);
void target_02201974(u8 *, void *, int, int, int, int);
void target_01ff87cc(void *, int, int);
void target_02201bec(u8 *, int, int);
void target_02201b00(u8 *, u8 *, Pair);
}

typedef void (*VFunc)(void *, int);

#define W(o) (*(s32 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))

extern "C" void ov005_021fd574_usa_Function(u8 *self) {
  int has, done, ok, hit, used;
  unsigned i;
  unsigned k;
  Sprite *spr;
  u8 *mgr;
  u8 *name;
  u8 *str;
  char buf[0x13];
  target_021ff3b8(self);
  has = **(u8 **)(self + 0x28e7c);
  mgr = target_021a2b34;
  done = 0;
  if (has != 0) {
    if (target_0201dc78(mgr) == 1) {
      target_021fff34(self, 1, 0, *(Pair *)(target_02204fa0 + 0x600));
      done = 1;
    } else {
      target_021ff934(self);
    }
  }
  hit = 0;
  ((VFunc *)*(u8 **)(self + 0x28c14))[1](self + 0x28c00, 0);
  if (has != 0 && done == 0) {
    if (target_0201dc78(mgr) != 0)
      target_021ff934(self);
    else if (mgr[0x23c4] == 0)
      target_0201de8c(mgr, target_021ff568(self));
  }
  i = 0;
  ok = done == 0;
  for (; i < 3; i++) {
    if (has != 0 && ok != 0)
      name = target_0201dfa8(mgr, i);
    else
      name = 0;
    used = 0;
    target_020b68d0(buf, 0x13);
    str = target_0200c3cc(target_021a2760, 0x7009e);
    if (str != 0) {
      for (k = 0; k < 0x12; k++)
        buf[k] = str[k];
      buf[0x12] = 0;
    }
    spr = &((Sprite *)(self + 0x94ac))[i];
    if (name != 0 && has != 0 && done == 0 && target_0201dc54(mgr) == 0) {
      for (k = 0; k < 0x13; k++)
        buf[k] = name[k];
      buf[0x12] = 0;
      used = 1;
      target_0200aa2c(spr->label, 0x6d);
    } else {
      target_0200aa2c(spr->label, 0x6b);
      if (B(0x25a1) == 0 && i == W(0x25a4))
        hit = 1;
    }
    target_02201974(self, buf, spr->x, spr->y, 0x12, 1);
    spr->hidden = used == 0;
  }
  spr = &((Sprite *)(self + 0x94ac))[3];
  target_02201974(self, target_0200c3cc(target_021a2760, W(0x28e4c)), spr->x, spr->y, 0x12, 1);
  target_01ff87cc(self + 0x28bd8, 0x16, 0x20);
  if (hit != 0) {
    B(0x25a1) = 1;
    target_02201bec(self, 1, 0);
    target_02201b00(self, (u8 *)&((Sprite *)(self + 0x94ac))[3], target_022055f8);
  }
}
