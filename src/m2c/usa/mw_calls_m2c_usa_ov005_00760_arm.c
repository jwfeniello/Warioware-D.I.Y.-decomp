/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferPromptEnabled ov005_02201bec_usa_m2c
#define SetTransferSlotEnabled ov005_0220185c_usa_m2c
#define RequestTransferPreviewRefresh ov005_022022b0_usa_m2c
#define ShowTransferSelectionMarker ov005_02201c10_usa_m2c
#define NormalizeTransferMode ov005_0220247c_usa_m2c
#define IsTransferIdleFlagClear ov005_0220286c_usa_m2c
#define IsTransferIdleFlagSet ov005_022028b8_usa_m2c
#define SetSpriteAnimationIndex target_0200aa2c
#define SeekKeyframeToEnd target_0200d3d8
#define SetControlVisibility target_0200ea20
#define CancelPendingSaveOperation target_0202c010
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 SetSpriteAnimationIndex();
 SeekKeyframeToEnd();
 SetControlVisibility();
 CancelPendingSaveOperation();
extern M2C_UNK target_021a2d24;

void SetTransferPromptEnabled(void *arg0, s32 arg1, s8 arg2) {
    M2C_FIELD(arg0, u8 *, 0x2808) = (u8) ((M2C_FIELD(arg0, u8 *, 0x2808) & ~1) | (arg1 & 1));
    if (arg1 != 0) {
        M2C_FIELD(arg0, s8 *, 0x25F6) = arg2;
    }
}

void SetTransferSlotEnabled(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_ip;

    temp_ip = (arg1 * 0x170) + (arg0 + 0x4ADC);
    M2C_FIELD(temp_ip, u8 *, 0x2C) = (u8) ((M2C_FIELD(temp_ip, u8 *, 0x2C) & ~1) | (arg2 & 1));
    if (arg3 == 0) {
        return;
    }
    SeekKeyframeToEnd(temp_ip + 0x24);
}

void RequestTransferPreviewRefresh(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x28E12) = 1;
    M2C_FIELD(arg0, s32 *, 0x28E20) = 3;
    if (M2C_FIELD(arg0, u8 *, 0x28E10) == 0) {
        return;
    }
    CancelPendingSaveOperation(&target_021a2d24);
}

void ShowTransferSelectionMarker(s32 arg0, s32 arg1, void *arg2, s32 arg3) {
    s16 var_r1;
    s32 temp_r4;

    temp_r4 = (arg1 * 0x170) + (arg0 + 0x27A70);
    SetControlVisibility(temp_r4, 1);
    M2C_FIELD(temp_r4, s16 *, 0x14) = (s16) ((M2C_FIELD(arg2, s16 *, 0x14) + M2C_FIELD(arg2, u16 *, 0x1A)) - 1);
    M2C_FIELD(temp_r4, s16 *, 0x16) = (s16) ((M2C_FIELD(arg2, s16 *, 0x16) - M2C_FIELD(arg2, u16 *, 0x1C)) + 6);
    if (arg3 != 0) {
        var_r1 = 0xA9;
    } else {
        var_r1 = 0xA8;
    }
    SetSpriteAnimationIndex(temp_r4 + 0xC8, var_r1);
}

s32 NormalizeTransferMode(s32 arg0) {
    s32 var_r1;

    var_r1 = 0;
    switch (arg0) {
    case 0:
        break;
    case 2:
        var_r1 = 2;
        break;
    case 1:
        var_r1 = 1;
        break;
    }
    return var_r1;
}

s32 IsTransferIdleFlagClear(void *arg0) {
    if ((M2C_FIELD(arg0, s32 *, 0x2886C) == 0) && (((u32) (M2C_FIELD(arg0, u8 *, 0x287C0) << 0x1C) >> 0x1F) == 0)) {
        return 1;
    }
    return 0;
}

s32 IsTransferIdleFlagSet(void *arg0) {
    if ((M2C_FIELD(arg0, s32 *, 0x2886C) == 0) && (((u32) (M2C_FIELD(arg0, u8 *, 0x287C0) << 0x1C) >> 0x1F) != 0)) {
        return 1;
    }
    return 0;
}

