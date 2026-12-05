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
int target_02030964(void *, int);
int target_0203135c(void *);
int target_0203137c(void *);
void target_02005ba4(void *, int);
void target_02038ab8(void *, int, void *, int);
void target_02038514(void *, u32, u32, s32, s32);
int target_0200c3cc(void *, int);
void target_020388fc(void *, void *, int, int, int, int, int, int);
int target_021e9f64(void *);
int target_021e9fb8(void *);
int target_021e9ffc(void *);
int target_021e9e10(void *);
int target_021e9e64(void *, int);
int target_021e9ebc(void *);
int target_021e9f10(void *);
void target_02037bd4(void *, int, int, int, int);
void target_0200f274(void *, int);
void target_02038ca0(void *, void *, int);
void target_02012198(void *, int, int, int, int);
void target_02005f8c(void *, int);
void target_0200ee5c(void *, int, u32, u32);

extern s32 target_021a2ca8;
extern s32 target_021a2ca4;
extern s32 target_021a2bd4;
extern u8 *target_021cb850;
extern u8 target_021cad24[];
extern u8 target_021ecd00[];
extern u8 target_021a2760[];
extern u8 target_020ca010[];
extern Pair target_020bfc00;
}

#define W(o) (*(s32 *)(self + (o)))
#define E(o) (*(s32 *)(target_021ecd00 + (o)))
#define STATE (*(s16 *)(self + 0x296a))
#define SHOW(r) target_02037bd4(self, arg, 0, (r) != 0 ? 3 : 1, 0)
#define OPEN(r, o)                                                             \
  do {                                                                         \
    SHOW(r);                                                                   \
    self[0x58] |= 0x80;                                                        \
    target_0200f274(self + 0x38, 8);                                           \
    W(0xec) = E(o);                                                            \
    W(0xf0) = E((o) + 4) - 0x70;                                               \
  } while (0)

extern "C" void ov012_021e1d58_usa_Function(u8 *self, int arg) {
  switch (STATE) {
  case 0: {
    int n = target_021a2ca8 - 1;
    if (n >= 0 && target_02030964(target_021cb850, n) == 0 &&
        target_0203135c(target_021cb850) == 0) {
      target_02005ba4(self + 0x285c, 3);
      target_02038ab8(self, 0xa000a, self + 0x27f8, 0x260);
      target_02038514(self, target_020bfc00.a, target_020bfc00.b, E(0x388), E(0x38c) - 0x70);
      return;
    }
    break;
  }
  case 2:
    if (target_021a2ca4 == 0) {
      if (target_0203137c(*(u8 **)(target_021cad24 + 0xb2c)) == 0) {
        target_02005ba4(self + 0x285c, 3);
        int s = target_0200c3cc(target_021a2760, 0xa0009);
        target_020388fc(self, self + 0x27f8, s, 0x260, 1, 0xb, 0xc, 0x14);
        target_02038514(self, target_020bfc00.a, target_020bfc00.b, target_020bfc00.a,
                        target_020bfc00.b);
        return;
      }
    } else if (target_021a2ca4 == 1) {
      OPEN(target_021e9f64(self), 0x120);
      return;
    }
    break;
  case 3:
    if (target_021a2bd4 == 0) {
      OPEN(target_021e9fb8(self), 0x1c0);
      return;
    } else if (target_021a2bd4 == 1) {
      OPEN(target_021e9ffc(self), 0x2a0);
      target_02038ca0(self, self + 0x2578, target_0200c3cc(target_021a2760, 0xa001d));
      return;
    }
    break;
  }

  switch (STATE) {
  case 0:
    if (target_021a2ca8 == 0) {
      SHOW(target_021e9e10(self));
    } else {
      SHOW(target_021e9e64(self, target_021a2ca8 - 1));
    }
    break;
  case 1:
    SHOW(target_021e9ebc(self));
    break;
  case 2:
    if (target_021a2ca4 == 0) {
      SHOW(target_021e9f10(self));
    } else {
      SHOW(target_021e9f64(self));
    }
    break;
  case 3:
    if (target_021a2bd4 == 0) {
      SHOW(target_021e9fb8(self));
    } else {
      SHOW(target_021e9ffc(self));
    }
    break;
  }
  target_02012198(self + 0x1e414, 2, 0x10, 1, 1);
  W(0x1e4c8) = E(0x390);
  W(0x1e4cc) = E(0x394) - 0x70;
  target_02005f8c(target_020ca010, 0x10);
  if (STATE == 0 && target_021a2ca8 != 0) {
    target_0200ee5c(self + 0xcca4, 0, target_020bfc00.a, target_020bfc00.b);
    target_0200ee5c(self + 0xd05c, 0, target_020bfc00.a, target_020bfc00.b);
  }
}
