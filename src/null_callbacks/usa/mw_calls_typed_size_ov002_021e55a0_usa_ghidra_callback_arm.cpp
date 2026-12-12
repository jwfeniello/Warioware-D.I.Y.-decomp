/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TickMenuEntryScoreDelay ov002_021e55a0_usa_ghidra_callback
#define SetUpMenuEntryBadge target_021e5fb0_a1
#define ShowEntryScoreDigits target_021eafa8_a2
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
struct Data_func_ov002_021e5fb0_arg0 {
    u8 padding_0[95132];
    u32 field_1739c;
    u32 field_173a0;
    u8 padding_173a4[92334];
    u8 field_2dc52;
};
struct Data_func_ov002_021eafa8_arg0 {
    u8 padding_0[90636];
    u32 field_1620c;
    u32 field_16210;
    u8 padding_16214[96830];
    u8 field_2dc52;
};
struct Data_func_ov002_021e55a0_arg0 {
    u8 padding_0[187474];
    u8 field_2dc52;
    u8 padding_2dc53[33];
    u32 field_2dc74;
};
struct Data_func_ov002_021e55a0_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
};
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" void SetUpMenuEntryBadge(struct Data_func_ov002_021e5fb0_arg0 *);
extern "C" void ShowEntryScoreDigits(struct Data_func_ov002_021eafa8_arg0 *, s32);

extern "C" void TickMenuEntryScoreDelay(struct Data_func_ov002_021e55a0_arg0 *arg0,struct Data_func_ov002_021e55a0_arg1 *arg1)

{
  if (arg0->field_2dc74 == 0) {
    arg0->field_2dc52 = arg0->field_2dc52 | 0x40;
    ShowEntryScoreDigits((struct Data_func_ov002_021eafa8_arg0 *)arg0,1);
    SetUpMenuEntryBadge((struct Data_func_ov002_021e5fb0_arg0 *)arg0);
    *reinterpret_cast<Callback *>(&(arg1->field_5c)) = 0;
    return;
  }
  arg0->field_2dc74 = arg0->field_2dc74 - 1;
  return;
}

