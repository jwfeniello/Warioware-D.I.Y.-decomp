/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeEntryListWithCallbacks target_0204f7b8
#define GetField00 target_0204f800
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


 FreeEntryListWithCallbacks();
 target_0206c62c();
 target_0206c644();
extern s32 target_02054e28();
extern s32 target_02055e04();
extern s32 target_02055e84();
s32 GetField00();
s32 target_02056340();
s32 target_0205638c();
s32 target_0205640c();
void * target_02053db0();

u16 main_02054b48_usa_m2c(void) {
    void *temp_r0;

    temp_r0 = target_02053db0();
    if (M2C_FIELD(temp_r0, s32 *, 0xC) != 0) {
        return M2C_FIELD(temp_r0, u16 *, 0x38);
    }
    return 0U;
}

s32 main_02054b08_usa_m2c(void) {
    void *temp_r0;

    temp_r0 = target_02053db0();
    if (M2C_FIELD(temp_r0, s32 *, 0xC) == 0) {
        return 3;
    }
    target_0206c62c(M2C_FIELD(temp_r0, s32 *, 0));
    FreeEntryListWithCallbacks(M2C_FIELD(temp_r0, s32 *, 8));
    FreeEntryListWithCallbacks(M2C_FIELD(temp_r0, s32 *, 4));
    M2C_FIELD(temp_r0, s32 *, 0xC) = 0;
    return 0;
}

s32 main_02054ae0_usa_m2c(void) {
    void *temp_r0;

    temp_r0 = target_02053db0();
    if (M2C_FIELD(temp_r0, s32 *, 0xC) == 0) {
        return 3;
    }
    target_0206c644(M2C_FIELD(temp_r0, s32 *, 0));
    return 0;
}

s32 main_02054d1c_usa_m2c(void) {
    void *temp_r0;

    temp_r0 = target_02053db0();
    if (M2C_FIELD(temp_r0, s32 *, 0xC) == 0) {
        return 1;
    }
    if (GetField00(M2C_FIELD(temp_r0, s32 *, 8)) == 0) {
        return 1;
    }
    return 0;
}

s32 main_02055e04_usa_m2c(u8 *arg0, M2C_UNK *arg1, M2C_UNK *arg2) {
    if ((target_02056340(arg0, 0x3C) == 0) || (target_0205638c(arg0, arg1) == 0) || (target_02056340(arg0, 0x3A) == 0) || (target_0205638c(arg0, arg2) == 0) || (target_02056340(arg0, 0x3E) == 0)) {
        return 0;
    }
    return 1;
}

s32 main_02055e84_usa_m2c(u8 *arg0, M2C_UNK *arg1, M2C_UNK *arg2) {
    if ((target_02056340(arg0, 0x3C) == 0) || (target_02056340(arg0, 0x2F) == 0) || (target_0205638c(arg0, arg1) == 0) || (target_02056340(arg0, 0x3A) == 0) || (target_0205638c(arg0, arg2) == 0) || (target_02056340(arg0, 0x3E) == 0)) {
        return 0;
    }
    return 1;
}

s32 main_02055fc0_usa_m2c(u8 *arg0, M2C_UNK *arg1, M2C_UNK *arg2, u16 *arg3) {
    s32 temp_r0;
    s32 var_ip;
    u16 temp_r3;

    temp_r0 = target_02054e28(arg3);
    var_ip = 0;
    if (temp_r0 > 0) {
loop_2:
        temp_r3 = arg3[var_ip];
        if ((u32) temp_r3 < 0x20U) {
            if ((temp_r3 != 9) && (temp_r3 != 0xA) && (temp_r3 != 0xD)) {
                return 0;
            }
            goto block_14;
        }
        if (((u32) temp_r3 > 0xD7FFU) && ((u32) temp_r3 < 0xE000U)) {
            return 0;
        }
        if ((u32) temp_r3 > 0xFFFDU) {
            return 0;
        }
block_14:
        var_ip += 1;
        if (var_ip >= temp_r0) {
            goto block_15;
        }
        goto loop_2;
    }
block_15:
    if ((target_02055e04(arg0, arg1, arg2) == 0) || (target_0205640c(arg0, arg3) == 0) || (target_02055e84(arg0, arg1, arg2) == 0)) {
        return 0;
    }
    return 1;
}

