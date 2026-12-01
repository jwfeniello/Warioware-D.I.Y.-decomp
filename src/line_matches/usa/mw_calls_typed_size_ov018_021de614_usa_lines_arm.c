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
extern int target_0208e9f8();
extern u8 target_021fb120[];
extern u8 target_021fb128[];
extern unsigned long long target_020b3f68();
extern void target_0208c368();
extern void target_0208c3d0();
extern void target_0208c3f0();

void  ov018_021de614_usa_lines(int a1, int a2, int a3, unsigned char a4, void *a5, int a6, unsigned char a7)
{
  unsigned char *v7; 
  unsigned short v9; 

  v7 = (unsigned char *)(a1 + 7 + 276 * a2);
  target_0208e9f8(a5, a6, -1, -1, 6, a4 + 14 * v7[270]);
  if ( a7 != 0 )
  {
    target_0208c368(a5, 127);
    target_0208c3d0((void **)a5, 0xFFFF, 0);
  }
  else
  {
    target_0208c368(a5, ((u8 *)target_021fb128)[v7[260]]);
    target_0208c3d0((void **)a5, 0xFFFF, ((s8 *)target_021fb120)[v7[265]]);
  }
  v9 = target_020b3f68((10 * a3 + 60) << 8, 120);
  target_0208c3f0(a5, v9);
}

