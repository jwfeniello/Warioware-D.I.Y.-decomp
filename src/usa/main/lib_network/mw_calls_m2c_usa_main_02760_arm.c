/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckMagic main_0206fba0_usa_m2c
#define qr2_check_send_heartbeat main_02071074_usa_m2c
#define NNFreeNegotiateList main_0206fb74_usa_m2c
#define send_heartbeat target_0207274c
#define current_time target_02050664
#define gNegotiateList target_021cd454
#define ArrayFree target_0204f7b8
#define send_keepalive target_020726ec
#define memcmp target_020a8d1c
#define gNatNegMagic target_020c5b48
#define str_No_challenge_value_was_received_from_the_master target_020c6964
/* NAMES END */
/* GameSpy natneg: list clean-up and packet check; qr2: when to send the
 * heartbeat of a hosted game. */
#include "wwdiy/net_stack.h"

int ArrayFree();
u32 current_time();
int send_keepalive();
int send_heartbeat();
int memcmp();
extern u8 gNatNegMagic[];
extern const char str_No_challenge_value_was_received_from_the_master[];
extern void *gNegotiateList;

#define NATNEG_MAGIC_SIZE 6

/* Times in milliseconds, and types of heartbeat. */
#define HEARTBEAT_RETRY_TIME 10000
#define HEARTBEAT_TIME 60000
#define KEEP_ALIVE_TIME 20000
#define HEARTBEAT_LIMIT 4
#define QR2_ERROR_NO_CHALLENGE 5
enum {
    HEARTBEAT_NORMAL = 0,
    HEARTBEAT_STATE_CHANGED = 1,
    HEARTBEAT_FIRST = 3
};

/* 1 if a received packet starts with the bytes of natneg. */
int CheckMagic(u8 *packet) {
    if (memcmp(packet, gNatNegMagic, NATNEG_MAGIC_SIZE) == 0) {
        return 1;
    }
    return 0;
}

/* Sends the heartbeat that keeps the game on the master server's list: every
 * 10 s until the first answer, giving up with an error after 4; soon after
 * the state changed; else once a minute. A keep-alive goes out each 20 s. */
void qr2_check_send_heartbeat(Qr2Record *record) {
    int listedState;
    u32 now;
    u32 last;

    now = current_time();
    if (record->heartbeatSocket == -1) {
        return;
    }
    listedState = record->listedState;
    if ((listedState > 0) && ((u32)(now - record->lastHeartbeat) > HEARTBEAT_RETRY_TIME)) {
        if (listedState >= HEARTBEAT_LIMIT) {
            record->listedState = 0;
            record->addErrorCallback(QR2_ERROR_NO_CHALLENGE, str_No_challenge_value_was_received_from_the_master,
                                     record->userData);
            return;
        }
        send_heartbeat(record, HEARTBEAT_FIRST);
        record->listedState = record->listedState + 1;
    } else if ((record->stateChangeRequested != 0) && ((u32)(now - record->lastHeartbeat) > HEARTBEAT_RETRY_TIME)) {
        send_heartbeat(record, HEARTBEAT_STATE_CHANGED);
    } else {
        last = record->lastHeartbeat;
        if (((u32)(now - last) > HEARTBEAT_TIME) || (last == 0) || (now < last)) {
            send_heartbeat(record, HEARTBEAT_NORMAL);
        }
    }
    if ((u32)(current_time() - record->lastKeepAlive) <= KEEP_ALIVE_TIME) {
        return;
    }
    send_keepalive(record);
}

/* Drops all running negotiations. */
void NNFreeNegotiateList(void) {
    if (gNegotiateList == 0) {
        return;
    }
    ArrayFree();
    gNegotiateList = 0;
}
