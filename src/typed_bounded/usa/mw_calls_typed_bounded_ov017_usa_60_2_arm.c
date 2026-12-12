/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetAnimationSpeedIcon ov017_021f4334_usa_typed_bounded
#define SetEntryAnimation target_02011960
#define GetObjectAnimationByte15 target_020310a4
#define _s32_div_f target_020b3f68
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
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int GetObjectAnimationByte15();
extern int _s32_div_f();
extern u8 target_021a2bcc[];
extern u8 target_021a2c8c[];
extern u8 target_021cad24[];
extern u8 target_021ff900[];
extern void SetEntryAnimation();

void  SetAnimationSpeedIcon(void *a1)
{
  int v2; 

  v2 = GetObjectAnimationByte15((*(u32 *)(target_021cad24 + 0xb2c)), (*(u32 *)target_021a2bcc), (*(u32 *)target_021a2c8c));
  switch ( v2 )
  {
    case 0:
    case 1:
      SetEntryAnimation((char *)a1 + 84136, 0, 0);
      break;
    case 2:
      SetEntryAnimation((char *)a1 + 84136, 0, 1);
      break;
    case 3:
    case 4:
      SetEntryAnimation((char *)a1 + 84136, 0, 2);
      break;
    default:
      break;
  }
  *((u32 *)a1 + 21097) = _s32_div_f(251658240, ((u32 *)target_021ff900)[v2]);
}

