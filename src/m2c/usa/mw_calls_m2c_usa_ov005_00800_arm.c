/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferDigitEditCursor ov005_02202e78_usa_m2c
#define SetTransferRecordCount ov005_02202ec4_usa_m2c
#define UpdateTransferNumberWidgets target_02202f1c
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


 UpdateTransferNumberWidgets();

void SetTransferDigitEditCursor(void *arg0, s8 arg1, s8 arg2) {
    s32 var_r1;

    M2C_FIELD(arg0, s8 *, 0x28E40) = arg1;
    M2C_FIELD(arg0, s8 *, 0x28E41) = arg2;
    M2C_FIELD(arg0, s32 *, 0x28E44) = -1;
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x3734) << 0x1C) >> 0x1F) == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    UpdateTransferNumberWidgets(arg0, var_r1);
    M2C_FIELD(arg0, s8 *, 0x28E42) = 1;
}

void SetTransferRecordCount(void *arg0, s32 arg1) {
    s32 var_r1;
    s32 var_r1_2;

    var_r1 = arg1;
    if (var_r1 > 0x3E7) {
        var_r1 = 0x3E7;
    }
    if (var_r1 < 0) {
        var_r1 = 0;
    }
    M2C_FIELD(arg0, s32 *, 0x28E44) = var_r1;
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x3734) << 0x1C) >> 0x1F) == 0) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    UpdateTransferNumberWidgets(arg0, var_r1_2);
    M2C_FIELD(arg0, s8 *, 0x28E42) = 1;
}

