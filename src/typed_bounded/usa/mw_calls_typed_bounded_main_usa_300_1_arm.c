/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyLinkPoolElement main_0201aa3c_usa_typed_bounded
#define GetPoolElement target_0201aa14
#define MemCopyWrapper target_0201856c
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
extern int GetPoolElement();
extern void MemCopyWrapper();
extern void MemCopyAsm();

int  CopyLinkPoolElement(void *a1, char a2, int a3, unsigned int a4)
{
  int v9; 
  unsigned int v10; 
  int v11; 

  if ( *((u32 *)a1 + 3) == 0 )
    return 0;
  v9 = *((u32 *)a1 + 8);
  if ( v9 == *((u32 *)a1 + 9) )
    return 0;
  v10 = GetPoolElement(a1, *((u32 *)a1 + 8));
  if ( a4 > *((u32 *)a1 + 7) )
    MemCopyWrapper(2228);
  MemCopyAsm((void *)a3, v10, a4);
  *(u8 *)(*((u32 *)a1 + 4) + v9) = a2;
  *(u32 *)(*((u32 *)a1 + 5) + 4 * v9) = a4;
  if ( *((u32 *)a1 + 9) >= *((u32 *)a1 + 6) )
    *((u32 *)a1 + 9) = v9;
  v11 = *((u32 *)a1 + 8) + 1;
  *((u32 *)a1 + 8) = v11;
  if ( v11 == *((u32 *)a1 + 6) )
    *((u32 *)a1 + 8) = 0;
  return 1;
}

