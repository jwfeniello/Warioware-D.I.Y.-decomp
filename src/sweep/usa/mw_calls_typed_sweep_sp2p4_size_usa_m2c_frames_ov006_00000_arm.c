/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditedTextLabels ov006_021e03f4_usa_m2c_sweep_sp2p4_frame_14_s
#define WriteEditedText_0203b3d0 target_0203b3d0
#define DrawThreeSpriteLabels target_021e1110
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK WriteEditedText_0203b3d0();
M2C_UNK DrawThreeSpriteLabels();

void RefreshEditedTextLabels(void *arg0) {
    struct {
        M2C_UNK sp0;
        u8 pad_4[16];
    } frame;

    if (M2C_FIELD(arg0, s32 *, 0x11BE4) == 1) {
        M2C_FIELD(arg0, s8 *, 0x10B3A) = 1;
        WriteEditedText_0203b3d0(arg0 + 0x5514, &frame.sp0);
        M2C_FIELD(arg0, s8 *, 0x10B3A) = 0;
        DrawThreeSpriteLabels(arg0, &frame.sp0);
    }
}

