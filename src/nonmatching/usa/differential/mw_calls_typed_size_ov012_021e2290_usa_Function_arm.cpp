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
void target_02037bd4(void *, int, int, int, int);
int target_0200c3cc(void *, int);
void target_020388fc(void *, void *, int, int, int, int, int, int);
void target_02038290(void *, int, s32, s32, u32, u32, u32, u32, u32, u32, u32, u32);
int target_02030a34(void *, int, int);
void target_02038ab8(void *, int, void *, int);
void target_02005ba4(void *, int);
void target_02038514(void *, u32, u32, u32, u32);

extern s32 target_021a2ca8;
extern s32 target_021a2ca4;
extern u8 target_021cad24[];
extern u8 target_021ecd00[];
extern u8 target_021a2760[];
extern Pair target_020bfc00;
}

#define E(o) (*(s32 *)(target_021ecd00 + (o)))
#define POS(o) E(o), E((o) + 4) - 0x70
#define NUL target_020bfc00.a, target_020bfc00.b
#define STATE (*(s16 *)(self + 0x296a))
#define PANEL(id) \
  target_020388fc(self, self + 0x27f8, target_0200c3cc(target_021a2760, id), 0x260, 1, 0xb, 0xc, 0x14)

extern "C" void ov012_021e2290_usa_Function(u8 *self, int arg) {
  switch (STATE) {
  case 0:
    if (target_021a2ca8 == 0) {
      target_02037bd4(self, arg, 0, 1, 0);
      PANEL(0xa000b);
      target_02038290(self, 0, POS(0x118), NUL, NUL, NUL, NUL);
    } else if (target_02030a34(*(u8 **)(target_021cad24 + 0xb2c), target_021a2ca8 - 1, 0) == 0) {
      target_02037bd4(self, arg, 0, 1, 0);
      target_02038ab8(self, 0xa000f, self + 0x27f8, 0x260);
      target_02038290(self, 0, POS(0x158), NUL, POS(0xb0), POS(0x278), NUL);
    } else {
      target_02005ba4(self + 0x285c, 3);
      PANEL(0xa0010);
      target_02038514(self, NUL, NUL);
    }
    break;
  case 1:
    target_02037bd4(self, arg, 0, 1, 0);
    PANEL(0xa000e);
    target_02038290(self, 0, POS(0x270), NUL, NUL, NUL, NUL);
    break;
  case 2:
    target_02037bd4(self, arg, 0, 1, 0);
    PANEL(target_021a2ca4 + 0xa000c);
    target_02038290(self, 0, POS(0x130), NUL, NUL, NUL, NUL);
    break;
  }
}
