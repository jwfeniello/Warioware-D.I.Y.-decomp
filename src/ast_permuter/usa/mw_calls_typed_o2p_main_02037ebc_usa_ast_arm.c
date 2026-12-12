/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPromptWindowText main_02037ebc_usa_ast
#define DrawCenteredTaggedText target_0200bea0_a7
#define HandleResourceChunk1A target_0200b8a0
#define SetRect_0203734c target_0203734c_a5
#define DrawTextDefaultFont target_0208b098_a5
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef unsigned int uint;
typedef unsigned short ushort;
typedef int bool;
typedef int code();

struct Data_DrawCenteredTaggedText_arg0_field4_field0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_DrawCenteredTaggedText_arg0 {
    u8 padding_0[4];
    struct Data_DrawCenteredTaggedText_arg0_field4_field0 ** field_4;
};
struct Data_DrawTextDefaultFont_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 field_c;
    u8 padding_d[3];
    u32 field_10;
    u32 field_14;
};
struct Data_SetRect_0203734c_arg0 {
    u32 field_0;
    u8 padding_4[8];
    u32 field_c;
};
extern s32 DrawCenteredTaggedText(struct Data_DrawCenteredTaggedText_arg0 *, s32, s32, s32, s32, M2C_UNK *, s32);
extern void HandleResourceChunk1A();
extern void SetRect_0203734c(struct Data_SetRect_0203734c_arg0 *, M2C_UNK *, M2C_UNK *, s32, s32);
extern void DrawTextDefaultFont(struct Data_DrawTextDefaultFont_arg0 *, s32, s32, s32, s32);

void DrawPromptWindowText(int arg0, ushort arg1, ushort arg2, int arg3, int *arg4, int *arg5, int arg6)
{
  struct Data_DrawTextDefaultFont_arg0 DStack_2c;
  struct Data_SetRect_0203734c_arg0 DStack_3c;
  int iStack_14;
  iStack_14 = arg3;
  DrawTextDefaultFont(&DStack_2c, (int) arg4, (uint) arg1, (uint) arg2, 4);
  SetRect_0203734c(&DStack_3c, (int *) (&DStack_2c), arg5, 0, 4);
  iStack_14 = ((uint) arg1) * 8;
  (*(*((code **) (DStack_2c.field_14 + 4))))(&DStack_2c, arg6);
  DrawCenteredTaggedText((struct Data_DrawCenteredTaggedText_arg0 *) (&DStack_3c), iStack_14 / 2, arg0 + 1, 1, arg3, (int *) HandleResourceChunk1A, 0);
  return;
}

