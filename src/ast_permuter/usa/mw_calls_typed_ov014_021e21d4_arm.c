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


M2C_UNK target_0200ea20();
M2C_UNK target_02011960();
extern s32 target_021a2c10;
extern s32 target_021a2c24;
extern s32 target_021a2c28;
s32 target_021e25fc();
s32 target_021e2648();

void ov014_021e21d4_usa_ast(void *arg0)
{
  void *temp_r0;
  if (target_021a2c24 == 1)
  {
    target_0200ea20(arg0 + 0x2C44, 0);
    target_0200ea20(arg0 + 0x2DB4, 0);
    target_0200ea20(arg0 + 0x2F24, 0);
  }
  switch (target_021a2c10)
  {
    case 0:
      if (target_021e25fc(arg0, target_021a2c28) != 0)
    {
      target_0200ea20(arg0 + 0x316C, 0);
      target_0200ea20(arg0 + 0x32DC, 0);
      target_0200ea20(arg0 + 0x3694, 0);
      target_0200ea20(arg0 + 0x3804, 0);
      target_0200ea20(arg0 + 0x3524, 1);
      target_02011960((s32) (arg0 + 0x3524), 0, 2);
      return;
    }
      target_0200ea20(arg0 + 0x3524, 1);
      target_02011960((s32) (arg0 + 0x3524), 0, 0);
      return;

    case 1:
      temp_r0 = arg0;
      temp_r0 = temp_r0 + 0x3524;
      if (target_021e2648(arg0) != 0)
    {
      target_0200ea20(temp_r0, 0);
      return;
    }
      target_0200ea20(temp_r0, 1);
      target_02011960((s32) (arg0 + 0x3524), 0, 0);
      return;

  }

}



