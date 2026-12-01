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
extern void * target_02242908();
extern void * target_022438b4();

void  ov030_02243454_usa_typed(int a1)
{
  if ( (void *)a1 == (char *)(*(u32 *)0x22557e4u) + 1552 )
    *((u8 *)(*(u32 *)0x22557e4u) + 1660) = 1;
  else
    *((u8 *)(*(u32 *)0x22557e4u) + 1661) = 1;
}

void  ov030_022441c0_usa_typed()
{
  u32 *v0; 

  v0 = target_022438b4(16, 4);
  *v0 = 0;
  v0[1] = v0 + 2;
  v0[2] = v0;
  v0[3] = 0;
}

void  ov030_022443a0_usa_typed(int a1)
{
  target_02242908(*((void **)(*(u32 *)0x225580cu) + a1 + 512));
}

