/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBitmapPixel main_0200962c_usa_related_routine
#define GetBitmapRowAddress target_020094d4
#define GetTilemapCellAddress target_020099ec
/* NAMES END */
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

struct Data_func_0200967c_arg0 {
    u8 padding_0[10];
    u16 field_a;
};
struct Data_GetTilemapCellAddress_arg0 {
    u8 padding_0[10];
    u16 field_a;
};
u16 * GetTilemapCellAddress(struct Data_GetTilemapCellAddress_arg0 *, u32, s32);


extern u16 *GetBitmapRowAddress(void *, u32);

s32 GetBitmapPixel(struct Data_func_0200967c_arg0 *arg0, u32 arg1 )
{
  s32 var_r1;
  u16 *temp_r0;
  u16 var_r2;
  if (arg1 >= ((u32) (*((u16 *) ((u8 *)arg0+8)))))
  {
    return 0;
  }
  temp_r0 = GetBitmapRowAddress(arg0,arg1);
  var_r2 = 0;
  if ((*((u16 *) (((u8 *) arg0) + 0xE))) == 1)
  {
    var_r1 = 1;
  }
  else
  {
    var_r1 = 2;
  }
  switch (var_r1)
  {
    case 2:
      var_r2 = *temp_r0;
      break;

    case 1:
      var_r2 = *((unsigned char *)(temp_r0));
      break;

  }

  return (s32) var_r2;
}
