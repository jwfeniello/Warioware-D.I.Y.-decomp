/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsimalloc target_020511fc
#define gsifree target_0205122c
#define gsiCoreExecuteTask target_020519dc
#define gsiSoapTaskThink target_02053980
#define gsiCoreCreateTask target_02051abc
#define gsiSoapTaskExecute target_020539a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK gsifree();
M2C_UNK gsiCoreExecuteTask();
extern s32 target_02053c58();
extern s32 target_02053c7c();
s16 * gsimalloc();
s32 gsiSoapTaskThink();
s32 target_02053a9c();
void * gsiCoreCreateTask();
void gsiSoapTaskExecute();
void target_02053a40();
void target_02053a78();

s16 * main_02053858_usa_m2c_abi_sweep_sp2p4_natural(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s16 *temp_r0;
    void *temp_r0_2;

    temp_r0 = gsimalloc(0x34);
    if (temp_r0 == NULL) {
        return NULL;
    }
    M2C_FIELD(temp_r0, s32 *, 0) = arg3;
    M2C_FIELD(temp_r0, s32 *, 4) = 0;
    M2C_FIELD(temp_r0, s32 *, 8) = arg0;
    M2C_FIELD(temp_r0, s32 *, 0xC) = arg1;
    M2C_FIELD(temp_r0, s32 *, 0x10) = arg2;
    M2C_FIELD(temp_r0, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x14) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x20) = arg4;
    M2C_FIELD(temp_r0, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x30) = 0;
    temp_r0_2 = gsiCoreCreateTask();
    if (temp_r0_2 == NULL) {
        gsifree(temp_r0);
        return NULL;
    }
    M2C_FIELD(temp_r0_2, void (**)(void *), 0x28) = target_02053a78;
    M2C_FIELD(temp_r0_2, void (**)(void *), 0x24) = gsiSoapTaskExecute;
    M2C_FIELD(temp_r0_2, s32 (**)(void *), 0x34) = gsiSoapTaskThink;
    M2C_FIELD(temp_r0_2, s32 (**)(s16 *), 0x30) = target_02053a9c;
    M2C_FIELD(temp_r0_2, void (**)(void *), 0x2C) = target_02053a40;
    M2C_FIELD(temp_r0_2, s16 **, 0x20) = temp_r0;
    M2C_FIELD(temp_r0, void **, 0x24) = temp_r0_2;
    gsiCoreExecuteTask(temp_r0_2, 0);
    return temp_r0;
}

s32 main_02053c7c_usa_m2c_abi_sweep_sp2p4_natural(s8 *arg0) {
    s32 var_r2;
    s8 *var_r0;
    u8 temp_r3;

    var_r0 = arg0;
    var_r2 = 0;
    if (var_r0 == NULL) {
        return 0;
    }
    if (*var_r0 != 0) {
        do {
            temp_r3 = M2C_FIELD(var_r0, u8 *, 0);
            if (((temp_r3 & 0xE0) == 0xC0) && ((M2C_FIELD(var_r0, u8 *, 1) & 0xC0) == 0x80)) {
                var_r0 += 2;
            } else if (((temp_r3 & 0xF0) == 0xE0) && ((M2C_FIELD(var_r0, u8 *, 1) & 0xC0) == 0x80) && ((M2C_FIELD(var_r0, u8 *, 2) & 0xC0) == 0x80)) {
                var_r0 += 3;
            } else {
                var_r0 += 1;
            }
            var_r2 += 1;
        } while (*var_r0 != 0);
    }
    return var_r2;
}

s16 * main_02053cf8_usa_m2c_abi_sweep_sp2p4_natural(u8 *arg0) {
    s16 *temp_r0;

    if (arg0 == NULL) {
        return NULL;
    }
    temp_r0 = gsimalloc((target_02053c7c() + 1) * 2);
    target_02053c58(arg0, temp_r0);
    return temp_r0;
}

