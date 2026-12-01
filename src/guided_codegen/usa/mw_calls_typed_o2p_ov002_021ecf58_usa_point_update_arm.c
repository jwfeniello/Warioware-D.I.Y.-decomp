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
extern s32 target_0202878c();
extern s32 target_0202da58();
extern s32 target_02034e88();
extern s32 target_02040060();
extern s32 target_021de4e0();
extern s32 target_021ec65c();
extern s32 target_021ec6a8();
extern s32 target_021ec6dc();
extern s32 target_021f26e0();
extern s8 * target_0200c3cc();
extern u32 target_0200e360();
extern u32 target_0202d3c4();
extern u32 target_021e96a8();
extern u32 target_021e97a4();
extern u64 target_020b3f68();
extern u64 target_020b4174();
extern u8 target_0202a48c();
extern u8 target_020c0b64[];
extern u8 target_021a2760[];
extern u8 target_021a2b67[];
extern u8 target_021a2be0[];
extern u8 target_021a2c04[];
extern u8 target_021a2c60[];
extern u8 target_021a2cc4[];
extern u8 target_021a2d24[];
extern u8 target_021a5850[];
extern u8 target_021a5978[];
extern u8 target_021a59d0[];
extern u8 target_021a5d24[];
extern u8 target_021cad24[];
extern u8 target_021cc990[];
extern u8 target_021ed3bc[];
extern u8 target_021ed3d4[];
extern u8 target_021ef7c0[];
extern void target_0200131c();
extern void target_0200ea20();
extern void target_0200ee2c();
extern void target_0200ee5c();
extern void target_0200f144();
extern void target_0200f5e0();
extern void target_0200f610();
extern void target_0200f67c();
extern void target_020116a4();
extern void target_02011960();
extern void target_02012198();
extern void target_020176ac();
extern void target_0202a478();
extern void target_0202a688();
extern void target_0202bddc();
extern void target_02037bd4();
extern void target_0203b2e8();
extern void target_020422a8();
extern void target_020b68d0();
extern void target_021dfe10();
extern void target_021e2c58();
extern void target_021e2e2c();
extern void target_021e5c04();
extern void target_021e6574();
extern void target_021e65f4();
extern void target_021e66e0();
extern void target_021e69a8();
extern void target_021e7088();
extern void target_021e751c();
extern void target_021e9a6c();
extern void target_021e9ab0();
extern void target_021e9c2c();
extern void target_021e9fe4();
extern void target_021ea6d4();
extern void target_021eaaec();
extern void target_021eb0c8();
extern void target_021eb1ec();
extern void target_021eb97c();

void ov002_021ecf58_usa_point_update(undefined *arg0)

{
  int iVar1;
  
  target_0203b2e8(arg0 + 0x225e4);
  target_021e66e0(arg0,(*(u32 *)target_020c0b64),0,1);
  target_021e69a8(arg0,(*(u32 *)target_020c0b64),0,1);
  target_021e7088(arg0,(*(u32 *)target_020c0b64));
  target_02012198(arg0 + 0x2208c,1,0x10,1,'\x01');
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021ef7c0+0x98));
      point.y = ((*(s32 *)(target_021ef7c0+0x9c))) + -0x70;
      *(struct Point *)&(*(undefined4 *)(arg0 + 0x22140)) = point;
  }
  arg0[0x2dc53] = arg0[0x2dc53] & ~0x4u;
  return;
}
