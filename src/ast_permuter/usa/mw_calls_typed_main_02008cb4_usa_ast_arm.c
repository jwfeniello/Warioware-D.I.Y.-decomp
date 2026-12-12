/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocTilemapBuffer main_02008cb4_usa_ast
#define AllocWithFlags target_02002730
#define ReleaseTileBuffer target_02008dec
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


u32 * AllocWithFlags();
void ReleaseTileBuffer();

void AllocTilemapBuffer(void *arg0, u16 arg1, u16 arg2)
{
  int new_var;
  s32 var_r3;
  ReleaseTileBuffer();
  *((u16 *) (((u8 *) arg0) + 0xA)) = arg1;
  *((u16 *) (((u8 *) arg0) + 0xC)) = arg2;
  if ((*((u16 *) (((u8 *) arg0) + 0xE))) == 1)
  {
    var_r3 = 1;
  }
  else
  {
    var_r3 = 2;
  }
  new_var = (*((u16 *) (((u8 *) arg0) + 0xA))) * (*((u16 *) (((u8 *) arg0) + 0xC)));
  *((u16 *) (((u8 *) arg0) + 8)) = (u16) (new_var * var_r3);
  *((u32 **) (((u8 *) arg0) + 4)) = AllocWithFlags((u32) (*((u16 *) (((u8 *) arg0) + 8))), 0);
}



