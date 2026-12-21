#include "wwdiy/dwc_core.h"

void OS_LockMutex();
void OS_UnlockMutex();
void OS_RestoreInterrupts();
void atermset_SendBroadcast();
extern u8 gAtermMutex[];
extern s32 OS_DisableInterrupts();
extern s32 gAtermEvents[4];
extern AtermState gAterm;

/* The socket library's allocator: the caller's, behind a mutex. */
s32 atermset_soAlloc(s32 name, s32 size) {
    s32 memory;

    if (size > 0) {
        OS_LockMutex(gAtermMutex);
        memory = gAterm.alloc(size);
        OS_UnlockMutex(gAtermMutex);
        return memory;
    }
    return 0;
}

void atermset_SendFrame(s32 context, void *unused, void *frame, s32 length) {
    atermset_SendBroadcast(context, frame, length);
}

void atermset_soFree(s32 name, s32 memory, s32 size) {
    if ((memory != 0) && (size > 0)) {
        OS_LockMutex(gAtermMutex);
        gAterm.release(memory);
        OS_UnlockMutex(gAtermMutex);
    }
}

/* Takes the oldest event out of the ring; 0 if there is none. */
s32 AtermApc_GetEvent(void) {
    s32 irq;
    s32 next;
    s32 event;

    irq = OS_DisableInterrupts();
    if (gAterm.eventWrite == gAterm.eventRead) {
        event = 0;
    } else {
        event = gAtermEvents[gAterm.eventRead];
        next = gAterm.eventRead + 1;
        gAterm.eventRead = next;
        if (next >= 4) {
            gAterm.eventRead = 0;
        }
    }
    OS_RestoreInterrupts(irq);
    return event;
}
