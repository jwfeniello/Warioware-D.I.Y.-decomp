/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWidgetMotionAnimation main_02037d88_usa_optimizer_match
#define StartWidgetMotion target_0200d78c_a7
#define Abs_020a7c48 target_020a7c48_a1
#define _s32_div_f target_020b3f68_a2
#define SetSpriteAnimationIndex target_0200aa2c_a2
#define UpdateAnimationTimer target_0200d814_a1
#define SetControlVisibility target_0200ea20_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef int bool;
typedef unsigned long long ulonglong;
struct Data_SetSpriteAnimationIndex_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[12];
    u32 field_2c;
    u8 padding_30[72];
    s16 field_78;
};
struct Data_UpdateAnimationTimer_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_UpdateWidgetMotionAnimation_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[332];
    u16 field_164;
};
extern s32 Abs_020a7c48(s32);
extern u64 _s32_div_f(s32, s32);
extern void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
extern void StartWidgetMotion(void *, u16, s16, s16, s16, u8, u8);
extern void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);

void UpdateWidgetMotionAnimation(struct Data_UpdateWidgetMotionAnimation_arg0 *arg0,short arg1,short arg2,short arg3,short arg4,
                  short arg5)

{
  int iVar1;
  s32 arg1_00;
  ulonglong uVar2;
  
  arg0->field_14 = 0;
  arg0->field_16 = 0;
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)arg0,1);
  SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *)(arg0->padding_18 + 0xb0),arg1);
  arg0->field_164 = (arg0->field_164 & ~0xc00) | 0xc00;
  UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *)(arg0->padding_18 + 0xc));
  StartWidgetMotion(arg0->padding_18 + 0xc,0,arg1,arg2,arg3,'\x01','\x01');
  StartWidgetMotion(arg0->padding_18 + 0xc,2,arg1,arg2,arg3,'\x01','\x01');
  iVar1 = Abs_020a7c48((int)arg2 - (int)arg4);
  uVar2 = _s32_div_f(iVar1,10);
  arg1_00 = (s32)uVar2 + 2;
  StartWidgetMotion(arg0->padding_18 + 0xc,arg1_00,arg1,arg4,arg3,'\x04','\x01');
  iVar1 = Abs_020a7c48((int)arg3 - (int)arg5);
  StartWidgetMotion(arg0->padding_18 + 0xc,
                arg1_00 + iVar1 / 8,arg1,arg4,arg5,
                '\0','\t');
  return;
}
