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
extern u8 target_021a2bdc[];
extern u8 target_021a2be0[];
extern u8 target_021a2c7c[];
extern u8 target_021a2cc0[];
extern u8 target_021a2cc4[];
extern void target_021e72a0();
extern void target_021e7ba8();
extern void target_021e7d4c();
extern void target_021e7f88();
extern void target_021e812c();
extern void target_021e8fe4();
extern void target_021e907c();
extern void target_021e97e8();
extern void target_021ea6d4();
extern void target_021eb1ec();

void  ov002_021e7088_usa_typed_bounded(void *a1, unsigned int a2)
{
  switch ( a2 )
  {
    case 1u:
      target_021e7ba8(a1, (*(u32 *)target_021a2bdc), 1);
      target_021ea6d4(a1, (char *)a1 + 66164);
      break;
    case 2u:
      target_021eb1ec(a1, 1, 1);
      target_021e7d4c(a1, (*(u32 *)target_021a2be0), 1);
      target_021ea6d4(a1, (char *)a1 + 67116);
      break;
    case 3u:
      target_021eb1ec(a1, 1, 1);
      target_021e7f88(a1, (*(u32 *)target_021a2be0), 1);
      target_021ea6d4(a1, (char *)a1 + 67116);
      break;
    case 4u:
      target_021e72a0(a1, 0, 0, 0);
      target_021e97e8(a1, 1, 1);
      target_021ea6d4(a1, (char *)a1 + 68068);
      break;
    case 5u:
      target_021eb1ec(a1, 1, 1);
      target_021e812c(a1, (*(u32 *)target_021a2c7c), (*(u32 *)target_021a2cc0), (*(u32 *)target_021a2cc4));
      break;
    case 6u:
      target_021eb1ec(a1, 1, 1);
      target_021e8fe4(a1, (*(u32 *)target_021a2c7c));
      break;
    case 7u:
      target_021eb1ec(a1, 1, 1);
      target_021e907c(a1, (*(u32 *)target_021a2cc4));
      break;
    default:
      return;
  }
}

