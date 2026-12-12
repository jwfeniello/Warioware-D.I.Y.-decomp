/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleTransferModeWithTransition ov005_021fd1e0_usa_call_args
#define NormalizeTransferMode target_0220247c
#define ActivateButtonAndPlaySound target_02037bd4
#define ToggleTransferPanelLayout target_021fd248
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Data_func_ov005_021fd1e0_arg0_field22e88 {
    u8 padding_0[22];
    u16 field_16;
    u8 padding_18[164];
    u8 field_bc;
};
struct Data_func_ov005_021fd1e0_arg0 {
    u8 padding_0[9556];
    u32 field_2554;
    u8 padding_2558[83];
    u8 field_25ab;
    u8 padding_25ac[32];
    u32 field_25cc;
    u8 padding_25d0[39];
    u8 field_25f7;
    u8 padding_25f8[132492];
    u32 field_22b84;
    u8 padding_22b88[76];
    u32 field_22bd4;
    u8 padding_22bd8[96];
    u32 field_22c38;
    u32 field_22c3c;
    u8 padding_22c40[80];
    u32 field_22c90;
    u32 field_22c94;
    u8 padding_22c98[168];
    u32 field_22d40;
    u32 field_22d44;
    u8 padding_22d48[96];
    u32 field_22da8;
    u8 padding_22dac[220];
    struct Data_func_ov005_021fd1e0_arg0_field22e88 * field_22e88;
    u8 padding_22e8c[4];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[24441];
    u8 field_28e11;
    u8 padding_28e12[26];
    u32 field_28e2c;
    u8 padding_28e30[12];
    u32 field_28e3c;
};
struct Data_func_ov005_021fd248_arg0_field22e88 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[8];
    u8 field_20;
    u8 field_21;
    u8 padding_22[154];
    u8 field_bc;
};
struct Data_func_ov005_021fd248_arg0 {
    u8 padding_0[9556];
    u32 field_2554;
    u8 padding_2558[83];
    u8 field_25ab;
    u8 padding_25ac[75];
    u8 field_25f7;
    u8 padding_25f8[132492];
    u32 field_22b84;
    u8 padding_22b88[76];
    u32 field_22bd4;
    u8 padding_22bd8[24];
    u16 field_22bf0;
    u16 field_22bf2;
    u8 padding_22bf4[8];
    u8 field_22bfc;
    u8 field_22bfd;
    u8 padding_22bfe[22];
    s16 field_22c14;
    u8 padding_22c16[2];
    s16 field_22c18;
    u8 padding_22c1a[2];
    u8 field_22c1c;
    u8 padding_22c1d[7];
    u32 field_22c24;
    u8 padding_22c28[12];
    u32 field_22c34;
    u32 field_22c38;
    u32 field_22c3c;
    u8 padding_22c40[64];
    u32 field_22c80;
    s32 field_22c84;
    u32 field_22c88;
    s32 field_22c8c;
    u32 field_22c90;
    s32 field_22c94;
    u8 padding_22c98[28];
    u32 field_22cb4;
    u8 padding_22cb8[4];
    u32 field_22cbc;
    u8 padding_22cc0[88];
    u32 field_22d18;
    u32 field_22d1c;
    u8 padding_22d20[32];
    u32 field_22d40;
    u32 field_22d44;
    u8 padding_22d48[89];
    u8 field_22da1;
    u8 field_22da2;
    u8 padding_22da3[1];
    u32 field_22da4;
    u32 field_22da8;
    u8 field_22dac;
    u8 field_22dad;
    u8 field_22dae;
    u8 field_22daf;
    u8 padding_22db0[76];
    u32 field_22dfc;
    u32 field_22e00;
    u32 field_22e04;
    u32 field_22e08;
    u32 field_22e0c;
    u8 padding_22e10[96];
    u32 field_22e70;
    u32 field_22e74;
    u32 field_22e78;
    u32 field_22e7c;
    u32 field_22e80;
    u32 field_22e84;
    struct Data_func_ov005_021fd248_arg0_field22e88 * field_22e88;
    u8 padding_22e8c[4];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[24440];
    u8 field_28e10;
    u8 field_28e11;
    u8 field_28e12;
    u8 padding_28e13[13];
    u32 field_28e20;
    u8 padding_28e24[8];
    u32 field_28e2c;
    u8 padding_28e30[12];
    u32 field_28e3c;
};

s32 NormalizeTransferMode(s32);
void ActivateButtonAndPlaySound(void *, u32 *, u8, s32, s32);
void ToggleTransferPanelLayout(struct Data_func_ov005_021fd248_arg0 *, int);

void ToggleTransferModeWithTransition(struct Data_func_ov005_021fd1e0_arg0 *arg0, u32 *arg1) {
    s32 outgoing_0;
    s32 var_r3;
    u8 var_r1;

    if (arg0->field_25f7 != 0) {
        var_r3 = 3;
    } else {
        var_r3 = 1;
    }
    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, arg1, 0U, var_r3, outgoing_0);
    if (arg0->field_25f7 == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    arg0->field_25f7 = var_r1;
    NormalizeTransferMode((s32) arg0->field_25cc);
    ToggleTransferPanelLayout((struct Data_func_ov005_021fd248_arg0 *) arg0, 0);
}
