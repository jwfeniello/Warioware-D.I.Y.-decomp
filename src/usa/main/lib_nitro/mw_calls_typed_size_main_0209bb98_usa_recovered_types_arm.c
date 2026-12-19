/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PMi_ForceToPowerOff main_0209bb98_usa_recovered_types
#define gPMWaitBusy target_020c7fb4
#define PMi_DummyCallback target_0209b674
#define PM_ForceToPowerOffAsync target_0209bb44
#define PMi_WaitBusy target_0209b588
#define PMi_WaitBusyIrqMasked target_0209b5c8
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void PMi_DummyCallback(u32 result, void *arg);
extern u32 PM_ForceToPowerOffAsync(void (*callback)(u32, void *), void *arg);
extern void PMi_WaitBusy(void);
extern void PMi_WaitBusyIrqMasked(void);
extern void (*gPMWaitBusy)(void);

/* Asks for the power-off and waits for the answer; 0 is success. */
u32 PMi_ForceToPowerOff(void) {
    u32 result;
    u32 sent = PM_ForceToPowerOffAsync(PMi_DummyCallback, &result);

    if (sent != 0) {
        return sent;
    }
    gPMWaitBusy = PMi_WaitBusyIrqMasked;
    gPMWaitBusy();
    gPMWaitBusy = PMi_WaitBusy;
    return result;
}
