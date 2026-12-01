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


extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0b0c;
extern s32 target_021a2760;
s8 * target_0200c3cc(M2C_UNK *, s32);
void target_02009770(void *, u32, s32, u16, u32, u32);
void target_0200e4a4(void *);
void target_0200ea20(void *, s32);
void target_0200ee2c(void *, s32);
void target_020116a4(void *, s32);
void target_02038bbc(M2C_UNK *, void *, s8 *);
void target_02038c68(void *);
void target_021e2e78(void *);
void target_021e3aa0(void *, s32);

void ov016_021e390c_usa_ast(void *arg0)
{
  void *temp_r6;
  s32 temp_r5;
  s32 var_r8;
  s32 var_r9;
  *((s32 *) (((u8 *) (&target_020c94f4)) + 0x138)) = (s32) (((*((s32 *) (((u8 *) (&target_020c94f4)) + 0x138))) & (~1)) | 8);
  *((s32 *) (((u8 *) (&target_020c94f4)) + 0x10)) = (s32) ((*((s32 *) (((u8 *) (&target_020c94f4)) + 0x10))) | 0xC);
  target_02009770(&target_021a0b0c, 4U, 0x10, 0xD358U, 0x18U, 3U);
  target_021e2e78(arg0);
  target_02038bbc((s32 *) arg0, arg0 + 0x24E8, target_0200c3cc(&target_021a2760, 0x90008));
  target_0200e4a4(arg0 + 0xC84);
  *((u8 *) (((u8 *) arg0) + 0xCB0)) = (u8) (((*((u8 *) (((u8 *) arg0) + 0xCB0))) & (~1)) | 1);
  target_02038c68(arg0);
  target_0200ea20(arg0 + 0x5B40, 1);
  target_020116a4(arg0 + 0x5B40, 0);
  target_0200ea20(arg0 + 0x6068, 1);
  target_0200ea20(arg0 + 0x61D8, 1);
  target_0200ea20(arg0 + 0x6348, 1);
  target_0200ea20(arg0 + 0x5618, 1);
  var_r8 = 0;
  temp_r6 = arg0;
  temp_r6 = temp_r6 + 0x56F0;
  do
  {
    temp_r5 = var_r8;
    temp_r5 = temp_r5 * 0x170;
    if (var_r8 != 0)
    {
      var_r9 = 1;
    }
    else
    {
      var_r9 = 0;
    }
    target_0200ea20(temp_r6 + temp_r5, var_r9);
    target_0200ee2c(temp_r6 + temp_r5, var_r9);
    var_r8 += 1;
  }
  while (var_r8 < 3);
  target_0200ea20(arg0 + 0x50F0, 1);
  target_0200ea20(arg0 + 0x54A8, 0);
  target_021e3aa0(arg0, *((s32 *) (((u8 *) arg0) + 0xC6D8)));
}



