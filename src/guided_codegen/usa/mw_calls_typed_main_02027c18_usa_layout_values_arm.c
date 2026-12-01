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
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int target_01ff8024();
extern int target_02006f38();
extern int target_02007558();
extern int target_020076b4();
extern int target_02026910();
extern int target_0202695c();
extern int target_02026ae0();
extern int target_02026b84();
extern int target_02026c6c();
extern int target_02026d78();
extern int target_02027398();
extern int target_02027f3c();
extern int target_02027ff8();
extern int target_02028050();
extern int target_020280f4();
extern int target_02028114();
extern int target_020285b4();
extern int target_02029620();
extern int target_0202a6d0();
extern int target_0202c4b0();
extern int target_0202d410();
extern int target_0202da58();
extern int target_02030964();
extern int target_020313b4();
extern int target_02031498();
extern int target_020314c0();
extern int target_02093140();
extern int target_02093410();
extern int target_020934dc();
extern int target_02094b6c();
extern int target_02094b80();
extern int target_02098d78();
extern int target_02098dc0();
extern int target_02098dfc();
extern int target_02098f24();
extern int target_020997cc();
extern int target_02099820();
extern int target_0209bb10();
extern int target_0209bc84();
extern int target_0209c234();
extern int target_0209c634();
extern int target_020b3f68();
extern int target_020b4174();
extern int target_021e09b8();
extern int target_021e09d4();
extern int target_021e0aa8();
extern int target_021e0b80();
extern signed char target_02031618();
extern u8 target_01ffe200[];
extern u8 target_020b7b64[];
extern u8 target_020b7b6c[];
extern u8 target_020b7b78[];
extern u8 target_020b7b88[];
extern u8 target_020b7b98[];
extern u8 target_020b7ba8[];
extern u8 target_020b7bb8[];
extern u8 target_020b7bcc[];
extern u8 target_020b7be0[];
extern u8 target_020b7bf4[];
extern u8 target_020b7c08[];
extern u8 target_020b7c1c[];
extern u8 target_020b7c34[];
extern u8 target_020b7c4c[];
extern u8 target_020b7c64[];
extern u8 target_020b7c88[];
extern u8 target_020c0b54[];
extern u8 target_020c0b80[];
extern u8 target_020c0cbc[];
extern u8 target_020c0d10[];
extern u8 target_020c0df0[];
extern u8 target_020c94f4[];
extern u8 target_020c975c[];
extern u8 target_020c97d8[];
extern u8 target_020ca010[];
extern u8 target_0219f920[];
extern u8 target_021a0a18[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b70[];
extern u8 target_021a2760[];
extern u8 target_021a2b3c[];
extern u8 target_021a2b5c[];
extern u8 target_021a2d24[];
extern u8 target_021a33e0[];
extern u8 target_021a33ec[];
extern u8 target_021cad24[];
extern unsigned char target_0202ccb8();
extern unsigned char target_02030fec();
extern unsigned int target_0202d3c4();
extern unsigned short target_0202a350();
extern unsigned short target_0202a448();
extern unsigned short target_0202a5a0();
extern unsigned short target_0202d37c();
extern void target_01ff813c();
extern void target_01ff8398();
extern void target_01ff89bc();
extern void target_0200138c();
extern void target_02001a88();
extern void target_0200274c();
extern void target_02003b50();
extern void target_02004df4();
extern void target_02005024();
extern void target_0200506c();
extern void target_02005cb4();
extern void target_02005d5c();
extern void target_02006238();
extern void target_02006cb0();
extern void target_02007188();
extern void target_020074dc();
extern void target_0200754c();
extern void target_02007580();
extern void target_020075e0();
extern void target_0200781c();
extern void target_02007894();
extern void target_02007de0();
extern void target_02007e24();
extern void target_02008150();
extern void target_02009b20();
extern void target_02009b64();
extern void target_0200ac60();
extern void target_0200c29c();
extern void target_0200c2b8();
extern void target_02028168();
extern void target_02028198();
extern void target_020281ec();
extern void target_0202820c();
extern void target_02028250();
extern void target_0202828c();
extern void target_020282ac();
extern void target_020282f0();
extern void target_02028350();
extern void target_020289f0();
extern void target_02028b58();
extern void target_02029f0c();
extern void target_02029f40();
extern void target_0202a434();
extern void target_0202a80c();
extern void target_0202b1a4();
extern void target_0202b670();
extern void target_0202c4e0();
extern void target_0202c600();
extern void target_0202d760();
extern void target_0202d8d8();
extern void target_0202d8dc();
extern void target_0202d914();
extern void target_020308a0();
extern void target_02032028();
extern void target_020321e4();
extern void target_02034c40();
extern void target_02034c4c();
extern void target_02087ec8();
extern void target_02087ef8();
extern void target_0208fd44();
extern void target_0208fd80();
extern void target_02093e28();
extern void target_02094c8c();
extern void target_02095568();
extern void target_02098ebc();
extern void target_02098f04();
extern void target_02098f14();
extern void target_020a8c44();
extern void target_020b68d0();

int  main_02027c18_usa_layout_values(void *a1)
{
  int v3[3]; 

  *((u32 *)a1 + 5) = 0;
  target_0209c634(v3);
  target_01ff813c(((void *)target_01ffe200), v3[2] + 60 * v3[1] + 3600 * v3[0]);
  target_02006cb0(((void *)target_0219f920));
  target_02026910((int)((void *)target_021a2b3c));
  return target_02027f3c((int)a1, 0);
}
