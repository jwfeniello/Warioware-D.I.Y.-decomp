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
extern s32 target_0202f00c();
extern s32 target_0202ff04();
extern s32 target_02030964();
extern s32 target_02030de4();
extern s32 target_02030f94();
extern s32 target_02031018();
extern s32 target_02031408();
extern s32 target_02031458();
extern s32 target_0203187c();
extern s32 target_02039dbc();
extern s32 target_02046d6c();
extern s32 target_02089fc4();
extern s8 * target_0200c084();
extern s8 * target_0200c3cc();
extern u16 target_02031188();
extern u16 target_02031200();
extern u16 target_0203135c();
extern u32 * target_0200b288();
extern u32 * target_0200b360();
extern u32 target_0200e360();
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_0219f010[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021a2760[];
extern u8 target_021a2b66[];
extern u8 target_021a2c24[];
extern u8 target_021a2c98[];
extern u8 target_021a2ca8[];
extern u8 target_021a2cb0[];
extern u8 target_021a5d24[];
extern u8 target_021a5d40[];
extern u8 target_021b5d24[];
extern u8 target_021cad24[];
extern u8 target_021cb850[];
extern u8 target_021ea1d8[];
extern u8 target_021ea218[];
extern u8 target_021ea258[];
extern u8 target_021ea2d8[];
extern u8 target_021ea3d8[];
extern u8 target_021ea4d8[];
extern u8 target_021ea5d8[];
extern u8 target_021ea6d8[];
extern u8 target_021ea918[];
extern u8 target_021eab58[];
extern u8 target_021eb018[];
extern u8 target_021eb8d8[];
extern u8 target_021ecd00[];
extern u8 target_021ed170[];
extern u8 target_021ed250[];
extern u8 target_021ed2d0[];
extern u8 target_021ed350[];
extern u8 target_021ed458[];
extern u8 target_021ed518[];
extern u8 target_021ed7d0[];
extern u8 target_021ed8d0[];
extern u8 target_021ed9d0[];
extern u8 target_021edb50[];
extern u8 target_021edcd0[];
extern u8 target_021ee190[];
extern u8 target_021ee910[];
extern u8 target_021ef1d0[];
extern u8 target_021ef1dc[];
extern u8 target_021ef1e8[];
extern u8 target_021ef1f4[];
extern u8 target_021ef200[];
extern u8 target_021ef20c[];
extern u8 target_021ef21c[];
extern u8 target_021ef22c[];
extern u8 target_021ef23c[];
extern u8 target_021ef24c[];
extern u8 target_021ef25c[];
extern u8 target_021ef26c[];
extern u8 target_021ef278[];
extern u8 target_021ef284[];
extern u8 target_021ef290[];
extern u8 target_021ef2a4[];
extern u8 target_021ef2bc[];
extern u8 target_021ef2d0[];
extern u8 target_021ef2e4[];
extern u8 target_021ef2f8[];
extern u8 target_021ef30c[];
extern u8 target_021ef320[];
extern u8 target_021ef328[];
extern u8 target_021ef33c[];
extern void * target_01ff81fc();
extern void * target_0200c05c();
extern void * target_020315e4();
extern void target_01ff81c4();
extern void target_01ff82f0();
extern void target_01ff8398();
extern void target_01ff8724();
extern void target_01ff87fc();
extern void target_01ff8898();
extern void target_02001304();
extern void target_0200136c();
extern void target_0200274c();
extern void target_02003e9c();
extern void target_02005ba4();
extern void target_02005f30();
extern void target_02007f08();
extern void target_020085c0();
extern void target_020088e0();
extern void target_02008ddc();
extern void target_02008e20();
extern void target_02009380();
extern void target_02009b20();
extern void target_0200aa2c();
extern void target_0200aff0();
extern void target_0200c034();
extern void target_0200c250();
extern void target_0200c2e0();
extern void target_0200d49c();
extern void target_0200d730();
extern void target_0200d814();
extern void target_0200e47c();
extern void target_0200e4a4();
extern void target_0200ea20();
extern void target_0200ee2c();
extern void target_0200ee5c();
extern void target_0200ef78();
extern void target_0200f084();
extern void target_0200f144();
extern void target_0200f274();
extern void target_0200f388();
extern void target_0200f3b4();
extern void target_0200f520();
extern void target_0200f580();
extern void target_0200f5e0();
extern void target_0200f67c();
extern void target_02010eb0();
extern void target_020114b0();
extern void target_020118bc();
extern void target_02011960();
extern void target_02011cc8();
extern void target_02011dbc();
extern void target_02011ddc();
extern void target_020176c4();
extern void target_020346e8();
extern void target_02034728();
extern void target_02035678();
extern void target_02037518();
extern void target_020376c4();
extern void target_020378f8();
extern void target_02037bd4();
extern void target_02038290();
extern void target_02038514();
extern void target_020388fc();
extern void target_02038ab8();
extern void target_02038b48();
extern void target_02038ca0();
extern void target_02038cf0();
extern void target_02038d04();
extern void target_02038d8c();
extern void target_02038dd0();
extern void target_02038de4();
extern void target_02039bd8();
extern void target_02039d4c();
extern void target_02039d9c();
extern void target_0203b330();
extern void target_0203b55c();
extern void target_02045e50();
extern void target_02046ca8();
extern void target_021e18f4();
extern void target_021e2acc();
extern void target_021e3f2c();
extern void target_021e7014();
extern void target_021e7318();
extern void target_021e74ec();
extern void target_021e7594();
extern void target_021e75e4();
extern void target_021e787c();
extern void target_021e7c48();
extern void target_021e7c8c();
extern void target_021e8460();
extern void target_021e87d4();
extern void target_021e88a0();
extern void target_021e896c();
extern void target_021e8c5c();
extern void target_021e904c();
extern void target_021e914c();
extern void target_021e94fc();
extern void target_021e95a0();
extern void target_021e9768();
extern void target_021e9884();
extern void target_021e9bf4();
extern void target_021e9cc0();

void ov012_021e50cc_usa_point_update(undefined *arg0,int arg1)

{
  int iVar1;
  undefined *arg2;
  
  target_02037bd4(arg0,(undefined *)arg1,'\0',1,0);
  target_0200f084(arg0 + 0xd6f4,0,0,8,'\x04');
  target_0200ee2c(arg0 + 0xd6f4,0);
  arg2 = target_0200c3cc((undefined *)((u32)target_021a2760),0xa0017);
  target_02038ca0(arg0,arg0 + 0x2578,(int)arg2);
  arg0[0xcb0] = arg0[0xcb0] & ~0x1u;
  arg0[0x58] = arg0[0x58] | 0x80;
  target_0200f274(arg0 + 0x38,8);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021ecd00+0x160));
      point.y = ((*(s32 *)(target_021ecd00+0x164))) + -0x70;
      *(struct Point *)&(*(undefined4 *)(arg0 + 0xec)) = point;
  }
  return;
}
