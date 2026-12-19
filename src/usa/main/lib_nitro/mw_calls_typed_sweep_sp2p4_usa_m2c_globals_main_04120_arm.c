/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PMi_SetLED main_0209ba54_usa_m2c_globals_sweep_sp2p4_natural
#define PM_SetBackLight main_0209bb10_usa_m2c_globals_sweep_sp2p4_natural
#define PMi_DummyCallback target_0209b674
#define gPMWaitBusy target_020c7fb4
#define PMi_SetLEDAsync target_0209b9f0
#define PM_SetBackLightAsync target_0209ba88
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void PMi_DummyCallback(u32 result, void *arg);
extern u32 PMi_SetLEDAsync(u32 pattern, void (*callback)(u32, void *), void *arg);
extern u32 PM_SetBackLightAsync(u32 screens, u32 on, void (*callback)(u32, void *), void *arg);
extern void (*gPMWaitBusy)(void);

/* Sets the power light and waits for it; 0 is success. */
u32 PMi_SetLED(u32 pattern) {
    u32 result;
    u32 sent = PMi_SetLEDAsync(pattern, PMi_DummyCallback, &result);

    if (sent != 0) {
        return sent;
    }
    gPMWaitBusy();
    return result;
}

/* Switches the light behind the upper (0), the lower (1) or both screens (2)
 * and waits for it; 0 is success. */
u32 PM_SetBackLight(u32 screens, u32 on) {
    u32 result;
    u32 sent = PM_SetBackLightAsync(screens, on, PMi_DummyCallback, &result);

    if (sent != 0) {
        return sent;
    }
    gPMWaitBusy();
    return result;
}
