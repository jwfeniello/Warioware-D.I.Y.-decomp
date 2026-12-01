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
M2C_UNK * target_02012c1c(M2C_UNK *, void *);
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02200a6a;
extern M2C_UNK target_02200a6c;
extern M2C_UNK target_02200d2a;
extern M2C_UNK target_02200d2c;
extern M2C_UNK target_02202600;
extern s16 target_021a2b78;
extern s32 target_021a2b8c;
extern s32 target_021a2bb4;
extern s32 target_021a2bc0;
extern s32 target_021a2bc4;
extern s32 target_021a2bcc;
extern s32 target_021a2c84;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021cb850;
extern u32 target_021a2c94;
s32 target_020310a4(s32, s32, s32);
s32 target_02031458(s32, s32, s32);
s32 target_021f5ec8(u32, u32, s32);
u16 target_0203127c(s32, s32);
u16 target_0203135c(s32);
void * target_01ff81fc(void *);
void target_01ff81c4(void *);
void target_01ff82f0(void *, s32, u32);
void target_01ff84c8(void *, s32, s32, u32, u32, void *, s32, s32);
void target_01ff8ab0(void *, u8 *);
void target_01ff8bc4(void *, u8 *);
void target_01ff8d74(void *, s8 *, s32);
void target_02005ba4(void *, s32);
void target_02005be0(void *, s32);
void target_02005f8c(void *, s32);
void target_0200aa2c(void *, s16);
void target_0200aa6c(void *, s32);
void target_0200e560(void *, s16, s16);
void target_0200ea20(void *, s32);
void target_0200ef44(void *, s16, s16);
void target_0200f084(void *, s16, s32, u16, u8);
void target_02011960(void *, s32, s32);
void target_02012198(void *, s32, s32, s32, u8);
void target_020167d0(void *);
void target_020168f8(void *);
void target_02039864(void *);
void target_021f3434(void *);
void target_021f3ae8(void *, s32);
void target_021f51f4(void *);


void ov017_021f5bf0_usa_ast(void *arg0, u8 arg1)
{
  s32 var_r5;
  *((u8 *) (((u8 *) arg0) + 0x1CDA8)) = (*((u8 *) (((u8 *) arg0) + 0x23E54)) = arg1);
  if ((*((u8 *) (((u8 *) arg0) + 0x23E54))) != 0)
  {
    var_r5 = 0;
    do
    {
      target_02012c1c((arg0 + 0x1D440) + (var_r5 << 7), (arg0 + 0x1D940) + (var_r5 << 7));
      target_020168f8((void *) ((var_r5 * 0xC) + ((s32) (arg0 + 0x1CE04))));
      var_r5 += 1;
    }
    while (var_r5 < 4);
    *((M2C_UNK **) (((u8 *) (&target_021cad24)) + 0xB2C)) = (M2C_UNK *) (*((M2C_UNK **) (((u8 *) arg0) + 0x23E58)));
    target_021f3ae8(arg0, 0);
    return;
  }
  *((M2C_UNK **) (((u8 *) (&target_021cad24)) + 0xB2C)) = &target_021b5d24;
  target_021f3ae8(arg0, 0);
}



