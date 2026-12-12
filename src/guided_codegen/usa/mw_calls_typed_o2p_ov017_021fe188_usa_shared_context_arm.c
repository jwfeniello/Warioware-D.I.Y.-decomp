/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawFrameEditorObjectName ov017_021fe188_usa_shared_context
#define gMessageBank target_021a2760
#define GetObjectNameString target_02031018
#define GetObjectAnimationByte16 target_02031458
#define GetMessageString target_0200c3cc
#define DrawSpriteText_020376c4 target_020376c4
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
struct Data_DrawSpriteText_020376c4_arg0 {
  u8 padding_0[200];
  u16 field_c8;
  u8 padding_ca[22];
  u16 *field_e0;
  u32 field_e4;
  u8 padding_e8[48];
  u32 field_118;
  u8 padding_11c[72];
  u16 field_164;
  u8 padding_166[6];
  s16 field_16c;
};
struct Data_func_ov017_021fe188_arg0 {
  u8 padding_0[41432];
  u16 field_a1d8;
  u8 padding_a1da[22];
  u32 field_a1f0;
  u32 field_a1f4;
  u8 padding_a1f8[48];
  u32 field_a228;
  u8 padding_a22c[72];
  u16 field_a274;
  u8 padding_a276[6];
  s16 field_a27c;
  u8 padding_a27e[22866];
  u32 field_fbd0;
};

extern s32 gMessageBank;
extern s32 target_021a2ba4;
extern s32 target_021cb850;
s32 GetObjectNameString(s32, s32, s32);
s32 GetObjectAnimationByte16(s32, s32, s32);
struct Data_GetMessageString_result *GetMessageString(M2C_UNK *, s32);
void DrawSpriteText_020376c4(struct Data_DrawSpriteText_020376c4_arg0 *, M2C_UNK *, s32);

void DrawFrameEditorObjectName(
    struct Data_func_ov017_021fe188_arg0 *arg0) {
  s32 *context = &target_021cb850;

  s32 var_r0;

  if (GetObjectAnimationByte16((*context), target_021a2ba4, (s32)arg0->field_fbd0) !=
      0) {
    var_r0 =
        GetObjectNameString((*context), target_021a2ba4, (s32)arg0->field_fbd0);
  } else {
    var_r0 = (s32)GetMessageString(&gMessageBank, 0x24);
  }
  DrawSpriteText_020376c4(
      (struct Data_DrawSpriteText_020376c4_arg0 *)(&arg0->padding_0[0x110] + 0xA000),
      (s32 *)var_r0, 0xE);
}
