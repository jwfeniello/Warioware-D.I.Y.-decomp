/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleBrushPanelButton ov017_021ea090_usa_ast
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

struct Data_AnimatePromptTextFromTable_arg1 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov017_021ea090_arg0 {
    u8 padding_0[118181];
    u8 field_1cda5;
    u8 field_1cda6;
};
struct Data_func_ov017_021f33b0_arg0 {
    u8 padding_0[118172];
    u8 field_1cd9c;
};
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void AnimatePromptTextFromTable(void *, struct Data_AnimatePromptTextFromTable_arg1 *, s32, s32);
void DrawGraphicsEditorBrushPanel_021f33b0(struct Data_func_ov017_021f33b0_arg0 *);


void ToggleBrushPanelButton(struct Data_func_ov017_021ea090_arg0 *arg0, s32 arg1)
{
  s32 outgoing_0;
  u8 temp_r2;
  u16 var_r1;
  temp_r2 = arg0->field_1cda6;
  arg0->field_1cda5 = temp_r2;
  if (temp_r2 == 0)
  {
    var_r1 = 1;
  }
  else
  {
    var_r1 = 0;
  }
  arg0->field_1cda6 = (arg0->field_1cda5 = var_r1);
  if (arg0->field_1cda5 != 0)
  {
    outgoing_0 = -1;
    ActivateButtonAndPlaySound(arg0, (void *) arg1, 0U, 1, outgoing_0);
  }
  else
  {
    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, (void *) arg1, 1U, 1, outgoing_0);
  }
  DrawGraphicsEditorBrushPanel_021f33b0((struct Data_func_ov017_021f33b0_arg0 *) arg0);
  AnimatePromptTextFromTable(arg0, (struct Data_AnimatePromptTextFromTable_arg1 *) arg1, (s32) arg0->field_1cda5, 0);
}



