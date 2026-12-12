/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTransferMessageText ov005_021e452c_usa_stack_layout
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define DrawSceneText_02201974 target_02201974
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define FreeTextStringBuffer target_0200c05c
#define CopyTilesWithDefault target_01ff87cc
#define InitTextStringBuffer target_0200c034
#define snprintf target_020ab05c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

struct Data_CopyTilesWithDefault_arg0 {
  u8 padding_0[4];
  u32 field_4;
  u32 field_8;
};
struct Data_InitTextStringBuffer_arg0 {
  u32 field_0;
  u32 field_4;
};
struct Data_FreeTextStringBuffer_arg0 {
  u8 padding_0[4];
  u32 field_4;
};
struct Data_ExpandTextMarkers_arg0 {
  u32 field_0;
  u32 field_4;
};
struct Data_GetMessageString_result {
  u8 padding_0[1];
  s8 field_1;
  s8 field_2;
};
struct Data_func_ov005_021e452c_arg0_field28c14 {
  u8 padding_0[4];
  u32 field_4;
};
struct Data_func_ov005_021e452c_arg0_field28c1c_field0 {
  u8 padding_0[8];
  u32 field_8;
};
struct Data_func_ov005_021e452c_arg0 {
  u8 padding_0[9696];
  u32 field_25e0;
  u8 padding_25e4[157176];
  u32 field_28bdc;
  u32 field_28be0;
  u8 padding_28be4[48];
  struct Data_func_ov005_021e452c_arg0_field28c14 *field_28c14;
  u8 padding_28c18[4];
  struct Data_func_ov005_021e452c_arg0_field28c1c_field0 **field_28c1c;
  u8 padding_28c20[4];
  u32 field_28c24;
};
struct Data_func_ov005_02201974_arg0_field28c1c_field0 {
  u8 padding_0[8];
  u32 field_8;
};
struct Data_func_ov005_02201974_arg0 {
  u8 padding_0[166940];
  struct Data_func_ov005_02201974_arg0_field28c1c_field0 **field_28c1c;
};

extern M2C_UNK target_02208454;
extern s32 target_02208450;
extern u32 gMessageBank;
s8 *ExpandTextMarkers(struct Data_ExpandTextMarkers_arg0 *, s8 *);
struct Data_GetMessageString_result *GetMessageString(M2C_UNK *, s32);
void *FreeTextStringBuffer(struct Data_FreeTextStringBuffer_arg0 *);
void CopyTilesWithDefault(struct Data_CopyTilesWithDefault_arg0 *, s32, s32);
void InitTextStringBuffer(struct Data_InitTextStringBuffer_arg0 *);
void SetMessageArg(void *, s32, s32);
void snprintf(u8 *, u32, M2C_UNK *, s32);
void DrawSceneText_02201974(struct Data_func_ov005_02201974_arg0 *, M2C_UNK *, s32,
                     s32, s32, u8);

void DrawTransferMessageText(struct Data_func_ov005_021e452c_arg0 *arg0,
                                     s32 arg1, s32 arg2) {
  u8 outgoing_4;
  s32 outgoing_0;
  union {
    struct Data_InitTextStringBuffer_arg0 data;
    u8 storage[76];
  } object;
  u8 sp8[16];
  struct Data_GetMessageString_result *temp_r1;
  struct Data_GetMessageString_result *temp_r1_2;
  u32 temp_r4;

  ((M2C_UNK (*)(void *, M2C_UNK))arg0->field_28c14->field_4)(
      ((void *)arg0) + 0x28C00, 0);
  temp_r4 = arg0->field_28c24;
  arg0->field_28c24 = 0;
  temp_r1 = GetMessageString((s32 *)&gMessageBank, arg1);
  outgoing_0 = 0x211;
  outgoing_4 = 2;
  DrawSceneText_02201974((struct Data_func_ov005_02201974_arg0 *)arg0, (s32 *)temp_r1,
                  0x80, 8, outgoing_0, outgoing_4);
  temp_r1_2 = GetMessageString((s32 *)&gMessageBank, arg2);
  outgoing_0 = 0x209;
  outgoing_4 = 2;
  DrawSceneText_02201974((struct Data_func_ov005_02201974_arg0 *)arg0,
                  (s32 *)temp_r1_2, 8, 0x18, outgoing_0, outgoing_4);
  InitTextStringBuffer(&object.data);
  snprintf(sp8, 0x10U, &target_02208450, arg0->field_25e0 + 1);
  SetMessageArg(&object.data, 6, (s32)sp8);
  SetMessageArg(&object.data, 7, (s32)&target_02208454);
  ExpandTextMarkers((struct Data_ExpandTextMarkers_arg0 *)&object.data,
                  (s8 *)GetMessageString((s32 *)&gMessageBank, 0x70099));
  outgoing_0 = 0x411;
  outgoing_4 = 2;
  DrawSceneText_02201974((struct Data_func_ov005_02201974_arg0 *)arg0,
                  (s32 *)object.data.field_4, 0x80, 0x96, outgoing_0,
                  outgoing_4);
  FreeTextStringBuffer((struct Data_FreeTextStringBuffer_arg0 *)&object.data);
  arg0->field_28c24 = temp_r4;
  CopyTilesWithDefault(
      (struct Data_CopyTilesWithDefault_arg0 *)(&arg0->padding_0[0x3D8] + 0x28800),
      0x16, 0x20);
}
