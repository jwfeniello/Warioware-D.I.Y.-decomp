/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMenuRecordNextPage ov004_021e8380_usa_cache_types
#define SetControlVisibility target_0200ea20
#define ActivateButtonAndPlaySound target_02037bd4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define DrawMenuRecordPage target_021e5d04
#define StartFadeAndSetCursor_021e6990 target_021e6990
#define IncrementPageIndexClamped target_021ea244
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define GetSceneSelectionIndex_021ea560 target_021ea560
#define GetMenuSlotValue target_021e7c00
#define PlaySoundEffect target_02005ba4
#define ResetMenuSoundState target_02005f8c
#define MoveSpriteToObjectPos target_0200f144
#define ShowControlWithParams target_02012198
#define SetupMenuSlotSprite target_021e5a4c
#define SetSceneSettingValue_0B5A_2B7A target_021ea444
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
struct Data_MoveWidgetToAbsolutePositionAlt_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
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
struct Data_func_ov004_021e5d04_arg0 {
    u8 padding_0[11121];
    u8 field_2b71;
};
struct Data_func_ov004_021e7734_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov004_021e7974_arg0 {
    u8 padding_0[11082];
    u8 field_2b4a;
};
struct Data_func_ov004_021e7b70_arg0 {
    u8 padding_0[11081];
    u8 field_2b49;
    u8 padding_2b4a[14];
    u16 field_2b58;
    u16 field_2b5a;
    u8 padding_2b5c[22];
    u8 field_2b72;
};
struct Data_func_ov004_021e7c00_arg0 {
    u8 padding_0[2068];
    u32 field_814;
};
struct Data_func_ov004_021e7f0c_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov004_021e7fb0_arg0 {
    u8 padding_0[11076];
    u32 field_2b44;
};
struct Data_func_ov004_021e8014_arg0 {
    u8 padding_0[11076];
    u32 field_2b44;
};
struct Data_func_ov004_021e8380_arg0 {
    u8 padding_0[11121];
    u8 field_2b71;
};
struct Data_func_ov004_021ea244_arg0 {
    u8 padding_0[11121];
    u8 field_2b71;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021ea6dc;
extern M2C_UNK target_021eb480;
extern s16 target_021a2b76;
extern struct Data_func_ov004_021e7c00_arg0 target_020c97d8;
extern u8 target_021a2b5d;
s16 GetSceneSelectionIndex_021ea4b8(void *, u8);
s16 GetSceneSelectionIndex_021ea560(void *, u8);
u16 GetMenuSlotValue(struct Data_func_ov004_021e7c00_arg0 *);
void PlaySoundEffect(void *, s32);
void ResetMenuSoundState(void *, s32);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, u8);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void ShowControlWithParams(struct Data_ShowControlWithParams_arg0 *, s32, s32, s32, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void SetupMenuSlotSprite(void *, s32, s16);
void DrawMenuRecordPage(struct Data_func_ov004_021e5d04_arg0 *, s16, u32);
void StartFadeAndSetCursor_021e6990(void *);
void IncrementPageIndexClamped(struct Data_func_ov004_021ea244_arg0 *);
void SetSceneSettingValue_0B5A_2B7A(void *, s16, s16);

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
