/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UtilAcWcm_Start ov030_02226260_usa_m2c
#define atermset_DisconnectAP ov030_0222663c_usa_m2c
#define UtilAcWcm_Connect ov030_022261dc_usa_m2c
#define atermset_GetAdapterMac ov030_02226f60_usa_m2c
#define UtilAcWcm_Cleanup ov030_02226184_usa_m2c
#define APC_GetState ov030_0222631c_usa_m2c
#define UtilAcWcm_Disconnect ov030_0222614c_usa_m2c
#define UtilAc_OnAlarm ov030_02226410_usa_m2c
#define AtermApc_callback ov030_022263e0_usa_m2c
#define gAterm target_02254130
#define OS_RestoreInterrupts target_02094b80
#define OS_DisableInterrupts target_02094b6c
#define AtermApc_GetEvent target_022263a9
#define atermset_APCi_MoveIdleState target_02225fb9
#define SOC_Cleanup target_0207ac30
#define OS_Sleep target_020936b0
#define OS_GetMacAddress target_02094c8c
#define MIi_CpuCopy32 target_02095540
#define MI_CpuFill8 target_0209561c
#define MI_CpuCopy8 target_020956d8
#define atermset_APCi_Notify target_02225cad
#define gAtermEvents target_022541b4
#define gAtermWcmCallback target_022541b0
#define WCM_StartupAsync target_02084c60
#define WCM_CleanupAsync target_02084e64
#define WCM_ConnectAsync target_02085190
#define WCM_DisconnectAsync target_02085394
/* NAMES END */
#include "wwdiy/dwc_core.h"

/* Functions of this file are called by address: the check against the
 * retail code needs it. */
#define Call_UtilAcWcm_Disconnect target_0222614d
#define Call_AtermApc_callback target_022263e1

void SOC_Cleanup();
void OS_Sleep();
s32 OS_DisableInterrupts();
void OS_RestoreInterrupts();
void OS_GetMacAddress();
void MIi_CpuCopy32();
void MI_CpuFill8();
void MI_CpuCopy8();
void Call_AtermApc_callback();
extern void atermset_APCi_Notify();
extern s32 Call_UtilAcWcm_Disconnect();
extern s32 AtermApc_GetEvent();
extern s32 gAtermEvents[4];
extern AtermState gAterm;
extern void (*gAtermWcmCallback)(s32, s32);
s32 target_02084af0();         /* WCM_Init */
s32 WCM_StartupAsync();
s32 WCM_CleanupAsync();
s32 WCM_ConnectAsync();
s32 WCM_DisconnectAsync();
s32 atermset_APCi_MoveIdleState();

/* Starts the wireless manager in the caller's memory: its options, work
 * and access point list share it. Returns 0 if that fails. */
s32 UtilAcWcm_Start(void (*callback)(s32, s32), s32 memory, s32 size) {
    s32 savedSize;
    s32 config;
    s32 irq;
    s32 wcmWork;
    s32 beacon;

    savedSize = size;
    irq = OS_DisableInterrupts();
    config = (memory + 0x63) & ~3;
    gAterm.wepKey = (void *) memory;
    gAterm.config = (WcmWrapperConfig *) config;
    wcmWork = (config + 0x2F) & ~0x1F;
    gAterm.wcmWork = (void *) wcmWork;
    beacon = (wcmWork + 0x231F) & ~0x1F;
    gAterm.beacon = (void *) beacon;
    ((WcmWrapperConfig *) config)->apList = (beacon + 0xDF) & ~0x1F;
    gAterm.config->apListSize = (memory + savedSize) - gAterm.config->apList;
    gAterm.config->option_0C = 0;
    gAterm.config->dmaNo = 3;
    gAtermWcmCallback = callback;
    if (gAterm.state == WCM_WRAPPER_NONE) {
        if (target_02084af0(gAterm.wcmWork, 0x2300) != 0) {
            OS_RestoreInterrupts(irq);
            return 0;
        }
        gAterm.state = WCM_WRAPPER_INITIALIZED;
        goto startup;
    }
startup:
    if (gAterm.state == WCM_WRAPPER_INITIALIZED) {
        if (WCM_StartupAsync(gAterm.config, atermset_APCi_Notify) != 3) {
            OS_RestoreInterrupts(irq);
            return 0;
        }
        gAterm.state = WCM_WRAPPER_BUSY;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

/* Leaves the access point, waiting for that to end, and ends the sockets.
 * Events 4 and 5 (found something) may still come in between. */
void atermset_DisconnectAP(void) {
    s32 event;
    s32 waiting;

    waiting = 1;
    if (gAterm.connected != 0) {
        if (Call_UtilAcWcm_Disconnect() != 0) {
            do {
                OS_Sleep(0xA);
                event = AtermApc_GetEvent();
                if (event != 0) {
                    do {
                        switch (event) {
                        case 4:
                        case 5:
                            break;
                        case 14:
                            waiting = 0;
                            break;
                        default:
                            waiting = 0;
                            break;
                        }
                        event = AtermApc_GetEvent();
                    } while (event != 0);
                }
            } while (waiting != 0);
        }
        gAterm.connected = 0;
    }
    if (gAterm.socketsStarted != 0) {
        gAterm.socketsStarted = 0;
        SOC_Cleanup();
    }
}

/* Begins to join an access point, without a key if there is none. */
s32 UtilAcWcm_Connect(AcBeacon *beacon, void *wepKey, s32 option) {
    s32 irq;

    irq = OS_DisableInterrupts();
    gAterm.connectOption = option;
    if (wepKey != 0) {
        MI_CpuCopy8(wepKey, gAterm.wepKey, 0x60);
    } else {
        MI_CpuFill8(gAterm.wepKey, 0, 0x60);
    }
    MIi_CpuCopy32(beacon, gAterm.beacon, 0xC0);
    if (atermset_APCi_MoveIdleState() == 1) {
        gAterm.state = WCM_WRAPPER_CONNECTING;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    if ((gAterm.state == WCM_WRAPPER_IDLE) && (WCM_ConnectAsync(gAterm.beacon, gAterm.wepKey, gAterm.connectOption) == 3)) {
        gAterm.state = WCM_WRAPPER_CONNECTING;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

s32 atermset_GetAdapterMac(void) {
    OS_GetMacAddress();
    return 1;
}

/* Begins to switch the wireless off, or first what must end before that. */
s32 UtilAcWcm_Cleanup(void) {
    s32 irq;

    irq = OS_DisableInterrupts();
    if (gAterm.state == WCM_WRAPPER_IDLE) {
        if (WCM_CleanupAsync() != 3) {
            OS_RestoreInterrupts(irq);
            return 0;
        }
        gAterm.state = WCM_WRAPPER_ENDING;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    if (atermset_APCi_MoveIdleState() == 1) {
        gAterm.state = WCM_WRAPPER_ENDING;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

s32 APC_GetState(void) {
    return gAterm.state;
}

/* Begins to leave the access point; 0 if there is none. */
s32 UtilAcWcm_Disconnect(void) {
    s32 irq;

    irq = OS_DisableInterrupts();
    if ((gAterm.state == WCM_WRAPPER_CONNECTED) && (WCM_DisconnectAsync() == 3)) {
        gAterm.state = WCM_WRAPPER_BUSY;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

void UtilAc_OnAlarm(s32 event) {
    Call_AtermApc_callback(event, 0);
}

/* Puts an event in the ring of 4; if it is full the event is lost. */
void AtermApc_callback(s32 event) {
    s32 next;

    next = gAterm.eventWrite + 1;
    if ((next != gAterm.eventRead) && (gAterm.eventWrite != (gAterm.eventRead + 3))) {
        gAtermEvents[gAterm.eventWrite] = event;
        gAterm.eventWrite = next;
        if (next >= 4) {
            gAterm.eventWrite = 0;
        }
    }
}
