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
extern void target_0200ea20();
extern void target_02011960();
extern void target_02037bd4();
extern void target_021e59cc();
extern void target_021e647c();
extern void target_021eb2c8();

void  ov002_021e3768_usa_typed(void *a1, int a2)
{
  *((u8 *)a1 + 187474) |= 4u;
  *((u8 *)a1 + 187475) &= ~2u;
  target_02011960((char *)a1 + 65796, 0, 0);
  target_0200ea20((char *)a1 + 19540, 0);
  target_0200ea20((char *)a1 + 25644, 0);
  target_021e59cc(a1, 0);
  target_021e647c(a1, (*(u32 *)0x21a2be0u) + 5, 0);
  target_021eb2c8(a1, 0x2000, 4096, 3);
  target_02037bd4((int)a1, (void *)a2, 0, 1, 0);
}

