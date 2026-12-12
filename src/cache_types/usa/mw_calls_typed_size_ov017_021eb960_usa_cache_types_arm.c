/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowGraphicsEditorMainControls ov017_021eb960_usa_cache_types
#define SetControlVisibility target_0200ea20
#define CopyCanvasLayerBuffer target_02012c1c
#define SetupSpriteTileOffset target_02016860
#define ShowControlWithParams target_02012198
#define RefreshGraphicsEditorState target_021eca68
#define DrawSelectedObjectName_021f29d0 target_021f29d0
#define PositionGraphicsToolCursor_021f35e0 target_021f35e0
#define PositionGraphicsToolCursor_021f3650 target_021f3650
#define PositionGraphicsToolCursor_021f36b8 target_021f36b8
#define GetObjectFrameTiles_02031498 target_02031498
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define GetGraphicsToolPaletteOffset target_021f5de8
#define GetMessageString target_0200c3cc
#define WritePackedTileRegion target_01ff8bc4
#define PlaySoundEffect target_02005ba4
#define FillCanvasRectangle target_02013a84
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptActions_02038290 target_02038290
#define SizePromptToText target_020388fc
#define ClosePromptAndRestoreState target_021eca38
#define SaveCanvasUndoSnapshot target_021f1a80
#define CommitCanvasRectFill target_021f1d0c
#define PlayGraphicsEditorChangeSound target_021f3434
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

struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_ShowControlWithParams_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[188];
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u8 field_d8;
};
struct Data_func_ov017_021eb960_arg0 {
    u8 padding_0[11362];
    s16 field_2c62;
};
struct Data_func_ov017_021ec6c8_arg0 {
    u8 padding_0[118204];
    u32 field_1cdbc;
    u32 field_1cdc0;
};
struct Data_func_ov017_021eca38_arg0 {
    u8 padding_0[118181];
    u8 field_1cda5;
    u8 field_1cda6;
};
struct Data_func_ov017_021eca68_arg0 {
    u8 padding_0[118181];
    u8 field_1cda5;
    u8 field_1cda6;
    u8 padding_1cda7[40];
    u8 field_1cdcf;
};
struct Data_func_ov017_021f1a80_arg0 {
    u8 padding_0[118178];
    u8 field_1cda2;
};
struct Data_func_ov017_021f1d0c_arg0 {
    u8 padding_0[118164];
    u32 field_1cd94;
};
struct Data_func_ov017_021f3434_arg0 {
    u8 padding_0[118175];
    u8 field_1cd9f;
    u8 padding_1cda0[2];
    u8 field_1cda2;
};
struct Data_func_ov017_021f35e0_arg0 {
    u8 padding_0[31392];
    u16 field_7aa0;
    u16 field_7aa2;
    u8 padding_7aa4[90960];
    u32 field_1ddf4;
};
struct Data_func_ov017_021f3650_arg0 {
    u8 padding_0[36084];
    u16 field_8cf4;
    u16 field_8cf6;
    u8 padding_8cf8[86292];
    u32 field_1de0c;
    u32 field_1de10;
};
struct Data_func_ov017_021f36b8_arg0 {
    u8 padding_0[36084];
    u16 field_8cf4;
    u16 field_8cf6;
    u8 padding_8cf8[86316];
    u32 field_1de24;
    u32 field_1de28;
};
struct Data_func_ov017_021f4ea4_arg0 {
    u8 padding_0[118177];
    u8 field_1cda1;
};
struct Data_func_ov017_021f5de8_arg0 {
    u8 padding_0[118172];
    u8 field_1cd9c;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK * CopyCanvasLayerBuffer();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02202600;
extern s32 target_021a2760;
extern s32 target_021a2bcc;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021a2c94;
s32 GetObjectFrameTiles_02031498();
s32 FinishGraphicsToolStep_021f4ea4();
s32 GetGraphicsToolPaletteOffset();
s8 * GetMessageString();
void WritePackedTileRegion();
void PlaySoundEffect();
void SetControlVisibility();
void ShowControlWithParams();
void FillCanvasRectangle();
void SetupSpriteTileOffset();
void ActivateButtonAndPlaySound();
void ConfigurePromptActions_02038290();
void SizePromptToText();
void ClosePromptAndRestoreState();
void RefreshGraphicsEditorState();
void SaveCanvasUndoSnapshot();
void CommitCanvasRectFill();
void DrawSelectedObjectName_021f29d0();
void PlayGraphicsEditorChangeSound();
void PositionGraphicsToolCursor_021f35e0();
void PositionGraphicsToolCursor_021f3650();
void PositionGraphicsToolCursor_021f36b8();

void ShowGraphicsEditorMainControls(struct Data_func_ov017_021eb960_arg0 *arg0)
{
  u8 outgoing_0;
  s16 temp_r0;
  s32 var_r1;
  s32 var_r1_2;
  s32 var_r1_3;
  s32 var_r1_4;
  s32 var_r7;
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x38C]) + 0x2800), 1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x2FC]) + 0x3800), 1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0xF8]) + 0x4800), 1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x124]) + 0x5000), 1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x950]) + 0x5000), 1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0xD20]) + 0x5000), 1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x14C]) + 0x6400), 1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x28C]) + 0x7800), 1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x3FC]) + 0x7800), 1);
  temp_r0 = arg0->field_2c62;
  switch (temp_r0)
  {
    case 6:
      PositionGraphicsToolCursor_021f3650((struct Data_func_ov017_021f3650_arg0 *) arg0);
      break;

    case 7:
      PositionGraphicsToolCursor_021f36b8((struct Data_func_ov017_021f36b8_arg0 *) arg0);
      break;

    default:
      PositionGraphicsToolCursor_021f35e0((struct Data_func_ov017_021f35e0_arg0 *) arg0);
      break;

  }

  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0xE50]) + 0x8000), 1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x128]) + 0xBC00), 1);
  var_r1 = 1;
  if ((target_021a2c94 != 1) && (target_021a2c94 != 4))
  {
    var_r1 = 0;
  }
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x380]) + 0x1C000), var_r1);
  if (target_021a2c94 == 4)
  {
    var_r1_2 = 1;
  }
  else
  {
    var_r1_2 = 0;
  }
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x4F0]) + 0x1C000), var_r1_2);
  if (((*((u8 *) (((u8 *) arg0) + 0x1CD9C))) == 0) && (target_021a2c94 == 1))
  {
    var_r1_3 = 1;
  }
  else
  {
    var_r1_3 = 0;
  }
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0xF20]) + 0xE000), var_r1_3);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0xB8]) + 0xD800), 1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x228]) + 0xD800), 1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x398]) + 0xD800), 1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x108]) + 0xDC00), 1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x278]) + 0xDC00), 1);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x3E8]) + 0xDC00), 1);
  if ((arg0->field_2c62 == 6) && (((u32) (*((u32 *) (((u8 *) arg0) + 0x2648)))) >= 3U))
  {
    var_r1_4 = 1;
  }
  else
  {
    var_r1_4 = 0;
  }
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x158]) + 0xE000), var_r1_4);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x218]) + 0x14800), 0);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x20]) + 0x18000), 0);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0xC8]) + 0x19C00), 0);
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x84]) + 0xC00), 0);
  DrawSelectedObjectName_021f29d0(arg0);
  *((s32 *) (((u8 *) (&target_020c94f4)) + 0x10)) = 0x1B;
  *((s32 *) (((u8 *) (&target_020c94f4)) + 0x138)) = 0x1F;
  CopyCanvasLayerBuffer(((&arg0->padding_0[0x1240]) + 0x1C000) + (target_021a2c88 << 7), (((&arg0->padding_0[0xE40]) + 0x1C000) + (target_021a2c88 << 8)) + ((*((s32 *) (((u8 *) arg0) + 0x1DD40))) << 7));
  CopyCanvasLayerBuffer(((&arg0->padding_0[0x1440]) + 0x1C000) + (target_021a2c88 << 7), (((&arg0->padding_0[0xE40]) + 0x1C000) + (target_021a2c88 << 8)) + ((*((s32 *) (((u8 *) arg0) + 0x1DD40))) << 7));
  SetupSpriteTileOffset((u32 *) ((target_021a2c88 * 0xC) + ((s32) ((&arg0->padding_0[0x1D4]) + 0x1CC00))));
  var_r7 = 0;
  do
  {
    SetupSpriteTileOffset((u32 *) ((var_r7 * 0xC) + ((&arg0->padding_0[0x204]) + 0x1CC00)));
    var_r7 += 1;
  }
  while (var_r7 < 4);
  outgoing_0 = 1;
  ShowControlWithParams((struct Data_ShowControlWithParams_arg0 *) ((&arg0->padding_0[0x228]) + 0x1BC00), 1, 0x10, 1, outgoing_0);
  *((Copy2 *) (((u8 *) arg0) + 0x1bedc)) = *((const Copy2 *) (((u8 *) (&target_020bfc00)) + 0x0));
  RefreshGraphicsEditorState((struct Data_func_ov017_021eca68_arg0 *) arg0);
}
