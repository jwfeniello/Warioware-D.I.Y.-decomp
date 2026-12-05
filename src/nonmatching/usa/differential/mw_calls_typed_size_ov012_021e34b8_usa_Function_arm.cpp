typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct Pair {
  u32 a;
  u32 b;
};

extern "C" {
int target_02031188(void *, int);
void target_02005ba4(void *, int);
int target_0203135c(void *);
void target_021e88a0(void *, int);
void target_0200f084(void *, int, int, int, int);
void target_021e87d4(void *, int);
void target_0202f00c(void *, int, int);
void target_0202ff04(void *, int, int);
void target_0200f144(void *, void *, int, int);
void target_021e896c(void *, int, int);
void target_0200ee2c(void *, int);
void target_021e7318(void *);
void target_021e7c8c(void *);
void target_021e8460(void *);
void target_0200ea20(void *, int);
void target_021e7014(void *);

extern u8 *target_021cb850;
extern s32 target_021a2ca8;
extern u8 target_021ecd00[];
extern Pair target_020bfc00;
}

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define E(o) W(target_021ecd00, o)
#define SLOT W(self, 0x1e800)

extern "C" void ov012_021e34b8_usa_Function(u8 *self, u8 *obj) {
  s32 t = W(obj, 0xc);
  s32 k = t >> 12;
  s32 m = target_02031188(target_021cb850, SLOT - 1);
  if (m >= (t >> 12) && (k & 1)) {
    target_02005ba4(self + 0x285c, 0x27);
  }
  if (k > m) {
    k = m;
  }
  target_021e88a0(self, target_0203135c(target_021cb850) - k);
  if (W(obj, 0xc) < ((m + 0x1e) << 12)) {
    return;
  }
  self[0xcb0] &= ~1;
  target_0200f084(self + 0x997c, 0, 0, 8, 4);
  W(self, 0x9a30) = E(0x1f0);
  W(self, 0x9a34) = E(0x1f4) - 0x70;
  target_021e87d4(self, target_0203135c(target_021cb850) - k);
  target_0202f00c(target_021cb850, SLOT - 1, target_021a2ca8 - 1);
  if (self[0x1e818] != 0) {
    target_0202ff04(target_021cb850, SLOT - 1, target_021a2ca8 - 1);
  }
  u8 *base = self + 0x9a54;
  for (int i = 1; i <= 0xf; i++) {
    u8 *s = base + i * 0x170;
    *(u16 *)(s + 0x164) &= ~0xf000;
    s[0x20] &= ~0x80;
  }
  SLOT = -1;
  W(obj, 0x5c) = target_020bfc00.a;
  W(obj, 0x60) = target_020bfc00.b;
  target_0200f144(self + 0xb154, base + target_021a2ca8 * 0x170, 8, 4);
  target_021e896c(self, target_021a2ca8 - 1, 0);
  target_0200ee2c(self + 0xcca4, 0);
  target_0200ee2c(self + 0xd05c, 0);
  target_021e7318(self);
  target_021e7c8c(self);
  target_021e8460(self);
  self[0x28b4] &= ~0x80;
  target_0200ea20(self + 0x3d54, 1);
  target_0200ea20(self + 0x43ec, 0);
  target_021e7014(self);
  target_02005ba4(self + 0x285c, 0x23);
}
