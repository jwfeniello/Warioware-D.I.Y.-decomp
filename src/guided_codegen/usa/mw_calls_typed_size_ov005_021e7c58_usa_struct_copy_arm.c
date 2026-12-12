/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferRestoreStateAndReset ov005_021e7c58_usa_struct_copy
#define CheckTransferSecondaryDoneAndFlag target_021fffd8_a1
#define ValidateTransferArchive target_022013c0_a2
#define RestoreTransferState target_021e6ec4_a1
#define ResetTransferRecordStatistics target_02202a14_a2
#define CheckTransferDoneAndFlag target_021fffb4_a1
#define GetMessageString target_0200c3cc_a2
#define HideTransferPromptControls target_020387d4_a0
#define SetTransferDialogText target_021fc71c_a3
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
struct Data_func_ov005_021fc71c_arg0 {
    u8 padding_0[167436];
    u32 field_28e0c;
};
struct Data_func_ov005_021e6e64_arg0_field28e7c {
    u8 padding_0[24];
    u32 field_18;
};
struct Data_func_ov005_021e6e64_arg0 {
    u8 padding_0[9608];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[136];
    u32 field_2618;
    u8 padding_261c[157792];
    struct Data_func_ov005_021e6e64_arg0_field28e7c * field_28e7c;
};
struct Data_func_ov005_021e6ec4_arg0 {
    u8 padding_0[9748];
    u32 field_2614;
    u32 field_2618;
    u8 padding_261c[3];
    u8 field_261f;
};
struct Data_func_ov005_021e6f8c_arg0_field28e7c {
    u8 padding_0[100];
    u32 field_64;
};
struct Data_func_ov005_021e6f8c_arg0 {
    u8 padding_0[344];
    u32 field_158;
    u32 field_15c;
    u8 padding_160[9256];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[26];
    u8 field_25aa;
    u8 padding_25ab[109];
    u32 field_2618;
    u8 padding_261c[157792];
    struct Data_func_ov005_021e6f8c_arg0_field28e7c * field_28e7c;
};
struct Data_func_ov005_021e7c58_arg0_field28e7c {
    u8 padding_0[100];
    u32 field_64;
};
struct Data_func_ov005_021e7c58_arg0 {
    u8 padding_0[9608];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[40];
    u32 field_25b8;
    u8 padding_25bc[92];
    u32 field_2618;
    u8 padding_261c[157792];
    struct Data_func_ov005_021e7c58_arg0_field28e7c * field_28e7c;
};
extern s32 CheckTransferDoneAndFlag(void *);
extern s32 CheckTransferSecondaryDoneAndFlag(void *);
extern s32 ValidateTransferArchive(s32, s32);
extern u8 * GetMessageString(s32, s32);
extern u8 target_021a2760[];
extern u8 target_02204fa0[];
extern void HideTransferPromptControls(void);
extern void RestoreTransferState(struct Data_func_ov005_021e6ec4_arg0 *);
extern void SetTransferDialogText(struct Data_func_ov005_021fc71c_arg0 *, s8 *, s32);
extern void ResetTransferRecordStatistics(void *, void **);

void TransferRestoreStateAndReset(struct Data_func_ov005_021e7c58_arg0 *arg0)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  
  arg0->field_2618 = arg0->field_28e7c->field_64;
  iVar2 = CheckTransferSecondaryDoneAndFlag(arg0);
  bVar3 = iVar2 == 0;
  if (bVar3) {
    iVar2 = *(int *)(arg0->field_28e7c->padding_0 + 0x5c);
    if (iVar2 == 3) {
      iVar2 = ValidateTransferArchive((int)arg0,arg0->field_25b8);
      if (iVar2 == 0) {
        arg0[1].padding_0[0xc] = '\x01';
      }
      else {
        ResetTransferRecordStatistics(arg0,(void **)arg0->field_25b8);
      }
      RestoreTransferState((struct Data_func_ov005_021e6ec4_arg0 *)arg0);
      { typedef struct { u32 x; u32 y; } Pair; *(Pair *)(&arg0->field_2588) = *(const Pair *)(target_02204fa0 + 0xdc8); }
      return;
    }
  }
  return;
}
