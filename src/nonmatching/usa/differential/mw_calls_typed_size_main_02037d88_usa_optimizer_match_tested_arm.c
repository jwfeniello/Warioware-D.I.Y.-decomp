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
struct Data_func_0200aa2c_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[12];
    u32 field_2c;
    u8 padding_30[72];
    s16 field_78;
};
struct Data_func_0200d814_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_0200ea20_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_02037d88_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[332];
    u16 field_164;
};
extern s32 target_020a7c48_a1(s32);
extern u64 target_020b3f68_a2(s32, s32);
extern void target_0200aa2c_a2(struct Data_func_0200aa2c_arg0 *, s16);
extern void target_0200d78c_a7(void *, u16, s16, s16, s16, u8, u8);
extern void target_0200d814_a1(struct Data_func_0200d814_arg0 *);
extern void target_0200ea20_a2(struct Data_func_0200ea20_arg0 *, s32);

void main_02037d88_usa_optimizer_match(struct Data_func_02037d88_arg0 *arg0,short arg1,short arg2,short arg3,short arg4,
                  short arg5)

{
  int iVar1;
  s32 arg1_00;
  ulonglong uVar2;
  
  arg0->field_14 = 0;
  arg0->field_16 = 0;
  target_0200ea20_a2((struct Data_func_0200ea20_arg0 *)arg0,1);
  target_0200aa2c_a2((struct Data_func_0200aa2c_arg0 *)(arg0->padding_18 + 0xb0),arg1);
  arg0->field_164 = arg0->field_164 & 0xf3ff | 0xc00;
  target_0200d814_a1((struct Data_func_0200d814_arg0 *)(arg0->padding_18 + 0xc));
  target_0200d78c_a7(arg0->padding_18 + 0xc,0,arg1,arg2,arg3,'\x01','\x01');
  target_0200d78c_a7(arg0->padding_18 + 0xc,2,arg1,arg2,arg3,'\x01','\x01');
  iVar1 = target_020a7c48_a1((int)arg2 - (int)arg4);
  uVar2 = target_020b3f68_a2(iVar1,10);
  arg1_00 = (short)uVar2 + 2;
  target_0200d78c_a7(arg0->padding_18 + 0xc,arg1_00,arg1,arg4,arg3,'\x04','\x01');
  iVar1 = target_020a7c48_a1((int)arg3 - (int)arg5);
  target_0200d78c_a7(arg0->padding_18 + 0xc,
                arg1_00 + (short)((int)(iVar1 + ((uint)(iVar1 >> 2) >> 0x1d)) >> 3),arg1,arg4,arg5,
                '\0','\t');
  return;
}
