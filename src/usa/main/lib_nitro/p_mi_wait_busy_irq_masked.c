#include "wwdiy/nitro_libs.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern PMWork PMi_Work;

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
