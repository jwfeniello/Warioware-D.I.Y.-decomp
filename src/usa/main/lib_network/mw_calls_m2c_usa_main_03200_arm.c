/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define enter_computebound main_0207fe70_usa_m2c
#define version_ok main_02080c20_usa_m2c
#define CPS_SetSslHandshakePriority main_0207fe60_usa_m2c
#define add1_be8 main_02081550_usa_m2c
#define CPS_GetSslHandshakePriority main_0207fe50_usa_m2c
#define rcv_client_key_exchange main_0208129c_usa_m2c
#define cache_session target_0207fcc4
#define decrypt_premaster_secret target_02080d94
#define create_master_secret target_02081070
#define create_key_block target_020810d0
#define OS_SetThreadPriority target_02093600
#define OSi_ThreadInfo target_021d4680
#define OS_GetThreadPriority target_020936a8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 cache_session();
 decrypt_premaster_secret();
 create_master_secret();
 create_key_block();
 OS_SetThreadPriority();
extern M2C_UNK target_020c798c;
extern M2C_UNK OSi_ThreadInfo;
u32 OS_GetThreadPriority();

u32 enter_computebound(void) {
    s32 temp_r5;
    u32 temp_r4;

    if ((u32) M2C_FIELD(&target_020c798c, u32 *, 4) >= 0x20U) {
        return -1U;
    }
    temp_r5 = M2C_FIELD(&OSi_ThreadInfo, s32 *, 4);
    temp_r4 = OS_GetThreadPriority(temp_r5);
    OS_SetThreadPriority(temp_r5, M2C_FIELD(&target_020c798c, u32 *, 4));
    return temp_r4;
}

s32 version_ok(u8 arg0) {
    if (arg0 == 3) {
        return 1;
    }
    return 0;
}

void CPS_SetSslHandshakePriority(s32 arg0) {
    M2C_FIELD(&target_020c798c, s32 *, 4) = arg0;
}

void add1_be8(u8 *arg0) {
    s32 var_r2;
    u8 *var_r0;
    u8 temp_r1;

    var_r0 = arg0;
    var_r2 = 8;
loop_1:
    var_r0 -= 1;
    temp_r1 = *var_r0 + 1;
    *var_r0 = temp_r1;
    if (temp_r1 != 0) {
        return;
    }
    var_r2 -= 1;
    if (var_r2 == 0) {
        return;
    }
    goto loop_1;
}

s32 CPS_GetSslHandshakePriority(void) {
    return M2C_FIELD(&target_020c798c, s32 *, 4);
}

void rcv_client_key_exchange(u8 *arg0, s32 arg1) {
    decrypt_premaster_secret(arg0, arg1, M2C_FIELD(arg0, void **, 0x81C));
    create_master_secret(arg0);
    cache_session(arg0, 0, 0);
    create_key_block(arg0);
    M2C_FIELD(arg0, s8 *, 0x455) = 5;
}

