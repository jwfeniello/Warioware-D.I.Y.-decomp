/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PM_SendUtilityCommand main_0209b9ac_usa_ghidra_infer
#define PMi_DummyCallback target_0209b674
#define PM_SendUtilityCommandAsync target_0209b928
#define gPMWaitBusy target_020c7fb4
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void PMi_DummyCallback(u32 result, void *arg);
extern u32 PM_SendUtilityCommandAsync(u32 request, u32 parameter, u16 *reply, void (*callback)(u32, void *),
                                      void *arg);
extern void (*gPMWaitBusy)(void);

/* Sends a request to the ARM7 and waits for the answer; 0 is success. The
 * code keeps the fourth register argument on the stack, so the function has
 * one parameter more than it uses. */
u32 PM_SendUtilityCommand(u32 request, u32 parameter, u16 *reply, u32 unused) {
    u32 result;
    u32 kept = unused;
    u32 sent = PM_SendUtilityCommandAsync(request, parameter, reply, PMi_DummyCallback, &result);

    if (sent == 0) {
        gPMWaitBusy();
        return result;
    }
    return sent;
}
