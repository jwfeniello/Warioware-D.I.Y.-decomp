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

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern s32 target_01ff8540();
extern s32 target_0200604c();
extern s32 target_02007eb0();
extern s32 target_0200aa84();
extern s32 target_0202d410();
extern s32 target_0202da58();
extern s32 target_02031f18();
extern s32 target_02032090();
extern s32 target_020320e8();
extern s32 target_02032274();
extern s32 target_02039a64();
extern s32 target_02039df4();
extern s32 target_0203cd60();
extern s8 * target_0200c3cc();
extern u16 target_0202a3f0();
extern u32 * target_0200b288();
extern u32 * target_0200b360();
extern u8 target_020c0b5c[];
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_0219f010[];
extern u8 target_0219f920[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b20[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021a2760[];
extern u8 target_021a2b78[];
extern u8 target_021a2bb4[];
extern u8 target_021a2bec[];
extern u8 target_021a2bf0[];
extern u8 target_021a2c24[];
extern u8 target_021a2c34[];
extern u8 target_021a2d24[];
extern u8 target_021a2d4c[];
extern u8 target_021a2d5f[];
extern u8 target_021a33da[];
extern u8 target_021b5d24[];
extern u8 target_021b5d40[];
extern u8 target_021b5e14[];
extern u8 target_021c3d24[];
extern u8 target_021cad24[];
extern u8 target_021cb850[];
extern u8 target_021cb854[];
extern u8 target_021e37c8[];
extern u8 target_021e39c8[];
extern u8 target_021e3e48[];
extern u8 target_021e46c8[];
extern u8 target_021e5540[];
extern u8 target_021e5b64[];
extern u8 target_021e5c64[];
extern u8 target_021e5da4[];
extern u8 target_021e5da6[];
extern u8 target_021e5da8[];
extern u8 target_021e6064[];
extern u8 target_021e63a4[];
extern u8 target_021e63b0[];
extern u8 target_021e63c0[];
extern u8 target_021e63d0[];
extern u8 target_021e63e0[];
extern u8 target_021e63f0[];
extern u8 target_021e6400[];
extern u8 target_021e6410[];
extern u8 target_021e6420[];
extern u8 target_021e6434[];
extern u8 target_021e6448[];
extern u8 target_021e6458[];
extern u8 target_021e6468[];
extern u8 target_021e6474[];
extern u8 target_021e6488[];
extern u8 target_021e649c[];
extern u8 target_021e64b0[];
extern void target_01ff82f0();
extern void target_01ff87cc();
extern void target_0200136c();
extern void target_0200274c();
extern void target_02003b50();
extern void target_02003e9c();
extern void target_02005ba4();
extern void target_02005bb0();
extern void target_02005f30();
extern void target_02005f8c();
extern void target_020075e0();
extern void target_02007a58();
extern void target_02007f08();
extern void target_020085c0();
extern void target_020088e0();
extern void target_02008d08();
extern void target_02008e20();
extern void target_02009380();
extern void target_02009b20();
extern void target_02009b8c();
extern void target_0200aff0();
extern void target_0200c2e0();
extern void target_0200d730();
extern void target_0200d75c();
extern void target_0200d814();
extern void target_0200d840();
extern void target_0200e47c();
extern void target_0200e4a4();
extern void target_0200e560();
extern void target_0200ea20();
extern void target_0200ee2c();
extern void target_0200ef44();
extern void target_0200ef78();
extern void target_0200f084();
extern void target_0200f144();
extern void target_0200f274();
extern void target_0200f3b4();
extern void target_0200f5e0();
extern void target_0200f610();
extern void target_0200f640();
extern void target_0200f67c();
extern void target_02010eb0();
extern void target_020114b0();
extern void target_020118bc();
extern void target_02011960();
extern void target_02012198();
extern void target_020176c4();
extern void target_0202a3dc();
extern void target_0202b244();
extern void target_0202b26c();
extern void target_0202b2c0();
extern void target_0202c25c();
extern void target_0202e7c0();
extern void target_0202e96c();
extern void target_02031ebc();
extern void target_020320d0();
extern void target_02035678();
extern void target_02037bd4();
extern void target_02038514();
extern void target_020388fc();
extern void target_02038ca0();
extern void target_02038de4();
extern void target_0203ac8c();
extern void target_0203b330();
extern void target_0203b55c();
extern void target_020955c4();
extern void target_020956d8();
extern void target_021dfc30();
extern void target_021dfd6c();
extern void target_021e2b20();
extern void target_021e2bc4();
extern void target_021e2d8c();
extern void target_021e3118();
extern void target_021e3244();

void ov008_021e1614_usa_point_update(undefined *arg0,undefined *arg1)

{
  int iVar1;
  
  target_02037bd4(arg0,arg1,'\0',1,0);
  target_0200ee2c(arg0 + 0x237ec,0);
  target_0200ee2c(arg0 + 0x23dac,0);
  target_0200ee2c(arg0 + 0x23f1c,0);
  target_0200ee2c(arg0 + 0x2492c,1);
  target_0200ee2c(arg0 + 0x247bc,1);
  arg0[0xcb0] = arg0[0xcb0] & ~0x1u;
  arg0[0x58] = arg0[0x58] | 0x80;
  target_0200f274(arg0 + 0x38,8);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021e5540+0x100));
      point.y = ((*(s32 *)(target_021e5540+0x104))) + -0x70;
      *(struct Point *)&(*(undefined4 *)(arg0 + 0xec)) = point;
  }
  return;
}
