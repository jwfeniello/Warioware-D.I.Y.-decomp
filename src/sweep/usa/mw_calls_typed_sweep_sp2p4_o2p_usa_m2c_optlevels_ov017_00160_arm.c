/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowGraphicsMainModeControls ov017_021ef5c4_usa_m2c_sweep_sp2p4_natural_o2p
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define SelectNodeEntry target_02011cc8
#define RefreshGraphicsCanvasControls target_021ef030
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK SetControlVisibility();
M2C_UNK SetEntryAnimation();
M2C_UNK SelectNodeEntry();
extern s16 target_021a2b78;
extern s32 RefreshGraphicsCanvasControls();

void ShowGraphicsMainModeControls(void *arg0) {
    s32 var_r2;

    RefreshGraphicsCanvasControls();
    M2C_FIELD(arg0, u8 *, 0x90C4) = (u8) (M2C_FIELD(arg0, u8 *, 0x90C4) & ~1);
    M2C_FIELD(arg0, u8 *, 0x93A4) = (u8) ((M2C_FIELD(arg0, u8 *, 0x93A4) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0xAD84) = (u8) ((M2C_FIELD(arg0, u8 *, 0xAD84) & ~1) | (M2C_FIELD(arg0, u8 *, 0x1CD9D) & 1));
    M2C_FIELD(arg0, u8 *, 0xAAA4) = (u8) ((M2C_FIELD(arg0, u8 *, 0xAAA4) & ~1) | (M2C_FIELD(arg0, u8 *, 0x1CD9D) & 1));
    M2C_FIELD(arg0, u8 *, 0xAC14) = (u8) ((M2C_FIELD(arg0, u8 *, 0xAC14) & ~1) | (M2C_FIELD(arg0, u8 *, 0x1CD9D) & 1));
    M2C_FIELD(arg0, u8 *, 0xAEF4) = (u8) ((M2C_FIELD(arg0, u8 *, 0xAEF4) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0xB064) = (u8) (M2C_FIELD(arg0, u8 *, 0xB064) & ~1);
    if (M2C_FIELD(arg0, u8 *, 0x1CD9D) == 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    M2C_FIELD(arg0, u8 *, 0xB1D4) = (u8) ((M2C_FIELD(arg0, u8 *, 0xB1D4) & ~1) | (var_r2 & 1));
    M2C_FIELD(arg0, u8 *, 0x3558) = (u8) ((M2C_FIELD(arg0, u8 *, 0x3558) & ~1) | (M2C_FIELD(arg0, u8 *, 0x1CD9D) & 1));
    M2C_FIELD(arg0, u8 *, 0x30FC) = (u8) ((M2C_FIELD(arg0, u8 *, 0x30FC) & ~1) | (M2C_FIELD(arg0, u8 *, 0x1CD9D) & 1));
    M2C_FIELD(arg0, u8 *, 0x36CC) = (u8) ((M2C_FIELD(arg0, u8 *, 0x36CC) & ~1) | (M2C_FIELD(arg0, u8 *, 0x1CD9D) & 1));
    SetControlVisibility((s32) (arg0 + 0xBD28), 0);
    SelectNodeEntry(arg0 + 0x654C, target_021a2b78);
    SetControlVisibility((s32) (arg0 + 0x1C380), 1);
    SetEntryAnimation(arg0 + 0xE2C8, 0, M2C_FIELD(arg0, u8 *, 0x1CD9D));
    SetControlVisibility((s32) (arg0 + 0xE2C8), 1);
    SetControlVisibility((s32) (arg0 + 0xE158), 0);
    SetControlVisibility((s32) (arg0 + 0xEF20), 0);
}

