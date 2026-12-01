/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021a0b70;
extern M2C_UNK target_021ee08c;
extern M2C_UNK target_021ee098;
extern M2C_UNK target_021ee0a4;
extern M2C_UNK target_021eee2c;
extern M2C_UNK target_021efa8c;
extern M2C_UNK target_021efad4;
extern M2C_UNK target_021efca4;
extern M2C_UNK target_021efd30;
extern M2C_UNK target_021efdc0;
extern M2C_UNK target_021f0430;
extern M2C_UNK target_021f0d50;
extern s32 target_020c0b70;
extern s32 target_021a2c44;
extern s32 target_021ee0b0;
extern s32 target_021ee0c8;
extern s32 target_021ee264;
extern s32 target_021ee330;
extern s32 target_021ee3b4;
extern s32 target_021ee4c8;
extern s32 target_021ee5e8;
extern s32 target_021ee678;
extern s32 target_021ee708;
extern s32 target_021ee854;
extern s32 target_021ee920;
extern s32 target_021eeb1c;
extern s32 target_021f03f4;
extern s32 target_021f0400;
extern s32 target_021f0410;
extern s32 target_021f0420;
extern u32 target_02215d3c;
extern u32 target_0223cecc;
extern u32 target_0223d5b0;
extern u32 target_0223db3c;
extern u32 target_0223dfa0;
extern u32 target_022465c8;
extern u32 target_02246c14;
s32 target_01ff8540(void *, M2C_UNK *, s32, s32);
s32 target_0200604c(void *, s32);
s32 target_02007eb0(s32);
s32 target_020b3f68(s32, s32);
u32 * target_0200b288(void *, M2C_UNK *, s32);
u32 * target_0200b2f4(void *, u32 *, s32);
u32 * target_0200b360(void *, M2C_UNK *, s32);
u32 * target_0200b3cc(void *, u32 *, s32);
u32 target_02007b0c(void *, void *, s32);
void target_01ff82f0(void *, s32, u32);
void target_01ff8398(void *, s32);
void target_01ff87cc(void *, s32, s32);
void target_0200136c(M2C_UNK *);
void target_0200274c(void);
void target_02005b84(void *, s32);
void target_02005ba4(void *, s32);
void target_02005bb0(void *, s32);
void target_02007a58(s32, M2C_UNK *, s32);
void target_02008ddc(void *, s16, s32);
void target_02008e20(void *, u16);
void target_02009380(void *, M2C_UNK *, s32, s32);
void target_0200aa2c(void *, s16);
void target_0200aa6c(void *, s32);
void target_0200b0d8(void *, s32, s32, s32, u8);
void target_0200b1c0(void *, s32, u32 *, s32, u8);
void target_0200d75c(s16, u8, s32, s32, s32, s32);
void target_0200d814(void *);
void target_0200ea20(void *, s32);
void target_02010eb0(void *, void *);
void target_020118bc(void *, s32, s32, s32);
void target_021e41c4(void *);
void target_021e42ec(void *, void *);
void target_021e920c(void *, s16, s16);
void target_021ed69c(void *, s32, M2C_UNK *, s32);
void target_021ed7c4(void *, s32, M2C_UNK *, s32);
void target_021ed9a8(void *, s32, M2C_UNK *, s32);
void target_021edba4(void *, s32, M2C_UNK *, s32);
void target_021edde4(void *, s32, M2C_UNK *, s32);

void ov023_021eab18_usa_cache_types(void *arg0, s32 arg1)
{
  s32 temp_r1;
  s32 temp_r4;
  u32 temp_r0;
  temp_r4 = arg1 >> 0xC;
  target_021ed7c4(arg0, temp_r4, &target_021ee0c8, 5);
  target_021ed69c(arg0, temp_r4, &target_021ee678, 0xC);
  temp_r1 = *((s32 *) (((u8 *) arg0) + 0x45014));
  if (temp_r1 != 0)
  {
    temp_r0 = (*((s32 *) (((u8 *) arg0) + 0x4500C))) - 0x2B;
    switch (temp_r0)
    {
      case 0:
        if (temp_r1 == 1)
      {
        target_0200aa2c(arg0 + 0x44DEC, 0xF);
      }
      else
      {
        target_0200aa2c(arg0 + 0x44DEC, 0x12);
      }
        target_0200ea20(arg0 + 0x44D24, 1);
        break;

      case 1:

      case 2:

      case 3:

      case 4:

      case 5:
        if (temp_r1 == 1)
      {
        target_0200aa2c(arg0 + 0x44DEC, 0x10);
      }
      else
      {
        target_0200aa2c(arg0 + 0x44DEC, 0x13);
      }
        target_0200ea20(arg0 + 0x44D24, 1);
        break;

      case 6:
        if (temp_r1 == 1)
      {
        target_0200aa2c(arg0 + 0x44DEC, 0x11);
      }
      else
      {
        target_0200aa2c(arg0 + 0x44DEC, 0x14);
      }
        target_0200ea20(arg0 + 0x44D24, 1);
        break;

      default:
        target_0200ea20(arg0 + 0x44D24, 0);
        break;

    }

  }
  if (temp_r4 <= 0x15)
  {
    return;
  }
  *((s16 *) (((u8 *) arg0) + 0x44EA8)) = 0xD1;
  *((s16 *) (((u8 *) arg0) + 0x44EAA)) = 0x70;
  target_0200aa6c(arg0 + 0x44F5C, 0xD);
  if ((*((u8 *) (arg0 + 0x46068))) != 0)
  {
    return;
  }
  target_02005ba4(arg0 + 0x46060, 0x124);
  target_021e42ec(arg0, arg0 + 0x46060);
  *((u8 *) (((u8 *) arg0) + 0x46068)) = 1U;
}
