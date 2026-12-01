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
extern s32 target_0200aa84();
extern s32 target_02032274();
extern s32 target_02039dbc();
extern s32 target_02046d6c();
extern s32 target_021e2330();
extern s32 target_021e23e4();
extern s32 target_021e25fc();
extern s32 target_021e2648();
extern s8 * target_0200c3cc();
extern u32 * target_0200b288();
extern u32 * target_0200b360();
extern u32 target_0200e360();
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b34[];
extern u8 target_021a2760[];
extern u8 target_021a2c10[];
extern u8 target_021a2c18[];
extern u8 target_021a2c24[];
extern u8 target_021a2c28[];
extern u8 target_021b5d24[];
extern u8 target_021b5d40[];
extern u8 target_021cad24[];
extern u8 target_021cb850[];
extern u8 target_021e273c[];
extern u8 target_021e277c[];
extern u8 target_021e27bc[];
extern u8 target_021e283c[];
extern u8 target_021e2c00[];
extern u8 target_021e2c98[];
extern u8 target_021e2e9c[];
extern u8 target_021e2f1c[];
extern u8 target_021e2f9c[];
extern u8 target_021e30a4[];
extern u8 target_021e335c[];
extern u8 target_021e345c[];
extern u8 target_021e369c[];
extern u8 target_021e395c[];
extern u8 target_021e3968[];
extern u8 target_021e3974[];
extern u8 target_021e3980[];
extern u8 target_021e398c[];
extern u8 target_021e3998[];
extern u8 target_021e39a8[];
extern u8 target_021e39b4[];
extern u8 target_021e39c0[];
extern u8 target_021e39cc[];
extern u8 target_021e39e0[];
extern u8 target_021e39f4[];
extern void target_01ff82f0();
extern void target_01ff8398();
extern void target_01ff87cc();
extern void target_01ff89bc();
extern void target_01ff8f88();
extern void target_0200136c();
extern void target_02003b50();
extern void target_02003e9c();
extern void target_02005ba4();
extern void target_02005f30();
extern void target_02005f8c();
extern void target_02007f08();
extern void target_020085c0();
extern void target_020088e0();
extern void target_02008d08();
extern void target_02008e20();
extern void target_02009380();
extern void target_02009b20();
extern void target_02009b8c();
extern void target_0200aa2c();
extern void target_0200aff0();
extern void target_0200c2e0();
extern void target_0200ea20();
extern void target_0200ee2c();
extern void target_0200ee5c();
extern void target_0200f144();
extern void target_0200f274();
extern void target_0200f3b4();
extern void target_02010eb0();
extern void target_020114b0();
extern void target_020118bc();
extern void target_02011960();
extern void target_02011cc8();
extern void target_02011dbc();
extern void target_02011ddc();
extern void target_02012198();
extern void target_02035678();
extern void target_02037bd4();
extern void target_02038290();
extern void target_020388fc();
extern void target_02038ca0();
extern void target_02038dd0();
extern void target_02038de4();
extern void target_02039d9c();
extern void target_0203ac8c();
extern void target_0203b55c();
extern void target_02045e50();
extern void target_02046ca8();
extern void target_021dfc24();
extern void target_021e18a8();
extern void target_021e1c78();
extern void target_021e1dd8();
extern void target_021e1f4c();

void ov014_021e093c_usa_point_update(undefined *arg0,int arg1)

{
  int iVar1;
  
  target_02037bd4(arg0,(undefined *)arg1,'\0',1,0);
  target_021e23e4(arg0,*(int *)(arg0 + 0x12964),(*(s32 *)target_021a2c28));
  target_021e1f4c(arg0);
  target_0200f274(arg0 + 0x38,8);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021e2c00+0x128));
      point.y = ((*(s32 *)(target_021e2c00+0x12c)) + -0x70);
      *(struct Point *)&(*(undefined4 *)(arg0 + 0xec)) = point;
  }
  arg0[0x58] = arg0[0x58] | 0x80;
  arg0[0xcb0] = arg0[0xcb0] & ~0x1u;
  target_02005ba4(arg0 + 0x120,0x23);
  return;
}
