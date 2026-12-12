/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundEditorMode ov018_021f66a4_usa_recovered_operand
#define SetControlVisibility target_0200ea20_a2
#define GetArrangementBarX target_021f44b0_a2
#define SetEntryAnimation target_02011960_a3
#define MoveWidgetToAbsolutePositionAlt target_0200f084_a5
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8_a2
#define HasActiveSoundPattern target_021f7958_a1
#define SelectSoundPanelLayout target_021f75bc_a2
#define RefreshArrangementBarControls_021f3af0 target_021f3af0_a1
#define RefreshArrangementStripPositions target_021f3c7c_a1
#define SelectSoundPattern target_021f6550_a2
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
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_MoveWidgetToAbsolutePositionAlt_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_ov018_021f3af0_arg0 {
    u8 padding_0[45364];
    u8 field_b134;
};
struct Data_func_ov018_021f6550_arg0 {
    u8 padding_0[55848];
    u16 field_da28;
    u16 field_da2a;
    u8 padding_da2c[364];
    u16 field_db98;
    u16 field_db9a;
    u8 padding_db9c[364];
    u16 field_dd08;
    u16 field_dd0a;
    u8 padding_dd0c[59588];
    u8 field_1c5d0;
    u8 padding_1c5d1[1];
    u8 field_1c5d2;
    u8 padding_1c5d3[17433];
    u32 field_209ec;
};
struct Data_func_ov018_021f66a4_arg0 {
    u8 padding_0[45364];
    u8 field_b134;
    u8 padding_b135[1471];
    u8 field_b6f4;
    u8 padding_b6f5[21015];
    u8 field_1090c;
    u8 padding_1090d[48319];
    u32 field_1c5cc;
};
struct Data_func_ov018_021f75bc_arg0 {
    u8 padding_0[43384];
    u32 field_a978;
    u32 field_a97c;
    u8 padding_a980[360];
    u32 field_aae8;
    u32 field_aaec;
};
extern s16 GetArrangementBarX(s32, s32);
extern s32 IsSoundPatternInactive_021ed3c8(u8 *, s32);
extern s32 HasActiveSoundPattern(void *);
extern u8 target_021a2bf4[];
extern u8 target_021a2bfc[];
extern u8 target_021a2c1c[];
extern u8 target_0220ad1c[];
extern u8 target_0220b5de[];
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, int);
extern void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
extern void RefreshArrangementBarControls_021f3af0(struct Data_func_ov018_021f3af0_arg0 *);
extern void RefreshArrangementStripPositions(void *);
extern void SelectSoundPattern(struct Data_func_ov018_021f6550_arg0 *, u32);
extern void SelectSoundPanelLayout(struct Data_func_ov018_021f75bc_arg0 *, s32);

void SetSoundEditorMode(struct Data_func_ov018_021f66a4_arg0 *arg0,uint arg1)

{
  u32 bVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  uint uVar5;
  
  uVar5 = arg0->field_1c5cc;
  arg0->field_1c5cc = arg1;
  switch(arg1) {
  case 0:
    iVar4 = IsSoundPatternInactive_021ed3c8(*(u8 **)target_021a2c1c,(*(s32 *)target_021a2bfc));
    if (!(iVar4 == 0)) {
      SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x14f),1);
      SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x677),0);
    }
    else {
      SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x14f),0);
      SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x677),1);
    }
    iVar4 = HasActiveSoundPattern(arg0);
    if (!(iVar4 == 0)) {
      SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x227),1);
    }
    else {
      SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x227),0);
    }
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xf57),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xa2f),0);
    arg0->padding_b6f5[0x2ebf] = arg0->padding_b6f5[0x2ebf] & ~0x80;
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_1090d + 0x23cf),1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_1090d + 0x26af),0);
    arg0->padding_0[0xaa9c] = arg0->padding_0[0xaa9c] & ~0x80;
    arg0->padding_0[0xa92c] = arg0->padding_0[0xa92c] & ~0x80;
    break;
  case 1:
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x14f),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x677),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xa2f),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xf57),0);
    arg0->padding_b6f5[0x2ebf] = arg0->padding_b6f5[0x2ebf] & ~0x80u;
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_1090d + 0x23cf),1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_1090d + 0x26af),0);
    arg0->padding_0[0xaa9c] = arg0->padding_0[0xaa9c] & ~0x80;
    arg0->padding_0[0xa92c] = arg0->padding_0[0xa92c] & ~0x80;
    break;
  case 2:
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x14f),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x677),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xa2f),1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xf57),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xb07),1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xc77),1);
    iVar4 = *(int *)(arg0[1].padding_0 + 0x34);
    sVar2 = GetArrangementBarX((int)arg0,iVar4);
    *(s16 *)(arg0->padding_b6f5 + 0xdfb) = *(s16 *)((iVar4 + 0x19) * 0x40 + ((u32)target_0220b5de))
    ;
    *(short *)(arg0->padding_b6f5 + 0xdfd) = sVar2;
    arg0->padding_b6f5[0x2ebf] = arg0->padding_b6f5[0x2ebf] & ~0x80;
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_1090d + 0x23cf),1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_1090d + 0x26af),0);
    arg0->padding_0[0xaa9c] = arg0->padding_0[0xaa9c] | 0x80;
    arg0->padding_0[0xa92c] = arg0->padding_0[0xa92c] | 0x80;
    break;
  case 3:
    iVar4 = IsSoundPatternInactive_021ed3c8(*(u8 **)target_021a2c1c,*(int *)(arg0[1].padding_0 + 0x3c));
    if (!(iVar4 == 0)) {
      SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x14f),1);
      SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x677),0);
    }
    else {
      SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x14f),0);
      SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x677),1);
    }
    iVar4 = HasActiveSoundPattern(arg0);
    if (!(iVar4 == 0)) {
      SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x227),1);
    }
    else {
      SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x227),0);
    }
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xa2f),1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xf57),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xb07),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xc77),0);
    iVar4 = *(int *)(arg0[1].padding_0 + 0x38);
    sVar2 = GetArrangementBarX((int)arg0,iVar4);
    *(s16 *)(arg0->padding_b6f5 + 0xdfb) = *(s16 *)((iVar4 + 0x19) * 0x40 + ((u32)target_0220b5de))
    ;
    *(short *)(arg0->padding_b6f5 + 0xdfd) = sVar2;
    arg0->padding_b6f5[0x2ebf] = arg0->padding_b6f5[0x2ebf] & ~0x80;
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_1090d + 0x23cf),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_1090d + 0x26af),1);
    arg0->padding_0[0xaa9c] = arg0->padding_0[0xaa9c] | 0x80;
    arg0->padding_0[0xa92c] = arg0->padding_0[0xa92c] | 0x80;
    break;
  case 4:
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x14f),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x677),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xa2f),1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xf57),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xb07),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xc77),0);
    bVar1 = (*(u8 * *)target_021a2c1c)[2];
    sVar2 = GetArrangementBarX((int)arg0,bVar1 - 1);
    *(s16 *)(arg0->padding_b6f5 + 0xdfb) = *(s16 *)((bVar1 + 0x18) * 0x40 + ((u32)target_0220b5de))
    ;
    *(short *)(arg0->padding_b6f5 + 0xdfd) = sVar2;
    arg0->padding_b6f5[0x2ebf] = arg0->padding_b6f5[0x2ebf] & ~0x80;
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_1090d + 0x23cf),1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_1090d + 0x26af),0);
    arg0->padding_0[0xaa9c] = arg0->padding_0[0xaa9c] | 0x80;
    arg0->padding_0[0xa92c] = arg0->padding_0[0xa92c] | 0x80;
    break;
  case 5:
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x14f),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x677),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xa2f),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0xf57),1);
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)(arg0->padding_b6f5 + (*(u32 *)target_021a2bf4) * 0x170 + 0x2f77),0,
                  0);
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)(arg0->padding_b6f5 + (*(u32 *)target_021a2bf4) * 0x170 + 0x2f77),0,
                  1);
    sVar2 = *(short *)(((*(u32 *)target_021a2bf4) + 0x19) * 0x40 + ((u32)target_0220b5de));
    sVar3 = GetArrangementBarX((int)arg0,(*(u32 *)target_021a2bf4));
    MoveWidgetToAbsolutePositionAlt((struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *)(arg0->padding_1090d + 0x23cf),sVar2,(int)sVar3,0,
                  '\x04');
    SelectSoundPattern((struct Data_func_ov018_021f6550_arg0 *)arg0,(*(u32 *)target_021a2bf4));
    arg0->padding_b6f5[0x2ebf] = arg0->padding_b6f5[0x2ebf] & ~0x80;
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_1090d + 0x23cf),1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_1090d + 0x26af),0);
  }
  if (arg0->field_1c5cc == 2) {
    SelectSoundPanelLayout((struct Data_func_ov018_021f75bc_arg0 *)arg0,0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x13e7),0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x1557),0);
    arg0->field_1090c = arg0->field_1090c | 0x80;
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)(arg0->padding_b135 + 0x59f),0,2);
    arg0->field_b6f4 = arg0->field_b6f4 | 0x80;
    MoveWidgetToAbsolutePositionAlt((struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *)(arg0->padding_0 + 0xb114),(*(s16 *)(target_0220ad1c+0x42)),
                  ((*(s16 *)(target_0220ad1c+0x44)) + 0x20) * 0x10000 >> 0x10,8,'\x04');
    arg0->field_b134 = arg0->field_b134 | 0x80;
  }
  else {
    if (uVar5 == 2) {
      SelectSoundPanelLayout((struct Data_func_ov018_021f75bc_arg0 *)arg0,1);
    }
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x13e7),1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_b6f5 + 0x1557),1);
    arg0->field_1090c = arg0->field_1090c & ~0x80;
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)(arg0->padding_b135 + 0x59f),0,0);
    arg0->field_b6f4 = arg0->field_b6f4 & ~0x80;
    if (uVar5 == 2) {
      int x = *(volatile s16 *)(target_0220ad1c + 0x42);
      int y = *(volatile s16 *)(target_0220ad1c + 0x44);
      MoveWidgetToAbsolutePositionAlt(
          (struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *)(arg0->padding_0 + 0xb114),
          x, y, 8, 4);
    }
    arg0->field_b134 = arg0->field_b134 & ~0x80;
  }
  RefreshArrangementBarControls_021f3af0((struct Data_func_ov018_021f3af0_arg0 *)arg0);
  RefreshArrangementStripPositions(arg0);
  return;
}
