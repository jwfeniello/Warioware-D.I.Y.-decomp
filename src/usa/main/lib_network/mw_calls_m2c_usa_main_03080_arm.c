/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SOC_Shutdown main_0207a804_usa_m2c
#define SOC_Cleanup main_0207ac30_usa_m2c
#define ip_islocal main_0207b4c4_usa_m2c
#define SOC_Startup main_0207aabc_usa_m2c
#define is_multicast main_0207b564_usa_m2c
#define get_targetip main_0207b504_usa_m2c
#define SOC_Close main_0207a810_usa_m2c
#define is_broadcast main_0207b528_usa_m2c
#define OS_SetThreadPriority target_02093600
#define SOCL_Shutdown target_02079c0c
#define SOCL_Close target_02079d1c
#define SOCL_Cleanup target_0207a060
#define OS_YieldThread target_02093548
#define OS_Sleep target_020936b0
#define MemCopyAsm target_020956d8
#define SOC_Startup_bss_021cd9f8 target_021cd9f8
#define AllocFunc_SOCL target_0207aa64
#define WCM_SendDCFDataEx target_02087284
#define FreeFunc_SOCL target_0207aa90
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_020781d8();
 SOCL_Shutdown();
 SOCL_Close();
 SOCL_Cleanup();
 target_0207a324();
 OS_YieldThread();
 OS_SetThreadPriority();
 OS_Sleep();
 MemCopyAsm();
extern M2C_UNK target_020c796c;
extern M2C_UNK target_021cd9b8;
extern M2C_UNK SOC_Startup_bss_021cd9f8;
extern M2C_UNK target_021cdcec;
extern M2C_UNK target_021cddac;
extern s32 target_0207b4c4();
extern s32 target_020c7960;
extern s8 target_021cdb44;
s32 * AllocFunc_SOCL();
s32 WCM_SendDCFDataEx();
u32 target_0207a358();
void FreeFunc_SOCL();

void SOC_Shutdown(void) {
    SOCL_Shutdown();
}

void main_0207b2f8_usa_m2c(s32 arg0) {
    M2C_FIELD(&target_021cdb44, s32 *, 0x3C) = arg0;
}

void main_0207b624_usa_m2c(s32 arg0, s32 arg1, M2C_UNK arg2, s32 arg3) {
    s8 var_r1;

    MemCopyAsm(&target_020c796c, arg0 + 6, 6);
    if (WCM_SendDCFDataEx(arg0, arg0 + 6, arg1 - 6, arg2, arg3) < 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_021cdb44 = var_r1;
}

void main_0207a9a8_usa_m2c(u32 *arg0, u32 *arg1) {
    u32 temp_ip;
    u32 temp_r0;

    temp_ip = *arg1;
    temp_r0 = *arg0;
    target_0207a324(((temp_r0 << 0x18) & 0xFF000000) | (((temp_r0 << 8) & 0xFF0000) | ((u8) (temp_r0 >> 0x18) | ((temp_r0 >> 8) & 0xFF00))), ((temp_ip << 0x18) & 0xFF000000) | (((temp_ip << 8) & 0xFF0000) | ((u8) (temp_ip >> 0x18) | ((temp_ip >> 8) & 0xFF00))));
}

void main_0207b038_usa_m2c(void) {
    if (M2C_FIELD(&target_021cdb44, s32 *, 0x24) == 0) {
        OS_YieldThread();
        return;
    }
    OS_Sleep();
}

void SOC_Cleanup(void) {
    SOCL_Cleanup();
}

s32 ip_islocal(s32 arg0) {
    s32 var_ip;

    var_ip = 1;
    if ((arg0 != -1) && (arg0 != 0x7F000001)) {
        if ((arg0 & M2C_FIELD(&target_021cdb44, s32 *, 0x1C)) != (M2C_FIELD(&target_021cdb44, s32 *, 0x50) & M2C_FIELD(&target_021cdb44, s32 *, 0x1C))) {
            var_ip = 0;
        }
    }
    return var_ip;
}

void SOC_Startup(void *arg0) {
    s32 var_r2;
    u32 temp_lr;
    u32 temp_lr_2;
    u32 temp_lr_3;
    u32 temp_r6;
    u32 temp_r6_2;

    if (M2C_FIELD(arg0, s32 *, 0xC) == 1) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    M2C_FIELD(&target_021cd9b8, s32 *, 0x40) = var_r2;
    temp_r6 = M2C_FIELD(arg0, u32 *, 0x10);
    M2C_FIELD(&target_021cd9b8, s32 *, 0x44) = (s32) (((temp_r6 << 0x18) & 0xFF000000) | (((temp_r6 << 8) & 0xFF0000) | ((u8) (temp_r6 >> 0x18) | ((temp_r6 >> 8) & 0xFF00))));
    temp_lr = M2C_FIELD(arg0, u32 *, 0x14);
    M2C_FIELD(&target_021cd9b8, s32 *, 0x48) = (s32) (((temp_lr << 0x18) & 0xFF000000) | (((temp_lr << 8) & 0xFF0000) | ((u8) (temp_lr >> 0x18) | ((temp_lr >> 8) & 0xFF00))));
    temp_lr_2 = M2C_FIELD(arg0, u32 *, 0x18);
    M2C_FIELD(&target_021cd9b8, s32 *, 0x4C) = (s32) (((temp_lr_2 << 0x18) & 0xFF000000) | (((temp_lr_2 << 8) & 0xFF0000) | ((u8) (temp_lr_2 >> 0x18) | ((temp_lr_2 >> 8) & 0xFF00))));
    temp_lr_3 = M2C_FIELD(arg0, u32 *, 0x1C);
    M2C_FIELD(&target_021cd9b8, s32 *, 0x50) = (s32) (((temp_lr_3 << 0x18) & 0xFF000000) | (((temp_lr_3 << 8) & 0xFF0000) | ((u8) (temp_lr_3 >> 0x18) | ((temp_lr_3 >> 8) & 0xFF00))));
    temp_r6_2 = M2C_FIELD(arg0, u32 *, 0x20);
    M2C_FIELD(&target_021cd9b8, s32 *, 0x54) = (s32) (((temp_r6_2 << 0x18) & 0xFF000000) | (((temp_r6_2 << 8) & 0xFF0000) | ((u8) (temp_r6_2 >> 0x18) | ((temp_r6_2 >> 8) & 0xFF00))));
    M2C_FIELD(&target_021cd9b8, s32 *(**)(s32), 0x58) = AllocFunc_SOCL;
    M2C_FIELD(&target_021cd9b8, void (**)(void *), 0x5C) = FreeFunc_SOCL;
    M2C_FIELD(&target_021cd9b8, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(&target_021cd9b8, s32 *, 4) = (s32) M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(&target_021cd9b8, s32 *, 0x60) = 0x40;
    M2C_FIELD(&target_021cd9b8, s32 *, 0x70) = (s32) M2C_FIELD(arg0, s32 *, 0x2C);
    M2C_FIELD(&target_021cd9b8, s32 *, 0x74) = (s32) M2C_FIELD(arg0, s32 *, 0x30);
    target_020781d8(&SOC_Startup_bss_021cd9f8);
}

s32 is_multicast(s32 arg0) {
    if ((arg0 & 0xF0000000) == 0xE0000000) {
        return 1;
    }
    return 0;
}

void main_0207b350_usa_m2c(s32 arg0) {
    target_020c7960 = arg0;
    OS_SetThreadPriority(&target_021cddac, arg0);
    OS_SetThreadPriority(&target_021cdcec, arg0);
}

s32 get_targetip(s32 arg0) {
    s32 var_r4;

    var_r4 = arg0;
    if (target_0207b4c4() == 0) {
        var_r4 = M2C_FIELD(&target_021cdb44, s32 *, 0x2C);
    }
    return var_r4;
}

void SOC_Close(void) {
    SOCL_Close();
}

s32 main_0207a970_usa_m2c(void) {
    u32 temp_r0;

    temp_r0 = target_0207a358();
    return ((temp_r0 << 0x18) & 0xFF000000) | (((temp_r0 << 8) & 0xFF0000) | ((u8) (temp_r0 >> 0x18) | ((temp_r0 >> 8) & 0xFF00)));
}

s32 is_broadcast(s32 arg0) {
    s32 temp_r1;
    s32 var_r4;

    var_r4 = 0;
    if (target_0207b4c4() != 0) {
        temp_r1 = ~M2C_FIELD(&target_021cdb44, s32 *, 0x1C);
        if (temp_r1 == (temp_r1 & arg0)) {
            var_r4 = 1;
        }
    }
    return var_r4;
}

