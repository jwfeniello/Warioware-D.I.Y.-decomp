/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetCallbackFunction main_02089ff4_usa_typed
#define NNSi_G2dGetUnpackedFont target_0208bb2c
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
extern int NNSi_G2dGetUnpackedFont();
extern unsigned int target_0207e57c();
extern unsigned int target_020817bc();

void  main_02082b30_usa_typed(void *a1)
{
  unsigned char *v2; 
  unsigned int v3; 
  unsigned char v4[28]; 

  v2 = *((unsigned char **)a1 + 3);
  if ( v2[1109] == 8 )
  {
    v4[0] = 21;
    v4[1] = 3;
    v4[2] = 0;
    v4[3] = 0;
    v4[4] = 2;
    v4[5] = 1;
    v4[6] = 0;
    v3 = target_020817bc(v2, v4);
    target_0207e57c((int)v4, v3, 0, 0, a1);
  }
  v2[1109] = 0;
}

int  SetCallbackFunction(int a1, int a2)
{
  NNSi_G2dGetUnpackedFont((void *)a2, (void **)a1);
  *(u32 *)(a1 + 4) = 0x0208bdbcu;
  return (int)0x0208bdbcu;
}

