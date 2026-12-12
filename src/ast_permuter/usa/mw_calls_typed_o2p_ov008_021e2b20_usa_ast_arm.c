/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRecordSlotTextAlt ov008_021e2b20_usa_ast
#define GetSpriteTileNumber target_0200aa84_a1
#define gFont target_021a0a38
#define DrawOrientedText target_020175e4_a6
#define NNS_G2dTextCanvasInit target_0203734c_a5
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4_a5
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

typedef int bool;
typedef int code();

struct Data_GetSpriteTileNumber_arg0 {
    u16 field_0;
    u8 padding_2[22];
    u16 * field_18;
    u32 field_1c;
    u8 padding_20[48];
    u32 field_50;
    u8 padding_54[72];
    u16 field_9c;
};
struct Data_NNS_G2dCharCanvasInitForOBJ1D_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 field_c;
    u8 padding_d[3];
    u32 field_10;
    u32 field_14;
};
struct Data_DrawOrientedText_arg0_field4_field0 {
    u8 padding_0[1];
    s8 field_1;
    u8 padding_2[6];
    u32 field_8;
};
struct Data_DrawOrientedText_arg0 {
    u8 padding_0[4];
    struct Data_DrawOrientedText_arg0_field4_field0 ** field_4;
    u8 padding_8[4];
    u32 field_c;
};
struct Data_SetRect_0203734c_arg0 {
    u32 field_0;
    u8 padding_4[8];
    u32 field_c;
};
struct Data_func_ov008_021e2b20_arg1 {
    u8 padding_0[200];
    u16 field_c8;
    u8 padding_ca[22];
    u16 * field_e0;
    u32 field_e4;
    u8 padding_e8[48];
    u32 field_118;
    u8 padding_11c[72];
    u16 field_164;
    u8 padding_166[6];
    s16 field_16c;
};
extern s32 GetSpriteTileNumber(struct Data_GetSpriteTileNumber_arg0 *);
extern u8 gFont[];
extern void DrawOrientedText(struct Data_DrawOrientedText_arg0 *, s32, s32, s32, s32, M2C_UNK *);
extern void NNS_G2dTextCanvasInit(struct Data_SetRect_0203734c_arg0 *, M2C_UNK *, M2C_UNK *, s32, s32);
extern void NNS_G2dCharCanvasInitForOBJ1D(struct Data_NNS_G2dCharCanvasInitForOBJ1D_arg0 *, s32, s32, s32, s32);

void DrawRecordSlotTextAlt(void *arg0, struct Data_func_ov008_021e2b20_arg1 *arg1, int *slot_2)
{
  int iVar1;
  struct Data_NNS_G2dCharCanvasInitForOBJ1D_arg0 DStack_28;
  struct Data_DrawOrientedText_arg0 DStack_38;
  iVar1 = GetSpriteTileNumber((struct Data_GetSpriteTileNumber_arg0 *) (&arg1->field_c8));
  if ((arg1->field_16c & 0x30U) == 0x10)
  {
    iVar1 = (iVar1 * 0x80) + 0x6400000;
  }
  else
  {
    iVar1 = (iVar1 * 0x80) + 0x6600000;
  }
  NNS_G2dCharCanvasInitForOBJ1D(&DStack_28, iVar1, 0x10, 4, 4);
  (*(*((code **) (DStack_28.field_14 + 4))))(&DStack_28, 0);
  NNS_G2dTextCanvasInit((struct Data_SetRect_0203734c_arg0 *) (&DStack_38), (int *) (&DStack_28), (int *) ((u32) gFont), 0, 6);
  DrawOrientedText(&DStack_38, 0x40, 0x10, 1, 0x412, slot_2);
  return;
}

