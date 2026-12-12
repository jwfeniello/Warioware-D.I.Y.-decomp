/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeEntryListWithCallbacks target_0204f7b8
#define memcmp target_020a8d1c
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
 target_020736bc();
 target_020736fc();
 target_0207432c();
 target_02074458();
 target_020744c4();
 target_02074e18();
 target_020750d8();
extern M2C_UNK target_020c7020;
extern s32 target_02074f50();
extern s32 target_02074f7c();
extern s32 target_02075000();
extern s32 target_02075148();
s32 target_02073920();
s32 target_02073f78();
s32 target_02074050();
s32 memcmp();

void main_0207446c_usa_m2c(void *arg0) {
    s32 sp0;
    s32 var_r5;

    var_r5 = M2C_FIELD(arg0, s32 *, 0x7D8);
    if (var_r5 == 0) {
        return;
    }
    sp0 = var_r5;
    if (var_r5 != 0) {
        do {
            var_r5 = target_02073920(var_r5);
            target_020736fc(&sp0);
            sp0 = var_r5;
        } while (var_r5 != 0);
    }
    M2C_FIELD(arg0, s32 *, 0x7D8) = 0;
}

void main_02074314_usa_m2c(s32 arg0) {
    target_02074458(arg0 + 0x4C);
}

void main_02074e7c_usa_m2c(void *arg0) {
    target_02074e18();
    target_020744c4(arg0);
    target_020736bc(arg0);
    if (M2C_FIELD(arg0, s32 *, 4) != 0) {
        FreeEntryListWithCallbacks();
    }
    M2C_FIELD(arg0, s32 *, 4) = 0;
}

s32 main_02075420_usa_m2c(void *arg0, u8 *arg1, s32 arg2) {
    s32 sp8;
    u16 sp4;
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r7;
    u8 temp_r8;

    if (arg2 < 1) {
        return 0;
    }
    temp_r8 = *arg1;
    temp_r0 = target_02074f50(temp_r8);
    if (arg2 < temp_r0) {
        return 0;
    }
    if ((temp_r8 & 0x40) && (target_02075000(arg0, arg1 + temp_r0, arg2 - temp_r0) == 0)) {
        return 0;
    }
    if ((temp_r8 & 0x80) && (target_02074f7c(arg1 + temp_r0, arg2 - temp_r0) == 0)) {
        return 0;
    }
    if (memcmp(arg1 + 1, &target_020c7020, 4) == 0) {
        return -1;
    }
    target_020750d8(arg0, arg1, arg2, &sp8, &sp4);
    temp_r7 = target_02073f78(arg0, sp8, sp4);
    if (target_02074050() != 0) {
        return -2;
    }
    temp_r4 = target_02075148(arg0, temp_r7, arg1, arg2, 1);
    target_0207432c(arg0, temp_r7);
    return temp_r4;
}

