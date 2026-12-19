/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_ShutdownGHTTP ov030_02222774_usa_m2c
#define DWCi_ShutdownTransport ov030_022222dc_usa_m2c
#define DWCi_ClearTransConnection ov030_02222250_usa_m2c
#define DWC_InitGHTTP ov030_02222750_usa_m2c
#define DWCs_RecvSystemDataBody ov030_022226f0_usa_m2c
#define gTransport target_0225319c
#define gGhttpState target_022531a0
#define ghttpStartup target_02059fc8
#define DWCi_ProcessMatchSynPacket target_0221bfb4
#define DWCs_ClearSendPool target_02221b5c
#define DWCi_RemoveAllDWCGHTTPParamEntry target_02222db4
#define DWCs_GetTransConnection target_022222f8
/* NAMES END */
#include "wwdiy/dwc_core.h"

typedef struct GhttpState {    /* statics of dwc_ghttp */
    void *firstParam;
    s32 startCount;            /* 0x04 */
} GhttpState;

void ghttpStartup();
void target_0205a01c();        /* ghttpCleanup */
void DWCi_ProcessMatchSynPacket();
void DWCs_ClearSendPool();
void DWCi_RemoveAllDWCGHTTPParamEntry();
extern TransportConnection *DWCs_GetTransConnection();
extern Transport *gTransport;
extern GhttpState gGhttpState;

s32 DWC_ShutdownGHTTP(void) {
    s32 startCount;

    if (gGhttpState.startCount <= 0) {
        return 1;
    }
    target_0205a01c();
    startCount = gGhttpState.startCount - 1;
    gGhttpState.startCount = startCount;
    if (startCount == 0) {
        DWCi_RemoveAllDWCGHTTPParamEntry();
    }
    return 1;
}

void DWCi_ShutdownTransport(void) {
    gTransport = 0;
    DWCs_ClearSendPool();
}

/* Forgets what was being sent to and received from a player. */
void DWCi_ClearTransConnection(s32 aid) {
    if (gTransport == 0) {
        return;
    }
    gTransport->connections[aid].sentSize = 0;
    gTransport->connections[aid].receivedSize = 0;
    gTransport->connections[aid].sendSize = 0;
    gTransport->connections[aid].recvSize = 0;
    gTransport->connections[aid].sendState = 0;
    gTransport->connections[aid].recvBuffer = 0;
    gTransport->connections[aid].recvBufferSize = 0;
    gTransport->connections[aid].recvState = 0;
    gTransport->connections[aid].lastRecvType = 0;
}

/* The HTTP part may be started several times; it is ended by the last
 * DWC_ShutdownGHTTP. */
s32 DWC_InitGHTTP(void) {
    ghttpStartup();
    gGhttpState.startCount = gGhttpState.startCount + 1;
    return 1;
}

/* The body of a message of DWC's own: types 2-4 belong to the matchmaking. */
void DWCs_RecvSystemDataBody(s32 aid, void *data) {
    u16 type;
    TransportConnection *connection;

    connection = DWCs_GetTransConnection();
    connection->recvState = connection->lastRecvState;
    type = connection->lastRecvType;
    if ((type != 2) && (type != 3) && (type != 4)) {
        return;
    }
    DWCi_ProcessMatchSynPacket(aid, type, data);
}
