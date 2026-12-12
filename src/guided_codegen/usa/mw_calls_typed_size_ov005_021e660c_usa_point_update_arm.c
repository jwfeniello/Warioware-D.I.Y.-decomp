/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferSelectionPreviewControls ov005_021e660c_usa_point_update
#define ShowControlWithParams target_02012198_a5
#define SetTransferSelectionAnimation target_021fce78_a4
#define SetTransferSelectionControlVisibility target_02201cac_a3
#define SetTransferSelectionPreview target_02201e48_a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;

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
struct Data_func_ov005_02201e48_arg0 {
    u8 padding_0[9556];
    u32 field_2554;
    u8 padding_2558[132772];
    u8 field_22bfc;
    u8 field_22bfd;
    u8 padding_22bfe[2];
    u32 field_22c00;
    u8 padding_22c04[4];
    u8 field_22c08;
    u8 padding_22c09[11];
    s16 field_22c14;
    u8 padding_22c16[2];
    s16 field_22c18;
    u8 padding_22c1a[2];
    u8 field_22c1c;
    u8 padding_22c1d[3];
    void * field_22c20;
    u32 field_22c24;
    u8 padding_22c28[12];
    u32 field_22c34;
    u32 field_22c38;
    u32 field_22c3c;
    u8 padding_22c40[64];
    u32 field_22c80;
    s32 field_22c84;
    u32 field_22c88;
    s32 field_22c8c;
    u32 field_22c90;
    s32 field_22c94;
    u8 padding_22c98[504];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[24440];
    u8 field_28e10;
    u8 field_28e11;
    u8 field_28e12;
    u8 padding_28e13[13];
    u32 field_28e20;
    u8 padding_28e24[8];
    u32 field_28e2c;
    u8 padding_28e30[12];
    u32 field_28e3c;
};
struct Data_func_ov005_021e660c_arg0 {
    u8 padding_0[9551];
    u8 field_254f;
    u8 padding_2550[4];
    u32 field_2554;
    u8 padding_2558[112];
    u32 field_25c8;
    u8 padding_25cc[24];
    u32 field_25e4;
    u8 padding_25e8[4];
    u32 field_25ec;
    u8 padding_25f0[5];
    u8 field_25f5;
    u8 padding_25f6[8526];
    u8 field_4744;
    u8 field_4745;
    u8 padding_4746[366];
    u8 field_48b4;
    u8 field_48b5;
    u8 padding_48b6[48094];
    u8 field_10494;
    u8 padding_10495[75623];
    u8 field_22bfc;
    u8 field_22bfd;
    u8 padding_22bfe[22];
    s16 field_22c14;
    u8 padding_22c16[2];
    s16 field_22c18;
    u8 padding_22c1a[2];
    u8 field_22c1c;
    u8 padding_22c1d[7];
    u32 field_22c24;
    u8 padding_22c28[12];
    u32 field_22c34;
    u32 field_22c38;
    u32 field_22c3c;
    u8 padding_22c40[64];
    u32 field_22c80;
    s32 field_22c84;
    u32 field_22c88;
    s32 field_22c8c;
    u32 field_22c90;
    s32 field_22c94;
    u8 padding_22c98[504];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[22804];
    u32 field_287ac;
    u8 padding_287b0[16];
    u8 field_287c0;
    u8 field_287c1;
    u8 padding_287c2[146];
    u32 field_28854;
    u32 field_28858;
    u8 padding_2885c[12];
    u32 field_28868;
    u32 field_2886c;
    u32 field_28870;
    u32 field_28874;
    u8 field_28878;
    u8 padding_28879[1431];
    u8 field_28e10;
    u8 field_28e11;
    u8 field_28e12;
    u8 padding_28e13[13];
    u32 field_28e20;
    u8 padding_28e24[8];
    u32 field_28e2c;
    u8 padding_28e30[12];
    u32 field_28e3c;
};
struct Data_func_ov005_021fce78_arg0 {
    u8 padding_0[9551];
    u8 field_254f;
    u8 padding_2550[57156];
    u8 field_10494;
    u8 padding_10495[99115];
    u8 field_287c0;
    u8 padding_287c1[171];
    u32 field_2886c;
};
struct Data_func_ov005_02201cac_arg0 {
    u8 padding_0[9700];
    u32 field_25e4;
    u8 padding_25e8[4];
    u32 field_25ec;
    u8 padding_25f0[5];
    u8 field_25f5;
    u8 padding_25f6[8526];
    u8 field_4744;
    u8 field_4745;
    u8 padding_4746[366];
    u8 field_48b4;
    u8 field_48b5;
};
extern u8 target_02205fa0[];
extern void ShowControlWithParams(struct Data_ShowControlWithParams_arg0 *, s32, s32, s32, u8);
extern void SetTransferSelectionAnimation(struct Data_func_ov005_021fce78_arg0 *, s32, s32, s32);
extern void SetTransferSelectionControlVisibility(struct Data_func_ov005_02201cac_arg0 *, s32, s32);
extern void SetTransferSelectionPreview(struct Data_func_ov005_02201e48_arg0 *, s32, s32, u32);

void UpdateTransferSelectionPreviewControls(struct Data_func_ov005_021e660c_arg0 *arg0,int arg1,int arg2)

{
  uint uVar1;
  
  if (arg2 != arg0->field_25c8) {
    arg0->field_25c8 = arg2;
    SetTransferSelectionAnimation((struct Data_func_ov005_021fce78_arg0 *)arg0,arg2,1,0);
    arg0->field_28868 = 0x10;
    ShowControlWithParams((struct Data_ShowControlWithParams_arg0 *)(arg0->padding_22e98 + 0x5908),2,8,1,'\x01');
    {
        struct Point { int x,y; } point;
        point.x = (*(u32 *)(target_02205fa0+0x18));
        point.y = ((*(s32 *)(target_02205fa0+0x1c)) - 0x70);
        *(struct Point *)&(arg0->field_28854) = point;
    }
    SetTransferSelectionPreview((struct Data_func_ov005_02201e48_arg0 *)arg0,0,0,0);
    SetTransferSelectionControlVisibility((struct Data_func_ov005_02201cac_arg0 *)arg0,0,0);
  }
  return;
}
