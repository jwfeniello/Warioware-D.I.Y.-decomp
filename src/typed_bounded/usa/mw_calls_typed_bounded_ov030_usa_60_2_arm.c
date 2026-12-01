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
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern u8 target_02252a08[];
extern void target_02244fd0();

void  ov030_0221908c_usa_typed_bounded(int *a1, int *a2, void *a3, int a4, int a5)
{
  int v5; 
  int v6; 
  int v7; 

  (*(u32 *)(target_02252a08 + 0xc)) = (int)a1;
  v5 = 0;
  *a1 = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 4) = a2;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 8) = 0;
  v6 = (*(u32 *)(target_02252a08 + 0xc));
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 12) = 0;
  *(u32 *)(v6 + 16) = 0;
  *(u32 *)(v6 + 20) = a5;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 24) = a4;
  *(u8 *)((*(u32 *)(target_02252a08 + 0xc)) + 28) = 0;
  *(u8 *)((*(u32 *)(target_02252a08 + 0xc)) + 29) = 0;
  *(u8 *)((*(u32 *)(target_02252a08 + 0xc)) + 30) = 0;
  *(u8 *)((*(u32 *)(target_02252a08 + 0xc)) + 31) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 32) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 36) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 40) = a3;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 44) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 48) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 52) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 56) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 60) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 64) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 68) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 72) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 76) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 80) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 84) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 88) = 0;
  *(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 92) = 0;
  if ( a5 > 0 )
  {
    v7 = 0;
    do
    {
      target_02244fd0((unsigned int *)(*(u32 *)((*(u32 *)(target_02252a08 + 0xc)) + 24) + v7), 0);
      ++v5;
      v7 += 12;
    }
    while ( v5 < a5 );
  }
}

