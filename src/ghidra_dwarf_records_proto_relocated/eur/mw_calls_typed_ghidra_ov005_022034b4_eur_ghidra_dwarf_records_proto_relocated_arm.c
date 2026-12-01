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
struct Data_func_02042e90_arg0 {
    u8 padding_0[456];
    u32 field_1c8;
    u8 padding_1cc[84];
    u32 field_220;
    u32 field_224;
    u8 padding_228[4];
    u32 field_22c;
    u32 field_230;
};
struct Data_func_ov005_02203128_arg0 {
    u8 padding_0[9556];
    u32 field_2554;
    u8 padding_2558[136376];
    u32 field_23a10;
    u32 field_23a14;
    u8 padding_23a18[24441];
    u8 field_29991;
    u8 padding_29992[26];
    u32 field_299ac;
    u8 padding_299b0[12];
    u32 field_299bc;
};
struct Data_func_ov005_022034b4_arg0 {
    u8 padding_0[9553];
    u8 field_2551;
    u8 padding_2552[166];
    u32 field_25f8;
    u8 padding_25fc[160660];
    u8 field_29990;
    u8 padding_29991[1];
    u8 field_29992;
    u8 padding_29993[1];
    u32 field_29994;
    u32 field_29998;
    u32 field_2999c;
    u32 field_299a0;
    u32 field_299a4;
    u32 field_299a8;
};
extern s32 target_0202ca64_a5(u32 *, s32, s32, s32, s32);
extern s32 target_0220375c_a1(s32);
extern u8 target_021a3a24[];
extern u8 target_021a6a24[];
extern void target_02042e90_a2(struct Data_func_02042e90_arg0 *, s32);
extern void target_02203128_a4(struct Data_func_ov005_02203128_arg0 *, s32, s32, u32);

void ov005_022034b4_eur_ghidra_dwarf_records_proto_relocated(struct Data_func_ov005_022034b4_arg0 *arg0,int arg1,int arg2,uint arg3)

{
  int iVar1;
  uint arg4;
  
  if (arg0->field_29990 != '\0') {
    arg0->field_299a0 = arg1;
    arg0->field_299a4 = arg2;
    arg0->field_299a8 = arg0->field_2999c;
    arg0->field_29992 = '\0';
    return;
  }
  iVar1 = target_0220375c_a1(arg1);
  target_02042e90_a2((struct Data_func_02042e90_arg0 *)(arg0->padding_25fc + 0x21160),iVar1);
  target_02203128_a4((struct Data_func_ov005_02203128_arg0 *)arg0,1,0,arg3);
  arg0->field_29994 = arg1;
  arg0->field_29998 = arg2;
  arg0->field_2999c = arg3;
  arg0->field_29992 = '\0';
  arg4 = arg0->field_29998;
  iVar1 = target_0220375c_a1(arg0->field_29994);
  iVar1 = target_0202ca64_a5((uint *)((u32)target_021a3a24),((u32)target_021a6a24),iVar1,0,arg4);
  if (iVar1 == 0) {
    return;
  }
  arg0->field_29990 = '\x01';
  arg0->field_2551 = '\0';
  arg0->field_25f8 = 0x14;
  return;
}

