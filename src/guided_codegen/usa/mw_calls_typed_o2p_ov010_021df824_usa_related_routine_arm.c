/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideControlBackward ov010_021df824_usa_related_routine
#define SetControlVisibility target_0200ea20_a2
#define StartWidgetMotionDefault target_0200d75c_a6
#define PlaySoundEffect target_02005ba4_a0
#define SetSpriteAnimationIndex target_0200aa2c_a2
#define UpdateAnimationTimer target_0200d814_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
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
struct Data_func_ov010_021df720_arg0 {
    u8 padding_0[160528];
    u32 field_27310;
    u8 padding_27314[4];
    u32 field_27318;
    u32 field_2731c;
    u32 field_27320;
    u32 field_27324;
};
struct Data_func_ov010_021df720_arg1 {
    u8 padding_0[44];
    u8 field_2c;
};
extern void PlaySoundEffect();
extern void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
extern void StartWidgetMotionDefault(void *, u16, s16, s16, s16, u8);
extern void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);

void SlideControlBackward(struct Data_func_ov010_021df720_arg0 *arg0,struct Data_func_ov010_021df720_arg1 *arg1)

{
  uint uVar1;
  
  UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *)(arg1->padding_0 + 0x24));
  StartWidgetMotionDefault(arg1->padding_0 + 0x24,0,0x21,0,0,'\0');
  StartWidgetMotionDefault(arg1->padding_0 + 0x24,8,0x20,0,0,'\0');
  arg1->field_2c = arg1->field_2c & ~0x2u;
  uVar1 = arg0->field_27310 - 1;
  arg0->field_27310 = uVar1;
  if (!((int)uVar1 > 0)) {
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_0 + 0x26f54),0);
    arg0->field_27310 = 0;
  }
  else {
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_0 + 0x26f54),1);
  }
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_0 + 0x270c4),1);
  SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *)(((u8 *)(arg0->padding_0) + 0x26eac)),
                (short)((arg0->field_27310 + 0xa8) * 0x10000 >> 0x10));
  arg0->field_2731c = arg0->field_27318;
  arg0->field_27320 = arg0->field_27310 * -0x100;
  arg0->field_27324 = 0x10;
  PlaySoundEffect(((u8 *)(arg0) + 0x120), 5, ((u8 *)(arg0) + 0x27000), 16);
  return;
}
