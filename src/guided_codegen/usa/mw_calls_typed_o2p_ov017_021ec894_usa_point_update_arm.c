/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenFramePickerButton ov017_021ec894_usa_point_update
#define MoveWidgetToAbsolutePositionAlt target_0200f084_a5
#define SetControlVisibility target_0200ea20_a2
#define SetAnimationActive target_0200ee2c_a2
#define RestartControlAnimation target_0200f274_a2
#define ActivateButtonAndPlaySound target_02037bd4_a5
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;

struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_SetAnimationActive_arg0 {
    u8 padding_0[36];
    s32 field_24;
    u8 padding_28[4];
    u8 field_2c;
    u8 padding_2d[23];
    void * field_44;
    u32 field_48;
    u8 padding_4c[12];
    u32 field_58;
    u8 padding_5c[80];
    u32 field_ac;
    s32 field_b0;
    u32 field_b4;
    s32 field_b8;
};
struct Data_MoveWidgetToAbsolutePositionAlt_arg0 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[12];
    u32 field_24;
    u32 field_28;
    u8 padding_2c[8];
    u16 field_34;
    u8 padding_36[2];
    s16 field_38;
    s16 field_3a;
    u16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[7];
    u32 field_48;
};
struct Data_RestartControlAnimation_arg0 {
    u8 padding_0[36];
    u32 field_24;
    u32 field_28;
    u8 padding_2c[8];
    u16 field_34;
    u8 padding_36[2];
    u16 field_38;
    u16 field_3a;
    u16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[7];
    u32 field_48;
};
struct Data_func_ov017_021ec894_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[39];
    u32 field_80;
    u8 padding_84[104];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[2996];
    s32 field_ca8;
    u8 padding_cac[4];
    u8 field_cb0;
    u8 padding_cb1[23];
    void * field_cc8;
    u32 field_ccc;
    u8 padding_cd0[12];
    u32 field_cdc;
    u8 padding_ce0[80];
    u32 field_d30;
    s32 field_d34;
    u32 field_d38;
    s32 field_d3c;
    u8 padding_d40[93136];
    u8 field_17910;
    u8 field_17911;
    u8 padding_17912[1826];
    s16 field_18034;
    s16 field_18036;
    u8 padding_18038[32];
    s16 field_18058;
    s16 field_1805a;
    u8 padding_1805c[12];
    u32 field_18068;
    u8 padding_1806c[7280];
    s16 field_19cdc;
    s16 field_19cde;
    u8 padding_19ce0[32];
    s16 field_19d00;
    s16 field_19d02;
    u8 padding_19d04[12];
    u32 field_19d10;
};
extern u8 target_02202600[];
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern void SetAnimationActive(struct Data_SetAnimationActive_arg0 *, s32);
extern void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, u8);
extern void RestartControlAnimation(struct Data_RestartControlAnimation_arg0 *, u16);
extern void ActivateButtonAndPlaySound(s32, void *, u8, s32, s32);

void OpenFramePickerButton(struct Data_func_ov017_021ec894_arg0 *arg0,uint *arg1)

{
  int iVar1;
  
  ActivateButtonAndPlaySound((int)arg0,arg1,'\x01',1,0);
  SetAnimationActive((struct Data_SetAnimationActive_arg0 *)(arg0->padding_f4 + 0xb90),0);
  arg0->field_58 = arg0->field_58 | 0x80;
  MoveWidgetToAbsolutePositionAlt((struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *)(arg0->padding_17912 + 0x70e),0,0,8,'\x04');
  MoveWidgetToAbsolutePositionAlt((struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *)(arg0->padding_1806c + 0x1c5c),-0x16,-0xc0,8,'\x04');
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_d40 + 0x16bb0),0);
  RestartControlAnimation((struct Data_RestartControlAnimation_arg0 *)(arg0->padding_0 + 0x38),8);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_02202600+0x230));
      point.y = ((*(s32 *)(target_02202600+0x234))) - 0x70;
      *(struct Point *)&(arg0->field_ec) = point;
  }
  return;
}
