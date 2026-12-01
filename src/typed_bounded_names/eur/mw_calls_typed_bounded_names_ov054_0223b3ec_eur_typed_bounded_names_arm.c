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

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SHIDWORD(v) (((s32 *)&(v))[1])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int target_0220d1a8();
extern int target_0220d278();
extern u8 target_0225647c[];
extern void target_0222b1a4();
extern void target_0222eb28();
extern void target_0223607c();
extern void target_0223dee0();
extern void target_0223df48();
extern void target_02245928();

void  ov054_0223b3ec_eur_typed_bounded_names(int a1)
{
  int v1; 
  signed int v3; 

  if ( (*(u32 *)(target_0225647c + 0x4)) == 0 || (v1 = target_0220d1a8()) != 0 )
  {
    target_0222b1a4();
    target_0223df48();
    if ( (*(u32 *)(target_0225647c + 0x4)) != 0 && v1 > 0 )
    {
      (*(u8 *)target_0225647c) = 1;
      target_0223dee0(17);
    }
    else
    {
      if ( (*(u32 *)(target_0225647c + 0x4)) != 0 )
        v3 = target_0220d278();
      else
        v3 = -50199;
      if ( v3 >= -10 )
        v3 = -50199;
      target_0223607c(v3);
      target_0223dee0(18);
    }
    target_0222eb28(0x0223b2fcu);
    target_02245928(0, (void *)a1);
  }
}

