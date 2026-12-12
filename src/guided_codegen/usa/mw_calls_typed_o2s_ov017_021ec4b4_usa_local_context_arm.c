/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowFramePickerPrompt ov017_021ec4b4_usa_local_context
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define gMessageBank target_021a2760
#define GetObjectAnimationByte16 target_02031458
#define GetMessageString target_0200c3cc
#define GetObjectAnimationByte target_02030fec
#define SetAnimationActive target_0200ee2c
#define MoveControlToControl target_0200ef78
#define DrawEditorPromptBackground target_02038ca0
#define RefreshGraphicsFramePreviews target_021f489c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

struct Data_GetMessageString_result {
  u8 padding_0[1];
  s8 field_1;
  s8 field_2;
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
  void *field_44;
  u32 field_48;
  u8 padding_4c[12];
  u32 field_58;
  u8 padding_5c[80];
  u32 field_ac;
  s32 field_b0;
  u32 field_b4;
  s32 field_b8;
};
struct Data_MoveControlToControl_arg1 {
  u8 padding_0[20];
  s16 field_14;
  s16 field_16;
  u8 padding_18[32];
  s16 field_38;
  s16 field_3a;
};
struct Data_MoveControlToControl_arg0 {
  u8 padding_0[20];
  u16 field_14;
  u16 field_16;
  u8 padding_18[32];
  u16 field_38;
  u16 field_3a;
  u8 padding_3c[12];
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
  struct Data_SetEntryAnimation_arg0_fielde4 *field_e4;
  u8 padding_e8[12];
  u32 field_f4;
  u8 padding_f8[72];
  s16 field_140;
  u8 padding_142[44];
  s16 field_16e;
};
struct Data_DrawEditorPromptBackground_arg0 {
  u8 padding_0[3248];
  u8 field_cb0;
};
struct Data_DrawEditorPromptBackground_arg1 {
  u8 padding_0[8];
  u32 field_8;
};
struct Data_func_ov017_021ec4b4_arg0 {
  u8 padding_0[88];
  u8 field_58;
  u8 padding_59[3159];
  u8 field_cb0;
  u8 padding_cb1[93251];
  u32 field_178f4;
  u8 padding_178f8[12];
  u16 field_17904;
  u16 field_17906;
  u8 padding_17908[8];
  u8 field_17910;
  u8 field_17911;
  u8 padding_17912[194];
  u32 field_179d4;
  u8 padding_179d8[12];
  u32 field_179e4;
  u8 padding_179e8[72];
  s16 field_17a30;
  u8 padding_17a32[44];
  s16 field_17a5e;
  u8 padding_17a60[4];
  u32 field_17a64;
  u8 padding_17a68[24];
  u8 field_17a80;
  u8 field_17a81;
  u8 padding_17a82[194];
  u32 field_17b44;
  u8 padding_17b48[12];
  u32 field_17b54;
  u8 padding_17b58[72];
  s16 field_17ba0;
  u8 padding_17ba2[44];
  s16 field_17bce;
  u8 padding_17bd0[4];
  u32 field_17bd4;
  u8 padding_17bd8[28];
  s32 field_17bf4;
  u8 padding_17bf8[4];
  u8 field_17bfc;
  u8 padding_17bfd[23];
  void *field_17c14;
  u32 field_17c18;
  u8 padding_17c1c[12];
  u32 field_17c28;
  u8 padding_17c2c[80];
  u32 field_17c7c;
  s32 field_17c80;
  u32 field_17c84;
  s32 field_17c88;
  u8 padding_17c8c[40];
  u32 field_17cb4;
  u8 padding_17cb8[12];
  u32 field_17cc4;
  u8 padding_17cc8[72];
  s16 field_17d10;
  u8 padding_17d12[44];
  s16 field_17d3e;
  u8 padding_17d40[7736];
  u8 field_19b78;
  u8 field_19b79;
  u8 padding_19b7a[22];
  u16 field_19b90;
  u16 field_19b92;
  u8 padding_19b94[7308];
  u8 field_1b820;
  u8 field_1b821;
  u8 padding_1b822[22];
  u16 field_1b838;
  u16 field_1b83a;
  u8 padding_1b83c[5460];
  u32 field_1cd90;
  u8 padding_1cd94[40];
  u32 field_1cdbc;
  u32 field_1cdc0;
};
struct Data_func_ov017_021f489c_arg0 {
  u8 padding_0[96500];
  u32 field_178f4;
  u8 padding_178f8[12];
  u16 field_17904;
  u16 field_17906;
  u8 padding_17908[204];
  u32 field_179d4;
  u8 padding_179d8[12];
  u32 field_179e4;
  u8 padding_179e8[72];
  s16 field_17a30;
  u8 padding_17a32[44];
  s16 field_17a5e;
  u8 padding_17a60[8472];
  u8 field_19b78;
  u8 field_19b79;
  u8 padding_19b7a[22];
  u16 field_19b90;
  u16 field_19b92;
  u8 padding_19b94[544];
  s16 field_19db4;
  s16 field_19db6;
  u8 padding_19db8[32];
  s16 field_19dd8;
  s16 field_19dda;
  u8 padding_19ddc[6724];
  u8 field_1b820;
  u8 field_1b821;
  u8 padding_1b822[22];
  u16 field_1b838;
  u16 field_1b83a;
  u8 padding_1b83c[5460];
  u32 field_1cd90;
  u8 padding_1cd94[40];
  u32 field_1cdbc;
  u32 field_1cdc0;
};

extern s32 gMessageBank;
extern s32 target_021a2bcc;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021cb850;
s32 GetObjectAnimationByte16(s32, s32, s32);
struct Data_GetMessageString_result *GetMessageString(M2C_UNK *, s32);
u8 GetObjectAnimationByte(s32, s32);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SetAnimationActive(struct Data_SetAnimationActive_arg0 *, s32);
void MoveControlToControl(struct Data_MoveControlToControl_arg0 *,
                     struct Data_MoveControlToControl_arg1 *);
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
void DrawEditorPromptBackground(struct Data_DrawEditorPromptBackground_arg0 *,
                     struct Data_DrawEditorPromptBackground_arg1 *, s32);
void RefreshGraphicsFramePreviews(struct Data_func_ov017_021f489c_arg0 *, s32);

void ShowFramePickerPrompt(
    struct Data_func_ov017_021ec4b4_arg0 *arg0) {
  s32 var_r2;
  u32 temp_ip;
  u32 temp_r2;
  u8 temp_r4;

  arg0->field_58 &= ~0x80;
  SetControlVisibility(
      (struct Data_SetControlVisibility_arg0 *)(&arg0->padding_59[0x897] + 0x17000),
      1);
  SetAnimationActive(
      (struct Data_SetAnimationActive_arg0 *)(&arg0->padding_59[0xB77] + 0x17000),
      1);
  SetEntryAnimation(
      (struct Data_SetEntryAnimation_arg0 *)(&arg0->padding_59[0xB77] + 0x17000), 1,
      0);
  DrawEditorPromptBackground(
      (struct Data_DrawEditorPromptBackground_arg0 *)arg0,
      (struct Data_DrawEditorPromptBackground_arg1 *)(&arg0->padding_59[0x16B] + 0x2400),
      (s32)GetMessageString(&gMessageBank, 0xE001C));
  RefreshGraphicsFramePreviews((struct Data_func_ov017_021f489c_arg0 *)arg0, 1);
  s32 *context = &target_021cb850;
  GetObjectAnimationByte16((*context), target_021a2bcc, (s32)arg0->field_1cdbc);
  arg0->field_1cdc0 = 0;
  temp_ip = arg0->field_1cdbc;
  if (target_021a2c8c == temp_ip) {
    temp_r2 = arg0->field_1cdc0;
    if (target_021a2c88 == temp_r2) {
      if ((target_021a2c8c == temp_ip) && (target_021a2c88 == temp_r2)) {
        var_r2 = 2;
      } else {
        var_r2 = 0;
      }
      SetEntryAnimation(
          (struct Data_SetEntryAnimation_arg0 *)(&arg0->padding_59[0xA07] +
                                             0x17000),
          0, var_r2);
      return;
    }
  }
  temp_r4 = GetObjectAnimationByte((*context), target_021a2bcc);
  MoveControlToControl(
      (struct Data_MoveControlToControl_arg0 *)(&arg0->padding_59[0x897] + 0x17000),
      (struct Data_MoveControlToControl_arg1 *)((arg0->field_1cdc0 * 0xD8) +
                                         (s32)(&arg0->padding_cb1[0xEF] +
                                               0x19000)));
  SetEntryAnimation(
      (struct Data_SetEntryAnimation_arg0 *)(&arg0->padding_59[0x897] + 0x17000), 1,
      (s32)temp_r4);
  SetControlVisibility(
      (struct Data_SetControlVisibility_arg0 *)(&arg0->padding_59[0x897] + 0x17000),
      1);
  SetControlVisibility(
      (struct Data_SetControlVisibility_arg0 *)(&arg0->padding_59[0xA07] + 0x17000),
      1);
}
