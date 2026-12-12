/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PMi_SetLCDPower main_0209c01c_usa_width
#define SVC_WaitByLoop target_02094bdc
#define FsSyncCall_b9f0 target_0209ba54
#define PMi_SetAmp target_0209bc38
#define OS_WaitVBlankIntr target_02094be8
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
#define SHIDWORD(v) (((s32 *)&(v))[1])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int SVC_WaitByLoop();
extern int FsSyncCall_b9f0();
extern u8 target_021d66cc[];
extern unsigned int target_0209b9f0();
extern unsigned int PMi_SetAmp();
extern void OS_WaitVBlankIntr();

int  PMi_SetLCDPower(int a1, int a2, int a3, int a4)
{
  if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      if ( a3 == 0 && (unsigned int)((*(volatile u32 *)0x27FFC3Cu) - (*(u32 *)(target_021d66cc + 0x4))) <= 7 )
        return 0;
      if ( a2 != 0 )
      {
        if ( a4 != 0 )
        {
          while ( FsSyncCall_b9f0(a2) != 0 )
            SVC_WaitByLoop(670279);
        }
        else
        {
          while ( target_0209b9f0(a2, 0, 0) != 0 )
            SVC_WaitByLoop(670279);
        }
      }
      (*(volatile u16 *)0x4000304u) |= 1u;
      while ( PMi_SetAmp((*(u32 *)(target_021d66cc + 0x10))) != 0 )
        SVC_WaitByLoop(670279);
    }
  }
  else
  {
    while ( PMi_SetAmp(0) != 0 )
      SVC_WaitByLoop(670279);
    if ( (unsigned int)((*(volatile u32 *)0x27FFC3Cu) - (*(u32 *)(target_021d66cc + 0x8))) <= 2 )
    {
      OS_WaitVBlankIntr();
      OS_WaitVBlankIntr();
    }
    (*(volatile u16 *)0x4000304u) &= ~1u;
    (*(u32 *)(target_021d66cc + 0x4)) = (*(volatile u32 *)0x27FFC3Cu);
    if ( a2 != 0 )
    {
      if ( a4 != 0 )
      {
        while ( FsSyncCall_b9f0(a2) != 0 )
          SVC_WaitByLoop(670279);
      }
      else
      {
        while ( target_0209b9f0(a2, 0, 0) != 0 )
          SVC_WaitByLoop(670279);
      }
    }
  }
  return 1;
}

