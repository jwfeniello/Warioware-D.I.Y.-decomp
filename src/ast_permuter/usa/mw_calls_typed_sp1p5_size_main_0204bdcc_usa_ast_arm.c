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
extern M2C_UNK target_020ba054;
extern M2C_UNK target_020c28cc;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021c3d24;
extern M2C_UNK target_021cb860;
extern M2C_UNK target_021cc990;
extern s16 target_020c0b5c;
extern s16 target_021a2b78;
extern s32 *target_021a2be8;
extern s32 *target_021cb850;
extern s32 target_0200136c();
extern s32 target_0200c3cc();
extern s32 target_0202b26c();
extern s32 target_0202b2c0();
extern s32 target_0202be60();
extern s32 target_0202cfec();
extern s32 target_0202d284();
extern s32 target_0202da58();
extern s32 target_0202e7e4();
extern s32 target_0202ea58();
extern s32 target_0202ed64();
extern s32 target_0202eed8();
extern s32 target_020302c0();
extern s32 target_020302ec();
extern s32 target_02030328();
extern s32 target_0203039c();
extern s32 target_02030404();
extern s32 target_020304f0();
extern s32 target_02030520();
extern s32 target_0203064c();
extern s32 target_02030688();
extern s32 target_020306b0();
extern s32 target_0203075c();
extern s32 target_020315fc();
extern s32 target_02043ae4();
extern s32 target_02048db8();
extern s32 target_0204c464();
extern s32 target_0204c52c();
extern s32 target_0204c6d4();
extern s32 target_0204c790();
extern s32 target_0204c84c();
extern s32 target_0204ce94();
extern s32 target_0204d2f8();
extern s32 target_0204d3b4();
extern s32 target_020b6384();
extern s32 target_020c0544;
extern s32 target_020c0b60;
extern s32 target_020c0b6c;
extern s32 target_020c165c;
extern s32 target_020c27c8;
extern s32 target_020c27f8;
extern s32 target_021a2b8c;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2ba0;
extern s32 target_021a2bac;
extern s32 target_021a2bb4;
extern s32 target_021a2bbc;
extern s32 target_021a2bc0;
extern s32 target_021a2bc4;
extern s32 target_021a2bcc;
extern s32 target_021a2c24;
extern s32 target_021a2c38;
extern s32 target_021a2c40;
extern s32 target_021a2c60;
extern s32 target_021a2c64;
extern s32 target_021a2c68;
extern s32 target_021a2c84;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021a2c90;
extern s32 target_021a2c94;
extern s32 target_021a2ca0;
extern s32 target_021b5d24;
extern s32 target_021ebe4c();
extern s32 target_021ebfc8();
extern s32 target_021ebfec();
extern s32 target_021ec014();
extern s32 target_021f593c();
extern s32 target_021f5a00();
extern s32 target_021f5b10();
extern s8 target_020c0b54;
extern s8 target_020c0b55;
extern s8 target_020c0b56;
extern s8 target_021a2b63;
extern s8 target_021a2b67;
extern s8 target_021a2b68;
extern s8 target_021a2b75;
extern u32 target_021cc998;
extern u32 target_021cc99c;
extern u8 *target_021a2c50;
extern u8 target_021a2d5f;
extern u8 target_021b5d6c;
extern u8 target_021b5e24;


s32 main_0204bdcc_usa_ast(void **arg0)
{
  s32 sp0;
  s32 *var_r4;
  var_r4 = *((s32 **) (((u8 *) arg0) + 8));
  if (var_r4 != 0)
  {
    var_r4 = (s32 *) target_020b6384(var_r4, &target_020c0544, &target_020c165c, -1);
  }
  if (var_r4 == 0)
  {
    return 1;
  }
  sp0 = 0;
  target_0204ce94(arg0, &sp0, &target_021cc99c);
  if (sp0 != (-1))
  {
    if ((*((u8 *) (((u8 *) arg0) + 0xD5))) == 0)
    {
      *((u8 *) (((u8 *) arg0) + 0xD5)) = 1U;
      target_02043ae4((s32) (((void *) var_r4) + 0x23E8), (s32) target_0200c3cc((s32) (&target_021a2760), sp0));
    }
    if ((((u32) ((*((u8 *) (((u8 *) var_r4) + 0x24B4))) << 0x1D)) >> 0x1F) == 0)
    {
      return 0;
    }
  }
  *((u8 *) (((u8 *) arg0) + 0xD5)) = 0U;
  return 0;
  return 0;
  *((u8 *) (((u8 *) arg0) + 0xD5)) = 0U;
}



