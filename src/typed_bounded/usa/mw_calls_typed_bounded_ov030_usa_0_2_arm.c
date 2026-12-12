/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
#define WakeThreadIfNotDone target_020933e0
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define MemCopyAsm target_020956d8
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
extern int WakeThreadIfNotDone();
extern int target_0220f58c();
extern u8 target_02252738[];
extern u8 target_02252744[];
extern void * target_02215bc8();
extern void OS_LockMutex();
extern void OS_UnlockMutex();
extern void MemFill32_0209561c();
extern void MemCopyAsm();

int  ov030_0220f8b0_usa_typed_bounded(int a1, int a2)
{
  unsigned int v4; 

  v4 = target_0220f58c();
  (*(u32 *)(target_02252738 + 0x4)) = (int)target_02215bc8(1, v4);
  (*(u32 *)target_02252738) = (int)target_02215bc8(1, 0x794u);
  MemFill32_0209561c((*(u32 *)target_02252738), 0, 0x794u);
  *(u32 *)(*(u32 *)target_02252738) = a1;
  *(u32 *)((*(u32 *)target_02252738) + 1936) = a2;
  (*(u32 *)(target_02252738 + 0x8)) = 0;
  return 1;
}

int  ov030_022100c0_usa_typed_bounded(int *a1)
{
  int v2; 
  int result; 

  if ( (*(u32 *)(target_02252744 + 0x8)) == 0 )
    MemFill32_0209561c((unsigned int)a1, 0, 0x1C4u);
  MemCopyAsm((void *)((*(u32 *)(target_02252744 + 0x8)) + 4104), (unsigned int)a1, 0x1C4u);
  if ( *a1 < 20000 || *a1 >= 30000 )
    *a1 = 20998;
  v2 = *a1;
  result = 20100;
  if ( *a1 >= 20100 )
  {
    *a1 = -v2;
    return -v2;
  }
  return result;
}

int  ov030_02210074_usa_typed_bounded()
{
  int v1; 

  if ( (*(u32 *)(target_02252744 + 0x8)) == 0 )
    return 22;
  OS_LockMutex((void *)((*(u32 *)(target_02252744 + 0x8)) + 5080));
  v1 = *(u32 *)((*(u32 *)(target_02252744 + 0x8)) + 4100);
  OS_UnlockMutex((void *)((*(u32 *)(target_02252744 + 0x8)) + 5080));
  return v1;
}

int  ov030_02210044_usa_typed_bounded()
{
  int result; 

  result = *(u32 *)((*(u32 *)(target_02252744 + 0x8)) + 4996);
  if ( result != 0 )
    return WakeThreadIfNotDone((void *)((*(u32 *)(target_02252744 + 0x8)) + 4888));
  return result;
}

