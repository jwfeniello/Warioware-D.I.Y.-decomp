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
extern int target_0209f354();
extern int target_020a6238();
extern int target_02214570();
extern signed char target_0223e804();
extern void * target_022438b4();
extern void target_0222de28();
extern void target_0223d040();
extern void target_0223d1e0();
extern void target_0223e7c0();

void  ov030_0223c834_usa_typed(int a1)
{
  target_0223d040(a1, (int)(*(u32 *)0x22557a8u) + 1224);
}

void  ov030_0223c580_usa_typed()
{
  (*(u32 *)0x22557a8u) = target_022438b4(1784, 32);
  target_020a6238((int)(*(u32 *)0x22557a8u) + 1272, 40961);
  target_02214570((int)(*(u32 *)0x22557a8u));
}

void  ov030_0223c7f8_usa_typed(int a1)
{
  target_0223d040(a1, (int)(*(u32 *)0x22557a8u) + 1264);
}

void  ov030_0223c7dc_usa_typed(int a1)
{
  target_0223d040(a1, (int)(*(u32 *)0x22557a8u) + 1216);
}

void  ov030_0223b74c_usa_typed()
{
  int v0; 

  v0 = target_0223e804();
  if ( v0 != 0 )
  {
    if ( v0 != 1 )
      return;
    (*(u8 *)0x2255790u) = 3;
    target_0223d1e0(6);
  }
  else
  {
    (*(u8 *)0x2255790u) = 1;
    target_0223d1e0(7);
  }
  target_0223e7c0();
  target_0222de28((int *)0x0223b7a8u);
}

void  ov030_0223c854_usa_typed(int a1)
{
  target_0223d040(a1, (int)(*(u32 *)0x22557a8u) + 1228);
}

void  ov030_0223c814_usa_typed(int a1)
{
  target_0223d040(a1, (int)(*(u32 *)0x22557a8u) + 1220);
}

int  ov030_0223c21c_usa_typed()
{
  return target_0209f354((int)0x0223c348u, (char *)(*(u32 *)0x22557a4u) + 5704) == 2;
}

