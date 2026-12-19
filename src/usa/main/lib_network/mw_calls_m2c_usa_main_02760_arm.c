/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckMagic main_0206fba0_usa_m2c
#define qr2_check_send_heartbeat main_02071074_usa_m2c
#define NNFreeNegotiateList main_0206fb74_usa_m2c
#define send_heartbeat target_0207274c
#define current_time target_02050664
#define ArrayFree target_0204f7b8
#define send_keepalive target_020726ec
#define str_No_challenge_value_was_received_from_the_master target_020c6964
#define memcmp target_020a8d1c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ArrayFree();
 current_time();
 send_keepalive();
 send_heartbeat();
extern M2C_UNK target_020c5b48;
extern M2C_UNK str_No_challenge_value_was_received_from_the_master;
extern s32 target_021cd454;
s32 memcmp();

s32 CheckMagic(M2C_UNK arg0) {
    if (memcmp(arg0, &target_020c5b48, 6) == 0) {
        return 1;
    }
    return 0;
}

void qr2_check_send_heartbeat(void *arg0) {
    s32 temp_r3;
    u32 temp_r0;
    u32 temp_r3_2;

    temp_r0 = current_time();
    if (M2C_FIELD(arg0, s32 *, 0) == -1) {
        return;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0xB8);
    if ((temp_r3 > 0) && ((u32) (temp_r0 - M2C_FIELD(arg0, u32 *, 0xAC)) > 0x2710U)) {
        if (temp_r3 >= 4) {
            M2C_FIELD(arg0, s32 *, 0xB8) = 0;
            M2C_FIELD(arg0, M2C_UNK (**)(M2C_UNK, M2C_UNK *, s32), 0x9C)(5, &str_No_challenge_value_was_received_from_the_master, M2C_FIELD(arg0, s32 *, 0x10C));
            return;
        }
        send_heartbeat(arg0, 3);
        M2C_FIELD(arg0, s32 *, 0xB8) = (s32) (M2C_FIELD(arg0, s32 *, 0xB8) + 1);
        goto block_14;
    }
    if ((M2C_FIELD(arg0, s32 *, 0xB4) != 0) && ((u32) (temp_r0 - M2C_FIELD(arg0, u32 *, 0xAC)) > 0x2710U)) {
        send_heartbeat(arg0, 1);
    } else {
        temp_r3_2 = M2C_FIELD(arg0, u32 *, 0xAC);
        if (((u32) (temp_r0 - temp_r3_2) > 0xEA60U) || (temp_r3_2 == 0) || (temp_r0 < temp_r3_2)) {
            send_heartbeat(arg0, 0);
        }
    }
block_14:
    if ((u32) (current_time() - M2C_FIELD(arg0, s32 *, 0xB0)) <= 0x4E20U) {
        return;
    }
    send_keepalive(arg0);
}

void NNFreeNegotiateList(void) {
    if (target_021cd454 == 0) {
        return;
    }
    ArrayFree();
    target_021cd454 = 0;
}

