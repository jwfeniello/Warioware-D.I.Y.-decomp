/* The routines of the local wireless layer that its own sources share (main
 * 0x0201856c-0x02020a00, with wwdiy/multiplayer.h). Declared by address, so
 * that a source calls them under the name its NAMES block gives.
 *
 * How a session moves from state to state: QueueMpStates (0x0201e300) fills
 * MpMgr.stateQueue. Each step of it has a routine (the MpStep... functions,
 * table gMpSteps 0x020b76cc) that makes one WM call with a callback and
 * returns an MpStepResult. The WM callback is a Wireless_... function, which
 * finds the session in gMpMgr and passes the result to the handler proper;
 * that one calls CompleteMpStep or FailMpStep, and UpdateMpSession takes the
 * next step.
 *
 * C and C++ compatible. */
#ifndef WWDIY_MULTIPLAYER_CALLS_H
#define WWDIY_MULTIPLAYER_CALLS_H
#include "wwdiy/multiplayer.h"

/* What a step routine returns. */
enum MpStepResult {
    MP_STEP_DONE = 0,              /* no WM call was needed */
    MP_STEP_WAITING = 1,           /* its callback will end the step */
    MP_STEP_FAILED = 2
};

/* CompleteMpStep and FailMpStep take the state the step leads to, so that a
 * late callback cannot end another step; this value fits any step. */
#define MP_ANY_STEP MP_STATE_END

/* What an asynchronous WM function returns when the call was made
 * (WM_ERRCODE_OPERATING). */
#define MP_WM_OPERATING 2

/* The start of every record WM passes to a callback. */
typedef struct MpWmResult {
    unsigned short apiid;          /* the WM function the callback belongs to */
    unsigned short errcode;        /* 0x02 0 success */
} MpWmResult;
MP_FIELD(MpWmResult, errcode, 0x02);
typedef void (*MpWmCallback)(const MpWmResult *result);

/* A found parent is usable while its timer is above this: the last 60
 * frames are for parents about to be dropped. */
#define MP_PARENT_FADING_FRAMES 60

/* MpMgr.field17C9 and field17C8 before the session has a local AID. */
#define MP_AID_UNKNOWN 0xFF

/* MpMgr + 0x04: the functions the session allocates and frees its buffers
 * with (SetMpMemoryFunctions, 0x0201d94c, sets them). */
typedef struct MpMemoryFunctions {
    void *(*allocate)(unsigned size);
    void (*release)(void *buffer);
} MpMemoryFunctions;
#define MP_MEMORY(session) ((MpMemoryFunctions *)(session)->pad4)

/* The configuration block of the session, MpMgr + 0x20 (GetMpConfig
 * returns it); the fields are MpMgr's. */
typedef struct MpConfig {
    unsigned ggid;
    unsigned char maxEntry;        /* MpMgr.field24 */
    unsigned char foundParentSlots;
    unsigned short parentLifetime;
    unsigned perPeerSize;
    unsigned parentDataSize;
    unsigned childDataSize;
    unsigned char maxPlayers;
    unsigned char dmaChannel;
} MpConfig;
MP_FIELD(MpConfig, parentDataSize, 0x2C - 0x20);
MP_FIELD(MpConfig, dmaChannel, 0x35 - 0x20);

/* What MpMgr.parentParam points to: WM's parameters of a parent
 * (WMParentParam); the names are the SDK's as far as the code shows. */
typedef struct MpParentParam {
    void *userGameInfo;
    unsigned short userGameInfoLength; /* 0x04 */
    unsigned ggid;                 /* 0x08 */
    unsigned short tgid;           /* 0x0C */
    unsigned short entryFlag;      /* 0x0E children may connect */
    unsigned short maxEntry;       /* 0x10 */
    unsigned short multiBootFlag;  /* 0x12 */
    unsigned short keySharing;     /* 0x14 */
    unsigned short pad16;
    unsigned short beaconPeriod;   /* 0x18 */
    unsigned short pad1A[(0x32 - 0x1A) / 2];
    unsigned short channel;        /* 0x32 */
    unsigned short parentMaxSize;  /* 0x34 */
    unsigned short childMaxSize;   /* 0x36 */
} MpParentParam;
MP_FIELD(MpParentParam, beaconPeriod, 0x18);
MP_FIELD(MpParentParam, channel, 0x32);

/* MpMgr.pad1C78: what a child sends to the parent it connects to
 * (MpConnection.ssid there). */
#define MP_CHILD_SSID_SIZE 24

#ifdef __cplusplus
extern "C" {
#endif

extern MpMgr *target_021a2b34;     /* gMpMgr */

/* A failed check; `line` is the line of the original source. It hangs. */
void target_0201856c(int line);
int target_02094b6c(void);                 /* OS_DisableInterrupts, returns the old state */
int target_02094b80(int state);            /* OS_RestoreInterrupts: restores it */
void target_020956d8(const void *source, void *destination, unsigned size); /* MI_CpuCopy8 */

/* -- handles -- */
MpSRHandle *target_020185d8(MpSRHandle *handle);    /* ConstructMpSRHandle */
MpSRHandle *target_02018698(MpSRHandle *handle);    /* DestructMpSRHandleBase */
MpSendHandle *target_0201880c(MpSendHandle *sender); /* ConstructMpSendHandle */
void target_02018850(MpSendHandle *sender);         /* ResetMpSendHandle */
unsigned target_02018a0c(const MpSRHandle *handle); /* GetMpHandlePacketNumber */
MpRecvHandle *target_02018b58(MpRecvHandle *receiver); /* ConstructMpRecvHandle */
void target_02018b8c(MpRecvHandle *receiver);       /* ResetMpRecvHandle */

/* -- the send/receive manager -- */
MpSRMgr *target_02019744(MpSRMgr *manager);         /* ConstructMpSRMgr */
MpSRMgr *target_0201988c(MpSRMgr *manager);         /* DestructMpSRMgr */
void target_02019f64(MpSRMgr *manager);             /* ResetChannelManagerSlots */
void target_0201a040(MpSRMgr *manager);             /* ResetChannelSlots */
int target_02019c30(const MpSRMgr *manager, const void *sender); /* IsMpSenderListed */
unsigned char *target_0201aa14(const MpSRMgr *manager, unsigned slot); /* GetMpPacketSlot */
void target_0201abd4(MpSRMgr *manager, MpPeer *peer); /* AllocMpPeerData */
void target_0201ac98(MpSRMgr *manager, MpPeer *peer); /* ClearMpPeer */
void target_0201acb0(MpSRMgr *manager);             /* ClearMpPeers */
void target_0201ae58(MpSRMgr *manager, unsigned aid, int connected, int value,
                     const void *data);             /* SetMpPeer */
void target_0201aed4(MpSRMgr *manager, MpRemotePort *port); /* ClearMpRemotePort */
void target_0201b554(MpSRMgr *manager, MpRecord *record); /* ClearMpRecord */
int target_0201b7c4(const MpRecord *a, const MpRecord *b); /* MessagesEqual */
int target_0201b97c(MpSRMgr *manager, const MpRecord *record); /* IsMpRecordQueued */
int target_0201b9c4(MpSRMgr *manager, const MpRecord *record); /* EnqueueChannelRecord */
unsigned target_0201bebc(MpSRMgr *manager, const MpRecord *record); /* GetEncodedRecordSize */
void target_0201c3ac(MpSRMgr *manager, MpSendRequest *request); /* ClearMpSendRequest */

/* -- the session -- */
MpMgr *target_0201d5a0(MpMgr *session);             /* ConstructMpMgr */
void target_0201d67c(void *space);                  /* ConstructMpParentParam */
void target_0201d690(void *space);                  /* ConstructMpScanBuffers */
void target_0201d7d0(MpMgr *session);               /* InitMpConfig */
void target_0201d8cc(MpMgr *session, MpSRMgr *manager); /* SetMpSRMgr */
void target_0201db08(MpMgr *session);               /* ShutDownMpSession */
int target_0201e16c(MpMgr *session);                /* IsMpConnected */
int target_0201e18c(MpMgr *session);                /* GetMpOwnAid */
void *target_0201e23c(MpMgr *session, unsigned size);  /* AllocMpBuffer */
void target_0201e2ac(MpMgr *session, void *buffer); /* ReleaseMpBuffer */
int target_0201e300(MpMgr *session, int state);     /* QueueMpStates */
int target_0201e430(MpMgr *session);                /* GetMpTargetState: where the queue ends */
void target_0201e4dc(MpMgr *session);               /* UpdateMpSession */
void target_0201e908(MpMgr *session);               /* ResetMpStateMachine */
void target_0201e980(MpMgr *session);               /* ClearMpConnections */
void target_0201e9c0(MpMgr *session);               /* ResetMpParentParam */
void target_0201ea30(MpMgr *session);               /* ResetMpChildState */
void target_0201ea74(MpMgr *session);               /* ClearMpFoundParents */
void target_0201eb10(MpMgr *session);               /* ResetMpConnections */
void target_0201eef0(MpMgr *session, int state);    /* CompleteMpStep */
void target_0201ef1c(MpMgr *session, int state);    /* FailMpStep */
int target_0201ef4c(MpMgr *session);                /* IsMpScanning */
void target_0201ef74(MpMgr *session, int error);    /* RaiseMpError */
int target_0201f3d4(MpMgr *session, unsigned short *channel); /* MeasureNextChannel */
int target_0201f840(MpMgr *session);                /* MpStepStartScan */

/* -- WM callbacks (the Wireless_... functions) and WM itself -- */
void target_0201fbd4(const MpWmResult *result);     /* reset */
void target_0201fc24(const MpWmResult *result);     /* WM's own indications */
void target_0201ff84(const MpWmResult *result);     /* enable */
void target_0201ffd8(const MpWmResult *result);     /* disable */
void target_0202002c(const MpWmResult *result);     /* power on */
void target_020200b0(const MpWmResult *result);     /* power off */
void target_020202e0(const MpWmResult *result);     /* end scan */
void target_02020334(const MpWmResult *result);     /* connect to a parent */
void target_020204d8(const MpWmResult *result);     /* child: start MP */
void target_020205a0(const MpWmResult *result);     /* child: end MP */
void target_020205f4(const MpWmResult *result);     /* disconnect */
void target_02020648(const MpWmResult *result);     /* set the parent parameters */
void target_0202069c(const MpWmResult *result);     /* start the parent */
void target_02020790(const MpWmResult *result);     /* end the parent */
void target_020207e4(const MpWmResult *result);     /* parent: start MP */
void target_02020874(const MpWmResult *result);     /* parent: end MP */

int target_0209dff0(void);                          /* WM_Finish */
int target_0209e740(MpWmCallback callback);         /* probably WM_SetIndCallback */
int target_0209ee5c(MpWmCallback callback);         /* probably WM_Enable */
int target_0209eed0(MpWmCallback callback);         /* probably WM_Disable */
int target_0209ef10(MpWmCallback callback);         /* probably WM_PowerOn */
int target_0209ef50(MpWmCallback callback);         /* probably WM_PowerOff */
int target_0209f018(MpWmCallback callback);         /* probably WM_Reset */
int target_0209f090(MpWmCallback callback, const void *parentParam); /* WM_SetParentParameter */
int target_0209f218(MpWmCallback callback);         /* probably WM_StartParent */
int target_0209f228(MpWmCallback callback);         /* probably WM_EndParent */
int target_0209f4a4(MpWmCallback callback);         /* probably WM_EndScan */
int target_0209f5b0(MpWmCallback callback, int aid); /* WM_Disconnect */
int target_0209f8ac(MpWmCallback callback, void *receiveBuffer, int receiveBufferSize,
                    void *sendBuffer, int sendBufferSize, int mpFrequency); /* WM_StartMP */
int target_0209fa44(MpWmCallback callback);         /* WM_EndMP */

#ifdef __cplusplus
}

/* The original has an object with a destructor in each block that runs with
 * interrupts disabled, probably a scoped lock. Only its unused stack slot is
 * left, so what its members did is a guess. */
struct InterruptLock {
    unsigned long mode;
    ~InterruptLock() {}
};
#endif
#endif
