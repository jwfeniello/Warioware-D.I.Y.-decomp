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
extern int target_02039a64();
extern int target_0208e9f8();
extern int target_020b3f68();
extern int target_021ed3c8();
extern int target_021ed9a0();
extern int target_021f78e4();
extern int target_021f7928();
extern int target_021f7940();
extern int target_021f7958();
extern int target_021f79a0();
extern int target_021f79c0();
extern int target_021f7a48();
extern int target_021f7a8c();
extern short target_0200eed4();
extern short target_0200eeec();
extern short target_021f44b0();
extern signed char * target_0200c3cc();
extern u8 target_020c94f4[];
extern u8 target_020c97d8[];
extern u8 target_0219f010[];
extern u8 target_021a0b5c[];
extern u8 target_021a2760[];
extern u8 target_021a2b6b[];
extern u8 target_021a2b75[];
extern u8 target_021a2be4[];
extern u8 target_021a2bf4[];
extern u8 target_021a2bf8[];
extern u8 target_021a2bfc[];
extern u8 target_021a2c08[];
extern u8 target_021a2c0c[];
extern u8 target_021a2c1c[];
extern u8 target_021a2c20[];
extern u8 target_021a2c24[];
extern u8 target_021a2c9c[];
extern u8 target_021a5d24[];
extern u8 target_021fef78[];
extern u8 target_021fef80[];
extern u8 target_021fef88[];
extern u8 target_021fef92[];
extern u8 target_021fef9c[];
extern u8 target_021fefb0[];
extern u8 target_021fefbc[];
extern u8 target_021fefcc[];
extern u8 target_021fefdc[];
extern u8 target_0220a244[];
extern u8 target_0220ad1c[];
extern u8 target_0220aea0[];
extern u8 target_0220b0a0[];
extern u8 target_0220b29c[];
extern u8 target_0220b39c[];
extern u8 target_0220b5dc[];
extern u8 target_0220b5e0[];
extern unsigned char target_02031e90();
extern unsigned char target_021f78a0();
extern unsigned short * target_020059b4();
extern void target_02005ba4();
extern void target_02005bb0();
extern void target_0200906c();
extern void target_0200aa2c();
extern void target_0200aa6c();
extern void target_0200d730();
extern void target_0200d814();
extern void target_0200e47c();
extern void target_0200e560();
extern void target_0200ea20();
extern void target_0200ee2c();
extern void target_0200ef44();
extern void target_0200f084();
extern void target_0200f274();
extern void target_0200f67c();
extern void target_02011960();
extern void target_02012198();
extern void target_02031e70();
extern void target_02031ebc();
extern void target_020346e8();
extern void target_02034728();
extern void target_02037cf8();
extern void target_0203812c();
extern void target_0203822c();
extern void target_02038290();
extern void target_02038514();
extern void target_02038880();
extern void target_020388fc();
extern void target_02039324();
extern void target_0203956c();
extern void target_02039814();
extern void target_02039834();
extern void target_0203984c();
extern void target_02039864();
extern void target_0208c368();
extern void target_0208c3d0();
extern void target_0208c3f0();
extern void target_020956d8();
extern void target_021deb10();
extern void target_021def24();
extern void target_021f3460();
extern void target_021f3560();
extern void target_021f3698();
extern void target_021f374c();
extern void target_021f38f0();
extern void target_021f39e0();
extern void target_021f3af0();
extern void target_021f3c7c();
extern void target_021f3d84();
extern void target_021f41a4();
extern void target_021f42e8();
extern void target_021f4430();
extern void target_021f4464();
extern void target_021f4510();
extern void target_021f4584();
extern void target_021f4620();
extern void target_021f46b4();
extern void target_021f4778();
extern void target_021f4af8();
extern void target_021f4ca0();
extern void target_021f4ce0();
extern void target_021f4d20();
extern void target_021f4e44();
extern void target_021f5298();
extern void target_021f574c();
extern void target_021f5ba0();
extern void target_021f5fec();
extern void target_021f6550();
extern void target_021f66a4();
extern void target_021f6df4();
extern void target_021f6f18();
extern void target_021f706c();
extern void target_021f719c();
extern void target_021f7238();
extern void target_021f7588();
extern void target_021f75bc();

void  ov018_021f4d20_usa_buffer_layout(void *a1, unsigned char a2, unsigned char a3)
{
  int i; 

  for ( i = 0; i < *(unsigned char *)((*(u32 *)target_021a2c1c) + 6); ++i )
    *(u8 *)(a2 + (276 * i + ((*(u32 *)target_021a2c1c) + 273))) = a3;
}
