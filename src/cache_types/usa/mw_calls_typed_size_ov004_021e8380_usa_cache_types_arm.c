/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMenuRecordNextPage ov004_021e8380_usa_cache_types
#define SetControlVisibility target_0200ea20
#define ActivateButtonAndPlaySound target_02037bd4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define DrawMenuRecordPage target_021e5d04
#define StartFadeAndSetCursor_021e6990 target_021e6990
#define IncrementPageIndexClamped target_021ea244
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_MoveWidgetToAbsolutePositionAlt_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_func_ov004_021e5d04_arg0 {
    u8 padding_0[11121];
    u8 field_2b71;
};
struct Data_func_ov004_021e8380_arg0 {
    u8 padding_0[11121];
    u8 field_2b71;
};
struct Data_func_ov004_021ea244_arg0 {
    u8 padding_0[11121];
    u8 field_2b71;
};

extern M2C_UNK target_021ea6dc;
extern s16 target_021a2b76;
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void DrawMenuRecordPage(struct Data_func_ov004_021e5d04_arg0 *, s16, u32);
void StartFadeAndSetCursor_021e6990(void *);
void IncrementPageIndexClamped(struct Data_func_ov004_021ea244_arg0 *);

void HandleMenuRecordNextPage(struct Data_func_ov004_021e8380_arg0 *arg0, void *arg1)
{
  s32 outgoing_0;
  s16 temp_r5;
  u8 temp_r4;
  temp_r5 = target_021a2b76;
  temp_r4 = arg0->field_2b71;
  if (((s32) temp_r4) < ((s32) ((*((unsigned char *)(((unsigned char *)(&target_021ea6dc)) + temp_r5))) - 1)))
  {
    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, outgoing_0);
    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, (&arg0->padding_0[0xFD0]) + 0x22000, 0U, 1, outgoing_0);
    SetControlVisibility(((void *) arg0) + 0x23140, 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x2B0]) + 0x23000), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((&arg0->padding_0[0x420]) + 0x23000), 0);
    outgoing_0 = 4;
    MoveWidgetToAbsolutePositionAlt((struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *) ((&arg0->padding_0[0x4C]) + 0x23C00), (s16) ((-0x100) - (temp_r4 << 8)), 0, 0x14U, (u8) outgoing_0);
    IncrementPageIndexClamped((struct Data_func_ov004_021ea244_arg0 *) arg0);
    DrawMenuRecordPage((struct Data_func_ov004_021e5d04_arg0 *) arg0, temp_r5, (u32) arg0->field_2b71);
    StartFadeAndSetCursor_021e6990(arg0);
  }
}
