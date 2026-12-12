/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSceneTextWidget main_02045d24_usa_ast
#define ConstructWidget_0200dc94 target_0200dc94
#define SetControlVisibility target_0200ea20
#define ClearTextRowBuffer target_0204645c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_ConstructSceneTextWidget_arg0 {
    u32 field_0;
    u8 padding_4[28];
    u8 field_20;
    u8 padding_21[167];
    u8 field_c8;
    u8 field_c9;
    u8 field_ca;
    u8 field_cb;
    u16 field_cc;
    u16 field_ce;
    u16 field_d0;
    u8 padding_d2[2];
    u32 field_d4;
};
struct Data_ClearTextRowBuffer_arg0 {
    u8 padding_0[203];
    u8 field_cb;
};
M2C_UNK ** ConstructWidget_0200dc94(void);
extern M2C_UNK target_020c2244;
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void ClearTextRowBuffer(struct Data_ClearTextRowBuffer_arg0 *);

void *ConstructSceneTextWidget(struct Data_ConstructSceneTextWidget_arg0 *arg0)
{
  u16 temp_ip;
  ConstructWidget_0200dc94();
  arg0->field_0 = (u32) (&target_020c2244);
  arg0->field_c9 = 0;
  arg0->field_ca = 4;
  arg0->field_cb = 0;
  arg0->field_cc = 1;
  temp_ip = (arg0->field_c8 = arg0->field_c8 | 4);
  arg0->field_c8 = (s8) ((temp_ip & (~1)) | 1);
  arg0->field_c8 = arg0->field_c8 | 2;
  arg0->field_d4 = 0;
  arg0->field_ce = 0;
  arg0->field_d0 = 4;
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) arg0, 0);
  arg0->field_20 |= 0x80;
  ClearTextRowBuffer((struct Data_ClearTextRowBuffer_arg0 *) arg0);
  return arg0;
}

