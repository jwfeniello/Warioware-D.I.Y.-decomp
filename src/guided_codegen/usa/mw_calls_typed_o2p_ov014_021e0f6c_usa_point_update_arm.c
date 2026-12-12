/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshRecordTabScreenState ov014_021e0f6c_usa_point_update
#define SetControlVisibility target_0200ea20_a2
#define ShowControlWithParams target_02012198_a5
#define RefreshSelectedTab target_021e18a8_a1
#define SelectRecordTabItem target_021e1c78_a2
#define DrawSceneEditTextLabels_021e1dd8 target_021e1dd8_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef int bool;

struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_ShowControlWithParams_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[16];
    u8 field_20;
    u8 field_21;
    u8 padding_22[170];
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u8 field_d8;
};
struct Data_func_ov014_021e18a8_arg0_field2300 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov014_021e18a8_arg0 {
    u8 padding_0[8960];
    struct Data_func_ov014_021e18a8_arg0_field2300 * field_2300;
    u8 padding_2304[16];
    u32 field_2314;
    u32 field_2318;
    u32 field_231c;
    u8 padding_2320[4];
    u32 field_2324;
    u8 padding_2328[4];
    u32 field_232c;
    u8 padding_2330[4];
    u8 field_2334;
    u8 field_2335;
    u8 padding_2336[6678];
    u8 field_3d4c;
    u8 field_3d4d;
    u8 padding_3d4e[3526];
    u8 field_4b14;
    u8 field_4b15;
    u8 padding_4b16[950];
    u8 field_4ecc;
    u8 field_4ecd;
    u8 padding_4ece[6178];
    u8 field_66f0;
    u8 padding_66f1[3099];
    u32 field_730c;
    u8 padding_7310[46680];
    u32 field_12968;
};
struct Data_func_ov014_021e1c78_arg0_field730c {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u32 field_10;
};
struct Data_func_ov014_021e1c78_arg0 {
    u8 padding_0[9480];
    u32 field_2508;
    u8 padding_250c[12];
    s32 field_2518;
    s32 field_251c;
    s32 field_2520;
    s32 field_2524;
    u8 padding_2528[2956];
    u8 field_30b4;
    u8 field_30b5;
    u8 padding_30b6[214];
    u8 field_318c;
    u8 field_318d;
    u8 padding_318e[366];
    u8 field_32fc;
    u8 field_32fd;
    u8 padding_32fe[366];
    u8 field_346c;
    u8 field_346d;
    u8 padding_346e[582];
    u8 field_36b4;
    u8 field_36b5;
    u8 padding_36b6[366];
    u8 field_3824;
    u8 field_3825;
    u8 padding_3826[366];
    u8 field_3994;
    u8 field_3995;
    u8 padding_3996[4098];
    u16 field_4998;
    u16 field_499a;
    u8 padding_499c[4476];
    u16 field_5b18;
    u16 field_5b1a;
    u8 padding_5b1c[164];
    u8 field_5bc0;
    u8 padding_5bc1[2863];
    u8 field_66f0;
    u8 padding_66f1[3099];
    struct Data_func_ov014_021e1c78_arg0_field730c * field_730c;
    u32 field_7310;
    u16 field_7314;
    u8 padding_7316[46670];
    u32 field_12964;
    u32 field_12968;
};
struct Data_func_ov014_021e1dd8_arg0 {
    u8 padding_0[19604];
    u16 field_4c94;
    u8 padding_4c96[22];
    u32 field_4cac;
    u32 field_4cb0;
    u8 padding_4cb4[48];
    u32 field_4ce4;
    u8 padding_4ce8[72];
    u16 field_4d30;
    u8 padding_4d32[6];
    s16 field_4d38;
    u8 padding_4d3a[5418];
    u16 field_6264;
    u8 padding_6266[22];
    u32 field_627c;
    u32 field_6280;
    u8 padding_6284[48];
    u32 field_62b4;
    u8 padding_62b8[72];
    u16 field_6300;
};
struct Data_func_ov014_021e0f6c_arg0_field2300 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov014_021e0f6c_arg0 {
    u8 padding_0[8960];
    struct Data_func_ov014_021e0f6c_arg0_field2300 * field_2300;
    u8 padding_2304[16];
    u32 field_2314;
    u32 field_2318;
    u32 field_231c;
    u8 padding_2320[4];
    u32 field_2324;
    u8 padding_2328[4];
    u32 field_232c;
    u8 padding_2330[4];
    u8 field_2334;
    u8 field_2335;
    u8 padding_2336[790];
    u8 field_264c;
    u8 field_264d;
    u8 padding_264e[974];
    u8 field_2a1c;
    u8 field_2a1d;
    u8 padding_2a1e[8986];
    s16 field_4d38;
    u8 padding_4d3a[3718];
    u8 field_5bc0;
    u8 padding_5bc1[1899];
    u8 field_632c;
    u8 field_632d;
    u8 padding_632e[366];
    u8 field_649c;
    u8 field_649d;
    u8 padding_649e[1330];
    u32 field_69d0;
    u8 padding_69d4[16];
    u8 field_69e4;
    u8 field_69e5;
    u8 padding_69e6[146];
    u32 field_6a78;
    u32 field_6a7c;
    u8 padding_6a80[16];
    u32 field_6a90;
    u32 field_6a94;
    u32 field_6a98;
    u8 field_6a9c;
    u8 padding_6a9d[2159];
    u32 field_730c;
    u8 padding_7310[46676];
    u32 field_12964;
    u32 field_12968;
};
extern u8 target_021a2c28[];
extern u8 target_021e2c00[];
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern void ShowControlWithParams(struct Data_ShowControlWithParams_arg0 *, s32, s32, s32, u8);
extern void RefreshSelectedTab(struct Data_func_ov014_021e18a8_arg0 *);
extern void SelectRecordTabItem(struct Data_func_ov014_021e1c78_arg0 *, s32);
extern void DrawSceneEditTextLabels_021e1dd8(struct Data_func_ov014_021e1dd8_arg0 *);
extern void target_021e1f4c_a1(void *);

void RefreshRecordTabScreenState(struct Data_func_ov014_021e0f6c_arg0 *arg0)

{
  int iVar1;
  
  RefreshSelectedTab((struct Data_func_ov014_021e18a8_arg0 *)arg0);
  DrawSceneEditTextLabels_021e1dd8((struct Data_func_ov014_021e1dd8_arg0 *)arg0);
  target_021e1f4c_a1(arg0);
  SelectRecordTabItem((struct Data_func_ov014_021e1c78_arg0 *)arg0,(*(s32 *)target_021a2c28));
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_2336 + 0x2f6),1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_264e + 0x3ae),1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_5bc1 + 0x74b),1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_632e + 0x14e),1);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021e2c00+0xd8));
      point.y = ((*(s32 *)(target_021e2c00+0xdc))) - 0x70;
      *(struct Point *)&(arg0->field_6a78) = point;
  }
  ShowControlWithParams((struct Data_ShowControlWithParams_arg0 *)(arg0->padding_649e + 0x526),1,0x10,1,'\x01');
  return;
}
