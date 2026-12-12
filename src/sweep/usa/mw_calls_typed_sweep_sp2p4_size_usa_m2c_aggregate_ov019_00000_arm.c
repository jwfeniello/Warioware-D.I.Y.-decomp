/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetEditorPreviewControls ov019_021e422c_usa_m2c_sweep_sp2p4_aggregate_s
#define SetControlVisibility target_0200ea20
#define RestartMicrogameRuntime target_01ff9d5c
#define PositionObjectSpriteOverlays target_02033068
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK RestartMicrogameRuntime();
M2C_UNK SetControlVisibility();
M2C_UNK PositionObjectSpriteOverlays();
extern M2C_UNK target_020bfc00;

void ResetEditorPreviewControls(void *arg0) {
    s32 var_r1;
    s32 var_r7;

    RestartMicrogameRuntime(arg0 + 0x2B99C);
    var_r7 = 0;
    do {
        PositionObjectSpriteOverlays((var_r7 * 0x118) + (arg0 + 0x5DB98));
        var_r7 += 1;
    } while (var_r7 < 0xF);
    SetControlVisibility(arg0 + 0x6D28, 0);
    if (M2C_FIELD(arg0, s32 *, 0x2B744) == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetControlVisibility(arg0 + 0x7BC8, var_r1);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    M2C_FIELD(arg0, Copy2 *, 0xec) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

