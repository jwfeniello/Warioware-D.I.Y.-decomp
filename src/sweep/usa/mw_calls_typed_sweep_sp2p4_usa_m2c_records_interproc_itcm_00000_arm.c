/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetCanvasPixel itcm_01ff8a38_usa_m2c_records_interproc_sweep_sp2p4_natural
#define GetTilePixelAddress target_020080c8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Data_GetCanvasPixel_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u8 padding_16[2];
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
};
struct Data_GetTilePixelAddress_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u8 padding_10[4];
    u16 field_14;
};
u8 * GetTilePixelAddress(struct Data_GetTilePixelAddress_arg0 *, s32, s32);

s32 GetCanvasPixel(struct Data_GetCanvasPixel_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 var_r0;
    u8 *temp_r0;
    u8 temp_r0_2;

    if (arg1 < (s32) arg0->field_18) {
        return 0;
    }
    if (arg1 >= (s32) arg0->field_1c) {
        return 0;
    }
    if (arg2 < (s32) arg0->field_20) {
        return 0;
    }
    if (arg2 >= (s32) arg0->field_24) {
        return 0;
    }
    temp_r0 = GetTilePixelAddress((struct Data_GetTilePixelAddress_arg0 *) arg0, arg1, arg2);
    if (arg0->field_14 == 0) {
        temp_r0_2 = *temp_r0;
        if (arg1 & 1) {
            var_r0 = (s32) temp_r0_2 >> 4;
        } else {
            var_r0 = temp_r0_2 & 0xF;
        }
        return var_r0;
    }
    return (s32) *temp_r0;
}

