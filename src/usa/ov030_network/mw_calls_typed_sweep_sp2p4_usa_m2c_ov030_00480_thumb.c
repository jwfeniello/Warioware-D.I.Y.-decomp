/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define aoss_RecvMessage ov030_02223d38_usa_m2c_sweep_sp2p4_byte
#define AOSS_Ntohs target_02224fc1
#define aoss_AstsSetInitRes target_02223dd9
#define aoss_AstsSetSecureRes target_02223eb5
#define aoss_AstsRestartRes target_02223f8d
#define aoss_DecodePacket target_02224031
/* NAMES END */
#include "wwdiy/dwc_core.h"

typedef struct AossPacket {    /* behind 12 bytes of addresses */
    u8 addresses[0xc];
    u16 signature;             /* 0x0C */
    u8 unused_0E[4];
    u16 sequence;              /* 0x12 */
    u8 unused_14[7];
    u8 protocol;               /* 0x1B */
} AossPacket;

u32 AOSS_Ntohs();
s32 aoss_AstsSetInitRes();
s32 aoss_AstsSetSecureRes();
s32 aoss_AstsRestartRes();
s32 aoss_DecodePacket();

/* Takes an answer of the access point: each of the three steps of AOSS
 * returns the state that follows. A wrong packet only counts as an error. */
s32 aoss_RecvMessage(s32 stateArg, AossPacket *packet, s32 *errorCount, void *param) {
    void *savedParam;
    s32 state;
    u32 type;
    u8 *body;

    state = stateArg;
    savedParam = param;
    body = (u8 *) packet + 0xC;
    if (AOSS_Ntohs(packet->signature) < 1U) {
        *errorCount += 1;
        return state;
    }
    if (body[0xF] != 0x11) {
        *errorCount += 1;
        return state;
    }
    if (aoss_DecodePacket((u8 *) packet + 0xC) > 0) {
        *errorCount += 1;
        return state;
    }
    type = AOSS_Ntohs(*(u16 *) (body + 6));
    switch (type) {
    case 0x1010:
        state = aoss_AstsSetInitRes(state, packet, errorCount, savedParam);
        break;
    case 0x2010:
        state = aoss_AstsSetSecureRes(state, packet, errorCount, savedParam);
        break;
    case 0x3010:
        state = aoss_AstsRestartRes(state, packet, errorCount, savedParam);
        break;
    }
    return state;
}
