/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FsSyncCall_b9f0 main_0209ba54_usa_m2c_globals_sweep_sp2p4_natural
#define PM_SetBackLight main_0209bb10_usa_m2c_globals_sweep_sp2p4_natural
#define StoreIfNonNullAndReturn target_0209b674
#define PMi_SetLEDAsync target_0209b9f0
#define PM_SetBackLightAsync target_0209ba88
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

extern M2C_UNK StoreIfNonNullAndReturn;
extern u32 target_020c7fb4[];
s32 PMi_SetLEDAsync();
s32 PM_SetBackLightAsync();

s32 FsSyncCall_b9f0(M2C_UNK arg0) {
    s32 sp0;
    s32 temp_r0;

    temp_r0 = PMi_SetLEDAsync(arg0, &StoreIfNonNullAndReturn, &sp0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    ((M2C_UNK (*)()) *target_020c7fb4)();
    return sp0;
}

s32 PM_SetBackLight(s32 arg0, s32 arg1) {
    s32 sp0;
    s32 temp_r0;

    temp_r0 = PM_SetBackLightAsync(arg0, arg1, &StoreIfNonNullAndReturn, &sp0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    ((M2C_UNK (*)()) *target_020c7fb4)();
    return sp0;
}

