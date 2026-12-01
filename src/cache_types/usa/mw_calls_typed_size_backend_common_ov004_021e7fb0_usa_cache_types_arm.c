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
extern s16 target_021ef6ec();
extern s32 target_01ff8540();
extern s32 target_0200604c();
extern s32 target_0202d95c();
extern s32 target_0202da58();
extern s32 target_02030964();
extern s32 target_020310dc();
extern s32 target_02031458();
extern s32 target_02031498();
extern s32 target_02202ae0();
extern s32 target_02206258();
extern s8 * target_0200c3cc();
extern u16 * target_02005950();
extern u16 target_0203127c();
extern u32 * target_0200b288();
extern u32 * target_0200b2f4();
extern u32 * target_0200b360();
extern u32 * target_0200b3cc();
extern u32 target_0202d690();
extern u32 target_021e389c();
extern u64 target_020b3f68();
extern u64 target_020b4174();
extern u8 target_01ffe200[];
extern u8 target_02030fec();
extern u8 target_020c0b60[];
extern u8 target_020c0b70[];
extern u8 target_020c94f4[];
extern u8 target_020c97d8[];
extern u8 target_020ca010[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b5c[];
extern u8 target_021a2760[];
extern u8 target_021a2b3c[];
extern u8 target_021a2c40[];
extern u8 target_021cad24[];
extern u8 target_021e76ec[];
extern u8 target_021ecf68[];
extern u8 target_021ecf94[];
extern u8 target_021ed340[];
extern u8 target_021ed7d4[];
extern u8 target_021eee2c[];
extern u8 target_021ef900[];
extern u8 target_021ef908[];
extern u8 target_021efa8c[];
extern u8 target_021efad4[];
extern u8 target_021efca4[];
extern u8 target_021efd30[];
extern u8 target_021efdc0[];
extern u8 target_021f03f4[];
extern u8 target_021f0400[];
extern u8 target_021f0410[];
extern u8 target_02207820[];
extern u8 target_0221bf24[];
extern u8 target_0221c3a0[];
extern u8 target_0221c63c[];
extern u8 target_0221c8e0[];
extern u8 target_0223cecc[];
extern u8 target_0223d5b0[];
extern u8 target_0223db3c[];
extern u8 target_0223dfa0[];
extern u8 target_022465c8[];
extern u8 target_02246c14[];
extern void target_01ff82f0();
extern void target_01ff8364();
extern void target_01ff8398();
extern void target_01ff87cc();
extern void target_0200136c();
extern void target_0200274c();
extern void target_02005ba4();
extern void target_02005f8c();
extern void target_0200620c();
extern void target_02008dec();
extern void target_02008e20();
extern void target_0200906c();
extern void target_02009380();
extern void target_0200aa2c();
extern void target_0200aa6c();
extern void target_0200c390();
extern void target_0200ea20();
extern void target_0200ef78();
extern void target_02011960();
extern void target_020183a4();
extern void target_020183dc();
extern void target_02032fd8();
extern void target_020346e8();
extern void target_02035ad4();
extern void target_02037bd4();
extern void target_02037cf8();
extern void target_02038ca0();
extern void target_02039d3c();
extern void target_0203b2e8();
extern void target_02095568();
extern void target_020955c4();
extern void target_021e2670();
extern void target_021e2c84();
extern void target_021e3020();
extern void target_021e3360();
extern void target_021e3468();
extern void target_021e3640();
extern void target_021e4fac();
extern void target_021e5384();
extern void target_021e973c();
extern void target_021e9834();
extern void target_021eb160();
extern void target_021eb858();
extern void target_021ebda8();
extern void target_021ef674();
extern void target_021ef748();
extern void target_021efe84();
extern void target_021efea0();
extern void target_021f840c();
extern void target_021f9f20();
extern void target_021fa018();
extern void target_021fb614();
extern void target_021fc9c0();
extern void target_02201554();
extern void target_02201664();
extern void target_02201cac();
extern void target_02201e48();
extern void target_022032e4();
extern void target_02203c30();

void ov004_021e7fb0_usa_cache_types(signed char *arg0,undefined *arg1)

{
  if (*(int *)(arg0 + 0x2b44) == 0) {
    target_02037bd4(arg0,arg1,'\0',1,0);
    *(undefined4 *)(arg0 + 0x2b44) = *(undefined4 *)(arg0 + *(int *)(*(int *)arg0 + -0xc) + 0x20);
    arg0[0x2b42] = 0xee;
    target_02005f8c((undefined *)((u32)target_020ca010),0x10);
  }
  return;
}
