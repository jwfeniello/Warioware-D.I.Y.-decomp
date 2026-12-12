/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleProfileSliderDrag ov027_021dfb58_usa_variable_lifetimes
#define gTouchInput target_020c97d8
#define _s32_div_f target_020b3f68
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Data_GetTouchPosition_arg0 {
    u8 padding_0[2068];
    u32 field_814;
};
struct Data_func_ov027_021dfb58_arg0 {
    u8 padding_0[53636];
    u32 field_d184;
    u8 padding_d188[4];
    u32 field_d18c;
    u8 padding_d190[48];
    u32 field_d1c0;
};
struct Data_func_ov027_021dfb58_arg1 {
    u8 padding_0[20];
    u16 field_14;
};

extern struct Data_GetTouchPosition_arg0 gTouchInput;
s32 _s32_div_f(s32, s32);
u16 * GetTouchPosition(struct Data_GetTouchPosition_arg0 *);
void PlaySoundEffect(void *, s32);

void HandleProfileSliderDrag(struct Data_func_ov027_021dfb58_arg0 *arg0, struct Data_func_ov027_021dfb58_arg1 *arg1) {
    s32 var_r1;
    s32 temp_r2;
    s32 var_r4;
    u32 temp_r3;
    u32 temp_r5;

    var_r4 = arg0->field_d18c + (*GetTouchPosition(&gTouchInput) - arg0->field_d184);
    if (var_r4 > 0xEE) {
        var_r4 = 0xEE;
    }
    if (var_r4 < 0xB2) {
        var_r4 = 0xB2;
    }
    arg1->field_14 = (u16) var_r4;
    temp_r5 = arg0->field_d1c0;
    arg0->field_d1c0 = (u32) _s32_div_f((var_r4 - 0xB2) << 0xC, 0x3C);
    if (var_r4 >= 0xEE) {
        arg0->field_d1c0 = 0x1000;
    }
    if (var_r4 <= 0xB2) {
        arg0->field_d1c0 = 0;
    }
    temp_r3 = arg0->field_d1c0;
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
