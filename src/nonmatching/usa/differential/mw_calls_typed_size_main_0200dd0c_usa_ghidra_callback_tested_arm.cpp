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
typedef signed char schar;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code(...);
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))
#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
struct Data_func_0200cd1c_arg0 {
    u32 field_0;
    u32 field_4;
    u8 field_8;
    u8 padding_9[1];
    u16 field_a;
    u32 field_c;
    u16 field_10;
    u16 field_12;
    u16 field_14;
    u16 field_16;
    u16 field_18;
    u16 field_1a;
    u8 field_1c;
    u8 padding_1d[7];
    u32 field_24;
};
struct Data_func_0200dd0c_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u16 field_10;
    u16 field_12;
    u16 field_14;
    u16 field_16;
    u8 field_18;
    u8 padding_19[1];
    u16 field_1a;
    u16 field_1c;
    u8 field_1e;
    u8 field_1f;
    u8 field_20;
    u8 field_21;
    u8 field_22;
    u8 field_23;
    u32 field_24;
    u32 field_28;
    u8 field_2c;
    u8 padding_2d[1];
    u16 field_2e;
    u32 field_30;
    u16 field_34;
    u16 field_36;
    u16 field_38;
    u16 field_3a;
    u16 field_3c;
    u16 field_3e;
    u8 field_40;
    u8 padding_41[7];
    u32 field_48;
    u8 padding_4c[4];
    u16 field_50;
    u16 field_52;
    u16 field_54;
    u16 field_56;
    u32 field_58;
    u32 field_5c;
    u32 field_60;
    u32 field_64;
    u32 field_68;
    u32 field_6c;
    u32 field_70;
    u32 field_74;
    u32 field_78;
    u32 field_7c;
    u32 field_80;
    u32 field_84;
    u32 field_88;
    u32 field_8c;
    u32 field_90;
    u32 field_94;
    u32 field_98;
    u32 field_9c;
    u32 field_a0;
    u32 field_a4;
    u32 field_a8;
    u32 field_ac;
    u32 field_b0;
    u32 field_b4;
    u32 field_b8;
    u8 field_bc;
};
struct Data_func_0200ea20_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" void target_0200cd1c(...);
extern "C" void target_0200ea20(...);

extern "C" void main_0200dd0c_usa_ghidra_callback(struct Data_func_0200dd0c_arg0 *arg0)

{
  byte bVar1;
  
  arg0->field_4 = 0;
  arg0->field_8 = 0;
  arg0->field_c = 0;
  arg0->field_10 = 0;
  arg0->field_12 = 0;
  arg0->field_14 = 0;
  arg0->field_16 = 0;
  arg0->field_18 = '\0';
  arg0->field_1a = 0;
  arg0->field_1c = 0;
  arg0->field_20 = arg0->field_20 & 0xf8 | 1;
  arg0->field_1e = '\0';
  arg0->field_1f = arg0->field_1f & 0xc0;
  target_0200ea20((struct Data_func_0200ea20_arg0 *)arg0,1);
  bVar1 = arg0->field_20;
  arg0->field_20 = bVar1 | 0x30;
  arg0->field_20 = bVar1 & 0x3f | 0x30;
  bVar1 = arg0->field_21;
  arg0->field_21 = bVar1 & 0xfc;
  arg0->field_21 = bVar1 & 0xf0;
  arg0->field_21 = bVar1 & 0xc0;
  arg0->field_21 = arg0->field_21 & 0xbf;
  arg0->field_22 = arg0->field_22 & 0xe0 | 0x1e;
  arg0->field_23 = arg0->field_23 & 0xe0 | 0xf;
  arg0->field_50 = 0;
  arg0->field_52 = 0;
  arg0->field_54 = 0;
  arg0->field_56 = 0;
  arg0->field_58 = (uint)arg0;
  *reinterpret_cast<Callback *>(&(arg0->field_5c)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_64)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_6c)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_74)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_7c)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_84)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_8c)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_94)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_9c)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_a4)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_b4)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_ac)) = 0;
  arg0->field_bc = '\0';
  target_0200cd1c((struct Data_func_0200cd1c_arg0 *)&arg0->field_24);
  return;
}

