/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorScrollArrows ov019_02204ce8_usa_point_update
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

struct Data_SetEntryAnimation_arg0_fielde4 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[220];
    struct Data_SetEntryAnimation_arg0_fielde4 * field_e4;
    u8 padding_e8[12];
    u32 field_f4;
    u8 padding_f8[72];
    s16 field_140;
    u8 padding_142[44];
    s16 field_16e;
};
struct Data_func_ov019_02204ce8_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[72035];
    u32 field_119bc;
    u8 padding_119c0[580];
    u32 field_11c04;
    u8 padding_11c08[212];
    u32 field_11cdc;
    u32 field_11ce0;
    u8 padding_11ce4[2328];
    u32 field_125fc;
    u8 padding_12600[220];
    u32 field_126dc;
    u8 padding_126e0[12];
    u32 field_126ec;
    u8 padding_126f0[72];
    s16 field_12738;
    u8 padding_1273a[44];
    s16 field_12766;
    u8 padding_12768[3532];
    u32 field_13534;
    u8 padding_13538[220];
    u32 field_13614;
    u8 padding_13618[12];
    u32 field_13624;
    u8 padding_13628[72];
    s16 field_13670;
    u8 padding_13672[44];
    s16 field_1369e;
    u8 padding_136a0[1844];
    u32 field_13dd4;
    u8 padding_13dd8[220];
    u32 field_13eb4;
    u8 padding_13eb8[12];
    u32 field_13ec4;
    u8 padding_13ec8[72];
    s16 field_13f10;
    u8 padding_13f12[44];
    s16 field_13f3e;
    u8 padding_13f40[96544];
    u32 field_2b860;
    u32 field_2b864;
    u32 field_2b868;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_0220b5e0;
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);

void RefreshEditorScrollArrows(struct Data_func_ov019_02204ce8_arg0 *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r5;
    s32 var_r2;
    s32 var_r2_2;
    u32 temp_r1;

    arg0->field_58 &= ~0x80;
    temp_r5 = arg0->field_2b860 - (arg0->field_2b864 + arg0->field_2b868);
    if (temp_r5 >= 1) {
        var_r2 = 0;
    } else {
        var_r2 = 2;
    }
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *) (&arg0->padding_59[0x4D7] + 0x13000), 0, var_r2);
    if (temp_r5 >= 1) {
        var_r2_2 = 0;
    } else {
        var_r2_2 = 2;
    }
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *) (&arg0->padding_59[0xD77] + 0x13000), 0, var_r2_2);
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *) (&arg0->padding_59[0x19F] + 0x12400), 0, 0);
    arg0->field_119bc = 1;
    arg0->field_11c04 = 1;
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_0220b5e0, u32 *, 0xC8);
        point.y = VOL_FIELD(&target_0220b5e0, s32 *, 0xCC) - 0x70;
        *(struct Point *)&(arg0->field_11cdc) = point;
    }
}
