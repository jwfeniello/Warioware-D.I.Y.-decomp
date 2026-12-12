/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MicGetResultCallback main_0209b540_usa_typed_bounded
#define PM_SetAmp main_0209bc20_usa_typed_bounded
#define WM_Init main_0209dde0_usa_typed_bounded
#define TryAcquireBusyFlag main_0209b568_usa_typed_bounded
#define PMi_SetAmp target_0209bc38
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
extern int PMi_SetAmp();
extern int target_0209de0c();
extern u8 target_021d66ac[];
extern u8 target_021d66cc[];
extern u8 target_021d7040[];

int  MicGetResultCallback(int a1)
{
  (*(u32 *)(target_021d66ac + 0x10)) = a1;
  return a1;
}

int  PM_SetAmp(int a1)
{
  (*(u32 *)(target_021d66cc + 0x10)) = a1;
  return PMi_SetAmp(a1);
}

int  WM_Init(int a1, unsigned char a2)
{
  int result; 

  result = target_0209de0c(a1, a2, 3840);
  if ( result == 0 )
    *(u16 *)((*(u32 *)(target_021d7040 + 0x4)) + 22) = 0;
  return result;
}

int  TryAcquireBusyFlag()
{
  if ( (*(u32 *)(target_021d66cc + 0x1c)) != 0 )
    return 0;
  (*(u32 *)(target_021d66cc + 0x1c)) = 1;
  return 1;
}

