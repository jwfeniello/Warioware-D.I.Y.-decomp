/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteEditedTextToControl ov016_021e1220_usa_m2c_sweep_sp2p4_frame_4c
#define WriteEditedText_0203b3d0 target_0203b3d0
#define DrawTwoLineTextPreview target_020416b0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

M2C_UNK WriteEditedText_0203b3d0();
M2C_UNK DrawTwoLineTextPreview();

void WriteEditedTextToControl(s32 arg0) {
    struct {
        M2C_UNK sp0;
        u8 pad_4[72];
    } frame;

    WriteEditedText_0203b3d0(arg0 + 0xC6F4, &frame.sp0);
    DrawTwoLineTextPreview(arg0 + 0x94D8, &frame.sp0, 1);
}

