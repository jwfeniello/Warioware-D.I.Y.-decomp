/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EditorShowControlButtonHandler_021f9fa8 ov017_021f9fa8_usa_point_update
#define SetAnimationCallback target_0200ee5c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_SetAnimationCallback_arg0 {
    u8 padding_0[172];
    u32 field_ac;
    u32 field_b0;
    u32 field_b4;
    u32 field_b8;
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
struct Data_func_ov017_021f9fa8_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[63539];
    u32 field_f88c;
    u32 field_f890;
};
typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02205524;
void SetAnimationCallback();
void ShowControlWithParams();
void ActivateButtonAndPlaySound();

void EditorShowControlButtonHandler_021f9fa8(struct Data_func_ov017_021f9fa8_arg0 *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    u32 temp_r1;

    arg0->field_58 |= 0x80;
    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, (void *) arg1, 0U, 1, outgoing_0);
    SetAnimationCallback((struct Data_SetAnimationCallback_arg0 *) (&arg0->padding_59[0xAB7] + 0x9000), 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    outgoing_0 = 1;
    ShowControlWithParams((struct Data_ShowControlWithParams_arg0 *) (&arg0->padding_59[0x37F] + 0xF400), 2, 0x10, 1, (u8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_02205524, u32 *, 0x210);
        point.y = M2C_FIELD(&target_02205524, s32 *, 0x214) - 0x70;
        *(struct Point *)&(arg0->field_f88c) = point;
    }
}
