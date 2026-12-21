#include "wwdiy/nitro_libs.h"

extern PMWork PMi_Work;
extern int OS_GetProcMode(void);
extern void PXIi_HandlerRecvFifoNotEmpty(void);

#define PROC_MODE_IRQ 0x12

/* Waits for the ARM7's answer to a power management request. In an interrupt
 * handler the one for the FIFO cannot run, so it is called here. The normal
 * gPMWaitBusy. */
void PMi_WaitBusy(void) {
    volatile BOOL *lock = &PMi_Work.lock;

    if (!PMi_Work.lock) {
        return;
    }
    do {
        if (OS_GetProcMode() == PROC_MODE_IRQ) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    } while (*lock);
}
