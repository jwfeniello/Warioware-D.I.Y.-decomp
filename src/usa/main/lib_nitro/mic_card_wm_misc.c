#include "wwdiy/nitro_libs.h"

extern void OS_LockCard(u16 lockId);
extern void OS_UnlockCard(u16 lockId);
extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);
extern int PXI_SendWordByFifo(int tag, u32 data, BOOL error);
extern void CARDi_LockResource(int lockId, int target);
extern void CARDi_UnlockResource(int lockId, int target);
extern void CARDi_ReadCard(void);

/* ---- spi ---- */

#define SHARED_MIC_LAST_ADDRESS (*(volatile u32 *)0x027FFF90)

/* Where the ARM7 wrote the latest sample to. */
u32 MIC_GetLastSamplingAddress(void) {
    return SHARED_MIC_LAST_ADDRESS;
}

#define PXI_POWER_MANAGEMENT 8

/* Sends a word to the ARM7's power management, trying until it fits. */
void PMi_SendPxiData(u32 data) {
    while (PXI_SendWordByFifo(PXI_POWER_MANAGEMENT, data, FALSE) != 0) {
    }
}

/* ---- rtc ---- */

typedef struct RTCTime {
    int hour;                      /* 0x00 */
    int minute;                    /* 0x04 */
    int second;                    /* 0x08 */
} RTCTime;

/* Seconds since midnight. */
int RTCi_ConvertTimeToSecond(RTCTime *time) {
    return time->second + 60 * (time->minute + 60 * time->hour);
}

/* ---- card ---- */

extern BOOL gCardEnabled;
extern BOOL gCardPulledOut;

BOOL CARD_IsEnabled(void) {
    return gCardEnabled;
}

void CARD_Enable(BOOL enable) {
    gCardEnabled = enable;
}

#define CARD_TARGET_ROM 1

/* Reserve the card for reading: from the other threads, then from the ARM7. */
void CARD_LockRom(u16 lockId) {
    CARDi_LockResource(lockId, CARD_TARGET_ROM);
    OS_LockCard(lockId);
}

void CARD_UnlockRom(u16 lockId) {
    OS_UnlockCard(lockId);
    CARDi_UnlockResource(lockId, CARD_TARGET_ROM);
}

/* The function that reads from the card. */
void *CARDi_GetRomAccessor(void) {
    return CARDi_ReadCard;
}

BOOL CARD_IsPulledOut(void) {
    return gCardPulledOut;
}

/* ---- wm: the wireless manager ---- */

typedef struct WmSystemWork {
    void *arm7Work;                /* 0x000 */
    void *status;                  /* 0x004 */
    u8 unused008[8];
    void *fifo7to9;                /* 0x010 */
    u8 unused014[0xB4];
    void (*indicationCallback)();  /* 0x0C8 */
    u8 unused0cc[0x80];
    u32 connectedChildren;         /* 0x14C bit per child, probably */
    u16 parentTgid;                /* 0x150 probably */
} WmSystemWork;
NITRO_FIELD(WmSystemWork, indicationCallback, 0xC8);
NITRO_FIELD(WmSystemWork, connectedChildren, 0x14C);

extern int WM_Init(void *buffer, u16 dmaChannel);
extern void WMi_SetCallbackTable(int api, void (*callback)());
extern int WMi_SendCommand(int api, int argumentCount, ...);
extern WmSystemWork *WMi_GetSystemWork(void);
extern int WMi_CheckInitialized(void);
extern int WMi_CheckIdle(void);
extern int WMi_CheckStateEx(int stateCount, ...);

#define SHARED_WM_FLAGS (*(volatile u16 *)0x027FFF96)
#define SHARED_WM_CHANNELS (*(u16 *)0x027FFCFA)

/* Tells the ARM7 that its last message was read. */
void WmClearFifoRecvFlag(void) {
    u16 flags = SHARED_WM_FLAGS;

    if (flags & 1) {
        flags &= ~1;
        SHARED_WM_FLAGS = flags;
    }
}

/* Sets the function for events that answer no command. */
int WM_SetIndCallback(void (*callback)()) {
    u32 state = OS_DisableInterrupts();
    int result = WMi_CheckInitialized();

    if (result != WM_ERRCODE_SUCCESS) {
        OS_RestoreInterrupts(state);
        return result;
    }
    WMi_GetSystemWork()->indicationCallback = callback;
    OS_RestoreInterrupts(state);
    return WM_ERRCODE_SUCCESS;
}

#define WM_NO_CHANNELS 0x8000

/* The wireless channels this DS may use, bit 0 for channel 1. */
u16 WM_GetAllowedChannel(void) {
    if (WMi_CheckInitialized() != WM_ERRCODE_SUCCESS) {
        return WM_NO_CHANNELS;
    }
    return SHARED_WM_CHANNELS;
}

/* The functions below order one step of the wireless hardware each. They give
 * WM_ERRCODE_OPERATING when the order is on its way; the callback gets the
 * result. First the state has to fit. */

/* READY to STOP; `mode` tells the kinds of WM_Enable apart. */
int WMi_EnableEx(void (*callback)(), u32 mode) {
    int result = WMi_CheckStateEx(1, WM_STATE_READY);
    WmSystemWork *work;

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_APIID_ENABLE, callback);
    work = WMi_GetSystemWork();
    result = WMi_SendCommand(WM_APIID_ENABLE, 4, work->arm7Work, work->status, work->fifo7to9, mode);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    return WM_ERRCODE_OPERATING;
}

/* STOP to READY */
int WM_Disable(void (*callback)()) {
    int result = WMi_CheckStateEx(1, WM_STATE_STOP);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_APIID_DISABLE, callback);
    result = WMi_SendCommand(WM_APIID_DISABLE, 0);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    return WM_ERRCODE_OPERATING;
}

/* STOP to IDLE */
int WM_PowerOn(void (*callback)()) {
    int result = WMi_CheckStateEx(1, WM_STATE_STOP);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_APIID_POWER_ON, callback);
    result = WMi_SendCommand(WM_APIID_POWER_ON, 0);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    return WM_ERRCODE_OPERATING;
}

/* IDLE to STOP */
int WM_PowerOff(void (*callback)()) {
    int result = WMi_CheckStateEx(1, WM_STATE_IDLE);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_APIID_POWER_OFF, callback);
    result = WMi_SendCommand(WM_APIID_POWER_OFF, 0);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    return WM_ERRCODE_OPERATING;
}

/* Starts the wireless manager and goes to IDLE at once. */
int WMi_InitializeEx(void *buffer, void (*callback)(), u16 dmaChannel, u32 mode) {
    int result = WM_Init(buffer, dmaChannel);
    WmSystemWork *work;

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_APIID_INITIALIZE, callback);
    work = WMi_GetSystemWork();
    result = WMi_SendCommand(WM_APIID_INITIALIZE, 4, work->arm7Work, work->status, work->fifo7to9, mode);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    return WM_ERRCODE_OPERATING;
}

/* Back to IDLE from anywhere. */
int WM_Reset(void (*callback)()) {
    int result = WMi_CheckIdle();

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_APIID_RESET, callback);
    result = WMi_SendCommand(WM_APIID_RESET, 0);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    return WM_ERRCODE_OPERATING;
}

/* IDLE to READY, and the wireless manager is done. */
int WM_End(void (*callback)()) {
    int result = WMi_CheckStateEx(1, WM_STATE_IDLE);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_APIID_END, callback);
    result = WMi_SendCommand(WM_APIID_END, 0);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    return WM_ERRCODE_OPERATING;
}

/* IDLE to PARENT: opens a session that other systems can join. The argument
 * is probably whether the hardware may save power. */
int WMi_StartParentEx(void (*callback)(), BOOL powerSave) {
    int result = WMi_CheckStateEx(1, WM_STATE_IDLE);
    WmSystemWork *work;

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    work = WMi_GetSystemWork();
    work->parentTgid = 0;
    work->connectedChildren = 0;
    WMi_SetCallbackTable(WM_APIID_START_PARENT, callback);
    result = WMi_SendCommand(WM_APIID_START_PARENT, 1, powerSave);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    return WM_ERRCODE_OPERATING;
}

/* PARENT to IDLE */
int WM_EndParent(void (*callback)()) {
    int result = WMi_CheckStateEx(1, WM_STATE_PARENT);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_APIID_END_PARENT, callback);
    result = WMi_SendCommand(WM_APIID_END_PARENT, 0);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    return WM_ERRCODE_OPERATING;
}

/* SCAN to IDLE */
int WM_EndScan(void (*callback)()) {
    int result = WMi_CheckStateEx(1, WM_STATE_SCAN);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_APIID_END_SCAN, callback);
    result = WMi_SendCommand(WM_APIID_END_SCAN, 0);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    return WM_ERRCODE_OPERATING;
}
