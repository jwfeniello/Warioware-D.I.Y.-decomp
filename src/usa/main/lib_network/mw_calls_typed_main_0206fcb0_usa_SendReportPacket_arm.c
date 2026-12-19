/* GameSpy natneg: the report about a negotiation. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendReportPacket main_0206fcb0_usa_SendReportPacket
#define gNatNegGameName target_021ccaf8
#define gNatNegMagic target_020c5b48
#define gNatNegNatType target_020c5b3c
#define gNatNegMappingScheme target_021cd45c
#define gNegotiateList target_021cd454
#define natneg_SendPacket target_0206fbc4
#define memcpy target_020a8c44
#define strlen target_020ab40c
/* NAMES END */
#include "wwdiy/net_stack.h"

typedef struct NatNegReport {
    u8 magic[6];            /* 0x00 */
    u8 version;             /* 0x06 */
    u8 type;                /* 0x07 */
    u32 cookie;             /* 0x08: network byte order */
    u8 portType;            /* 0x0C: not set */
    u8 clientIndex;         /* 0x0D */
    u8 isSuccess;           /* 0x0E */
    u8 natType[4];          /* 0x0F */
    u8 mappingScheme[4];    /* 0x13 */
    char gameName[50];      /* 0x17: not set when no name is known */
} NatNegReport;
#define NATNEG_REPORT_SIZE 73
#define NATNEG_VERSION 3

typedef struct NatNegGlobals {
    void *negotiators;      /* 0x00 */
    u8 unused04[0x28 - 0x04];
    u32 matchupServerIp;    /* 0x28 */
} NatNegGlobals;

extern u8 gNatNegMagic[];
extern u8 gNatNegNatType[];
extern u8 gNatNegMappingScheme[];
extern char gNatNegGameName[];
extern NatNegGlobals gNegotiateList;
extern int natneg_SendPacket();
extern int memcpy();
extern int strlen();

/* Tells the matchup server how the negotiation ended. */
void SendReportPacket(NatNegotiator *negotiator)
{
    NatNegReport packet;
    u32 cookie;

    __memcpy(packet.magic, gNatNegMagic, 6);
    packet.version = NATNEG_VERSION;
    packet.type = NN_PACKET_REPORT;
    cookie = negotiator->cookie;
    packet.cookie = NET_SWAP32(cookie);
    packet.clientIndex = negotiator->clientIndex;
    packet.isSuccess = negotiator->result == NN_RESULT_SUCCESS ? 1 : 0;
    __memcpy(packet.natType, gNatNegNatType, 4);
    __memcpy(packet.mappingScheme, gNatNegMappingScheme, 4);
    if (strlen(gNatNegGameName) != 0)
        memcpy(packet.gameName, gNatNegGameName, 50);
    natneg_SendPacket(negotiator->socket, gNegotiateList.matchupServerIp, NN_SERVER_PORT, &packet,
                      NATNEG_REPORT_SIZE);
}
