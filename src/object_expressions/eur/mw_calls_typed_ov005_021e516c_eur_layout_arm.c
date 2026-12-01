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
extern void target_021e5358();
extern void target_02202b3c();

void  ov005_021e516c_eur_layout(void *a1)
{
    struct ObjectFields {
        u8 reserved_0[9695];
        u8 field_25df;
        u32 field_25e0;
        u8 reserved_25e4[104];
        u8 field_264c;
    };

  int v2; 

  if ( ((struct ObjectFields *)a1)->field_25e0 == 0 )
    target_02202b3c((int)a1, 14, 1, 0);
  v2 = ((struct ObjectFields *)a1)->field_25e0;
  if ( v2 < 1 )
    ((struct ObjectFields *)a1)->field_25e0 = v2 + 1;
  if ( ((struct ObjectFields *)a1)->field_25e0 == 1 )
  {
    target_02202b3c((int)a1, 13, 0, 1);
    if ( ((struct ObjectFields *)a1)->field_25df != 0 )
      target_02202b3c((int)a1, 11, 1, 0);
    target_021e5358(a1, 458931, 458930, 2);
  }
  ((struct ObjectFields *)a1)->field_264c &= ~0x80u;
}

