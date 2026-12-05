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
int target_0202da58(void *);
void target_021e00d8(void *);
void target_021e5844(void *);
void target_021e4774(void *);
void target_020956d8(void *, void *, int);
void target_021e8c5c(void *);
void target_021e914c(void *);
void target_021e787c(void *);
void target_021e7c8c(void *);
int target_0200c3cc(void *, int);
void target_020388fc(void *, void *, int, int, int, int, int, int);
void target_02038514(void *, u32, u32, u32, u32);
void target_02005ba4(void *, int);
void target_02012198(void *, int, int, int, int);

extern u8 target_021a2b66[];
extern u8 target_021a5d24[];
extern s32 target_021a2cb0;
extern s32 target_021a2ca8;
extern s32 target_021a2c98;
extern s32 target_021a2c9c;
extern u8 target_021cad24[];
extern u8 target_021a8d24[];
extern u8 *target_021cb850;
extern u8 target_021b5d24[];
extern u8 target_021b1685[];
extern u8 target_021a5e2b[];
extern u8 target_021a2760[];
extern Pair target_020bfc00;
}

#define CUR (*(u8 **)(target_021cad24 + 0xb2c))

extern "C" void ov012_021dfd4c_usa_Function(u8 *self) {
  if (target_021a2b66[0] == 0) {
    target_021e00d8(self);
  } else {
    u8 *f = target_021a5d24;
    if (target_0202da58(f) == 0) {
      CUR = target_021b5d24;
      target_021a2b66[0] = 0;
      target_021a2c98 = target_021a2ca8 - 1;
      target_021e00d8(self);
    } else {
      switch (target_021a2cb0) {
      case 0:
        if (target_021a2ca8 == 0) {
          CUR = f;
          target_021a8d24[0x101] = 0;
          target_021e00d8(self);
          target_021e5844(self);
        } else {
          CUR = f;
          target_021e00d8(self);
          target_021e4774(self);
        }
        break;
      case 1: {
        s32 mode = *(s32 *)(target_021cad24 + 0xb0c);
        target_021cb850 = target_021b5d24;
        target_021a2b66[0] = 0;
        target_021a2c98 = target_021a2ca8 - 1;
        target_021e00d8(self);
        if (mode == 0) {
          target_020956d8(target_021b1685, target_021cb850 + 0xb961, 0x114);
        } else {
          target_020956d8(target_021a5e2b + target_021a2c9c * 0x114, target_021cb850 + 0xb961, 0x114);
        }
        target_021e8c5c(self);
        target_021e914c(self);
        target_021e787c(self);
        target_021e7c8c(self);
        int str = target_0200c3cc(target_021a2760, 0xa0005);
        target_020388fc(self, self + 0x27e4, str, 0x260, 1, 0xb, 0xc, 0x14);
        target_02038514(self, target_020bfc00.a, target_020bfc00.b, target_020bfc00.a, target_020bfc00.b);
        target_02005ba4(self + 0x285c, 0x23);
        break;
      }
      }
    }
  }
  target_02012198(self + 0x1e414, 1, 0x10, 1, 1);
  *(u32 *)(self + 0x1e4c8) = target_020bfc00.a;
  *(u32 *)(self + 0x1e4cc) = target_020bfc00.b;
}
