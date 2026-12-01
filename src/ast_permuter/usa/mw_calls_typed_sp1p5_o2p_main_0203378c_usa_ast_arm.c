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
M2C_UNK ** target_0200794c(M2C_UNK **);
M2C_UNK ** target_02012b0c(M2C_UNK **);
extern M2C_UNK target_01ffe200;
extern M2C_UNK target_020b7d50;
extern M2C_UNK target_020b7d58;
extern M2C_UNK target_020b7d60;
extern M2C_UNK target_020c0ea0;
extern M2C_UNK target_020c0efc;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0a6c;
extern s32 target_020c0544;
extern s32 target_020c0588;
s32 target_01ff8024(void *);
s32 target_02005b70(void *);
s32 target_02007eb0(s32);
s32 target_02030964(s32, s32);
s32 target_020310a4(s32, s32, s32);
s32 target_020310dc(s32, s32, s32, s32);
s32 target_020313b4(s32);
s32 target_02031458(s32, s32, s32);
s32 target_02031498(s32, s32, s32, s32);
s32 target_0203237c(void *);
s32 target_020345d4(void *);
s32 target_0208e9f8(s32, s32, s32, s32, s32, s32);
s32 target_020b3f68(s32, s32);
s32 target_020b6384(s32 *, M2C_UNK *, M2C_UNK *, s32);
s8 target_02031538(s32, s32, s32);
s8 target_0203154c(s32, s32, s32);
s8 target_02031618(s32, s32);
u16 target_0203127c(s32, s32);
u8 target_02030fec(s32, s32);
u8 target_02031560(s32, s32);
u8 target_02031570(s32, s32);
u8 target_02031580(s32, s32);
void * target_02005b54(void *);
void * target_0201168c(void *, u32);
void * target_02012a90(void *);
void * target_020322c4(void *);
void target_0200274c(void);
void target_02002878(void *);
void target_02007930(void *);
void target_02007a08(void *, s32, s32, s32, u32);
void target_02007a24(void *, s32, void *);
void target_02007c60(void *, s32, s32, void *, s32);
void target_02009ecc(void *);
void target_0200aa2c(void *, s16);
void target_0200d78c(s16, u8, u8, s32, s32, s32, s32);
void target_0200d814(void *);
void target_0200ea20(void *, s32);
void target_020116a4(void *, s32);
void target_0201683c(void *);
void target_0203378c(s32);
void target_02034480(void *);
void target_0208c368(void **, s8);
void target_0208c3b0(void **, s32, s32);
void target_0208c3d0(void **, s32, s8);
void target_0208c3f0(void **, u16);
void target_02095568(s32, void *, u32);
void target_020955c4(u32 *, s32, u32);
void target_020b5f70(void *, s32, s32, void *, void *);
void target_020b6020(void *, s32, s32, void *);


void main_0203378c_usa_ast(s32 arg0)
{
  s32 temp_r1;
  s32 temp_r2;
  s32 var_r3;
  s32 var_r3_2;
  void *temp_r0;
  void *temp_r1_2;
  void *temp_r2_2;
  var_r3 = 0;
  do
  {
    temp_r1 = (var_r3 * 0x118) + arg0;
    *((s16 *) (((u8 *) temp_r1) + 0xF0)) = (s16) (*((s32 *) (((u8 *) arg0) + 0x14)));
    var_r3 += 1;
  }
  while (var_r3 < 0xF);
  var_r3_2 = 0;
  *((s32 *) (((u8 *) arg0) + 0x10D8)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x10DC)) = 0;
  *((s32 *) (((u8 *) (&target_020c94f4)) + 0xB4)) = 0;
  *((s32 *) (((u8 *) (&target_020c94f4)) + 0xCC)) = 0;
  do
  {
    temp_r2 = (var_r3_2 * 0x118) + arg0;
    var_r3_2 += 1;
    *((s16 *) (((u8 *) temp_r2) + 0x50)) = 0;
  }
  while (var_r3_2 < 0xF);
  temp_r0 = *((void **) (((u8 *) arg0) + 0x10E0));
  if (temp_r0 != 0)
  {
    target_0200ea20(temp_r0, 0);
    target_020116a4(*((void **) (((u8 *) arg0) + 0x10E0)), 0);
    temp_r2_2 = *((void **) (((u8 *) arg0) + 0x10E0));
    *((u8 *) (((u8 *) temp_r2_2) + 0x20)) = (u8) ((*((u8 *) (((u8 *) temp_r2_2) + 0x20))) | 0x80);
    temp_r1_2 = *((void **) (((u8 *) arg0) + 0x10E0));
    *((u8 *) (((u8 *) temp_r1_2) + 0x20)) = (u8) ((*((u8 *) (((u8 *) temp_r1_2) + 0x20))) & (~0x20));
  }
  *((s8 *) (((u8 *) arg0) + 0x10E4)) = 0;
  target_02034480((void *) arg0);
}



