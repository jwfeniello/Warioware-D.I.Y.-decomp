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
extern int target_0200355c();
extern int target_020038a0();
extern int target_02003928();
extern int target_02003ab4();
extern int target_02003acc();
extern int target_02007600();
extern int target_020076b4();
extern int target_0200811c();
extern int target_0200967c();
extern int target_0208dce0();
extern int target_0208dea0();
extern int target_0208e930();
extern int target_02092c0c();
extern int target_02093410();
extern int target_020936a8();
extern int target_020936b0();
extern int target_020b4174();
extern unsigned int target_0208db34();
extern unsigned short * target_020099ec();
extern void target_02002730();
extern void target_02002b00();
extern void target_02002b4c();
extern void target_02003110();
extern void target_02004fdc();
extern void target_02005ca0();
extern void target_02005e68();
extern void target_02007780();
extern void target_02008dec();
extern void target_020094f0();
extern void target_0200952c();
extern void target_0208bf3c();
extern void target_0208c33c();
extern void target_0208c368();
extern void target_0208dd2c();
extern void target_02092b80();
extern void target_02092b9c();
extern void target_02092bb8();
extern void target_02093bcc();
extern void target_02093be4();
extern void target_02093c68();
extern void target_02093df0();
extern void target_02093e0c();
extern void target_02095540();
extern void target_02095568();

void  main_02005ae8_usa_recovered_types(void *a1, int a2, int a3, int a4, int a5, int a6)
{
  int i; 
  int v7; 
  unsigned short v8; 
  int v9; 

  for ( i = 0; i < a3; ++i )
  {
    v7 = 8 * i;
    v8 = *(u16 *)(a2 + 8 * i);
    v9 = a2 + 8 * i;
    *(u16 *)(a2 + v7) = v8 + a5;
    *(u16 *)(v9 + 2) += a6;
  }
  *((u32 *)a1 + 519) = a2;
  *((u32 *)a1 + 520) = 0;
  *((u32 *)a1 + 521) = a3;
  *((u32 *)a1 + 522) = a4;
  *((u32 *)a1 + 517) = 1;
}
