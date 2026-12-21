#include "wwdiy/nitro_libs.h"

extern PMWork PMi_Work;
extern u32 OS_GetCpsrIrq(void);
extern int OS_GetProcMode(void);
extern void PXIi_HandlerRecvFifoNotEmpty(void);

#define REG_IME REG16(0x04000208)
#define CPSR_IRQ_DISABLED 0x80
#define PROC_MODE_IRQ 0x12

/* PMi_WaitBusy while PMi_LCDOnAvoidReset runs: reads the ARM7's words here
 * when the interrupts are off and inside interrupt handlers. */
void PMi_WaitBusyAny(void) {
    volatile BOOL *lock = &PMi_Work.lock;

    if (!PMi_Work.lock) {
        return;
    }
    do {
        if (OS_GetCpsrIrq() == CPSR_IRQ_DISABLED || REG_IME == 0 || OS_GetProcMode() == PROC_MODE_IRQ) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    } while (*lock);
}
