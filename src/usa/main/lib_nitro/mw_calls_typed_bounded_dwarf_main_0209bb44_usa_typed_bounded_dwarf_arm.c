/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PM_ForceToPowerOffAsync main_0209bb44_usa_typed_bounded_dwarf
#define gPMWaitBusy target_020c7fb4
#define PM_SendUtilityCommandAsync target_0209b928
#define PMi_LCDOnAvoidReset target_0209c420
#define PMi_WaitBusyAny target_0209b618
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern u32 PM_SendUtilityCommandAsync(u32 request, u32 parameter, u16 *reply, void (*callback)(u32, void *),
                                      void *arg);
extern void PMi_LCDOnAvoidReset(void);
extern void PMi_WaitBusyAny(void);
extern void (*gPMWaitBusy)(void);

#define PM_REQUEST_POWER_OFF 14

/* Asks the ARM7 to switch the DS off. The screens are put right before, which
 * has to work with the interrupts off too. */
u32 PM_ForceToPowerOffAsync(void (*callback)(u32, void *), void *arg) {
    void (*waitBusy)(void) = gPMWaitBusy;

    gPMWaitBusy = PMi_WaitBusyAny;
    PMi_LCDOnAvoidReset();
    gPMWaitBusy = waitBusy;
    return PM_SendUtilityCommandAsync(PM_REQUEST_POWER_OFF, 0, NULL, callback, arg);
}
