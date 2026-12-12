/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EditorAnimationButtonHandler_021f9f10 ov017_021f9f10_usa_point_update
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_SetAnimationActive_arg0 {
    u8 padding_0[44];
    u8 field_2c;
};
struct Data_SetAnimationCallback_arg0 {
    u8 padding_0[172];
    u32 field_ac;
    u32 field_b0;
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov017_021f9f10_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[147];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[64220];
    u32 field_fbd0;
};
typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02205524;
void SetAnimationActive();
void SetAnimationCallback();
void RestartControlAnimation();
void ActivateButtonAndPlaySound();

void EditorAnimationButtonHandler_021f9f10(struct Data_func_ov017_021f9f10_arg0 *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    u32 temp_r0;

    arg0->field_58 |= 0x80;
    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, (void *) arg1, 0U, 1, outgoing_0);
    SetAnimationCallback((struct Data_SetAnimationCallback_arg0 *) (&arg0->padding_59[0x2B] + 0xC00), 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_f4[0x1DC] + 0x3000), 0);
    arg0->field_fbd0 = -1U;
    RestartControlAnimation(&arg0->padding_0[0x38], 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_02205524, u32 *, 0x218);
        point.y = M2C_FIELD(&target_02205524, s32 *, 0x21C) - 0x70;
        *(struct Point *)&(arg0->field_ec) = point;
    }
}
