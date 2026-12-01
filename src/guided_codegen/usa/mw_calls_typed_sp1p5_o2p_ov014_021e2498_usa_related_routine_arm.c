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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021b8e24;
extern M2C_UNK target_021e2c00;
extern s32 *target_021cb850;
extern s32 target_021a2760;
extern s32 target_021a2c10;
extern s32 target_021a2c24;
extern s32 target_021a2c28;
extern s32 target_021b5d24;
extern u8 target_021a2b6e;
s32 target_0200aa84(void *);
s32 target_02032274(s32, s32);
s32 target_021e2330(void *, M2C_UNK *, s32);
s32 target_021e2378(void *, s32);
s32 target_021e25fc(void *, s32);
s32 target_021e2648(void);
s32 target_021e268c(void);
s8 * target_0200c3cc(M2C_UNK *, s32);
void target_01ff8398(void *, s32);
void target_01ff87cc(void *, s32, s32);
void target_01ff89bc(void *, s32, s32, u8);
void target_01ff8f88(void *, s32, s32, s32, s32);
void target_02005ba4(void *, s32);
void target_02005f8c(void *, s32);
void target_0200aa2c(void *, s16);
void target_0200ea20(void *, s32);
void target_0200f144(void *, void *, u16, s32);
void target_02011960(void *, s32, s32);
void target_02012198(void *, s32, s32, s32, u8);
void target_02017330(void *);
void target_020386ec(void *, void *, s32, s32);
void target_020388fc(void *, void *, s32, s32, u8, s16, s16, s32);
void target_0203a2dc(void *, u32);
void target_02095568(s32, void *, u32);
void target_020955c4(u32 *, s32, u32);
void target_021e1994(void *);
void target_021e1a10(void *);
void target_021e1ad0(void *);
void target_021e1b2c(void *);
void target_021e1e3c(void *);

s32 ov014_021e2498_usa_related_routine(void *arg0, s32 *source, s32 arg1, s32 arg2)
{
  s32 temp_r4;
  s32 *new_var;
  if (source == NULL) return 0;
  if ((arg1 < 0) || (arg1 >= 4))
  {
    return 0;
  }
  if ((arg2 < 0) || (arg2 >= 4))
  {
    return 0;
  }

  if (target_021e2330(arg0, source, arg1) == 0)
  {
    return 0;
  }
  new_var = &target_021b5d24;
  if (target_021e2330(arg0, new_var, arg2) != 0)
  {
    return 0;
  }
  target_021e2378(arg0, arg2);
  temp_r4 = target_02032274((s32) new_var, arg2);
  target_020955c4((u32 *) target_02032274((s32) source, arg1), temp_r4, 0xC00U);
  return 1;
}
