#include "wwdiy/nitro_libs.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern PMWork PMi_Work;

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
