/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetLayerBlendAlpha ov021_021ed220_usa_context
#define SetStageLayerBlendLevel ov021_021ed250_usa_context
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_020c94f4;

void SetLayerBlendAlpha(s32 arg0, s32 arg1) {
    s32 temp_r2;
    s32 var_r1;

    var_r1 = arg1;
    if (var_r1 < 6) {
        var_r1 = 6;
    }
    if (var_r1 > 0x10) {
        var_r1 = 0x10;
    }
    temp_r2 = 0x10 - var_r1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x124) = var_r1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x128) = temp_r2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x24C) = var_r1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x250) = temp_r2;
}

void SetStageLayerBlendLevel(s32 arg0, s32 arg1) {
    s32 var_r1;

    var_r1 = arg1;
    if (var_r1 > 0) {
        var_r1 = 0;
    }
    if (var_r1 < -0x10) {
        var_r1 = -0x10;
    }
    M2C_FIELD(&target_020c94f4, s32 *, 0x118) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x11C) = 0x14;
    M2C_FIELD(&target_020c94f4, s32 *, 0x12C) = var_r1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x240) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x244) = 0x14;
    M2C_FIELD(&target_020c94f4, s32 *, 0x254) = var_r1;
}

