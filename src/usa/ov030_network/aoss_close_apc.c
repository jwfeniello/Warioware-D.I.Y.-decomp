#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_lib_network.h"

void target_0207a5f4();        /* SOC_Socket */
void SOC_Close();
void OS_Sleep();
void OS_SendMessage();
s32 OS_DisableInterrupts();
void OS_RestoreInterrupts();
extern u8 gAossLinkQueue[];
extern WcmWrapper gApc;
extern s32 apc_APCi_MoveIdleState();
s32 target_02084af0();         /* WCM_Init */
s32 WCM_CleanupAsync();
s32 WCM_DisconnectAsync();
void apc_APCi_Notify();

void AOSS_Close(void) {
    SOC_Close();
}

/* Both events end up in the queue that aosslink waits on. */
void aosslink_alarmCallback(s32 event) {
    OS_SendMessage(gAossLinkQueue, event, 0);
}

void aosslink_aoss_apc_callback(s32 event) {
    OS_SendMessage(gAossLinkQueue, event, 0);
}

s32 AOSS_Strlen(const s8 *text) {
    s32 length;

    length = 0;
    if (*text != 0) {
        do {
            length += 1;
        } while (*(text + length) != 0);
    }
    return length;
}

void AOSS_Socket(void) {
    target_0207a5f4();
}

/* Starts the wireless manager in the caller's memory: its options, work
 * and access point list share it. Returns 0 if that fails. */
s32 APC_Init(WcmWrapperCallback callback, s32 memory, s32 size) {
    s32 savedSize;
    s32 config;
    s32 irq;
    s32 wcmWork;
    s32 beacon;

    savedSize = size;
    irq = OS_DisableInterrupts();
    config = (memory + 0x53) & ~3;
    gApc.wepKey = (void *) memory;
    gApc.config = (WcmWrapperConfig *) config;
    wcmWork = (config + 0x2F) & ~0x1F;
    gApc.wcmWork = (void *) wcmWork;
    beacon = (wcmWork + 0x231F) & ~0x1F;
    gApc.beacon = (void *) beacon;
    ((WcmWrapperConfig *) config)->apList = (beacon + 0xDF) & ~0x1F;
    gApc.config->apListSize = (memory + savedSize) - gApc.config->apList;
    gApc.config->option_0C = 0;
    gApc.config->dmaNo = 3;
    gApc.callback = callback;
    if (gApc.state == WCM_WRAPPER_NONE) {
        if (target_02084af0(gApc.wcmWork, 0x2300) != 0) {
            OS_RestoreInterrupts(irq);
            return 0;
        }
        gApc.state = WCM_WRAPPER_INITIALIZED;
        goto startup;
    }
startup:
    if (gApc.state == WCM_WRAPPER_INITIALIZED) {
        if (WCM_StartupAsync(gApc.config, apc_APCi_Notify) != 3) {
            OS_RestoreInterrupts(irq);
            return 0;
        }
        gApc.state = WCM_WRAPPER_BUSY;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

void AOSSi_Sleep(void) {
    OS_Sleep();
}

/* Begins to leave the access point; 0 if there is none. */
s32 APC_Disconnect(void) {
    s32 irq;

    irq = OS_DisableInterrupts();
    if ((gApc.state == WCM_WRAPPER_CONNECTED) && (WCM_DisconnectAsync() == 3)) {
        gApc.state = WCM_WRAPPER_BUSY;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

/* Begins to switch the wireless off, or first what must end before that. */
s32 APC_End(void) {
    s32 irq;

    irq = OS_DisableInterrupts();
    if (gApc.state == WCM_WRAPPER_IDLE) {
        if (WCM_CleanupAsync() != 3) {
            OS_RestoreInterrupts(irq);
            return 0;
        }
        gApc.state = WCM_WRAPPER_ENDING;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    if (apc_APCi_MoveIdleState() == 1) {
        gApc.state = WCM_WRAPPER_ENDING;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    OS_RestoreInterrupts(irq);
    return 0;
}
