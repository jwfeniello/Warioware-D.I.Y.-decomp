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
extern int target_02088374();
extern int target_02089b1c();
extern void target_0200952c();
extern void target_020096dc();

void  main_0200ac00_usa_typed(void *a1)
{
  unsigned short *v2; 
  int v3; 
  unsigned int i; 
  int v5; 

  v2 = (unsigned short *)target_02088374(*((void **)a1 + 7), *((unsigned short *)a1 + 60));
  v3 = 0;
  for ( i = 0; i < *v2; ++i )
  {
    v5 = *(unsigned short *)(*((u32 *)v2 + 3) + 8 * i + 4);
    v3 += v5;
  }
  if ( *((u32 *)a1 + 7) != 0 )
    target_02089b1c((int)a1 + 32, v3 << 12);
}

void  main_02009718_usa_typed(void *a1, int a2)
{
  unsigned int i; 
  unsigned int j; 

  for ( i = 0; i < *((unsigned short *)a1 + 6); ++i )
  {
    for ( j = 0; j < *((unsigned short *)a1 + 5); ++j )
      target_020096dc(a1, j, i, a2);
  }
}

void  main_020095d4_usa_typed(void *a1, int a2)
{
  unsigned int i; 
  unsigned int j; 

  for ( i = 0; i < *((unsigned short *)a1 + 6); ++i )
  {
    for ( j = 0; j < *((unsigned short *)a1 + 5); ++j )
      target_0200952c(a1, j, i, a2);
  }
}

