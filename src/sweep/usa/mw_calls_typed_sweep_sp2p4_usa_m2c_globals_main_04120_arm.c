/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FsSyncCall_b9f0 main_0209ba54_usa_m2c_globals_sweep_sp2p4_natural
#define FsSyncCall_ba88 main_0209bb10_usa_m2c_globals_sweep_sp2p4_natural
#define StoreIfNonNullAndReturn target_0209b674
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

extern M2C_UNK StoreIfNonNullAndReturn;
extern u32 target_020c7fb4[];
s32 target_0209b9f0();
s32 target_0209ba88();

s32 FsSyncCall_b9f0(M2C_UNK arg0) {
    s32 sp0;
    s32 temp_r0;

    temp_r0 = target_0209b9f0(arg0, &StoreIfNonNullAndReturn, &sp0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    ((M2C_UNK (*)()) *target_020c7fb4)();
    return sp0;
}

s32 FsSyncCall_ba88(s32 arg0, s32 arg1) {
    s32 sp0;
    s32 temp_r0;

    temp_r0 = target_0209ba88(arg0, arg1, &StoreIfNonNullAndReturn, &sp0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    ((M2C_UNK (*)()) *target_020c7fb4)();
    return sp0;
}

