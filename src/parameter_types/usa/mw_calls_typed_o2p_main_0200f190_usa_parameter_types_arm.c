/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWidgetMotionToPosition main_0200f190_usa_parameter_types
#define StartWidgetMotionDefault target_0200d75c_a6
#define GetAbsoluteX target_0200eed4_a1
#define GetAbsoluteY target_0200eeec_a1
#define UpdateAnimationTimer target_0200d814_a1
#define SetWidgetPosition target_0200e560_a3
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef unsigned char uchar;
typedef unsigned short ushort;
typedef int bool;
struct Data_UpdateAnimationTimer_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_SetWidgetPosition_arg0 {
    u8 padding_0[56];
    u16 field_38;
    u16 field_3a;
};
struct Data_GetAbsoluteX_arg0 {
    u8 padding_0[20];
    s16 field_14;
    u8 padding_16[34];
    s16 field_38;
};
struct Data_GetAbsoluteY_arg0 {
    u8 padding_0[22];
    s16 field_16;
    u8 padding_18[34];
    s16 field_3a;
};
struct Data_StartWidgetMotionToPosition_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
extern s16 GetAbsoluteX(struct Data_GetAbsoluteX_arg0 *);
extern s16 GetAbsoluteY(struct Data_GetAbsoluteY_arg0 *);
extern void StartWidgetMotionDefault(void *, u16, s16, s16, s16, u8);
extern void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
extern void SetWidgetPosition(struct Data_SetWidgetPosition_arg0 *, s16, s16);

void StartWidgetMotionToPosition(struct Data_StartWidgetMotionToPosition_arg0 *arg0,short arg1,s8 arg2,ushort arg3,ushort arg4,
                  uchar arg5)

{
  short arg1_00;
  short arg2_00;
  
  arg1_00 = GetAbsoluteX((struct Data_GetAbsoluteX_arg0 *)arg0);
  arg2_00 = GetAbsoluteY((struct Data_GetAbsoluteY_arg0 *)arg0);
  arg0->field_14 = 0;
  arg0->field_16 = 0;
  SetWidgetPosition((struct Data_SetWidgetPosition_arg0 *)arg0,arg1_00,arg2_00);
  UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *)(arg0[1].padding_0 + 0xc));
  StartWidgetMotionDefault(arg0[1].padding_0 + 0xc,0,-1,arg1_00,arg2_00,arg5);
  StartWidgetMotionDefault(arg0[1].padding_0 + 0xc,arg3,-1,arg1_00,arg2_00,arg5);
  StartWidgetMotionDefault(arg0[1].padding_0 + 0xc,arg4,-1,arg1,(short)arg2,'\0');
  StartWidgetMotionDefault(arg0[1].padding_0 + 0xc,arg4 + 1,-1,arg1,(short)arg2,'\0');
  return;
}

