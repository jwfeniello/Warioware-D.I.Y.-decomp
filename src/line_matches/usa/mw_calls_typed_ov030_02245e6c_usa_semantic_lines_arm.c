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
struct Data_func_ov030_02246acc_arg0_field20 {
    u8 padding_0[2048];
    u32 field_800;
};
struct Data_func_ov030_02246acc_arg0 {
    u8 padding_0[32];
    struct Data_func_ov030_02246acc_arg0_field20 * field_20;
    u32 field_24;
    u8 padding_28[12];
    u32 field_34;
    u32 field_38;
};
extern M2C_UNK * target_02245e14_a1(s32);
extern s32 target_02246acc_a1(struct Data_func_ov030_02246acc_arg0 *);
extern u8 target_02255858[];
extern u8 target_0225586c[];

int ov030_02245e6c_usa_semantic_lines(int slot_0)

{

  int *piVar1;
  struct Data_func_ov030_02246acc_arg0 *arg0;
  int iVar2;
  code *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  iVar2 = 0;
  piVar1 = target_02245e14_a1(slot_0);
  if (piVar1 != (int *)0x0) {
    if (!((*(s32 * *)target_0225586c) == (int *)*(*(s32 * *)target_0225586c))) {
      *(int *)(*piVar1 + 4) = piVar1[1];
      *(int *)piVar1[1] = *piVar1;
      if ((*(s32 * *)target_0225586c) == piVar1) {
        (*(s32 * *)target_0225586c) = (int *)piVar1[1];
      }
    }
    else {
      (*(s32 * *)target_0225586c) = (int *)0x0;
    }
    arg0 = (struct Data_func_ov030_02246acc_arg0 *)piVar1[3];
    pcVar3 = *(code **)arg0[1].padding_0;
    uVar4 = *(undefined4 *)(arg0->padding_28 + 8);
    uVar5 = *(undefined4 *)(arg0->padding_28 + 4);
    target_02246acc_a1(arg0);
    (*(*(s32 (**)())target_02255858))(piVar1);
    (*pcVar3)(8,uVar4,uVar5);
    iVar2 = 1;
  }
  return iVar2;
}

