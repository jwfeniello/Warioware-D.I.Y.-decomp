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
struct Data_func_0200ac60_arg0 {
    u8 padding_0[7136];
    u32 field_1be0;
};
struct Data_func_02088b00_arg0 {
    u32 field_0;
    u16 field_4;
    u16 field_6;
    u16 field_8;
    u16 field_a;
    u16 field_c;
    u16 field_e;
    u16 field_10;
    u8 padding_12[2];
    u32 field_14;
};
struct Data_func_02089220_arg0 {
    u32 field_0;
    u16 field_4;
    u8 padding_6[2];
    u32 field_8;
    u16 field_c;
    u16 field_e;
    u8 padding_10[4];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u8 padding_28[4];
    u32 field_2c;
};
struct Data_func_02089290_arg0 {
    u8 padding_0[24];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
};
struct Data_func_02089290_arg1 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
};
extern s32 target_02088a40_a0(void);
extern s32 target_02088b00_a4(struct Data_func_02088b00_arg0 *, s16, s32, s32);
extern s32 target_02089220_a7(struct Data_func_02089220_arg0 *, void *, s32, s32, void *, s32, void *);
extern s32 target_02089290_a2(struct Data_func_02089290_arg0 *, struct Data_func_02089290_arg1 *);
extern void target_0200b438();
extern void target_0200b44c();
extern void target_0200b460();
extern void target_0200b474();
extern void target_0200b488();
extern void target_0200b4a4();
extern void target_0200b4c0();
extern void target_0200b4d8();

void main_0200ac60_usa_ghidra_dwarf_records_proto_relocated(struct Data_func_0200ac60_arg0 *arg0)

{
  struct Data_func_02089290_arg1 DStack_1c;
  
  target_02088a40_a0();
  target_02088b00_a4((struct Data_func_02088b00_arg0 *)arg0,0,0x80,0);
  target_02088b00_a4((struct Data_func_02088b00_arg0 *)(arg0->padding_0 + 0x1c),0,0x80,1);
  target_02089220_a7((struct Data_func_02089220_arg0 *)(arg0->padding_0 + 0x38),arg0->padding_0 + 0x1098,0x20,
                0x80,arg0->padding_0 + 0x98,0x20,arg0->padding_0 + 0x1698);
  target_02089220_a7((struct Data_func_02089220_arg0 *)(arg0->padding_0 + 0x68),arg0->padding_0 + 0x1398,0x20,
                0x80,arg0->padding_0 + 0x898,0x20,arg0->padding_0 + 0x1918);
  DStack_1c.field_0 = (uint)target_0200b438;
  DStack_1c.field_4 = (uint)target_0200b460;
  DStack_1c.field_8 = (uint)target_0200b488;
  DStack_1c.field_c = (uint)target_0200b4c0;
  target_02089290_a2((struct Data_func_02089290_arg0 *)(arg0->padding_0 + 0x38),&DStack_1c);
  DStack_1c.field_0 = (uint)target_0200b44c;
  DStack_1c.field_4 = (uint)target_0200b474;
  DStack_1c.field_8 = (uint)target_0200b4a4;
  DStack_1c.field_c = (uint)target_0200b4d8;
  target_02089290_a2((struct Data_func_02089290_arg0 *)(arg0->padding_0 + 0x68),&DStack_1c);
  arg0->field_1be0 = 0;
  return;
}

