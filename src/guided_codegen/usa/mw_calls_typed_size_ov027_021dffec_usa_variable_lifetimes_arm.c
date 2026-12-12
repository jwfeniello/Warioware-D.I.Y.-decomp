/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleProfileTouchInput ov027_021dffec_usa_variable_lifetimes
#define gTouchInput target_020c97d8
#define _s32_div_f target_020b3f68
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_GetTouchPosition_arg0 {
    u8 padding_0[2068];
    u32 field_814;
};
struct Data_func_ov027_021dffec_arg0 {
    u8 padding_0[53640];
    u32 field_d188;
    u8 padding_d18c[8];
    u32 field_d194;
    u8 padding_d198[44];
    u32 field_d1c4;
};
struct Data_func_ov027_021dffec_arg1 {
    u8 padding_0[22];
    u16 field_16;
};
extern M2C_UNK target_0219f010;
extern struct Data_GetTouchPosition_arg0 gTouchInput;
s32 _s32_div_f(s32, s32);
u16 * GetTouchPosition(struct Data_GetTouchPosition_arg0 *);
void PlaySoundEffect(void *, s32);

void HandleProfileTouchInput(struct Data_func_ov027_021dffec_arg0 *arg0, struct Data_func_ov027_021dffec_arg1 *arg1) {
    s32 var_r4;
    s32 var_r1;
    s32 temp_r2;
    u32 temp_r3;
    u32 temp_r5;

    var_r4 = arg0->field_d194 + (M2C_FIELD(GetTouchPosition(&gTouchInput), u16 *, 2) - arg0->field_d188);
    if (var_r4 > 0xB2) {
        var_r4 = 0xB2;
    }
    if (var_r4 < 0x8E) {
        var_r4 = 0x8E;
    }
    arg1->field_16 = (u16) var_r4;
    temp_r5 = arg0->field_d1c4;
    arg0->field_d1c4 = (u32) _s32_div_f((0xB2 - var_r4) << 0xC, 0x24);
    if (var_r4 <= 0x8E) {
        arg0->field_d1c4 = 0x1000;
    }
    if (var_r4 >= 0xB2) {
        arg0->field_d1c4 = 0;
    }
    M2C_FIELD(&target_0219f010, s8 *, 0xEC) = (s8) ((s32) (arg0->field_d1c4 * 0x7F) >> 0xC);
    temp_r3 = arg0->field_d1c4;
    if (temp_r5 == temp_r3) {
        return;
    }
    var_r1 = 0;
    while (var_r1 < 0x18) {
        temp_r2 = var_r1 * 0xAA;
        if ((((s32) temp_r5 < temp_r2) && ((s32) temp_r3 >= temp_r2)) || (((s32) temp_r5 >= temp_r2) && ((s32) temp_r3 < temp_r2))) {
            PlaySoundEffect(&arg0->padding_0[0x154] + 0xD000, 0x3A);
            return;
        }
        var_r1 += 1;
    }
    return;
}
