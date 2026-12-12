/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderTextInputCanvas main_0203c5c4_usa_ast
#define IsBlankChar target_0203ce5c_a2
#define InitCanvasSurface target_01ff82f0_a3
#define FillBufferRange target_01ff8398_a2
#define DrawGlyph target_0203c3c8_a8
#define SetSelectedEntrySprite target_0203c8e4_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef unsigned int uint;
typedef unsigned char uchar;
typedef int bool;

struct Data_InitCanvasSurface_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
};
struct Data_FillBufferRange_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_DrawGlyph_arg0 {
    u8 padding_0[236];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[32];
    u32 field_114;
    u32 field_118;
};
struct Data_DrawGlyph_arg1 {
    u8 padding_0[200];
    u16 field_c8;
    u8 padding_ca[22];
    u16 * field_e0;
    u32 field_e4;
    u8 padding_e8[48];
    u32 field_118;
    u8 padding_11c[72];
    u16 field_164;
};
struct Data_RenderTextInputCanvas_arg0 {
    u8 padding_0[236];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[32];
    u32 field_114;
    u32 field_118;
    u8 padding_11c[46012];
    s32 field_b4d8;
    u32 field_b4dc;
};
struct Data_SetSelectedEntrySprite_arg0 {
    u8 padding_0[45204];
    u16 field_b094;
    u16 field_b096;
    u8 padding_b098[1092];
    u32 field_b4dc;
};
struct Data_IsBlankChar_arg1 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
};
extern s32 IsBlankChar(void *, struct Data_IsBlankChar_arg1 *);
extern void InitCanvasSurface(struct Data_InitCanvasSurface_arg0 *, s32, u32);
extern void FillBufferRange(struct Data_FillBufferRange_arg0 *, s32);
extern void DrawGlyph(struct Data_DrawGlyph_arg0 *, struct Data_DrawGlyph_arg1 *, s32, s32, s32, M2C_UNK *, u8 **, u8);
extern void SetSelectedEntrySprite(struct Data_SetSelectedEntrySprite_arg0 *, s32);

void RenderTextInputCanvas(struct Data_RenderTextInputCanvas_arg0 *arg0, int *arg1)
{
  int iVar1;
  struct Data_InitCanvasSurface_arg0 *arg0_00;
  uint uVar2;
  struct Data_IsBlankChar_arg1 *pDStack_28;
  for (uVar2 = 0; ((int) uVar2) < arg0->field_b4d8; uVar2 = uVar2 + 1)
  {
    arg0_00 = (struct Data_InitCanvasSurface_arg0 *) ((arg0->padding_11c + (uVar2 * 0x28)) + 0x1c);
    InitCanvasSurface(arg0_00, 2, 2);
    FillBufferRange((struct Data_FillBufferRange_arg0 *) arg0_00, 0);
    pDStack_28 = (struct Data_IsBlankChar_arg1 *) (arg0[1].padding_0 + (uVar2 * 3));
    iVar1 = IsBlankChar(arg0, pDStack_28);
    if (iVar1 == 0)
    {
      if (!(uVar2 == (arg0->field_b4d8 - 1U)))
      {
        arg0->field_b4dc = uVar2 + 1;
      }
      else
      {
        arg0->field_b4dc = uVar2;
      }
    }
    DrawGlyph((struct Data_DrawGlyph_arg0 *) arg0, (struct Data_DrawGlyph_arg1 *) ((arg0->padding_11c + (uVar2 * 0x170)) + 0x7754), 1, 0, (int) arg0_00, arg1, (uchar **) (&pDStack_28), '\x01');
  }

  SetSelectedEntrySprite((struct Data_SetSelectedEntrySprite_arg0 *) arg0, 1);
  return;
}

