/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartRandomWidgetMotion ov020_021e4624_usa_cache_types
#define StartWidgetMotionDefault target_0200d75c_a6
#define PushAnimationKeyframe target_0200d7bc_a8
#define UpdateAnimationTimer target_0200d814_a1
#define SetControlVisibility target_0200ea20_a2
#define ClampKeyboardValues target_0203d36c_a3
#define RandomRangeInclusive_01ff80b4 target_01ff80b4_a3
#define StartWidgetMotion target_0200d78c_a7
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned short ushort;
typedef int bool;

struct Data_PushAnimationKeyframe_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[12];
    u32 field_24;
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
struct Data_ClampKeyboardValues_arg0 {
    u8 padding_0[200];
    u16 field_c8;
    u8 padding_ca[166];
    u8 field_170;
    u8 field_171;
    u8 field_172;
};
struct Data_ClampKeyboardValues_arg1 {
    u8 padding_0[166];
    u8 field_a6;
    u8 field_a7;
    u8 field_a8;
    u8 field_a9;
};
extern s32 RandomRangeInclusive_01ff80b4(s32 *, s32, s32);
extern u8 target_01ffe200[];
extern void StartWidgetMotionDefault(void *, u16, s16, s16, s16, u8);
extern void StartWidgetMotion(void *, u16, s16, s16, s16, u8, u8);
extern void PushAnimationKeyframe(struct Data_PushAnimationKeyframe_arg0 *, u16, s16, s16, s16, u8, u8, s16);
extern void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern void ClampKeyboardValues(struct Data_ClampKeyboardValues_arg0 *, struct Data_ClampKeyboardValues_arg1 *, s32);

void StartRandomWidgetMotion(void *arg0, void *arg1, int arg2, ushort arg3, ushort arg4, ushort slot_5)

{
  short iVar1;
  short arg3_00;

  
  iVar1 = RandomRangeInclusive_01ff80b4((int *)&(*(u32 *)target_01ffe200),0x68,0x98);
  ClampKeyboardValues(arg1,(struct Data_ClampKeyboardValues_arg1 *)(uint)arg3,0);
  SetControlVisibility(arg1,1);
  UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *)((int)arg1 + 0x24));
  arg3_00 = (short)iVar1;
  StartWidgetMotionDefault((void *)((int)arg1 + 0x24),0,-1,arg3_00,-0x10,'\0');
  PushAnimationKeyframe((struct Data_PushAnimationKeyframe_arg0 *)((int)arg1 + 0x24),arg4,-1,arg3_00,-0x10,'\x01','\x01',
                0x21);
  PushAnimationKeyframe((struct Data_PushAnimationKeyframe_arg0 *)((int)arg1 + 0x24),slot_5,-1,arg3_00,0x1a0,
                '\0','\0',0x22);
  ClampKeyboardValues((struct Data_ClampKeyboardValues_arg0 *)arg2,(struct Data_ClampKeyboardValues_arg1 *)(uint)arg3,0);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)arg2,1);
  UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *)(arg2 + 0x24));
  StartWidgetMotionDefault((void *)(arg2 + 0x24),0,-1,arg3_00,-0x110,'\0');
  StartWidgetMotionDefault((void *)(arg2 + 0x24),arg4,-1,arg3_00,-0x110,'\x01');
  StartWidgetMotion((void *)(arg2 + 0x24),slot_5,-1,arg3_00,0xa0,'\0','\0');
  return;
}
