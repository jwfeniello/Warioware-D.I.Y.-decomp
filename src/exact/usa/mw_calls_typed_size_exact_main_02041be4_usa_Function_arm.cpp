typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))

#define RESET_ANIM(p)                                     \
  do {                                                    \
    u8 *q_ = (p);                                         \
    if (q_ != 0) {                                        \
      target_0200d814(q_ + 0x24);                         \
      target_0200d78c(q_ + 0x24, 0, -1, 0, 0, 0, 1);      \
    }                                                     \
  } while (0)

extern "C" {
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern const u8 target_020b8030[];
extern const s16 target_020b805c[];
extern const s16 target_020b8086[];
void target_02042420(void *, void *);
void target_0200d814(void *);
void target_0200d78c(void *, int, int, int, int, int, int);
void target_02042e00(void *, s32, int);
int target_02007eb0(s32);
void target_02007a08(void *, int, s32, int, int);
int target_02009c9c(s32);
void target_02008e20(void *, int);
void target_0200906c(void *, int, int, int, int, void *, int, int);
void target_02009578(void *, int, int, int, int, int);
void target_02009770(void *, int, int, int, int, int);
void target_02042a60(void *, int, int, int, int, int, int);
void target_020423c8(void *);

void main_02041be4_usa_Function(u8 *obj) {
  int i, j, k;
  U8(obj, 0x1c6) = 0;
  if (PTR(obj, 0x220) != 0)
    target_02042420(obj, PTR(obj, 0x220));
  RESET_ANIM(PTR(obj, 0x224));
  RESET_ANIM(PTR(obj, 0x228));
  RESET_ANIM(PTR(obj, 0x22c));
  RESET_ANIM(PTR(obj, 0x230));
  for (i = 0; i < 15; i++)
    RESET_ANIM(PTR(obj + i * 4, 0x234));
  for (j = 0; j < 6; j++)
    RESET_ANIM(PTR(obj + j * 4, 0x270));
  for (k = 0; k < 3; k++)
    RESET_ANIM(PTR(obj + k * 4, 0x288));
  for (i = 0; i < 6; i++)
    target_02042e00(obj, S32(obj + i * 4, 0x294), 0);
  target_02042e00(obj, S32(obj, 0x2ac), 0);

  u8 *bg = target_021a0a6c + target_02007eb0(S32(obj, 0xd8)) * 0xc;
  target_02007a08(bg, 0xa0, S32(obj, 0xe0), U8(obj, 0x1d0) << 5, 0x20);
  target_02007a08(bg, 0xb8, S32(obj, 0xe0), (U8(obj, 0x1d1) << 5) + 0x18, 8);

  u8 *tm = target_021a0ad0 + target_02009c9c(S32(obj, 0xd8)) * 0x14;
  target_02008e20(tm, 0);
  switch (S32(obj, 0x1c8)) {
  case 0: {
    int base = U8(obj, 0x1c5) != 0 ? 0 : 2;
    target_0200906c(tm, 0, 0, 0x18, 0x12, obj + 0x188, 0, (base + ((u32)U8(obj, 0x1d2) >> 3)) * 0x12);
    break;
  }
  case 1:
    target_0200906c(tm, 0, 0, 0x18, 0x12, obj + 0x188, 0, U8(obj, 0x1d2) * 0x12);
    target_0200906c(tm, 10, 7, 4, 4, obj + 0x188, 0x18, U8(obj, 0x1d3) << 2);
    break;
  case 2:
    target_0200906c(tm, 0, 0, 0x18, 0x12, obj + 0x188, 0, 0);
    target_0200906c(tm, 9, 6, 6, 6, obj + 0x188, 0x18, U8(obj, 0x1d3) * 6);
    break;
  }
  target_02009578(tm, 0, 0, 0x18, 0x12, 5);
  if (U8(obj, 0x1c5) != 0)
    target_02009770(target_021a0ad0 + target_02009c9c(S32(obj, 0xd8)) * 0x14, 10, 4, 0x2a0, 0xc, 8);
  s32 m = S32(obj, 0x1c8);
  target_02042a60(obj, target_020b805c[m], target_020b8086[m], 0x10, 3, target_020b8030[m], 0x3c0);
  target_020423c8(obj);
}
}
