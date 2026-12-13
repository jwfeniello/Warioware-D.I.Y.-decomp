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
extern u8 target_021a3a24[];
extern u8 target_021cba24[];
extern unsigned long long target_020b4b8c();
extern unsigned short target_02043940();
extern void target_01ff8488();
extern void target_0200eafc();
extern void target_020425dc();
extern void target_02042c60();
extern void target_020433d0();

void  main_02042074_eur_typed_bounded_names(void *a1, int *a2, int *a3, int a4)
{
  int *v6; 
  int v7; 
  int v8; 
  void *v9; 
  int v10; 
  int v11; 

  v6 = a3;
  v7 = a4;
  if ( a2 != 0 )
  {
    if ( *((u32 *)a1 + 115) != -1 )
    {
      if ( a3 == 0 )
        v6 = ((void *)target_021a3a24);
      if ( a4 == -1 )
        v7 = (*(u32 *)(target_021cba24 + 0xb14));
      v8 = target_02043940(a1, a2, v6, v7);
      v9 = *((void **)a1 + 171);
      if ( v9 != 0 )
      {
        v10 = *((unsigned short *)v6 + 19) - v8;
        v11 = v10 > 0 && v10 < 84;
        target_0200eafc(v9, v11);
        *(u8 *)(*((u32 *)a1 + 171) + 188) = target_020b4b8c(v10, 7);
        *(u16 *)(*((u32 *)a1 + 171) + 22) = 192;
      }
      target_020425dc(a1, (char *)a1 + 660, v8, 0, 1u);
      target_01ff8488((char *)a1 + 312, 0, *((u32 *)a1 + 89), 0, *((u32 *)a1 + 90));
      target_020433d0(a1, (int)a2, v6, *((u32 *)a1 + 115), v7);
    }
    target_02042c60(a1);
  }
}

