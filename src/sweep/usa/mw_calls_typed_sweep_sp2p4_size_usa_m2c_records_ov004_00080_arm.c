/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMenuRecordPrevPage ov004_021e846c_usa_m2c_records_sweep_sp2p4_byte_s
#define SetControlVisibility target_0200ea20
#define ActivateButtonAndPlaySound target_02037bd4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define DrawMenuRecordPage target_021e5d04
#define StartFadeAndSetCursor_021e6990 target_021e6990
#define DecrementCounter_021ea278 target_021ea278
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
struct Data_func_ov004_021e5d04_arg0 {
    u8 padding_0[11121];
    u8 field_2b71;
};
struct Data_func_ov004_021e846c_arg0 {
    u8 padding_0[11121];
    u8 field_2b71;
};
struct Data_func_ov004_021ea278_arg0 {
    u8 padding_0[11121];
    u8 field_2b71;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s16 target_021a2b76;
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void DrawMenuRecordPage(struct Data_func_ov004_021e5d04_arg0 *, s16, u32);
void StartFadeAndSetCursor_021e6990(void *);
void DecrementCounter_021ea278(struct Data_func_ov004_021ea278_arg0 *);

void HandleMenuRecordPrevPage(struct Data_func_ov004_021e846c_arg0 *arg0, void *arg1) {
    s32 outgoing_0;
    s16 temp_r4;
    u8 temp_r5;

    temp_r5 = arg0->field_2b71;
    temp_r4 = target_021a2b76;
    if (temp_r5 != 0) {
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, outgoing_0);
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, &arg0->padding_0[0xFD0] + 0x22000, 0U, 1, outgoing_0);
        SetControlVisibility(((void *)arg0) + 0x23140, 0);
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x2B0] + 0x23000), 0);
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x420] + 0x23000), 0);
        outgoing_0 = 4;
        MoveWidgetToAbsolutePositionAlt((struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *) (&arg0->padding_0[0x4C] + 0x23C00), (s16) (0 - ((temp_r5 - 1) << 8)), 0, 0x14U, (u8) outgoing_0);
        DecrementCounter_021ea278((struct Data_func_ov004_021ea278_arg0 *) arg0);
        DrawMenuRecordPage((struct Data_func_ov004_021e5d04_arg0 *) arg0, temp_r4, (u32) arg0->field_2b71);
        StartFadeAndSetCursor_021e6990(arg0);
    }
}

