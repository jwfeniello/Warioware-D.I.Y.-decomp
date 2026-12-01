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
extern M2C_UNK target_0219f010;
extern s32 target_0219f120;
extern s32 target_0219f920;
s32 target_0200355c(s32 *, u32, u32, s32);
s32 target_020038a0(void);
s32 target_02003928(M2C_UNK *, u32, u32, s32);
s32 target_02003ab4(void);
s32 target_02003acc(void);
s32 target_02007600(M2C_UNK *, M2C_UNK *, u32, u32);
s32 target_020076b4(M2C_UNK *);
s32 target_0208dce0(s32 *);
s32 target_0208dea0(s32, s32);
s32 target_0208e930(void *, s32);
s32 target_02093410(void *);
s32 target_020936b0(s32);
void target_0200274c(void);
void target_02007780(void *);
void target_0208bf3c(void);
void target_0208c368(void **, s8);
void target_0208dba4(s32 *);
void target_0208dd2c(s32 *, s32);
void target_02092b9c(u16);
void target_02093be4(void *);
void target_02093c68(void *);
void target_02093df0(s32, s32);
void target_02093e0c(M2C_UNK *, s32);
void target_02095540(s32 *, M2C_UNK *, s32);
void target_02095568(s32, void *, u32);


void main_02005e68_usa_ast(void *arg0)
{
  s32 *temp_r0;
  s32 var_r4;
  void *temp_r0_2;
  void *temp_r8;
  var_r4 = 0;
  do
  {
    temp_r8 = (arg0 + (var_r4 * 4)) + 0xD5030;
    temp_r0 = *((s32 **) (((u8 *) temp_r8) + 4));
    if (temp_r0 != 0)
    {
      target_0208dba4(temp_r0);
    }
    temp_r0_2 = arg0;
    temp_r0_2 = temp_r0_2 + (var_r4 * 4);
    *((s32 **) (((u8 *) temp_r8) + 4)) = 0;
    if ((*((s32 *) (((u8 *) temp_r0_2) + 0xD4000))) != 0)
    {
      target_0200274c();
      *((s32 *) (((u8 *) temp_r0_2) + 0xD4000)) = 0;
    }
    var_r4 += 1;
  }
  while (var_r4 < 2);
}



