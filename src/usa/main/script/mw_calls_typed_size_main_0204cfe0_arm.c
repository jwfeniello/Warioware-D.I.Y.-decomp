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


extern M2C_UNK target_020c97d8;
u16 *  target_020059b4_a2(void *, s32);
u16 * target_020059b4(void *);
u8 target_020059d8(void *);
u8 target_020059e0(void *);
void target_0200d814(void *);
void target_0200ee98(void *);
void target_02011960(void *, s32, s32);
void target_0204d0bc(void *);

void main_0204cfe0_usa_ast(void *arg0)
{
  s32 temp_r1;
  s32 temp_r1_2;
  s32 var_r0;
  u16 temp_r5;
  u16 new_var;
  if ((*((s32 *) (((u8 *) (&target_020c97d8)) + 0x814))) != 1)
  {
    return;
  }
  temp_r1 = *((s32 *) (((u8 *) arg0) + 0x120));
  if (temp_r1 == 0)
  {
    return;
  }
  if ((*((u16 *) (((u8 *) target_020059b4_a2(&target_020c97d8, temp_r1)) + 4))) != 0)
  {
    var_r0 = 1;
  }
  else
  {
    var_r0 = 0;
  }
  if (var_r0 != 0)
  {
    if (target_020059d8(&target_020c97d8) != 0)
    {
      target_0200ee98((void *) (*((s32 *) (((u8 *) arg0) + 0x120))));
      target_0200d814((*((s32 *) (((u8 *) arg0) + 0x120))) + 0x24);
      target_02011960((void *) (*((s32 *) (((u8 *) arg0) + 0x120))), 0, 1);
      *((s32 *) (((u8 *) (*((s32 *) (((u8 *) arg0) + 0x120)))) + 0xF4)) = 0;
    }
    temp_r5 = *((u16 *) (((u8 *) target_020059b4(&target_020c97d8)) + 2));
    new_var = *target_020059b4(&target_020c97d8);
    temp_r1_2 = *((s32 *) (((u8 *) arg0) + 0x120));
    *((u16 *) (((u8 *) temp_r1_2) + 0x14)) = (u16) new_var;
    *((s16 *) (((u8 *) temp_r1_2) + 0x16)) = (s16) (temp_r5 + 0xC0);
    return;
  }
  if (target_020059e0(&target_020c97d8) == 0)
  {
    return;
  }
  target_02011960((void *) (*((s32 *) (((u8 *) arg0) + 0x120))), 0, 0);
  target_0204d0bc(arg0);
}



