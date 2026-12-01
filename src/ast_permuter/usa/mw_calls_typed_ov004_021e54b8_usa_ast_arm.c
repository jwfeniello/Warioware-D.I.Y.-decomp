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
extern int target_02007eb0();
extern int target_02009c9c();
extern int target_0202966c();
extern int target_0208a1cc();
extern int target_020b3f68();
extern short target_021ea4b8();
extern short target_021ea560();
extern signed char * target_0200c3cc();
extern u8 target_020ba9c0[];
extern u8 target_020c0b5a[];
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_0219f010[];
extern u8 target_021a0a38[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b34[];
extern u8 target_021a2760[];
extern u8 target_021a2b5c[];
extern u8 target_021a2b5d[];
extern u8 target_021a2b61[];
extern u8 target_021a2b62[];
extern u8 target_021a2b64[];
extern u8 target_021a2b69[];
extern u8 target_021a2b6c[];
extern u8 target_021a2b6d[];
extern u8 target_021a2b6f[];
extern u8 target_021a2b71[];
extern u8 target_021a2b72[];
extern u8 target_021a2b73[];
extern u8 target_021a2b76[];
extern u8 target_021a2b7a[];
extern u8 target_021a2b7c[];
extern u8 target_021a2b7e[];
extern u8 target_021a2d24[];
extern u8 target_021a4d24[];
extern u8 target_021b5d24[];
extern u8 target_021cad24[];
extern u8 target_021ea6cc[];
extern u8 target_021ea6dc[];
extern u8 target_021ea6fc[];
extern u8 target_021ea77c[];
extern u8 target_021eb480[];
extern unsigned char target_0202a4b4();
extern unsigned char target_0202a4d8();
extern unsigned char target_0202a4fc();
extern unsigned char target_020437b0();
extern unsigned char target_021e3e34();
extern unsigned char target_021e3ea4();
extern unsigned short target_0202a448();
extern void target_01ff82f0();
extern void target_01ff8364();
extern void target_01ff84c8();
extern void target_01ff87cc();
extern void target_01ff87fc();
extern void target_0200274c();
extern void target_02003b50();
extern void target_02003e9c();
extern void target_02005ba4();
extern void target_02005f8c();
extern void target_020079c0();
extern void target_02007a40();
extern void target_02008dec();
extern void target_0200906c();
extern void target_02009770();
extern void target_0200a90c();
extern void target_0200aa2c();
extern void target_0200bf04();
extern void target_0200c390();
extern void target_0200d814();
extern void target_0200d840();
extern void target_0200df2c();
extern void target_0200e560();
extern void target_0200ea20();
extern void target_0200ef44();
extern void target_0200ef78();
extern void target_0200f144();
extern void target_02010eb0();
extern void target_020116a4();
extern void target_020118bc();
extern void target_02012198();
extern void target_0202a434();
extern void target_0202a4a0();
extern void target_0202a4ec();
extern void target_0202bff0();
extern void target_0202c25c();
extern void target_02035ad4();
extern void target_0203734c();
extern void target_02037bd4();
extern void target_02038290();
extern void target_02038514();
extern void target_020386ec();
extern void target_020387d4();
extern void target_020388fc();
extern void target_0203a2dc();
extern void target_0203b2e8();
extern void target_02043ae4();
extern void target_020463c0();
extern void target_0208b098();
extern void target_0208f6e8();
extern void target_021de674();
extern void target_021de6b0();
extern void target_021de738();
extern void target_021de8ec();
extern void target_021dea48();
extern void target_021deb3c();
extern void target_021ded94();
extern void target_021dfe7c();
extern void target_021e38d4();
extern void target_021e396c();
extern void target_021e45d8();
extern void target_021e4764();
extern void target_021e4c04();
extern void target_021e4eb4();
extern void target_021e4f64();
extern void target_021e612c();
extern void target_021e634c();
extern void target_021e6848();
extern void target_021ea290();
extern void target_021ea444();


void ov004_021e54b8_usa_ast(void *a1, unsigned char a2)
{
  int v2;
  char *new_var;
  v2 = a2;
  new_var = (char *) a1;
  target_0200906c((void *) target_021a0b34, 0, 0, 0x1Fu, 0xDu, new_var + 11584, 0, 13 * a2);
  target_021deb3c(new_var + 12640, 40, new_var + 95104, *((((u32 *) a1) + v2) + 2354), 0, 1);
  target_021de738(new_var + 12640, 37, 896, *((((u32 *) a1) + v2) + 2357), 14, 5, 16, 7, 0, 14, 0, 2, 0, 0);
}



