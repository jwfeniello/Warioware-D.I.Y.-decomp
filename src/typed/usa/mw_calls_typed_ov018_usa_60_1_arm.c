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
extern int target_021ec084();
extern void target_0200aa2c();
extern void target_0200ea20();
extern void target_02011960();
extern void target_021eae58();
extern void target_021eaeac();

void  ov018_021eb444_usa_typed(void *a1)
{
  if ( target_021ec084() != 0 )
  {
    target_0200ea20((char *)a1 + 9708, 0);
    target_0200ea20((char *)a1 + 15932, 0);
    target_0200ea20((char *)a1 + 14828, 0);
    target_0200ea20((char *)a1 + 15196, 0);
    target_02011960((char *)a1 + 13724, 0, 1);
    target_021eae58(a1, 1);
    target_021eaeac(a1, 1);
    *((u32 *)a1 + 3492) = 0;
    *((u32 *)a1 + 3584) = 0;
    *((u32 *)a1 + 3676) = 0;
    target_0200aa2c((char *)a1 + 44444, -1);
    target_0200ea20((char *)a1 + 44612, 0);
  }
}

