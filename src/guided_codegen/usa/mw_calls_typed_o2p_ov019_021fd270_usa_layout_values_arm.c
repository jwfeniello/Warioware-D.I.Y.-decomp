/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateEditorSlotControlMove ov019_021fd270_usa_layout_values
#define StartWidgetMotion target_0200d78c_a7
#define UpdateAnimationTimer target_0200d814_a1
#define SetControlPositionAndRefresh target_0200ef44_a3
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef int bool;
struct Data_UpdateAnimationTimer_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_SetControlPositionAndRefresh_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
extern u8 target_02208d3e[];
extern u8 target_02208d40[];
extern void StartWidgetMotion(void *, u16, s16, s16, s16, u8, u8);
extern void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
extern void SetControlPositionAndRefresh(struct Data_SetControlPositionAndRefresh_arg0 *, s16, s16);

void AnimateEditorSlotControlMove(void *arg0,int arg1,int arg2)

{
  short arg3;
  struct Data_SetControlPositionAndRefresh_arg0 *arg0_00;
  
  arg3 = *(short *)(&(*(s8 *)target_02208d3e) + arg2 * 0x40) - *(short *)(&(*(u8 *)target_02208d3e) + arg1 * 0x40);
  arg0_00 = (struct Data_SetControlPositionAndRefresh_arg0 *)(((int)arg0 + 0xedb0) + arg1 * 0x170);
  SetControlPositionAndRefresh(arg0_00,*(short *)(&(*(u8 *)target_02208d3e) + arg1 * 0x40),
                *(short *)(&(*(u8 *)target_02208d40) + arg1 * 0x40));
  UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *)(arg0_00[1].padding_0 + 0xc));
  StartWidgetMotion(arg0_00[1].padding_0 + 0xc,0,-1,0,0,'\x02','\x01');
  StartWidgetMotion(arg0_00[1].padding_0 + 0xc,7,-1,arg3,0,'\0','\x01');
  StartWidgetMotion(arg0_00[1].padding_0 + 0xc,8,-1,arg3,0,'\0','\0');
  return;
}
