#include "wwdiy/nitro_libs.h"

extern PMWork PMi_Work;
extern u32 OS_GetCpsrIrq(void);
extern void PXIi_HandlerRecvFifoNotEmpty(void);

#define REG_IME REG16(0x04000208)
#define CPSR_IRQ_DISABLED 0x80

/* PMi_WaitBusy for the last request, the power-off: reads the ARM7's words
 * here when the interrupts are off. */
void PMi_WaitBusyIrqMasked(void) {
    volatile BOOL *lock = &PMi_Work.lock;

    if (!PMi_Work.lock) {
        return;
    }
    do {
        if (OS_GetCpsrIrq() == CPSR_IRQ_DISABLED || REG_IME == 0) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    } while (*lock);
}
