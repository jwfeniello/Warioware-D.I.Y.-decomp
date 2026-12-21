#include "wwdiy/nitro_libs.h"

extern PMWork PMi_Work;
extern BOOL PXI_IsCallbackReady(int tag, int processor);
extern void PXI_Init(void);
extern void PXI_SetFifoRecvCallback(int tag, void *callback);
extern void PMi_CommonCallback();
extern void WaitByLoop(u32 cycles);

#define PXI_POWER_MANAGEMENT 8
#define PXI_ARM7 1
#define SHARED_VBLANK_COUNT (*(u32 *)0x027FFC3C)

/* Opens the line to the ARM7's power management and waits for its side. */
void PM_Init(void) {
    u32 count;

    if (PMi_Work.initialized) {
        return;
    }
    PMi_Work.initialized = TRUE;
    PMi_Work.lock = FALSE;
    PMi_Work.callback = NULL;
    PXI_Init();
    if (!PXI_IsCallbackReady(PXI_POWER_MANAGEMENT, PXI_ARM7)) {
        do {
            WaitByLoop(100);
        } while (!PXI_IsCallbackReady(PXI_POWER_MANAGEMENT, PXI_ARM7));
    }
    PXI_SetFifoRecvCallback(PXI_POWER_MANAGEMENT, PMi_CommonCallback);
    count = SHARED_VBLANK_COUNT;
    PMi_Work.lcdOnCount = count;
    PMi_Work.lcdOffCount = count;
}
