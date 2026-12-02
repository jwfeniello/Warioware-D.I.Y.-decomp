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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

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
#define SHIDWORD(v) (((s32 *)&(v))[1])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int target_01ff80b4();
extern int target_01ffd8f4();
extern int target_0200136c();
extern int target_02005be0();
extern int target_0200967c();
extern int target_0200aa84();
extern int target_0200bea0();
extern int target_0200c05c();
extern int target_0200e268();
extern int target_0200e290();
extern int target_0202d6f8();
extern int target_0202dde8();
extern int target_0202de40();
extern int target_0202de9c();
extern int target_02030964();
extern int target_0203099c();
extern int target_02030a34();
extern int target_02030ad8();
extern int target_02030f94();
extern int target_02030fec();
extern int target_02031018();
extern int target_020313b4();
extern int target_02031458();
extern int target_02031b7c();
extern int target_02032fd8();
extern int target_02037360();
extern int target_02039d3c();
extern int target_02039dbc();
extern int target_0208e930();
extern int target_020a7c48();
extern int target_021f0b50();
extern int target_021f3fd4();
extern int target_021f4abc();
extern int target_021f668c();
extern int target_021f7370();
extern int target_021f77a8();
extern int target_02201864();
extern int target_02206258();
extern int target_02206288();
extern int target_02206328();
extern int target_02206380();
extern int target_022063dc();
extern int target_02206698();
extern short * target_021eb858();
extern short * target_021f0844();
extern signed char * target_0200c084();
extern u8 target_01ffe200[];
extern u8 target_020c94f4[];
extern u8 target_020c975c[];
extern u8 target_020c97d8[];
extern u8 target_021a0a38[];
extern u8 target_021a0a50[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b0c[];
extern u8 target_021a2760[];
extern u8 target_021a2c24[];
extern u8 target_021cad24[];
extern u8 target_021cb850[];
extern u8 target_0220a1bc[];
extern u8 target_0220b5e0[];
extern u8 target_0220c2f0[];
extern u8 target_0220c2f4[];
extern u8 target_0220c2f6[];
extern u8 target_0220c2f7[];
extern u8 target_0220c6f0[];
extern u8 target_0220ce70[];
extern u8 target_0220d0f0[];
extern u8 target_0220d0f4[];
extern u8 target_0220d0f6[];
extern u8 target_0220d0f7[];
extern u8 target_0220f170[];
extern u8 target_0220f424[];
extern u8 target_0220f434[];
extern unsigned char * target_0200c3cc();
extern unsigned int * target_01ff81fc();
extern unsigned int * target_02001c50();
extern unsigned int * target_0203734c();
extern unsigned int target_0200c250();
extern unsigned int target_0200e4a4();
extern unsigned int target_0200eeec();
extern unsigned int target_0202d690();
extern unsigned int target_021e389c();
extern unsigned int target_02204418();
extern unsigned long long target_020b3f68();
extern unsigned long long target_020b4174();
extern unsigned short * target_02005950();
extern void target_01ff81c4();
extern void target_01ff82f0();
extern void target_01ff8398();
extern void target_01ff8488();
extern void target_01ff8724();
extern void target_01ff87cc();
extern void target_01ff87fc();
extern void target_01ffdcbc();
extern void target_02005b84();
extern void target_02005ba4();
extern void target_02005bbc();
extern void target_02008e20();
extern void target_02008ec0();
extern void target_0200906c();
extern void target_02009380();
extern void target_02009770();
extern void target_0200aa2c();
extern void target_0200c034();
extern void target_0200d480();
extern void target_0200d49c();
extern void target_0200d75c();
extern void target_0200d78c();
extern void target_0200d814();
extern void target_0200e560();
extern void target_0200ea20();
extern void target_0200ef78();
extern void target_0200f084();
extern void target_0200f144();
extern void target_02011910();
extern void target_02011960();
extern void target_02011994();
extern void target_0202cce8();
extern void target_0202d610();
extern void target_02032f98();
extern void target_020376c4();
extern void target_02038290();
extern void target_020388fc();
extern void target_02038ca0();
extern void target_0208b098();
extern void target_0208b9cc();
extern void target_021e93b8();
extern void target_021e9ab0();
extern void target_021f1740();
extern void target_021f1790();
extern void target_021f17e0();
extern void target_021f1960();
extern void target_021f697c();
extern void target_021f69e8();
extern void target_021f6a54();
extern void target_021f73c0();
extern void target_021f7418();
extern void target_021f7684();
extern void target_021f7d38();
extern void target_021f86e0();
extern void target_021f879c();
extern void target_021f908c();
extern void target_021fab54();
extern void target_021fb548();
extern void target_021fb614();
extern void target_021fb778();
extern void target_021fb9cc();
extern void target_021fc800();
extern void target_021fc8a0();
extern void target_021fd270();
extern void target_021fd3ac();
extern void target_021fd4e8();
extern void target_021fde10();
extern void target_021fe0d0();
extern void target_021ffe5c();
extern void target_0220044c();
extern void target_022011e0();
extern void target_02203498();
extern void target_02203680();
extern void target_02203818();
extern void target_02203fc4();
extern void target_022041c0();
extern void target_02204278();

void  ov019_021f7f9c_usa_bounded_loops(void *a1, int a2, int *a3)
{
  int i; 
  int j; 
  int v8; 

  target_0200136c((int)(target_0220f170));
  if ( a2 == 4 )
    target_02009380(((void *)target_021a0ad0), (target_0220f424), 0, 0);
  else
    target_02009380(((void *)target_021a0ad0), (target_0220f434), 0, 0);
  target_02008e20(((void *)target_021a0b0c), 0);
  target_02009770(((void *)target_021a0b0c), 2u, 4, 0xB001u, 0x1Cu, 0x14u);
  (*(u32 *)(target_020c94f4 + 0x64)) = 2;
  (*(u32 *)(target_020c94f4 + 0x70)) = 1;
  for ( i = 0; i < a2; ++i )
  {
    if ( *((u8 *)a3 + i) != 0 )
      target_021f879c((int)a1, i);
  }
  for(j=a2;j<(a2==4 ? 4 : 3);++j){
    target_021f86e0((int)a1, j);
  }
}
