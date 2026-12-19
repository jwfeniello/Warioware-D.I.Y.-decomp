/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define aoss_CheckRecvSeqID ov030_02224168_usa_m2c
#define aoss_CheckSeqID ov030_02224124_usa_m2c
#define aoss_GetSecurityType ov030_022245e0_usa_m2c
#define AOSS_Disconnect ov030_02224e60_usa_m2c
#define aoss_Rotate ov030_02224db0_usa_m2c
#define AOSS_Memcpy target_02224ea5
#define str_MELCO target_022509c4
#define AOSS_Memcmp target_02224e85
#define aoss_CryptSeqNo target_02224cdd
#define SOC_Cleanup target_0207ac30
#define AOSSi_Disconnect target_022252b5
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 aoss_CryptSeqNo();
 AOSS_Memcpy();
 target_02224fc1();
extern M2C_UNK str_MELCO;
extern u8 target_02253f08;
s32 SOC_Cleanup();
s32 AOSS_Memcmp();
s32 target_02224fd9();
s32 AOSSi_Disconnect();

s32 aoss_CheckRecvSeqID(u8 *arg0, u8 *arg1) {
    s32 var_r4;
    u32 temp_r6;

    var_r4 = 0;
    aoss_CryptSeqNo(arg1, 8U, &str_MELCO, target_02224fd9(&str_MELCO));
    if (AOSS_Memcmp(arg0, arg1, 6) != 0) {
        var_r4 = -1;
    } else {
        temp_r6 = target_02224fc1(M2C_FIELD(arg0, u16 *, 6));
        if ((temp_r6 + 1) != target_02224fc1(M2C_FIELD(arg1, u16 *, 6))) {
            var_r4 = -2;
        }
    }
    return var_r4;
}

s32 aoss_CheckSeqID(u32 arg0, u8 *arg1) {
    s32 var_r3;
    s32 var_r4;
    s32 var_r5;
    u8 *var_r6;

    var_r4 = 0;
    var_r6 = &target_02253f08;
    var_r5 = 0;
    var_r3 = 0;
loop_1:
    if (*var_r6 != 0) {
        var_r5 = 1;
    } else {
        var_r3 += 1;
        var_r6 += 1;
        if (var_r3 < 6) {
            goto loop_1;
        }
    }
    if (var_r5 != 0) {
        if (AOSS_Memcmp(&target_02253f08, arg1, 6) != 0) {
            var_r4 = 1;
        }
    } else if (arg0 != 0x1000) {
        var_r4 = 2;
    }
    return var_r4;
}

s32 aoss_GetSecurityType(s32 arg0) {
    s32 var_r2;

    var_r2 = 0;
    if (arg0 & 0x10) {
        var_r2 = 1;
    }
    return var_r2;
}

s32 AOSS_Disconnect(void) {
    s32 var_r0;

    if (SOC_Cleanup() < 0) {
        return -1;
    }
    if (AOSSi_Disconnect() != 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    return 0 - var_r0;
}

void aoss_Rotate(u8 *arg0, u32 arg1, u8 *arg2) {
    s32 temp_r7;

    temp_r7 = (s32) (arg1 + (arg1 >> 0x1F)) >> 1;
    AOSS_Memcpy(arg2, arg0 + temp_r7, (u32) temp_r7);
    AOSS_Memcpy(&arg2[temp_r7], arg0, (u32) temp_r7);
    AOSS_Memcpy(arg0, arg2, arg1);
}

