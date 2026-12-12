/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strcpy target_020ab428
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
extern void target_02077b48();
extern void strcpy();

void  main_02077d74_usa_typed(void *a1)
{
  int v1; 
  int v2; 

  v1 = *((u32 *)a1 + 3);
  v2 = *((u32 *)a1 + 2);
  if ( v1 != 0 )
    target_02077b48(*(u32 *)(v2 + 8), *(u32 *)v1, *(int **)(v1 + 4));
}

void  main_02077e4c_usa_typed(void *a1)
{
  int v1; 
  int v2; 

  v1 = *((u32 *)a1 + 3);
  v2 = *((u32 *)a1 + 2);
  if ( v1 != 0 )
    target_02077b48(*(u32 *)(v2 + 8), *(u32 *)v1, *(int **)(v1 + 4));
}

void  main_02077f54_usa_typed(void *a1)
{
  int v1; 
  int v2; 

  v1 = *((u32 *)a1 + 3);
  v2 = *((u32 *)a1 + 2);
  if ( v1 != 0 )
    target_02077b48(*(u32 *)(v2 + 16), *(u32 *)v1, *(int **)(v1 + 4));
}

void  main_02076540_usa_typed(void *a1, int a2, int a3, int a4)
{
  strcpy((int)a1 + 4, a2);
  strcpy((int)a1 + 24, a4);
  *((u32 *)a1 + 5) = a3;
  *(u32 *)a1 = 1;
}

