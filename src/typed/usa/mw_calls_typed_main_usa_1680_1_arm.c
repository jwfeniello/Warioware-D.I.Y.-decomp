/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WakeThreadLocked target_020934dc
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
extern int target_0207b504();
extern int target_0207b9d0();
extern int target_0207cbe0();
extern int target_0207cce4();
extern int WakeThreadLocked();
extern int target_02093548();

int  main_0207cd6c_usa_typed(int a1, int a2)
{
  return target_0207cce4(a1, 17, a2);
}

int  main_0207ccc8_usa_typed(int a1)
{
  int v1; 

  v1 = target_0207b504(a1);
  if ( v1 != 0 )
    return target_0207b9d0(v1);
  else
    return 1;
}

int  main_0207d5e4_usa_typed(int a1, int a2)
{
  int result; 
  int v3; 

  result = target_0207cbe0(a1, a2);
  v3 = result;
  if ( result != 0 )
  {
    target_02093548();
    *(u8 *)(v3 + 8) = 0;
    result = *(u32 *)(v3 + 4) - 1;
    if ( (unsigned int)result <= 1 )
    {
      *(u32 *)(v3 + 4) = 0;
      return WakeThreadLocked(*(u32 *)v3);
    }
  }
  return result;
}

int  main_0207cd58_usa_typed(int a1, int a2)
{
  return target_0207cce4(a1, 16, a2);
}

