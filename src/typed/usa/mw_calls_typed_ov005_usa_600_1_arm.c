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
extern int target_021fc1d8();
extern int target_02200448();
extern int target_022004ac();
extern int target_022012ec();
extern int target_02201324();
extern int target_0220286c();
extern int target_022028b8();
extern int target_02203400();

int  ov005_022028e4_usa_typed(void *a1)
{
  if ( (*((u32 *)a1 + 41498) & 0x10) != 0 )
    return target_022028b8(a1);
  else
    return 0;
}

int  ov005_02202898_usa_typed(void *a1)
{
  if ( (*((u32 *)a1 + 41498) & 0x20) != 0 )
    return target_0220286c(a1);
  else
    return 1;
}

int  ov005_02203548_usa_typed(void *a1)
{
  if ( target_021fc1d8(a1) != 0 )
    return target_02203400(a1);
  else
    return 1;
}

int  ov005_02201324_usa_typed(void *a1)
{
  if ( target_022004ac(a1, 1, 1) != 0 )
    return 1;
  else
    return target_02200448(a1, 1, 1);
}

int  ov005_02201358_usa_typed(void *a1)
{
  if ( target_022012ec((int)a1) != 0 )
    return 1;
  else
    return target_02201324(a1);
}

