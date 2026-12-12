/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSaveDayAndMacCheck main_0202b1b0_usa_m2c_sweep_sp2p4_natural_s
#define GetCurrentDayNumber target_0202d37c
#define SaveMatchesMacAddress target_02028870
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s32 SaveMatchesMacAddress();
u32 GetCurrentDayNumber();

void UpdateSaveDayAndMacCheck(void *arg0) {
    s32 var_r2_2;
    s8 var_r2;
    s8 var_r5;
    u16 temp_r5;
    u16 temp_r6;
    void *temp_r0;

    M2C_FIELD(arg0, s8 *, 0x28B08) = 0;
    temp_r5 = M2C_FIELD(arg0, u16 *, 0x26);
    if (GetCurrentDayNumber() < (u32) temp_r5) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    M2C_FIELD(arg0, s8 *, 0x28B28) = var_r2;
    var_r5 = 0;
    if (SaveMatchesMacAddress(arg0) == 0) {
        temp_r6 = M2C_FIELD(arg0, u16 *, 0x26);
        if (GetCurrentDayNumber() > (u32) temp_r6) {
            var_r5 = 1;
        }
    }
    var_r2_2 = 0;
    M2C_FIELD(arg0, s8 *, 0x28B29) = var_r5;
    M2C_FIELD(arg0, s32 *, 0x28B2C) = 0;
    do {
        temp_r0 = arg0 + (var_r2_2 * 4);
        M2C_FIELD(temp_r0, s32 *, 0x28B30) = 0;
        M2C_FIELD(temp_r0, s32 *, 0x28B3C) = 0;
        var_r2_2 += 1;
        M2C_FIELD(temp_r0, s32 *, 0x28B48) = 0;
    } while (var_r2_2 < 3);
    M2C_FIELD(arg0, s32 *, 0x28B54) = 0;
}

