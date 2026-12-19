/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_IsValidFriendData ov030_02245434_usa_m2c
#define DWCi_Acc_IsValidFriendData ov030_0224544c_usa_m2c
#define DWCi_Acc_IsValidLoginId ov030_0224540c_usa_m2c
#define DWC_CreateUserData ov030_02245458_usa_m2c
#define OS_SNPrintf target_02092cfc
#define OS_CreateThread target_02093140
#define OS_WakeupThreadDirect target_020934dc
#define DWCi_Acc_CreateUserData target_02245260
#define str_012llu target_02251e98
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 OS_SNPrintf();
 OS_CreateThread();
 OS_WakeupThreadDirect();
 DWCi_Acc_CreateUserData();
 target_02245434();
 target_022455a4();
 target_022455c8();
 target_02245f68();
 target_0224600c();
 target_02246c4c();
extern M2C_UNK str_012llu;
extern M2C_UNK target_0225584c;
extern M2C_UNK target_02255870;
extern M2C_UNK target_02256130;
s32 target_02244e00();
void target_02245a40();

s32 DWC_IsValidFriendData(void) {
    if (target_02244e00() != 0) {
        return 1;
    }
    return 0;
}

void DWCi_Acc_IsValidFriendData(void) {
    target_02245434();
}

s32 DWCi_Acc_IsValidLoginId(void) {
    if (target_02244e00() == 1) {
        return 1;
    }
    return 0;
}

void DWC_CreateUserData(void) {
    DWCi_Acc_CreateUserData();
}

void ov030_02245140_usa_m2c(M2C_UNK *arg0, M2C_UNK *arg1, s32 arg2) {
    OS_SNPrintf(arg0, 0xD, &str_012llu, arg1, arg2);
}

void ov030_02245598_usa_m2c(void) {
    target_022455a4();
}

s32 ov030_022455a4_usa_m2c(void *arg0) {
    if ((M2C_FIELD(arg0, s32 *, 0x20) & 1) == 1) {
        return 1;
    }
    return 0;
}

void ov030_022455bc_usa_m2c(void) {
    target_022455c8();
}

void ov030_022459f8_usa_m2c(M2C_UNK arg0) {
    OS_CreateThread(&target_02255870, target_02245a40, arg0, &target_02256130, 0x800, 0x10);
    OS_WakeupThreadDirect(&target_02255870);
}

void ov030_02245a40_usa_m2c(M2C_UNK (*arg0)()) {
    target_02246c4c();
    target_0224600c();
    M2C_FIELD(&target_0225584c, M2C_UNK (**)(s32), 0xC)(M2C_FIELD(&target_0225584c, s32 *, 0x18));
    target_02245f68();
    M2C_FIELD(&target_0225584c, s32 *, 0) = 0;
    arg0();
}

