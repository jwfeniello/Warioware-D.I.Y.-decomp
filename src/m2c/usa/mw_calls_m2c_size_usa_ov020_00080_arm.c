/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPresetRoundEntryC ov020_021e62c4_usa_m2c
#define LoadPresetRoundEntryA ov020_021e5b2c_usa_m2c
#define AdvanceRoundSpeedCounter ov020_021e57ac_usa_m2c
#define LoadPresetRoundEntryB ov020_021e5ef8_usa_m2c
#define LoadIntroductoryRoundEntry ov020_021e53e0_usa_m2c
#define ClampInt_021e4fac target_021e4fac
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


 ClampInt_021e4fac();
extern s32 target_020c0b70;

void LoadPresetRoundEntryC(void *arg0, u32 arg1, s32 arg2, u32 arg3, u32 arg4) {
    if ((arg1 != 0) && (arg3 == 0)) {
        if (arg4 == 1) {
            target_020c0b70 += 0xA;
        } else {
            target_020c0b70 += 0x18;
        }
    } else {
        if ((arg3 != 4) && (arg3 != 8)) {
            goto block_11;
        }
        if (arg4 <= 1U) {
            M2C_FIELD(arg0, s8 *, 4) = 1;
            target_020c0b70 += 0xA;
        } else {
block_11:
            if (arg3 == (arg2 - 1)) {
                M2C_FIELD(arg0, s8 *, 5) = 1;
                target_020c0b70 -= 0x14;
            } else if ((s32) arg4 >= 2) {
                target_020c0b70 += 4;
            }
        }
    }
    ClampInt_021e4fac(&target_020c0b70, 0x78, 0xF0);
}

void LoadPresetRoundEntryA(void *arg0, u32 arg1, s32 arg2, u32 arg3, u32 arg4) {
    if ((arg1 != 0) && (arg3 == 0)) {
        if (arg4 == 1) {
            target_020c0b70 += 0xA;
        } else {
            target_020c0b70 += 0x18;
        }
    } else {
        if ((arg3 != 4) && (arg3 != 8)) {
            goto block_11;
        }
        if (arg4 <= 1U) {
            M2C_FIELD(arg0, s8 *, 4) = 1;
            target_020c0b70 += 0xA;
        } else {
block_11:
            if (arg3 == (arg2 - 1)) {
                M2C_FIELD(arg0, s8 *, 5) = 1;
                target_020c0b70 -= 0x14;
            } else if ((s32) arg4 >= 2) {
                target_020c0b70 += 4;
            }
        }
    }
    ClampInt_021e4fac(&target_020c0b70, 0x78, 0xF0);
}

void AdvanceRoundSpeedCounter(void *arg0, u32 arg1, s32 arg2, u32 arg3, s32 arg4) {
    if ((arg1 != 0) && (arg3 == 0)) {
        if ((s32) target_020c0b70 < 0xF0) {
            M2C_FIELD(arg0, s8 *, 4) = 1;
        }
        if ((u32) (arg4 - 1) <= 1U) {
            target_020c0b70 += 0x14;
        } else {
            target_020c0b70 += 0x1E;
        }
    } else if (arg3 == (arg2 - 1)) {
        M2C_FIELD(arg0, s8 *, 5) = 1;
    }
    ClampInt_021e4fac(&target_020c0b70, 0x78, 0xF0);
}

void LoadPresetRoundEntryB(void *arg0, u32 arg1, s32 arg2, u32 arg3, u32 arg4) {
    if ((arg1 != 0) && (arg3 == 0)) {
        if (arg4 == 1) {
            target_020c0b70 += 0xA;
        } else {
            target_020c0b70 += 0x18;
        }
    } else {
        if ((arg3 != 4) && (arg3 != 8)) {
            goto block_11;
        }
        if (arg4 <= 1U) {
            M2C_FIELD(arg0, s8 *, 4) = 1;
            target_020c0b70 += 0xA;
        } else {
block_11:
            if (arg3 == (arg2 - 1)) {
                M2C_FIELD(arg0, s8 *, 5) = 1;
                target_020c0b70 -= 0x14;
            } else if ((s32) arg4 >= 2) {
                target_020c0b70 += 4;
            }
        }
    }
    ClampInt_021e4fac(&target_020c0b70, 0x78, 0xF0);
}

void LoadIntroductoryRoundEntry(void *arg0, u32 arg1, s32 arg2, u32 arg3, u32 arg4) {
    if ((arg1 != 0) && (arg3 == 0)) {
        if (arg4 == 1) {
            target_020c0b70 += 0xA;
        } else {
            target_020c0b70 += 0x18;
        }
    } else {
        if ((arg3 != 4) && (arg3 != 7)) {
            goto block_11;
        }
        if (arg4 <= 1U) {
            M2C_FIELD(arg0, s8 *, 4) = 1;
            target_020c0b70 += 0xA;
        } else {
block_11:
            if (arg3 == (arg2 - 1)) {
                M2C_FIELD(arg0, s8 *, 5) = 1;
                target_020c0b70 -= 0x14;
            } else if ((s32) arg4 >= 2) {
                target_020c0b70 += 4;
            }
        }
    }
    ClampInt_021e4fac(&target_020c0b70, 0x78, 0xF0);
}

