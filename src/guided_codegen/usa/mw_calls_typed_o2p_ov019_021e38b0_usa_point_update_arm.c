/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleEditorHideControlsButton ov019_021e38b0_usa_point_update
#define SetAnimationActive target_0200ee2c_a2
#define SetControlVisibility target_0200ea20_a2
#define FillTilemapRange target_02008e20_a2
#define MoveWidgetToAbsolutePositionAlt target_0200f084_a5
#define SetEntryAnimation target_02011960_a3
#define ActivateButtonAndPlaySound target_02037bd4_a5
#define ShowPromptTextFromRecord target_02037d3c_a3
#define ResetEditorIdleTimer target_02039d3c_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef int bool;

struct Data_FillTilemapRange_arg0 {
    u8 padding_0[8];
    u16 field_8;
};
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
struct Data_SetEntryAnimation_arg0_fielde4 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[220];
    struct Data_SetEntryAnimation_arg0_fielde4 * field_e4;
    u8 padding_e8[12];
    u32 field_f4;
    u8 padding_f8[72];
    s16 field_140;
    u8 padding_142[44];
    s16 field_16e;
};
struct Data_ShowPromptTextFromRecord_arg1_field4 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_ShowPromptTextFromRecord_arg1 {
    u8 padding_0[4];
    struct Data_ShowPromptTextFromRecord_arg1_field4 * field_4;
};
struct Data_ShowPromptTextFromRecord_arg0 {
    u8 padding_0[3624];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[48];
    u32 field_e5c;
    u8 padding_e60[88];
    u32 field_eb8;
    u32 field_ebc;
    u8 padding_ec0[8];
    u32 field_ec8;
    u32 field_ecc;
    u8 padding_ed0[5376];
    u32 field_23d0;
    u32 field_23d4;
    u32 field_23d8;
};
struct Data_ResetEditorIdleTimer_arg0 {
    u8 padding_0[9408];
    u32 field_24c0;
};
struct Data_func_ov019_021e38b0_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[3535];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[140];
    u32 field_eb8;
    u32 field_ebc;
    u8 padding_ec0[8];
    u32 field_ec8;
    u32 field_ecc;
    u8 padding_ed0[5376];
    u32 field_23d0;
    u32 field_23d4;
    u32 field_23d8;
    u8 padding_23dc[228];
    u32 field_24c0;
    u8 padding_24c4[1576];
    s32 field_2aec;
    u8 padding_2af0[4];
    u8 field_2af4;
    u8 padding_2af5[23];
    void * field_2b0c;
    u32 field_2b10;
    u8 padding_2b14[12];
    u32 field_2b20;
    u8 padding_2b24[80];
    u32 field_2b74;
    s32 field_2b78;
    u32 field_2b7c;
    s32 field_2b80;
    u8 padding_2b84[216];
    s32 field_2c5c;
    u8 padding_2c60[4];
    u8 field_2c64;
    u8 padding_2c65[23];
    void * field_2c7c;
    u32 field_2c80;
    u8 padding_2c84[12];
    u32 field_2c90;
    u8 padding_2c94[80];
    u32 field_2ce4;
    s32 field_2ce8;
    u32 field_2cec;
    s32 field_2cf0;
    u8 padding_2cf4[184];
    u32 field_2dac;
    u8 padding_2db0[220];
    u32 field_2e8c;
    u8 padding_2e90[12];
    u32 field_2e9c;
    u8 padding_2ea0[72];
    s16 field_2ee8;
    u8 padding_2eea[44];
    s16 field_2f16;
    u8 padding_2f18[772];
    s32 field_321c;
    u8 padding_3220[4];
    u8 field_3224;
    u8 padding_3225[23];
    void * field_323c;
    u32 field_3240;
    u8 padding_3244[12];
    u32 field_3250;
    u8 padding_3254[80];
    u32 field_32a4;
    s32 field_32a8;
    u32 field_32ac;
    s32 field_32b0;
    u8 padding_32b4[6472];
    s32 field_4bfc;
    u8 padding_4c00[4];
    u8 field_4c04;
    u8 padding_4c05[23];
    void * field_4c1c;
    u32 field_4c20;
    u8 padding_4c24[12];
    u32 field_4c30;
    u8 padding_4c34[80];
    u32 field_4c84;
    s32 field_4c88;
    u32 field_4c8c;
    s32 field_4c90;
    u8 padding_4c94[216];
    s32 field_4d6c;
    u8 padding_4d70[4];
    u8 field_4d74;
    u8 padding_4d75[23];
    void * field_4d8c;
    u32 field_4d90;
    u8 padding_4d94[12];
    u32 field_4da0;
    u8 padding_4da4[80];
    u32 field_4df4;
    s32 field_4df8;
    u32 field_4dfc;
    s32 field_4e00;
    u8 padding_4e04[216];
    s32 field_4edc;
    u8 padding_4ee0[4];
    u8 field_4ee4;
    u8 padding_4ee5[23];
    void * field_4efc;
    u32 field_4f00;
    u8 padding_4f04[12];
    u32 field_4f10;
    u8 padding_4f14[80];
    u32 field_4f64;
    s32 field_4f68;
    u32 field_4f6c;
    s32 field_4f70;
    u8 padding_4f74[212];
    u8 field_5048;
    u8 field_5049;
    u8 padding_504a[366];
    u8 field_51b8;
    u8 field_51b9;
    u8 padding_51ba[1106];
    s32 field_560c;
    u8 padding_5610[4];
    u8 field_5614;
    u8 padding_5615[23];
    void * field_562c;
    u32 field_5630;
    u8 padding_5634[12];
    u32 field_5640;
    u8 padding_5644[80];
    u32 field_5694;
    s32 field_5698;
    u32 field_569c;
    s32 field_56a0;
    u8 padding_56a4[3376];
    s32 field_63d4;
    u8 padding_63d8[4];
    u8 field_63dc;
    u8 padding_63dd[23];
    void * field_63f4;
    u32 field_63f8;
    u8 padding_63fc[12];
    u32 field_6408;
    u8 padding_640c[80];
    u32 field_645c;
    s32 field_6460;
    u32 field_6464;
    s32 field_6468;
    u8 padding_646c[6012];
    u8 field_7be8;
    u8 field_7be9;
    u8 padding_7bea[11822];
    u8 field_aa18;
    u8 field_aa19;
    u8 padding_aa1a[40410];
    s16 field_147f4;
    s16 field_147f6;
    u8 padding_147f8[8];
    u8 field_14800;
    u8 field_14801;
    u8 padding_14802[22];
    s16 field_14818;
    s16 field_1481a;
    u8 padding_1481c[12];
    u32 field_14828;
    u8 padding_1482c[104];
    u32 field_14894;
    u32 field_14898;
    u8 padding_1489c[93904];
    u32 field_2b76c;
};
struct Data_func_ov019_021e38b0_arg1_field4 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_func_ov019_021e38b0_arg1 {
    u32 field_0;
    struct Data_func_ov019_021e38b0_arg1_field4 * field_4;
};
extern u8 target_020c94f4[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b0c[];
extern u8 target_0220b5e0[];
extern void FillTilemapRange(struct Data_FillTilemapRange_arg0 *, u16);
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern void SetAnimationActive(struct Data_SetAnimationActive_arg0 *, s32);
extern void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, u8);
extern void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
extern void ActivateButtonAndPlaySound(s32, void *, u8, s32, s32);
extern void ShowPromptTextFromRecord(struct Data_ShowPromptTextFromRecord_arg0 *, struct Data_ShowPromptTextFromRecord_arg1 *, s32);
extern void ResetEditorIdleTimer(struct Data_ResetEditorIdleTimer_arg0 *);

void HandleEditorHideControlsButton(struct Data_func_ov019_021e38b0_arg0 *arg0,struct Data_func_ov019_021e38b0_arg1 *arg1)

{
  int iVar1;
  
  ActivateButtonAndPlaySound((int)arg0,arg1,'\0',1,0);
  ShowPromptTextFromRecord((struct Data_ShowPromptTextFromRecord_arg0 *)arg0,(struct Data_ShowPromptTextFromRecord_arg1 *)arg1,0);
  arg0->field_2b76c = 0;
  arg0->field_58 = arg0->field_58 | 0x80;
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_aa1a + 0x9dc6),0);
  MoveWidgetToAbsolutePositionAlt((struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *)(arg0->padding_aa1a + 0x9dc6),0,0,8,'\x04');
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_0220b5e0+0x430));
      point.y = ((*(s32 *)(target_0220b5e0+0x434))) - 0x70;
      *(struct Point *)&(arg0->field_14894) = point;
  }
  SetAnimationActive((struct Data_SetAnimationActive_arg0 *)(arg0->padding_24c4 + 0x604),0);
  SetAnimationActive((struct Data_SetAnimationActive_arg0 *)(arg0->padding_2b84 + 0xb4),0);
  SetAnimationActive((struct Data_SetAnimationActive_arg0 *)(arg0->padding_2f18 + 0x2e0),0);
  SetAnimationActive((struct Data_SetAnimationActive_arg0 *)(arg0->padding_32b4 + 0x1924),0);
  SetAnimationActive((struct Data_SetAnimationActive_arg0 *)(arg0->padding_4c94 + 0xb4),0);
  SetAnimationActive((struct Data_SetAnimationActive_arg0 *)(arg0->padding_4e04 + 0xb4),0);
  SetAnimationActive((struct Data_SetAnimationActive_arg0 *)(arg0->padding_51ba + 0x42e),0);
  SetAnimationActive((struct Data_SetAnimationActive_arg0 *)(arg0->padding_56a4 + 0xd0c),0);
  SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)(arg0->padding_2cf4 + 0xb4),0,0);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_4f74 + 0xb4),0);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_504a + 0x14e),0);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_646c + 0x175c),0);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_7bea + 0x2e0e),0);
  (*(u32 *)(target_020c94f4+0x64)) = 2;
  (*(u32 *)(target_020c94f4+0x70)) = 3;
  FillTilemapRange((struct Data_FillTilemapRange_arg0 *)((u32)target_021a0ad0),0);
  FillTilemapRange((struct Data_FillTilemapRange_arg0 *)((u32)target_021a0b0c),0);
  ResetEditorIdleTimer((struct Data_ResetEditorIdleTimer_arg0 *)arg0);
  return;
}
