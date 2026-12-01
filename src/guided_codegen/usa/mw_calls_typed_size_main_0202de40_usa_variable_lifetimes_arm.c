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
extern int target_020011ec();
extern int target_02006f38();
extern int target_02007558();
extern int target_0200811c();
extern int target_020285b4();
extern int target_0202c4b0();
extern int target_0202d410();
extern int target_0202d95c();
extern int target_0202d9d4();
extern int target_0202da58();
extern int target_0202de40();
extern int target_0202e804();
extern int target_0202ea98();
extern int target_0202ed94();
extern int target_0202eed8();
extern int target_0202f5e8();
extern int target_02030964();
extern int target_02030a34();
extern int target_020313b4();
extern int target_02031458();
extern int target_02031498();
extern int target_020314c0();
extern int target_0203187c();
extern int target_020318e8();
extern int target_02093140();
extern int target_02093410();
extern int target_020934dc();
extern int target_02098dc0();
extern int target_02098dfc();
extern int target_0209c588();
extern int target_0209cd70();
extern int target_020ab40c();
extern int target_020ab684();
extern int target_020b3f68();
extern signed char * target_0200c3cc();
extern signed char target_02031618();
extern unsigned char target_0202ccb8();
extern unsigned char target_0202e5f0();
extern unsigned char target_02030fec();
extern unsigned int target_0202d3e8();
extern unsigned int target_0202d690();
extern unsigned int target_0202dcec();
extern unsigned short target_0202d37c();
extern unsigned short target_02031188();
extern unsigned short target_0203127c();
extern unsigned short target_020312bc();
extern unsigned short target_0203135c();
extern void * target_01ff81fc();
extern void target_01ff81c4();
extern void target_01ff82f0();
extern void target_01ff8398();
extern void target_01ff89bc();
extern void target_02002730();
extern void target_0200274c();
extern void target_02007188();
extern void target_020074dc();
extern void target_0200754c();
extern void target_02007580();
extern void target_020289f0();
extern void target_0202a434();
extern void target_0202c4e0();
extern void target_0202c600();
extern void target_0202ce24();
extern void target_0202d610();
extern void target_0202d8dc();
extern void target_0202d914();
extern void target_0202e5d4();
extern void target_0202f5a8();
extern void target_020302c0();
extern void target_020304f0();
extern void target_02031964();
extern void target_02031a70();
extern void target_02031ebc();
extern void target_02093e28();
extern void target_02095568();
extern void target_020955c4();
extern void target_0209561c();
extern void target_020956d8();
extern void target_02095860();
extern void target_02098ebc();
extern void target_020ab4f0();
extern void target_020b68d0();

int  main_0202de40_usa_variable_lifetimes(int a1)
{
  int v2; 
  int v1; 
  unsigned int v3; 

  v1 = 0;
  v2 = a1 + 48;
  while ( v1 < 6 )
  {
    v3 = target_0202d690(v2 + 12 * v1, 0, 4);
    if ( target_0202dcec(v3, 0, 7u) == 0 )
      break;
    ++v1;
  }
  return v1;
}
