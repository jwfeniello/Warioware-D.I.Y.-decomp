/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MBi_CallReset main_020a4d0c_usa_m2c
#define MBi_SetMaxScanTime main_020a4fac_usa_m2c
#define MBi_OnReset main_020a4d44_usa_m2c
#define MBi_GetGgid main_020a50e8_usa_m2c
#define MBi_GetAttribute main_020a5110_usa_m2c
#define MBi_IsCommSizeValid main_020a4928_usa_m2c
#define MBi_InitCache main_020a51c8_usa_m2c
#define MBi_OnInitializeDone main_020a3554_usa_m2c
#define MBi_GetTgid main_020a50fc_usa_m2c
#define MBi_IsStarted main_020a5170_usa_m2c
#define MBi_IsSendEnabled main_020a34f4_usa_m2c
#define MB_EndToIdle main_020a4de4_usa_m2c
#define MB_InitSendGameInfoStatus main_020a2eb4_usa_m2c
#define MBi_StartCommon main_020a4a30_usa_m2c
#define MBi_InitSendVolatBeacon main_020a31e8_usa_m2c
#define gMBWork target_021dd620
#define gMBBeaconWork target_021d7b80
#define gMBLifeTime target_020c7ffc
#define WM_SetIndCallback target_0209e740
#define MBi_CheckWmErrcode target_020a5190
#define WM_SetLifeTime target_020a0a2c
#define WM_Initialize target_0209ef90
#define MBi_ParentCallback target_020a35e8
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define OS_Terminate target_02094ec0
#define MI_CpuFill8 target_0209561c
#define WM_Reset target_0209f018
#define MBi_ClearSendStatus target_020a2ee0
#define MBi_CommEnd target_020a4d50
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The build links calls inside this file by address, so they need a name of
 * their own. */
#define MBi_OnInitializeDone_call target_020a3554
#define MBi_CallReset_call target_020a4d0c
#define MBi_SetMaxScanTime_call target_020a4fac

extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);
extern void OS_Terminate(void);
extern void MI_CpuFill8(void *destination, int value, u32 size);
extern int WM_SetIndCallback(void (*callback)());
extern int WM_SetLifeTime(void (*callback)(), int tables, int camEntries, int frames, int mp);
extern int WM_Initialize(void *buffer, void (*callback)(), u16 dmaChannel);
extern s16 WM_Reset(void (*callback)());
extern void MBi_ParentCallback();
extern void MBi_ClearSendStatus(void);
extern void MBi_CommEnd(void);
extern void MBi_CheckWmErrcode(int api, int result);
extern MBWork gMBWork;

/* gMBBeaconWork: what the beacon of a download session says. One beacon is
 * too small for all of it, so the parts take turns. */
typedef struct MBBeaconWork {
    u8 unused00[0x14];
    void *volatileCallback;        /* 0x14 */
    struct MBGameInfo *firstGame;  /* 0x18 the programs on offer */
    struct MBGameInfo *game;       /* 0x1C the one being told about */
    u8 unused20[4];
    u8 state;                      /* 0x24 MB_BEACON_* */
    u8 fixedSequence;              /* 0x25 */
    u8 volatileSequence;           /* 0x26 */
} MBBeaconWork;
extern MBBeaconWork gMBBeaconWork;

typedef struct MBGameInfo {
    u8 unused000[0x4B0];
    u16 playersTold;               /* 0x4B0 bit per player, bit 0 the parent */
    u8 unused4b2[2];
    u8 volatileSequence;           /* 0x4B4 goes up when the players change */
} MBGameInfo;

#define MB_BEACON_READY 1
#define MB_BEACON_VOLATILE 5

/* gMBLifeTime: the four values for WM_SetLifeTime */
typedef struct MBLifeTime {
    u16 frames;                    /* 0x00 */
    u16 camEntries;                /* 0x02 */
    u16 mp;                        /* 0x04 */
    u16 tables;                    /* 0x06 */
} MBLifeTime;
extern MBLifeTime gMBLifeTime;

#define MB_SUCCESS 0
#define MB_WM_FAILURE 8

/* Takes the wireless manager back to IDLE. */
s16 MBi_CallReset(void) {
    s16 result = WM_Reset(gMBWork.param->callback);

    MBi_CheckWmErrcode(WM_APIID_RESET, result);
    if (result == WM_ERRCODE_OPERATING) {
        result = MB_SUCCESS;
    }
    return result;
}

void MBi_SetMaxScanTime(u16 time) {
    gMBWork.maxScanTime = time;
}

void MBi_OnReset(void) {
    MBi_CallReset_call();
}

/* The number that tells games apart. */
u32 MBi_GetGgid(void) {
    return gMBWork.param->parent.ggid;
}

#define WM_ATTRIBUTE_ENTRY 1       /* new children can join */
#define WM_ATTRIBUTE_MULTIBOOT 2   /* download play */
#define WM_ATTRIBUTE_KEY_SHARING 4
#define WM_ATTRIBUTE_CONTINUOUS 8

/* What the session allows, as bits for the beacon. */
u8 MBi_GetAttribute(void) {
    int multiBoot = gMBWork.param->parent.multiBootFlag ? WM_ATTRIBUTE_MULTIBOOT : 0;
    int entry = gMBWork.param->parent.entryFlag ? WM_ATTRIBUTE_ENTRY : 0;
    int keySharing = gMBWork.param->parent.keySharingFlag ? WM_ATTRIBUTE_KEY_SHARING : 0;
    int continuous = gMBWork.param->parent.continuousFlag ? WM_ATTRIBUTE_CONTINUOUS : 0;

    return continuous | (keySharing | (entry | multiBoot));
}

#define MB_SEND_MIN 0xE4
#define MB_SEND_MAX 0x1FE
#define MB_RECEIVE_MIN 8
#define MB_RECEIVE_MAX 16
#define MB_ROUND_LIMIT 5600

/* Whether one round of messages of these sizes takes less than 5.6 ms: 330
 * and 4 a byte for the parent, 112 and 4 a byte for each child, with the
 * 38 and 32 bytes around the data. */
BOOL MBi_IsCommSizeValid(u32 sendSize, u32 receiveSize, s16 children) {
    if (sendSize > MB_SEND_MAX || sendSize < MB_SEND_MIN) {
        return FALSE;
    }
    if (receiveSize > MB_RECEIVE_MAX || receiveSize < MB_RECEIVE_MIN) {
        return FALSE;
    }
    if ((int)(children * ((receiveSize + 32) * 4 + 112) + ((sendSize + 38) * 4 + 330)) < MB_ROUND_LIMIT) {
        return TRUE;
    }
    return FALSE;
}

#define MB_CACHE_LIST_SIZE 0x70

/* Empties the list of file parts in memory. */
void MBi_InitCache(void *cacheList) {
    MI_CpuFill8(cacheList, 0, MB_CACHE_LIST_SIZE);
}

/* After WM_Initialize: sets the callback and the timeouts. */
void MBi_OnInitializeDone(void) {
    MBi_CheckWmErrcode(WM_APIID_INDICATION, WM_SetIndCallback(MBi_ParentCallback));
    MBi_CheckWmErrcode(WM_APIID_SET_LIFETIME,
                       WM_SetLifeTime(MBi_ParentCallback, gMBLifeTime.tables, gMBLifeTime.camEntries, gMBLifeTime.frames,
                                      gMBLifeTime.mp));
}

/* The number that tells sessions of one parent apart. */
int MBi_GetTgid(void) {
    return gMBWork.param->parent.tgid;
}

/* Whether the download session runs. */
BOOL MBi_IsStarted(void) {
    if (gMBWork.param->started == 1) {
        return TRUE;
    }
    return FALSE;
}

/* Whether the parent can send now: messages are exchanged, the last one is
 * out, the session is not being closed and somebody is there. */
BOOL MBi_IsSendEnabled(void) {
    return gMBWork.param->mpStarted == 1 && !gMBWork.param->mpBusy && !gMBWork.param->endRequested &&
           gMBWork.param->children != 0;
}

/* Ends a session that MB_StartParentFromIdle began; after another start the
 * program stops here. */
void MB_EndToIdle(void) {
    u32 state = OS_DisableInterrupts();

    if (!gMBWork.parent->startedFromIdle) {
        OS_Terminate();
    }
    MBi_CommEnd();
    OS_RestoreInterrupts(state);
}

/* Forgets all programs on offer. */
void MB_InitSendGameInfoStatus(void) {
    gMBBeaconWork.firstGame = NULL;
    gMBBeaconWork.game = NULL;
    gMBBeaconWork.state = MB_BEACON_READY;
    gMBBeaconWork.volatileCallback = NULL;
    MBi_ClearSendStatus();
}

#define MB_SCAN_TIME 10

/* Starts the wireless manager for a session, unless it is at IDLE already.
 * 0 for success. */
int MBi_StartCommon(void) {
    int result;

    gMBWork.param->mpStarted = FALSE;
    gMBWork.param->children = 0;
    gMBWork.param->endRequested = FALSE;
    gMBWork.param->currentTgid = 0;
    MBi_SetMaxScanTime_call(MB_SCAN_TIME);
    if (!gMBWork.parent->startedFromIdle) {
        do {
            result = WM_Initialize(gMBWork.buffer, gMBWork.param->callback, gMBWork.dmaChannel);
        } while (result == WM_ERRCODE_WM_DISABLE);
        if (result != WM_ERRCODE_OPERATING) {
            return MB_WM_FAILURE;
        }
        WM_SetIndCallback(gMBWork.param->callback);
        gMBWork.param->started = TRUE;
        return MB_SUCCESS;
    }
    WM_SetIndCallback(gMBWork.param->callback);
    gMBWork.param->started = TRUE;
    MBi_OnInitializeDone_call();
    return MB_SUCCESS;
}

/* The next beacons tell who takes part in a program. */
void MBi_InitSendVolatBeacon(void) {
    gMBBeaconWork.game->playersTold = 1;
    gMBBeaconWork.volatileSequence = gMBBeaconWork.game->volatileSequence;
    gMBBeaconWork.state = MB_BEACON_VOLATILE;
}
