/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySoundRecordData main_02031da4_usa_layout_values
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
struct Data_CopySoundRecordData_arg0 {
    u8 padding_0[271];
    u8 field_10f;
    u8 field_110;
    u8 field_111;
    u8 field_112;
    u8 field_113;
};
struct Data_CopySoundRecordData_arg1 {
    u8 padding_0[271];
    u8 field_10f;
    u8 field_110;
    u8 field_111;
    u8 field_112;
    u8 field_113;
};

void CopySoundRecordData(struct Data_CopySoundRecordData_arg0 *arg0,struct Data_CopySoundRecordData_arg1 *arg1)

{
  int iVar1;
  struct Data_CopySoundRecordData_arg0 *pDVar2;
  uchar *puVar3;
  struct Data_CopySoundRecordData_arg1 *pDVar4;
  uchar *puVar5;
  
  iVar1 = 0x80;
  pDVar4 = arg1;
  pDVar2 = arg0;
  do {
    iVar1 = iVar1 + -1;
    pDVar2->padding_0[0] = pDVar4->padding_0[0];
    pDVar2 = (struct Data_CopySoundRecordData_arg0 *)(pDVar2->padding_0 + 1);
    pDVar4 = (struct Data_CopySoundRecordData_arg1 *)(pDVar4->padding_0 + 1);
  } while (iVar1 != 0);
  iVar1 = 0x80;
  puVar5 = arg1->padding_0 + 0x80;
  puVar3 = arg0->padding_0 + 0x80;
  do {
    iVar1 = iVar1 + -1;
    *puVar3 = *puVar5;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  } while (iVar1 != 0);
  iVar1 = 5;
  puVar5 = arg1->padding_0 + 0x100;
  puVar3 = arg0->padding_0 + 0x100;
  do {
    iVar1 = iVar1 + -1;
    *puVar3 = *puVar5;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  } while (iVar1 != 0);
  iVar1 = 5;
  puVar5 = arg1->padding_0 + 0x105;
  puVar3 = arg0->padding_0 + 0x105;
  do {
    iVar1 = iVar1 + -1;
    *puVar3 = *puVar5;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  } while (iVar1 != 0);
  iVar1 = 5;
  puVar5 = arg1->padding_0 + 0x10a;
  puVar3 = arg0->padding_0 + 0x10a;
  do {
    iVar1 = iVar1 + -1;
    *puVar3 = *puVar5;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  } while (iVar1 != 0);
  arg0->field_10f = arg1->field_10f;
  arg0->field_110 = arg1->field_110;
  arg0->field_111 = arg1->field_111;
  arg0->field_112 = arg1->field_112;
  arg0->field_113 = arg1->field_113;
  return;
}
