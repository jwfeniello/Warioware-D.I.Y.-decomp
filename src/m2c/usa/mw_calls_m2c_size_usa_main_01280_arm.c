/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSaveGroupEntryValue main_0202a350_usa_m2c
#define UpdateTileCellData main_02028b90_usa_m2c
#define GetSaveGroupEntry target_0202a448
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


u16 GetSaveGroupEntry();

u16 GetSaveGroupEntryValue(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u16 var_ip;

    var_ip = 0;
    switch (arg2) {
    case 10:
        var_ip = M2C_FIELD((arg0 + (arg1 * 4) + (arg3 * 2)), u16 *, 0x6D4);
        break;
    case 0:
        var_ip = M2C_FIELD(((arg1 * 0xB6) + arg0 + (arg3 * 2)), u16 *, 0x6E0);
        break;
    case 3:
        var_ip = M2C_FIELD(((arg1 * 6) + arg0 + (arg3 * 2)), u16 *, 0x93E);
        break;
    case 6:
        var_ip = GetSaveGroupEntry(arg0, arg1, arg3);
        break;
    }
    return var_ip;
}

void UpdateTileCellData(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_lr;
    s32 var_r3;

    if (arg1 == 0) {
        M2C_FIELD((arg0 + (arg2 * 2)), s16 *, 0xAB4) = 0;
    }
    if (arg1 == 0) {
        M2C_FIELD((arg0 + (arg2 * 2)), s16 *, 0xC1E) = 0;
    }
    if (arg1 == 0) {
        M2C_FIELD((arg0 + (arg2 * 2)), s16 *, 0xD88) = 0;
    }
    if (arg1 == 0) {
        M2C_FIELD((arg0 + (arg2 * 2)), s16 *, 0xEF2) = 0;
    }
    var_lr = 0;
    do {
        if (arg1 == 0) {
            M2C_FIELD(((arg2 * 0x18) + arg0 + (var_lr * 2)), s16 *, 0x105C) = 0;
        }
        var_lr += 1;
    } while (var_lr < 0xC);
    if (arg1 == 0) {
        M2C_FIELD((arg0 + (arg2 * 2)), s16 *, 0x2154) = 0;
    }
    if (arg1 == 0) {
        M2C_FIELD((arg0 + (arg2 * 2)), s16 *, 0x22BE) = 0;
    }
    var_r3 = 0;
    do {
        if (arg1 == 0) {
            M2C_FIELD(((arg2 * 6) + arg0 + (var_r3 * 2)), s16 *, 0x2428) = 0;
        }
        var_r3 += 1;
    } while (var_r3 < 3);
}

