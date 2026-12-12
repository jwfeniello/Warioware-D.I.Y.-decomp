/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawThreeSpriteLabels ov006_021e1110_usa_m2c_sweep_sp2p4_frame_100_s
#define FormatRecordLabelText target_02042e48
#define DrawSpriteLabel_021e116c target_021e116c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

M2C_UNK FormatRecordLabelText();
void DrawSpriteLabel_021e116c();

void DrawThreeSpriteLabels(s32 arg0, M2C_UNK arg1) {
    struct {
        M2C_UNK sp0;
        u8 pad_4[252];
    } frame;

    s32 var_r4;

    var_r4 = 0;
    do {
        FormatRecordLabelText(&frame.sp0, arg1, var_r4);
        DrawSpriteLabel_021e116c(arg0, ((var_r4 + 3) * 0x170) + (arg0 + 0x30E8), &frame.sp0);
        var_r4 += 1;
    } while (var_r4 < 3);
}

