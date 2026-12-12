/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTransferResourceData ov005_021ded54_usa_ghidra_callback
#define MemFill32_0209561c target_0209561c_a3
/* NAMES END */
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
struct Data_func_ov005_021ded54_arg0 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 padding_3[1];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u8 padding_1c[1812];
    u8 field_730;
    u8 padding_731[19];
    u32 field_744;
    u32 field_748;
    u32 field_74c;
    u32 field_750;
    u32 field_754;
    u32 field_758;
    u32 field_75c;
    u8 padding_760[4];
    u32 field_764;
    u32 field_768;
    u32 field_76c;
};
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" void MemFill32_0209561c(u32, s32, u32);

extern "C" void * LoadTransferResourceData(struct Data_func_ov005_021ded54_arg0 *arg0)

{
  int iVar1;
  int iVar2;
  
  arg0->field_0 = '\0';
  arg0->field_1 = '\0';
  arg0->field_2 = '\0';
  arg0->field_4 = 3;
  arg0->field_8 = 3;
  *reinterpret_cast<Callback *>(&(arg0->field_c)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_14)) = 0;
  arg0->field_744 = 0;
  arg0->field_748 = 0;
  arg0->field_74c = 0;
  arg0->field_750 = 0;
  MemFill32_0209561c((uint)arg0->padding_1c,0,0x40);
  MemFill32_0209561c((uint)(arg0->padding_1c + 0x40),0,0xc);
  MemFill32_0209561c((uint)(arg0->padding_1c + 0x4c),0,0xc);
  MemFill32_0209561c((uint)(arg0->padding_1c + 0x70),0,600);
  iVar1 = 0;
  do {
    arg0->padding_1c[iVar1 * 0x13 + 0x2c8] = '\0';
    arg0->padding_1c[iVar1 + 0x67e] = '\0';
    arg0->padding_1c[iVar1 + 0x6b0] = '\0';
    iVar2 = iVar1 + 1;
    arg0->padding_1c[iVar1 + 0x6e2] = '\0';
    iVar1 = iVar2;
  } while (iVar2 < 0x32);
  arg0->field_730 = '\0';
  arg0->field_754 = 0;
  arg0->field_758 = 1;
  arg0->field_75c = 1;
  arg0->field_764 = 0;
  arg0->field_768 = 0;
  arg0->field_76c = 0;
  return arg0;
}

