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
extern int target_0206ca40();
extern int target_0206dfc4();
extern int target_0206e0b8();
extern void target_0206b974();

int  main_0206e100_usa_typed(void *a1, int a2, int a3)
{
  int v7; 

  if ( target_0206dfc4(a1, 0, a3 + 7, &v7) == 0 )
    return 0;
  if ( v7 != 0 )
    return 1;
  target_0206b974((char *)a1 + 80, (int *)a2, a3);
  return target_0206e0b8(a1) != 0;
}

int  main_0206e358_usa_typed(void *a1, int *a2, int a3)
{
  int v7; 

  if ( target_0206dfc4(a1, 5u, a3 + 7 + *(u32 *)(*((u32 *)a1 + 2) + 68), &v7) == 0 )
    return 0;
  if ( v7 != 0 )
    return 1;
  target_0206b974((char *)a1 + 80, a2, a3);
  return target_0206e0b8(a1) != 0;
}

void  main_0206cad4_usa_typed(void *a1)
{
  target_0206ca40(a1, 7, 2);
}

int  main_0206e1dc_usa_typed(void *a1, int *a2, int *a3)
{
  int v7; 

  if ( target_0206dfc4(a1, 2u, *(u32 *)(*((u32 *)a1 + 2) + 68) + 71, &v7) == 0 )
    return 0;
  if ( v7 != 0 )
    return 1;
  target_0206b974((char *)a1 + 80, a2, 32);
  target_0206b974((char *)a1 + 80, a3, 32);
  if ( target_0206e0b8(a1) == 0 )
    return 0;
  *((u32 *)a1 + 35) = *((u32 *)a1 + 34);
  return 1;
}

int  main_0206e174_usa_typed(void *a1, int a2)
{
  int v5; 

  if ( target_0206dfc4(a1, 1u, *(u32 *)(*((u32 *)a1 + 2) + 68) + 39, &v5) == 0 )
    return 0;
  if ( v5 != 0 )
    return 1;
  target_0206b974((char *)a1 + 80, (int *)a2, 32);
  return target_0206e0b8(a1) != 0;
}

