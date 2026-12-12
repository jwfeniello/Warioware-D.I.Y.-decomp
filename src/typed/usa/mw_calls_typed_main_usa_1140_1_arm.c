/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ForEachArrayElementReverse main_0204fa80_usa_typed
#define InvokeCallbackForEntry main_0204f6e8_usa_typed
#define GetArrayElement target_0204f808
#define RecordErrorCode target_0204ffe8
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
extern int GetArrayElement();
extern int RecordErrorCode();
extern int target_0207a8dc();

void  main_020501ac_usa_typed(unsigned char *a1, int *a2, int a3)
{
  int v5; 
  int v6; 

  *(u8 *)a2 = *(u32 *)a3;
  v5 = target_0207a8dc(a1, a2);
  v6 = *(unsigned char *)a2;
  *(u32 *)a3 = v6;
  RecordErrorCode(v5, -1, v6);
}

void  ForEachArrayElementReverse(int *a1, void *a2, int a3, int a4)
{
  int i; 
  int v8; 

  for ( i = *a1 - 1; i >= 0; --i )
  {
    v8 = GetArrayElement(a1, i);
    ((void ( *)(int, int))a2)(v8, a3);
  }
}

void  InvokeCallbackForEntry(int *a1, int a2)
{
  int v3; 

  if ( a1[4] != 0 )
  {
    v3 = GetArrayElement(a1, a2);
    ((void ( *)(int))a1[4])(v3);
  }
}

