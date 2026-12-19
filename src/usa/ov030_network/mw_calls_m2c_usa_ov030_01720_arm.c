/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define sakeShutdown target_02076534
#define OS_SNPrintf target_02092cfc
#define OS_SendMessage target_0209397c
#define MI_CpuFill8 target_0209561c
#define Strlen_020a6724 target_020a6724
#define STD_CompareNString target_020a6778
#define StringToInt target_02248ab4
#define IntToString target_02248b4c
#define Gdb_Printf target_0224b108
#define str_Nitro_WiFi_SDK_d_d_022520f0 target_022520f0
#define str_not_initialized target_02252310
#define DWCi_IsError target_02215b50
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 sakeShutdown();
 OS_SNPrintf();
 OS_SendMessage();
 OS_LockMutex();
 OS_UnlockMutex();
 MI_CpuFill8();
 Strlen_020a6724();
 STD_CompareNString();
 target_02222774();
 target_022472b8();
 StringToInt();
 IntToString();
 target_02249968();
 target_0224a5cc();
 target_0224a5e0();
 Gdb_Printf();
 target_0224b220();
extern M2C_UNK str_Nitro_WiFi_SDK_d_d_022520f0;
extern M2C_UNK str_not_initialized;
extern M2C_UNK target_02256880;
extern M2C_UNK target_02256898;
extern s32 target_022566b0;
extern s32 target_022566b8;
extern s32 target_0225687c;
extern s32 target_022568b0;
s32 DWCi_IsError();
s32 target_02246b44();

void ov030_0224a668_usa_m2c(void) {
    OS_LockMutex(&target_02256880);
    target_0225687c = 0;
    OS_UnlockMutex(&target_02256880);
}

void ov030_0224a694_usa_m2c(M2C_UNK arg0) {
    OS_SendMessage(arg0, 0, 0);
}

s32 ov030_02249d3c_usa_m2c(s32 *arg0, s32 arg1) {
    s32 temp_r0;

    target_0224a5cc();
    temp_r0 = target_02246b44(arg1);
    *arg0 = temp_r0;
    target_022566b8 = temp_r0;
    target_0224a5e0();
    if ((s32) *arg0 >= 0) {
        return 1;
    }
    target_02249968(arg0, arg1);
    target_022566b0 = 3;
    return 0;
}

void ov030_02249614_usa_m2c(M2C_UNK arg0) {
    OS_SNPrintf(arg0, 0x21, &str_Nitro_WiFi_SDK_d_d_022520f0, 3, 1);
}

void ov030_0224a5cc_usa_m2c(void) {
    OS_LockMutex(&target_02256898);
}

void ov030_0224a2a0_usa_m2c(void) {
    target_022472b8();
}

s32 ov030_0224a620_usa_m2c(void) {
    s32 var_r4;

    OS_LockMutex(&target_02256880);
    if (target_0225687c == 0) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    if (var_r4 != 0) {
        target_0225687c = 1;
    }
    OS_UnlockMutex(&target_02256880);
    return var_r4;
}

void ov030_0224a5e0_usa_m2c(void) {
    OS_UnlockMutex(&target_02256898);
}

void ov030_0224a708_usa_m2c(void) {
    Strlen_020a6724();
}

void ov030_0224a720_usa_m2c(s32 *arg0, s32 arg1) {
    MI_CpuFill8(arg0, 0, arg1);
}

void ov030_0224a714_usa_m2c(void) {
    STD_CompareNString();
}

void ov030_0224a74c_usa_m2c(void) {
    StringToInt();
}

void ov030_0224a758_usa_m2c(void) {
    IntToString();
}

s32 ov030_0224aa14_usa_m2c(void) {
    if (DWCi_IsError() != 0) {
        return 3;
    }
    return M2C_FIELD(&target_022568b0, s32 *, 4);
}

s32 ov030_0224a99c_usa_m2c(void) {
    if (M2C_FIELD(&target_022568b0, s32 *, 4) == 0) {
        Gdb_Printf(0x10B, &str_not_initialized);
        return 0x13;
    }
    M2C_FIELD(&target_022568b0, s32 *, 4) = 0;
    target_02222774();
    sakeShutdown(M2C_FIELD(&target_022568b0, s32 *, 0));
    target_0224b220();
    return 0;
}

s32 ov030_0224aa34_usa_m2c(void) {
    return M2C_FIELD(&target_022568b0, s32 *, 0xC);
}

