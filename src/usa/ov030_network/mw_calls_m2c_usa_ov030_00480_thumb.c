/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define aoss_CheckRecvSeqID ov030_02224168_usa_m2c
#define aoss_CheckSeqID ov030_02224124_usa_m2c
#define aoss_GetSecurityType ov030_022245e0_usa_m2c
#define AOSS_Disconnect ov030_02224e60_usa_m2c
#define aoss_Rotate ov030_02224db0_usa_m2c
#define AOSS_Memcpy target_02224ea5
#define AOSS_Ntohs target_02224fc1
#define str_MELCO target_022509c4
#define gAossPeerMac target_02253f08
#define AOSS_Memcmp target_02224e85
#define aoss_CryptSeqNo target_02224cdd
#define SOC_Cleanup target_0207ac30
#define AOSS_Strlen target_02224fd9
#define AOSSi_Disconnect target_022252b5
/* NAMES END */
#include "wwdiy/dwc_core.h"

typedef struct AossSequenceId {        /* who, and which message */
    u8 mac[6];
    u16 number;
} AossSequenceId;

void aoss_CryptSeqNo();
void AOSS_Memcpy();
u32 AOSS_Ntohs();
extern char str_MELCO[];
extern u8 gAossPeerMac[8];
s32 SOC_Cleanup();
s32 AOSS_Memcmp();
s32 AOSS_Strlen();
s32 AOSSi_Disconnect();

/* 0 if an answer's number, encrypted with "MELCO", follows the one sent;
 * -1 for another sender, -2 for another number. */
s32 aoss_CheckRecvSeqID(AossSequenceId *sent, AossSequenceId *received) {
    s32 result;
    u32 sentNumber;

    result = 0;
    aoss_CryptSeqNo(received, 8U, str_MELCO, AOSS_Strlen(str_MELCO));
    if (AOSS_Memcmp(sent, received, 6) != 0) {
        result = -1;
    } else {
        sentNumber = AOSS_Ntohs(sent->number);
        if ((sentNumber + 1) != AOSS_Ntohs(received->number)) {
            result = -2;
        }
    }
    return result;
}

/* 0 if a message comes from the access point that AOSS is talking to; as
 * long as there is none, only the first message (0x1000) is right. */
s32 aoss_CheckSeqID(u32 type, u8 *mac) {
    s32 i;
    s32 result;
    s32 known;
    u8 *peerByte;

    result = 0;
    peerByte = gAossPeerMac;
    known = 0;
    i = 0;
next:
    if (*peerByte != 0) {
        known = 1;
    } else {
        i += 1;
        peerByte += 1;
        if (i < 6) {
            goto next;
        }
    }
    if (known != 0) {
        if (AOSS_Memcmp(gAossPeerMac, mac, 6) != 0) {
            result = 1;
        }
    } else if (type != 0x1000) {
        result = 2;
    }
    return result;
}

/* Whether bit 4 (probably "needs a key") is set. */
s32 aoss_GetSecurityType(s32 capability) {
    s32 result;

    result = 0;
    if (capability & 0x10) {
        result = 1;
    }
    return result;
}

/* Ends the sockets and the connection; 0 or -1. */
s32 AOSS_Disconnect(void) {
    s32 failed;

    if (SOC_Cleanup() < 0) {
        return -1;
    }
    if (AOSSi_Disconnect() != 0) {
        failed = 1;
    } else {
        failed = 0;
    }
    return 0 - failed;
}

/* Swaps the two halves of a block. */
void aoss_Rotate(u8 *block, u32 length, u8 *work) {
    s32 half;

    half = (s32) (length + (length >> 0x1F)) >> 1;
    AOSS_Memcpy(work, block + half, (u32) half);
    AOSS_Memcpy(&work[half], block, (u32) half);
    AOSS_Memcpy(block, work, length);
}
