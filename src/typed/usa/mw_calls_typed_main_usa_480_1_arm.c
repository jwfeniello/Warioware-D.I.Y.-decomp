/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitWideStringNameEntry main_02020b98_usa_typed
#define CopyWideStringName25 target_02020c24
#define MemClear target_020b68d0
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
extern void CopyWideStringName25();
extern void MemClear();

void * InitWideStringNameEntry(void *a1)
{
  *(u32 *)a1 = 0;
  *((u32 *)a1 + 1) = 0;
  *((u32 *)a1 + 2) = 16;
  *((u32 *)a1 + 3) = 1;
  *((u32 *)a1 + 4) = 0;
  *((u32 *)a1 + 5) = 0;
  *((u32 *)a1 + 6) = 0;
  *((u32 *)a1 + 7) = 0;
  *((u32 *)a1 + 8) = ((void *)0x20C0B4Cu);
  *((u32 *)a1 + 9) = ((void *)0x20C0B4Cu);
  MemClear((char *)a1 + 40, 52);
  *((u16 *)a1 + 46) = 3;
  *((u16 *)a1 + 47) = 20;
  *((u32 *)a1 + 24) = 0;
  *((u32 *)a1 + 25) = 0;
  *((u32 *)a1 + 26) = 0;
  *((u8 *)a1 + 108) = 0;
  CopyWideStringName25(a1, ((void *)0x20C0B50u));
  return a1;
}

