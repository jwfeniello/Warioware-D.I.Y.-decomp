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

extern M2C_UNK target_020c975c;
extern s32 target_021f23cc;
extern s32 target_021f23dc;
extern s32 target_021f23f0;
s32 target_01ff8540(void *, M2C_UNK *, s32, s32);
s32 target_0204fbf4();
s32 target_02066c40();
s32 target_02066c54();
s32 target_02093424(void *);
s32 target_02093548(void);
s32 target_02094b6c(void);
s32 target_02094b80(s32);
void * target_021e1b58(void *, void *);
void target_01ff82f0(void *, s32, u32);
void target_02007994(void *, u32);
void target_02007a58(s32, M2C_UNK *, s32);
void target_02009380(void *, M2C_UNK *, s32, s32);
void target_0200ea20(void *, s32);
void target_0204f7b8(s32 *);
void target_0205122c(void *);
void target_02066c64();
void target_02067160(void **, void *);


s32 main_02066d78_usa_ast(void **arg0)
{
  s32 temp_r0;
  void *temp_r4;
  temp_r4 = *arg0;
  *((s32 *) (((u8 *) temp_r4) + 0x5D0)) = 0;
  *((s32 *) (((u8 *) temp_r4) + 0x5CC)) = 0;
  temp_r0 = (*((s32 *) (((u8 *) temp_r4) + 0x5C8)) = target_0204fbf4(0x20, 4, target_02066c40, target_02066c54, target_02066c64));
  if (temp_r0 != 0)
  {
    return 1;
  }
  return 0;
}



